# -*- coding: utf-8 -*-
"""Read-only Wiki/Graph export from SQLite authoritative index + syntax compile checks for generated artifacts."""
import hashlib, io, json, os, sqlite3, subprocess, sys, tempfile, time
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def main():
    for s in ('pilot_validate.py','pilot_mappings.py','pilot_workspace.py'):
        subprocess.run([sys.executable,os.path.join(ROOT,'contracts',s)],check=True,stdout=subprocess.DEVNULL)
    db=os.path.join(ROOT,'contracts','index','contracts.sqlite'); con=sqlite3.connect('file:'+db+'?mode=ro',uri=True)
    maps=con.execute('SELECT m.mapping_id,m.ms_id,m.mir_id,m.target_id,m.status,t.backend,t.profile_id,t.profile_version,s.display_name,ms.abi_sig_hash FROM mappings m JOIN target_symbols t ON t.id=m.target_id JOIN matlab_symbols s ON s.id=m.ms_id JOIN mir_functions ms ON ms.id=m.mir_id ORDER BY m.mapping_id').fetchall()
    ws=con.execute('SELECT id,version,algorithm_id,target_profile_id,target_profile_version FROM workspaces ORDER BY id,version').fetchall(); alloc=con.execute('SELECT workspace_id,workspace_version,alloc_id,section,dtype,shape_json,align_bytes FROM allocations ORDER BY workspace_id,alloc_id').fetchall(); ev=con.execute('SELECT id,kind FROM evidence_anchors ORDER BY id').fetchall(); snaps=con.execute('SELECT run_id,git_commit,corpus_fp,manifest_hash FROM generation_snapshots ORDER BY created_at').fetchall(); con.close()
    lines=['# Contract Wiki (derived read-only view)','','> 由 `contracts/index/contracts.sqlite` 只读导出；**不是执行真源**，不可反写索引；运行时/生成器只消费二进制/生成配置。','', '## Target Workspaces','']
    for w in ws: lines.append('- `%s:%s` algorithm=`%s` target=`%s:%s`'%w)
    lines+=['','### Allocations']+['- `%s:%s/%s` section=`%s` dtype=`%s` shape=`%s` align=%d'%a for a in alloc]
    lines+=['','## Triplet Mappings (stable IDs; path not identity)','','| mapping | ms_id | mir_id | target_id | backend | profile | function |','|---|---|---|---|---|---|---|']
    for r in maps: lines.append('| `%s` | `%s` | `%s` | `%s` | %s | %s:%s | %s |'%(r[0],r[1],r[2],r[3],r[5],r[6],r[7],r[8]))
    lines+=['','## Evidence Anchors']+['- `%s` (%s)'%e for e in ev]
    lines+=['','## Generation Snapshots']+['- `%s` commit=`%s` corpus_fp=`%s` manifest=`%s`'%s for s in snaps]
    wiki=os.path.join(ROOT,'contracts','wiki','index.md'); os.makedirs(os.path.dirname(wiki),exist_ok=True)
    raw='\n'.join(lines)+'\n'; raw=raw.replace('\n','\r\n'); io.open(wiki,'w',encoding='utf-8',newline='').write(raw)
    # compile-level static checks for all generated workspace artifacts
    tmp=tempfile.mkdtemp(prefix='contract_compile_'); cfile=os.path.join(tmp,'check.c'); io.open(cfile,'w',encoding='utf-8',newline='\n').write('#include "workspace_config.h"\nint main(void){return 0;}\n')
    checks={}
    for w in ws:
        gen=os.path.join(ROOT,'contracts','generated',w[0])
        if not os.path.isfile(os.path.join(gen,'config.rs')) or not os.path.isfile(os.path.join(gen,'workspace_config.h')):
            checks[w[0]]={'c_header':{'rc':-1,'tail':'missing generated artifacts'},'rust_config':{'rc':-1,'tail':'missing generated artifacts'}}; continue
        cr=subprocess.run(['gcc','-std=c11','-Wall','-Wextra','-Werror','-fsyntax-only','-I',gen,cfile],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
        rr=subprocess.run(['rustc','--crate-type','lib','--emit=metadata','-o',os.path.join(tmp,w[0]+'.rmeta'),os.path.join(gen,'config.rs')],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
        checks[w[0]]={'c_header':{'rc':cr.returncode,'tail':cr.stdout.decode('utf-8','replace')[-300:]},'rust_config':{'rc':rr.returncode,'tail':rr.stdout.decode('utf-8','replace')[-300:]}}
    all_compile=all(v['c_header']['rc']==0 and v['rust_config']['rc']==0 for v in checks.values()) and len(checks)==len(ws)
    led={'schema':'wiki-compile-pilot/v1','run_id':'FS-R1594-WIKI-COMPILE-PILOT-20261220','ts':time.strftime('%Y-%m-%d %H:%M:%S'),'wiki':{'path':'contracts/wiki/index.md','sha256':hashlib.sha256(raw.encode('utf-8')).hexdigest(),'mappings':len(maps),'workspaces':len(ws),'allocations':len(alloc),'evidence':len(ev),'snapshots':len(snaps),'read_only_source':'contracts/index/contracts.sqlite'},'compile_checks':checks,'all_green':all_compile and len(maps)==6 and len(ws)==3 and len(alloc)==11}
    io.open(os.path.join(ROOT,'flow','fullscale_r1594','wiki_compile_pilot_ledger.json'),'w',encoding='utf-8',newline='\n').write(json.dumps(led,ensure_ascii=False,indent=2)+'\n')
    print('WIKI-COMPILE-PILOT:',{w:(c['c_header']['rc'],c['rust_config']['rc']) for w,c in checks.items()},'maps',len(maps),'ws',len(ws),'alloc',len(alloc),'wiki_sha',led['wiki']['sha256'][:16],'all_green',led['all_green'])
    r=subprocess.run([sys.executable,os.path.join(ROOT,'contracts','verify_consistency.py')])
    if r.returncode!=0: raise SystemExit(r.returncode)
if __name__=='__main__': main()
