# -*- coding: utf-8 -*-
"""Pilot L1(TOML)->L3(SQLite) contract loader/validator. No runtime JSON dependency."""
import glob, hashlib, io, json, os, sqlite3, sys, time
try: import tomli as toml
except Exception: import toml as _t; toml=type('T',(),{'loads':staticmethod(_t.loads)})
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def canon_file(p):
 b=io.open(p,'rb').read(); return b,hashlib.sha256(b).hexdigest()
def main():
 db=os.path.join(ROOT,'contracts','index','contracts.sqlite'); os.makedirs(os.path.dirname(db),exist_ok=True)
 if os.path.isfile(db): os.remove(db)
 con=sqlite3.connect(db); con.executescript(io.open(os.path.join(ROOT,'contracts','schema','sqlite_schema.sql'),encoding='utf-8').read()); con.execute("INSERT OR REPLACE INTO schema_meta VALUES('schema','1')")
 results=[]; errs=[]; now=time.strftime('%Y-%m-%d %H:%M:%S')
 for p in sorted(glob.glob(os.path.join(ROOT,'contracts','targets','*.target.toml'))):
  raw,sha=canon_file(p)
  try: d=toml.loads(raw.decode('utf-8'))
  except Exception as e: errs.append({'file':os.path.basename(p),'error':'MW-PARSE '+str(e)}); continue
  allowed_top={'schema_version','version','pointer_bits','word_bytes','malloc_allowed','align_bytes','name','id','abi','arch','tcm_max_array','isa','sections','custom_isa','_comment','_isa_comment'}
  allowed_sec={'name','capacity_bytes','align_bytes','dma_capable','max_array_bytes','kind','note'}
  bad=[k for k in d if k not in allowed_top]+['sections.'+k for s in d.get('sections',[]) for k in s if k not in allowed_sec]
  if bad: errs.append({'file':os.path.basename(p),'error':'MW-SCHEMA-010 unknown keys '+str(sorted(bad))}); continue
  name=d.get('name') or d.get('id'); ver=d.get('version'); missing=[k for k in ('schema_version','version','pointer_bits','word_bytes','malloc_allowed','isa','sections') if k not in d]
  if not name or missing: errs.append({'file':os.path.basename(p),'error':'MW-SCHEMA missing '+str(missing)}); continue
  secs=d['sections']; ok=True
  for s in secs:
   if not isinstance(s.get('capacity_bytes'),int) or s['capacity_bytes']<=0: errs.append({'file':name,'error':'MW-UNIT/BUDGET capacity_bytes'}); ok=False
   al=s.get('align_bytes', d.get('align_bytes',8))
   if al<=0 or (al & (al-1))!=0: errs.append({'file':name,'error':'MW-ALIGN-001 '+s.get('name','?')+' align '+str(al)}); ok=False
   if 'max_array_bytes' in s and s['max_array_bytes']>(d.get('tcm_max_array') or 1<<62) and s.get('kind')=='tcm': pass
  if not ok: continue
  con.execute('INSERT INTO target_profiles VALUES(?,?,?,?,?,?,?,?,?,?,?)',(name,ver,d['schema_version'],d.get('arch',''),d.get('abi',''),d['pointer_bits'],d['word_bytes'],1 if d['malloc_allowed'] else 0,json.dumps(d.get('isa',{}),sort_keys=True),os.path.relpath(p,ROOT),sha))
  for s in secs:
   con.execute('INSERT INTO target_sections VALUES(?,?,?,?,?,?,?,?,?)',(name,ver,s['name'],s.get('kind','ram'),s['capacity_bytes'],s.get('align_bytes',d.get('align_bytes',8)),1 if s.get('dma_capable',False) else 0,s.get('max_array_bytes'),s.get('note','')))
  # legacy JSON adapter parity
  oldp=os.path.join(ROOT,'tools','targets',name+'.json')
  if os.path.isfile(oldp):
   old=json.load(io.open(oldp,encoding='utf-8'))
   same=(old.get('sections')==d.get('sections') and old.get('isa')==d.get('isa') and old.get('tcm_max_array')==d.get('tcm_max_array') and old.get('custom_isa')==d.get('custom_isa'))
   if not same: errs.append({'file':name,'error':'legacy JSON parity mismatch'})
   results.append({'profile':name,'version':ver,'sections':len(secs),'total_capacity_bytes':sum(s['capacity_bytes'] for s in secs),'legacy_json_same':same,'sha256':sha})
 con.commit(); con.close()
 led={'schema':'mapping-workspace-pilot-ledger/v1','run_id':'FS-R1594-MAPPING-PILOT-20261220','ts':now,'commit':__import__('subprocess').check_output(['git','rev-parse','--short=8','HEAD'],cwd=ROOT).decode().strip(),'stage':'P0 target TOML->typed parse->SQLite index (CapnProto codegen pending due no capnp toolchain)','profiles':results,'errors':errs,'counts':{'profiles':len(results),'errors':len(errs)},'all_green':len(results)==2 and not errs,'pending':['CapnProto schema codegen/Rust typed contract (capnp toolchain absent)','workspace/mappings pilot rows','C workspace_config.h/linker.ld/Rust config.rs generation']}
 io.open(os.path.join(ROOT,'flow','fullscale_r1594','mapping_workspace_pilot_ledger.json'),'w',encoding='utf-8',newline='\n').write(json.dumps(led,ensure_ascii=False,indent=2)+'\n')
 print('CONTRACT-PILOT:',led['counts'],'green',led['all_green'],'profiles',[(r['profile'],r['sections'],r['legacy_json_same']) for r in results],'errors',errs)
 return 0 if led['all_green'] else 1
if __name__=='__main__': raise SystemExit(main())
