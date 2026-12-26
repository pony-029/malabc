# -*- coding: utf-8 -*-
"""Pilot L1 workspace TOML validator/budget fail-fast + C header/linker/Rust config generator + red samples (incl. DMA/ISR + nested cell peak)."""
import glob, hashlib, io, json, os, re, sqlite3, subprocess, sys, time
try: import tomllib as toml
except Exception:
    try: import tomli as toml
    except Exception: import toml
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0,os.path.join(ROOT,'contracts')); import contract_manifest as CM; import typed_schema as TS
_FUNC_CACHE=None
def load_function_contracts():
    global _FUNC_CACHE
    if _FUNC_CACHE is None:
        doc=toml.loads(io.open(os.path.join(ROOT,'contracts','functions','mvp.functions.toml'),encoding='utf-8').read())
        _FUNC_CACHE={f['name']:f for f in doc.get('functions',[])}
    return _FUNC_CACHE
def parse_cell_dtype(dtype):
    s=(dtype or '').strip()
    if not s.startswith('cell('): return None
    ok=set('abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_')
    def parse_desc(text):
        text=text.strip()
        if not text: raise ValueError('empty dtype')
        if not text.startswith('cell('):
            if any(ch not in ok for ch in text): raise ValueError('bad leaf '+text)
            return ('leaf',text)
        if not text.endswith(')'): raise ValueError('unclosed cell(')
        inner=text[5:-1]; depth=0; sep=-1
        for i,ch in enumerate(inner):
            if ch=='(': depth+=1
            elif ch==')':
                depth-=1
                if depth<0: raise ValueError('unbalanced )')
            elif ch==':' and depth==0: sep=i; break
        if sep<0: raise ValueError('missing :')
        sh=inner[:sep]; rest=inner[sep+1:]
        if 'x' not in sh: raise ValueError('missing x shape')
        rs,cs=sh.split('x',1); r=int(rs); c=int(cs)
        if r<=0 or c<=0: raise ValueError('nonpositive shape')
        return ('cell',r,c,parse_desc(rest))
    return parse_desc(s)
def nested_cell_peak_bytes(dtype, rows, cols, elem_bytes, ptr_bytes):
    desc=parse_cell_dtype(dtype)
    if desc is None: return None
    def held(d):
        if d[0]=='leaf': return elem_bytes
        _,r,c,inner=d
        return r*c*(ptr_bytes+held(inner))
    return rows*cols*(ptr_bytes+held(desc))
def dma_isr_error(d, fn):
    uses_dma=any(a.get('dma') for a in d.get('allocations',[]))
    return bool(uses_dma and not (fn and fn.get('isr_safe') and fn.get('reentrant')))
def validate(path, con, is_red=False):
    d=toml.loads(io.open(path,encoding='utf-8').read()); errs=[]
    try: TS.validate_workspace(d)
    except TS.SchemaError as e: errs.append((e.code, str(e))); return d,errs,{}, {}, {}
    d.setdefault('malloc_allowed',False)
    pid=d['target_profile_id']; pv=d['target_profile_version']; prof=con.execute('SELECT * FROM target_profiles WHERE id=? AND version=?',(pid,pv)).fetchone()
    if not prof: errs.append(('MW-MAP-008','target profile missing'))
    p_malloc=bool(prof[7]) if prof else True
    ptr_bytes=(prof[5]//8) if (prof and prof[5] in (32,64)) else 8
    if d.get('units')!='bytes': errs.append(('MW-UNIT-009','units must be bytes'))
    if d.get('malloc_allowed') and not p_malloc: errs.append(('MW-MALLOC-003','malloc not allowed by target profile'))
    if d.get('heap_bytes',0)!=0 or d.get('stack_peak_bytes',0)>d.get('stack_limit_bytes',0): errs.append(('MW-BUDGET-002','heap/stack budget'))
    secs={r[0]:(r[1],r[2],r[3],r[4],r[5]) for r in con.execute('SELECT name,capacity_bytes,align_bytes,dma_capable,max_array_bytes,kind FROM target_sections WHERE profile_id=? AND profile_version=?',(pid,pv))}
    # budgets
    bmap={b['section']:b for b in d.get('budgets',[])}
    for s,b in bmap.items():
        if s not in secs: errs.append(('MW-MAP-008','unknown section '+s)); continue
        if b.get('bytes',0)<0 or b.get('bytes',0)>secs[s][0]: errs.append(('MW-BUDGET-002','section capacity '+s))
    used={}; align_ok=True; dyn_ok=True
    for a in d.get('allocations',[]):
        sec=a['section'];
        if sec not in secs: errs.append(('MW-MAP-008','unknown alloc section '+sec)); continue
        al=a.get('align_bytes',1)
        if al<=0 or (al & (al-1))!=0 or al>64: errs.append(('MW-ALIGN-001','bad align id '+a['id']))
        cap_align=secs[sec][1]
        if al>cap_align and not is_red: errs.append(('MW-ALIGN-001','align exceeds section'))
        if a.get('dynamic'):
            bounds=a.get('dynamic_bounds',[])
            if not bounds: errs.append(('MW-DYNSHAPE-004','dynamic shape missing bound '+a['id']))
            else:
                mx=max(bounds)
                if mx>secs[sec][0] or (secs[sec][3] is not None and mx>secs[sec][3]):
                    errs.append(('MW-DYNSHAPE-004','dynamic bound %d exceeds cap in %s'%(mx,sec)))
        if a.get('bytes', a.get('rows',1)*a.get('cols',1)*a.get('elem_bytes',8))<0: errs.append(('MW-UNIT-009','bad bytes'))
        if a.get('dma'):
            if not secs[sec][2]: errs.append(('MW-DMA-006','dma unsupported in '+sec))
            else:
                bsz=a.get('bytes',0)
                if bsz<=0 or bsz>secs[sec][0] or (secs[sec][3] is not None and bsz>secs[sec][3]):
                    errs.append(('MW-DMA-006','dma buffer bounds exceeded in '+sec))
        if secs[sec][3] is not None and a.get('bytes',0)>secs[sec][3]: errs.append(('MW-BUDGET-002','max array '+a['id']))
        try: npk=nested_cell_peak_bytes(a.get('dtype',''),a.get('rows',1),a.get('cols',1),a.get('elem_bytes',8),ptr_bytes)
        except Exception as e:
            npk=None; errs.append(('MW-UNIT-009','bad nested cell dtype '+str(a.get('dtype'))+': '+str(e)))
        if npk is not None:
            if npk>secs[sec][0]: errs.append(('MW-CELLPEAK-016','nested cell peak %d exceeds section capacity in '%npk+sec))
            if secs[sec][3] is not None and npk>secs[sec][3]: errs.append(('MW-CELLPEAK-016','nested cell peak %d exceeds max array in '%npk+sec))
            blim=bmap.get(sec,{}).get('bytes')
            if blim is not None and npk>blim: errs.append(('MW-CELLPEAK-016','nested cell peak %d exceeds budget %d in %s'%(npk,blim,sec)))
        used[sec]=used.get(sec,0)+max(a.get('bytes',0), npk or 0)
        if 'max_array_bytes' not in a and 'rows' not in a: errs.append(('MW-UNIT-009','missing size'))
    # scratch life overlap per reuse_group + budget accounting
    pools=d.get('scratch_pools',[])
    for i,p in enumerate(pools):
        sec=p['section']; al=p.get('align_bytes',1)
        if al<=0 or (al & (al-1))!=0: errs.append(('MW-ALIGN-001','scratch align '+p['pool_id']))
        for q in pools[i+1:]:
            if q['section']==p['section'] and q.get('reuse_group')==p.get('reuse_group') and not (p['live_to']<=q['live_from'] or q['live_to']<=p['live_from']):
                errs.append(('MW-SCRATCH-005','scratch live overlap '+p['pool_id']+'/'+q['pool_id']))
        # scratch bytes checked in section budget (peak via sum; conservative)
        used[sec]=used.get(sec,0)+p.get('bytes',0)
    for sec,amt in used.items():
        b=bmap.get(sec,{}).get('bytes', secs.get(sec,(0,))[0])
        if amt>b: errs.append(('MW-BUDGET-002','used %d > budget %d in %s'%(amt,b,sec)))
    if not d.get('overflow_policy'): errs.append(('MW-OVF-007','missing overflow_policy'))
    if any(a.get('dma') for a in d.get('allocations',[])):
        fn=load_function_contracts().get(d.get('function'))
        if dma_isr_error(d,fn): errs.append(('MW-DMAISR-015','dma requires reentrant+isr_safe function mapping '+str(d.get('function'))))
    if not con.execute("SELECT 1 FROM mappings WHERE ms_id IN (SELECT id FROM matlab_symbols WHERE display_name=?)",(d.get('function',''),)).fetchone():
        errs.append(('MW-MAP-008','function mapping missing'))
    return d,errs,secs,bmap,used
def gen(d,secs,bmap,outdir):
    os.makedirs(outdir,exist_ok=True); name=d['id']; up=name.upper()
    hdr=['#ifndef %s_WORKSPACE_CONFIG_H'%up,'#define %s_WORKSPACE_CONFIG_H'%up,'/* generated from contracts/workspaces/%s.workspace.toml; profile=%s:%s; ws=%s:%s */'%(name,d['target_profile_id'],d['target_profile_version'],name,d['version'])]
    for s,b in bmap.items():
        hdr.append('#define %s_%s_BUDGET_BYTES %du'%(up,s.upper(),b['bytes']))
    hdr.append('#define %s_STACK_LIMIT_BYTES %du'%(up,d['stack_limit_bytes'])); hdr.append('#define %s_STACK_PEAK_BYTES %du'%(up,d['stack_peak_bytes'])); hdr.append('#define %s_HEAP_BYTES %du'%(up,d['heap_bytes']))
    hdr.append('#define %s_MALLOC_ALLOWED 0u'%up)
    for a in d.get('allocations',[]): hdr.append('#define %s_ALLOC_%s_BYTES %du'%(up,a['id'].upper(),a['bytes']))
    hdr.append('_Static_assert(%s_STACK_PEAK_BYTES <= %s_STACK_LIMIT_BYTES, "stack budget");'%(up,up)); hdr.append('#endif')
    io.open(os.path.join(outdir,'workspace_config.h'),'w',encoding='utf-8',newline='\n').write('\n'.join(hdr)+'\n')
    ld=['/* generated linker script pilot */','MEMORY','{']
    for s,(cap,align,dma,maxarr,kind) in secs.items(): ld.append('  %s (rw) : ORIGIN = 0x00000000, LENGTH = %d'%(s.upper(),cap))
    byup={k.upper():k for k in secs}
    ram=byup.get('DTCM') or byup.get('TCM') or (sorted(secs)[0] if secs else 'RAM')
    ld+=['}','SECTIONS {','  .stack (NOLOAD) : { *(.stack) } > %s'%ram.upper(),'  .scratch (NOLOAD) : { *(.scratch) } > %s'%ram.upper(),'}']
    io.open(os.path.join(outdir,'linker.ld'),'w',encoding='utf-8',newline='\n').write('\n'.join(ld)+'\n')
    rs=['// generated from workspace contract; do not edit','#![allow(dead_code)]']
    for s,b in bmap.items(): rs.append('pub const %s_%s_BUDGET_BYTES: usize = %d;'%(up,s.upper(),b['bytes']))
    rs += ['pub const %s_STACK_LIMIT_BYTES: usize = %d;'% (up,d['stack_limit_bytes']),'pub const %s_STACK_PEAK_BYTES: usize = %d;'%(up,d['stack_peak_bytes']),'pub const %s_HEAP_BYTES: usize = %d;'%(up,d['heap_bytes']),'const _: () = assert!(%s_STACK_PEAK_BYTES <= %s_STACK_LIMIT_BYTES);'%(up,up),'const _: () = assert!(%s_HEAP_BYTES == 0);'%up]
    io.open(os.path.join(outdir,'config.rs'),'w',encoding='utf-8',newline='\n').write('\n'.join(rs)+'\n')
    return {f:hashlib.sha256(io.open(os.path.join(outdir,f),'rb').read()).hexdigest()[:16] for f in ('workspace_config.h','linker.ld','config.rs')}
def compile_checks(outdir):
    cfile=os.path.join(outdir,'_syntax_check.c')
    io.open(cfile,'w',encoding='utf-8',newline='\n').write('#include "workspace_config.h"\nint main(void){return 0;}\n')
    cr=subprocess.run(['gcc','-std=c11','-Wall','-Wextra','-Werror','-fsyntax-only','-I',outdir,cfile],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
    rr=subprocess.run(['rustc','--crate-type','lib','--emit=metadata','-o',os.path.join(outdir,'_syntax_check.rmeta'),os.path.join(outdir,'config.rs')],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
    for p in (cfile,os.path.join(outdir,'_syntax_check.rmeta')):
        if os.path.isfile(p): os.remove(p)
    return {'c_header_rc':cr.returncode,'rust_config_rc':rr.returncode,'c_stderr_tail':cr.stdout.decode('utf-8','replace')[-200:],'rust_stderr_tail':rr.stdout.decode('utf-8','replace')[-200:]}
def cargo_build_contracts():
    mp=os.path.join(ROOT,'rust','matlabc-contracts','Cargo.toml')
    for extra in (['--offline'],[]):
        try:
            r=subprocess.run(['cargo','build','--manifest-path',mp,'--quiet']+extra,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=300)
            if r.returncode==0: return True
        except Exception:
            return False
    return False
def rust_writer(workspace_toml, outdir, rule_set_hash, evidence_root, c_rc, rust_rc):
    exe=os.path.join(ROOT,'rust','matlabc-contracts','target','debug','matlabc-contracts'+('.exe' if os.name=='nt' else ''))
    if not os.path.isfile(exe) and not cargo_build_contracts(): return None
    if not os.path.isfile(exe): return None
    tmp=os.path.join(outdir,'.manifest_rust.tmp')
    if os.path.isfile(tmp): os.remove(tmp)
    r=subprocess.run([exe,'generate-manifest',workspace_toml,outdir,rule_set_hash,evidence_root,tmp,str(c_rc),str(rust_rc)],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
    if r.returncode!=0 or not os.path.isfile(tmp): return None
    b=io.open(tmp,'rb').read(); os.remove(tmp); return b
def generated_artifacts_sha(outdir):
    h=hashlib.sha256()
    for f in ('manifest.mcbc','workspace_config.h','linker.ld','config.rs'):
        h.update(f.encode()); h.update(b'\0'); h.update(io.open(os.path.join(outdir,f),'rb').read()); h.update(b'\0')
    return h.hexdigest()
def generated_same_source_check(d, secs, bmap, outdir):
    try:
        hdr=io.open(os.path.join(outdir,'workspace_config.h'),encoding='utf-8').read()
        rs=io.open(os.path.join(outdir,'config.rs'),encoding='utf-8').read()
        ld=io.open(os.path.join(outdir,'linker.ld'),encoding='utf-8').read()
        up=d['id'].upper(); issues=[]
        for s,b in bmap.items():
            hv=re.search(r'#define\s+%s_%s_BUDGET_BYTES\s+(\d+)u'%(re.escape(up),re.escape(s.upper())),hdr)
            rv=re.search(r'pub const %s_%s_BUDGET_BYTES: usize = (\d+);'%(re.escape(up),re.escape(s.upper())),rs)
            if not hv or int(hv.group(1))!=b['bytes']: issues.append('h_budget:'+s)
            if not rv or int(rv.group(1))!=b['bytes']: issues.append('rs_budget:'+s)
        for key,val in (('STACK_LIMIT_BYTES',d['stack_limit_bytes']),('STACK_PEAK_BYTES',d['stack_peak_bytes']),('HEAP_BYTES',d['heap_bytes'])):
            hv=re.search(r'#define\s+%s_%s\s+(\d+)u'%(re.escape(up),key),hdr)
            rv=re.search(r'pub const %s_%s: usize = (\d+);'%(re.escape(up),key),rs)
            if not hv or int(hv.group(1))!=val: issues.append('h_'+key)
            if not rv or int(rv.group(1))!=val: issues.append('rs_'+key)
        for a in d.get('allocations',[]):
            hv=re.search(r'#define\s+%s_ALLOC_%s_BYTES\s+(\d+)u'%(re.escape(up),re.escape(a['id'].upper())),hdr)
            if not hv or int(hv.group(1))!=a['bytes']: issues.append('h_alloc:'+a['id'])
        for s,(cap,align,dma,maxarr,kind) in secs.items():
            m=re.search(r'^\s*%s\s+\(rw\)\s*:\s*ORIGIN\s*=\s*0x[0-9A-Fa-f]+,\s*LENGTH\s*=\s*(\d+)'%re.escape(s.upper()),ld,re.M)
            if not m or int(m.group(1))!=cap: issues.append('linker:'+s)
        if '_Static_assert(' not in hdr: issues.append('h_static_assert_missing')
        if 'const _: () = assert!(' not in rs: issues.append('rs_assert_missing')
        return len(issues)==0, issues
    except Exception as e:
        return False,['exception:'+str(e)]
def main():
    subprocess.run([sys.executable,os.path.join(ROOT,'contracts','pilot_validate.py')],check=True,stdout=subprocess.DEVNULL)
    # mapping pilot builds mappings, then reopen DB (else pilot_validate resets)
    subprocess.run([sys.executable,os.path.join(ROOT,'contracts','pilot_mappings.py')],check=True,stdout=subprocess.DEVNULL)
    con=sqlite3.connect(os.path.join(ROOT,'contracts','index','contracts.sqlite'))
    now=time.strftime('%Y-%m-%d %H:%M:%S'); out=[]; errs_all=[]
    for vp in sorted(glob.glob(os.path.join(ROOT,'contracts','workspaces','pilot_*.workspace.toml'))):
        d,errs,secs,bmap,used=validate(vp,con)
        if errs:
            errs_all.append({'file':os.path.basename(vp),'errors':errs}); continue
        con.execute('INSERT OR REPLACE INTO workspaces VALUES(?,?,?,?,?,?)',(d['id'],d['version'],d['algorithm_id'],d['target_profile_id'],d['target_profile_version'],json.dumps({'malloc_allowed':False,'overflow_policy':d['overflow_policy'],'stack_limit_bytes':d['stack_limit_bytes']})))
        for a in d['allocations']: con.execute('INSERT OR REPLACE INTO allocations(workspace_id,workspace_version,alloc_id,name,section,dtype,shape_json,dynamic_bounds_json,align_bytes,dma,bytes,elem_bytes) VALUES(?,?,?,?,?,?,?,?,?,?,?,?)',(d['id'],d['version'],a['id'],a['name'],a['section'],a['dtype'],json.dumps([a.get('rows'),a.get('cols')]),json.dumps(a.get('dynamic_bounds',[])),a['align_bytes'],1 if a.get('dma') else 0,a.get('bytes',0),a.get('elem_bytes',0)))
        for s,b in bmap.items(): con.execute('INSERT OR REPLACE INTO workspace_budgets VALUES(?,?,?,?,?,?)',(d['id'],d['version'],s,b['bytes'],b.get('stack_bytes',0),b.get('heap_bytes',0)))
        for p in d.get('scratch_pools',[]): con.execute('INSERT OR REPLACE INTO scratch_pools VALUES(?,?,?,?,?,?,?,?,?)',(d['id'],d['version'],p['pool_id'],p['section'],p['bytes'],p['align_bytes'],p['reuse_group'],p['live_from'],p['live_to']))
        con.commit(); outdir=os.path.join(ROOT,'contracts','generated',d['id'])
        gen_hashes=gen(d,secs,bmap,outdir); cc=compile_checks(outdir)
        same_ok,ss_issues=generated_same_source_check(d,secs,bmap,outdir)
        mrows=con.execute('SELECT rules_json,evidence_json FROM mappings WHERE ms_id IN (SELECT id FROM matlab_symbols WHERE display_name=?) ORDER BY mapping_id',(d['function'],)).fetchall()
        rules=sorted({r for rj,_ in mrows for r in json.loads(rj)}); evs=sorted({e for _,ej in mrows for e in json.loads(ej)})
        rule_set_hash=hashlib.sha256(json.dumps(rules,separators=(',',':')).encode('utf-8')).hexdigest()
        evidence_root=hashlib.sha256(json.dumps(evs,separators=(',',':')).encode('utf-8')).hexdigest()
        payload={'workspace_id':d['id'],'workspace_version':d['version'],'unit':'bytes','used_bytes':used,'budgets':bmap,'stack_peak_bytes':d['stack_peak_bytes'],'stack_limit_bytes':d['stack_limit_bytes'],'heap_bytes':d['heap_bytes'],'malloc_allowed':False,'allocations':d['allocations'],'scratch_pools':d.get('scratch_pools',[]),'generated_sha256_16':gen_hashes,'compile_checks':{'c_header_rc':cc['c_header_rc'],'rust_config_rc':cc['rust_config_rc']}}
        meta={'target_profile_id':d['target_profile_id'],'target_profile_version':d['target_profile_version'],'workspace_id':d['id'],'workspace_version':d['version'],'rule_set_hash':rule_set_hash,'evidence_root':evidence_root,'schema_version':TS.SCHEMA_VERSION,'schema_hash':TS.SCHEMA_HASH}
        if os.environ.get('MATLABC_CONTRACT_WRITER')=='python':
            mbytes=CM.encode(meta,payload); writer='python-explicit'
        else:
            rbytes=rust_writer(vp,outdir,rule_set_hash,evidence_root,cc['c_header_rc'],cc['rust_config_rc'])
            if rbytes is None: raise SystemExit('MANIFEST-ERROR rust writer unavailable/failed for '+d['id']+'; set MATLABC_CONTRACT_WRITER=python to explicitly allow fallback')
            mbytes=rbytes; writer='rust'
        parsed=CM.decode(mbytes)
        m_ok=all(parsed[k]==v for k,v in meta.items()) and parsed['payload']==payload
        if not m_ok: raise SystemExit('MANIFEST roundtrip mismatch '+d['id'])
        io.open(os.path.join(outdir,'manifest.mcbc'),'wb').write(mbytes)
        msha=hashlib.sha256(mbytes).hexdigest()
        gen_art_sha=generated_artifacts_sha(outdir)
        _bp=os.path.join(ROOT,'flow','fullscale_r1594','runtime_contracts','content_binding.json')
        runtime_bundle_sha=json.load(io.open(_bp,encoding='utf-8')).get('content_sha256','') if os.path.isfile(_bp) else ''
        audit={'schema':'workspace-audit/v1','run_id':'FS-R1594-WORKSPACE-PILOT-20261220','workspace_id':d['id'],'workspace_version':d['version'],'target_profile':d['target_profile_id']+':'+d['target_profile_version'],'unit':'bytes','used_bytes':used,'budgets':bmap,'stack_peak_bytes':d['stack_peak_bytes'],'stack_limit_bytes':d['stack_limit_bytes'],'heap_bytes':d['heap_bytes'],'malloc_allowed':False,'generated_sha256_16':gen_hashes,'manifest_sha256':msha,'manifest_sha256_16':msha[:16],'manifest_writer':writer,'generated_artifacts_sha256':gen_art_sha,'runtime_bundle_sha256':runtime_bundle_sha,'schema_version':TS.SCHEMA_VERSION,'schema_hash':TS.SCHEMA_HASH,'rule_set_hash':rule_set_hash,'evidence_root':evidence_root,'compile_checks':{'c_header_rc':cc['c_header_rc'],'rust_config_rc':cc['rust_config_rc']},'same_source_check':{'ok':same_ok,'issues':ss_issues},'checks':['MW-ALIGN-001','MW-BUDGET-002','MW-MALLOC-003','MW-DYNSHAPE-004','MW-SCRATCH-005','MW-DMA-006','MW-OVF-007','MW-MAP-008','MW-UNIT-009','MW-DMAISR-015','MW-CELLPEAK-016'],'ts':now}
        audit_path=os.path.join(outdir,'workspace_audit.json')
        if os.path.isfile(audit_path):
            try:
                prev=json.load(io.open(audit_path,encoding='utf-8')).get('verify_chain_anchor')
            except Exception:
                prev=None
            if prev is not None: audit['verify_chain_anchor']=prev
        io.open(audit_path,'w',encoding='utf-8',newline='\n').write(json.dumps(audit,ensure_ascii=False,indent=2)+'\n')
        out.append({'workspace':d['id'],'errors':0,'used_bytes':used,'generated_sha16':gen_hashes,'manifest_sha16':msha[:16],'manifest_writer':writer,'generated_artifacts_sha256':gen_art_sha,'runtime_bundle_sha256':runtime_bundle_sha,'schema_version':TS.SCHEMA_VERSION,'schema_hash16':TS.SCHEMA_HASH[:16],'manifest_ok':m_ok,'same_source_ok':same_ok,'same_source_issues':ss_issues,'c_header_rc':cc['c_header_rc'],'rust_config_rc':cc['rust_config_rc']})
    # 5 red invalid contracts must fail-fast with expected codes
    expect={'bad_align':'MW-ALIGN-001','bad_budget':'MW-BUDGET-002','bad_dynshape':'MW-DYNSHAPE-004','bad_dynshape_max':'MW-DYNSHAPE-004','bad_malloc':'MW-MALLOC-003','bad_scratch':'MW-SCRATCH-005','bad_dma_isr':'MW-DMAISR-015','bad_dma_bounds':'MW-DMA-006','bad_nested_cell':'MW-CELLPEAK-016','bad_nested_cell_struct':'MW-CELLPEAK-016','bad_unknown':'MW-SCHEMA-010','bad_type':'MW-SCHEMA-010'}
    reds=[]
    for nm,code in expect.items():
        p=os.path.join(ROOT,'contracts','workspaces','invalid',nm+'.workspace.toml'); dd,ee,_,_,_=validate(p,con,is_red=True); got=sorted(set(c for c,_ in ee)); ok=code in got
        reds.append({'file':os.path.basename(p),'expected':code,'got':got,'caught':ok})
    con.close()
    selftest=CM.selftest()
    dma_probe={'allocations':[{'dma':True}]}
    c_selftest={'dma_isr_positive_ok':not dma_isr_error(dma_probe,{'isr_safe':True,'reentrant':True}),'dma_isr_negative_caught':dma_isr_error(dma_probe,{'isr_safe':False,'reentrant':True}),'nested_cell_peak_sample':nested_cell_peak_bytes('cell(4x4:f64)',2,2,8,4),'nested_cell_struct_peak_sample':nested_cell_peak_bytes('cell(4x4:struct)',2,2,8,4)}
    cs_ok=c_selftest['dma_isr_positive_ok'] and c_selftest['dma_isr_negative_caught'] and c_selftest['nested_cell_peak_sample']==784 and c_selftest['nested_cell_struct_peak_sample']==784
    all_green=(not errs_all) and len(out)==3 and selftest['selftest_ok'] and all(x['c_header_rc']==0 and x['rust_config_rc']==0 and x['manifest_ok'] and x.get('same_source_ok') is True for x in out) and all(r['caught'] for r in reds) and cs_ok
    led={'schema':'workspace-pilot/v1','run_id':'FS-R1594-WORKSPACE-PILOT-20261220','ts':now,'workspaces':out,'errors':errs_all,'red_samples':reds,'manifest_selftest':selftest,'constraint_selftest':c_selftest,'all_green':all_green}
    io.open(os.path.join(ROOT,'flow','fullscale_r1594','workspace_pilot_ledger.json'),'w',encoding='utf-8',newline='\n').write(json.dumps(led,ensure_ascii=False,indent=2)+'\n')
    print('WORKSPACE-PILOT:',{'workspaces':len(out),'errors':len(errs_all),'red_caught':sum(1 for r in reds if r['caught']),'red_total':len(reds),'manifest_selftest':selftest,'all_green':all_green,'compile_rcs':[(x['workspace'],x['c_header_rc'],x['rust_config_rc'],x['manifest_sha16']) for x in out]})
if __name__=='__main__': main()
