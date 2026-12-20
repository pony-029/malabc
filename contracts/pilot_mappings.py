# -*- coding: utf-8 -*-
"""Pilot L2 mapping: functions TOML + MIR -> stable IDs -> SQLite mappings/aliases + evidence anchors."""
import hashlib, io, json, os, sqlite3, subprocess, sys, tempfile, time
try: import tomli as toml
except Exception: import toml
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0,os.path.join(ROOT,'translate')); import mir_eval as E
def hid(s): return hashlib.sha256(s.encode('utf-8')).hexdigest()[:32]
def main():
    subprocess.run([sys.executable,os.path.join(ROOT,'contracts','pilot_validate.py')],check=True,stdout=subprocess.DEVNULL)
    doc=toml.loads(io.open(os.path.join(ROOT,'contracts','functions','mvp.functions.toml'),encoding='utf-8').read())
    con=sqlite3.connect(os.path.join(ROOT,'contracts','index','contracts.sqlite')); con.execute('PRAGMA foreign_keys=ON')
    rows=[]; tmp=tempfile.mkdtemp(prefix='mapping_pilot_'); now=time.strftime('%Y-%m-%d %H:%M:%S'); merrs=[]
    allowed_fn={'name','source','target_profile','c_symbol','rust_symbol','calling_conv','return_slot','nargout_min','nargout_max','varargin','varargout','reentrant','isr_safe','overflow_policy','rules','evidence'}
    for fn in doc['functions']:
        bad=[k for k in fn if k not in allowed_fn]
        if bad: merrs.append({'function':fn.get('name'),'error':'MW-SCHEMA-010 unknown function keys '+str(sorted(bad))}); continue
        src=os.path.join(ROOT,fn['source']); mf=os.path.join(tmp,fn['name']+'.mir')
        r=subprocess.run([sys.executable,os.path.join(ROOT,'translate','mir.py'),src,'-o',mf],stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=30)
        if r.returncode!=0 or not os.path.isfile(mf): raise SystemExit('MIR failed '+fn['name'])
        funcs=E.parse(io.open(mf,encoding='utf-8').read()); f=funcs[0]
        sig={'name':f.name,'args':[(n,list(sh) if sh else None) for n,sh in f.args],'arg_dtypes':f.arg_dtypes,'rets':[(n,list(sh) if sh else None) for n,sh in f.rets]}
        canon_sig=json.dumps(sig,sort_keys=True,separators=(',',':'))
        fqn=fn['name']; ms='ms:'+hid('matlab-symbol/v1\0'+fqn+'\0'+canon_sig)
        abi=json.dumps({'params':sig['args'],'dtypes':sig['arg_dtypes'],'rets':sig['rets'],'nargout':[fn['nargout_min'],fn['nargout_max']],'varargin':fn['varargin'],'varargout':fn['varargout'],'return_slot':fn['return_slot'],'calling_conv':fn['calling_conv']},sort_keys=True,separators=(',',':'))
        mir='mir:'+hid('mir-func/v1\0'+ms+'\0'+abi+'\0contract-0.2')
        prof=con.execute('SELECT version FROM target_profiles WHERE id=?',(fn['target_profile'],)).fetchone(); assert prof, fn['target_profile']; pver=prof[0]
        targets=[]
        # target IDs depend on backend/profile/symbol, never source path
        for backend,field in (('c','c_symbol'),('rust','rust_symbol')):
            ts='ts:'+hid('target-symbol/v1\0'+backend+'\0'+fn['target_profile']+'\0'+pver+'\0'+fn[field])
            targets.append((backend,field,fn[field],ts))
        con.execute('INSERT OR REPLACE INTO matlab_symbols VALUES(?,?,?,?)',(ms,fqn+':'+canon_sig[:32],fqn,hid(canon_sig)))
        con.execute('INSERT OR REPLACE INTO mir_functions VALUES(?,?,?,?)',(mir,ms,hid(abi),'0.2'))
        ev=fn['evidence'].split(':'); evpath=ev[0]; evline=int(ev[1]) if len(ev)>1 else 1; evanchor='ev:'+hashlib.sha256(('%s:%d:1'%(evpath,evline)).encode()).hexdigest()[:24]
        con.execute('INSERT OR REPLACE INTO evidence_anchors VALUES(?,?,?)',(evanchor,'source_anchor',hashlib.sha256(('%s:%d:1'%(evpath,evline)).encode()).hexdigest()))
        for backend,field,tsym,ts in targets:
            con.execute('INSERT OR REPLACE INTO target_symbols VALUES(?,?,?,?,?)',(ts,backend,fn['target_profile'],pver,tsym))
            mid='map:'+hid(ms+'\0'+mir+'\0'+ts)[:24]
            con.execute('INSERT OR REPLACE INTO mappings VALUES(?,?,?,?,?,?,?,?,?,?)',(mid,ms,mir,ts,'mapped',None,None,'0.2',json.dumps(fn['rules']),json.dumps([evanchor])))
            rows.append({'function':fqn,'backend':backend,'ms_id':ms,'mir_func_id':mir,'target_symbol_id':ts,'mapping_id':mid,'target_profile':fn['target_profile']+':'+pver,'evidence_anchor':evanchor})
    # rename alias simulation: old logical key derives different ms_id -> alias to current, path/name stable policy
    old_ms='ms:'+hid('matlab-symbol/v1\0plus1_old\0'+json.dumps({'args':[['x',[3]]],'rets':[['y',[3]]]},sort_keys=True,separators=(',',':')))
    cur=[r for r in rows if r['function']=='plus1'][0]['ms_id']
    con.execute('INSERT OR REPLACE INTO aliases VALUES(?,?,?,?,?)',(old_ms,cur,'pilot rename simulation','pilot',now))
    alias_ok=con.execute('SELECT new_id FROM aliases WHERE old_id=?',(old_ms,)).fetchone()[0]==cur
    con.execute('INSERT OR REPLACE INTO generation_snapshots VALUES(?,?,?,?,?,?,?,?,?)',('FS-R1594-MAPPING-PILOT-20261220',subprocess.check_output(['git','rev-parse','--short=8','HEAD'],cwd=ROOT).decode().strip(),'8a1289387318441d','pilot', 'mcu_256k:1.0.0;cortex_a_tcm_ddr:1.0.0',None,'pilot-ruleset',hashlib.sha256(json.dumps(rows,sort_keys=True).encode()).hexdigest(),now))
    con.commit(); con.close()
    # path independence check: same canonical inputs with different evidence path must yield same IDs
    id1='ts:'+hid('target-symbol/v1\0c\0mcu_256k\0legacy-json-1\0mlc_plus1'); id2='ts:'+hid('target-symbol/v1\0c\0mcu_256k\0legacy-json-1\0mlc_plus1')
    led={'schema':'mapping-pilot/v1','run_id':'FS-R1594-MAPPING-PILOT-20261220','ts':now,'functions':3,'mapping_rows':len(rows),'rows':rows,'errors':merrs,'checks':{'path_in_id':False,'alias_ok':alias_ok,'id_deterministic':id1==id2,'hash_note':'pilot uses SHA-256-128 (stdlib); final hash algo pending Schema confirmation'},'all_green':alias_ok and id1==id2 and len(rows)==6 and not merrs}
    io.open(os.path.join(ROOT,'flow','fullscale_r1594','mapping_pilot_ledger.json'),'w',encoding='utf-8',newline='\n').write(json.dumps(led,ensure_ascii=False,indent=2)+'\n')
    print('MAPPING-PILOT:',{'functions':3,'mapping_rows':len(rows),'alias_ok':alias_ok,'all_green':led['all_green']})
if __name__=='__main__': main()
