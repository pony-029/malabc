# -*- coding: utf-8 -*-
"""End-to-end consistency gate for contracts pilot: DB <-> TOML <-> generated <-> manifest <-> Wiki <-> linker."""
import hashlib, io, json, os, sqlite3, subprocess, sys, tempfile, time
try: import tomllib as toml
except Exception:
    try: import tomli as toml
    except Exception: import toml
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0,os.path.join(ROOT,'contracts'))
import contract_manifest as CM
import typed_schema as TS

def h16(path):
    return hashlib.sha256(io.open(path,'rb').read()).hexdigest()[:16]
def gen_art_sha(gdir):
    h=hashlib.sha256()
    for fn in ('manifest.mcbc','workspace_config.h','linker.ld','config.rs'):
        p=os.path.join(gdir,fn)
        if not os.path.isfile(p): return None
        h.update(fn.encode()); h.update(b'\0'); h.update(io.open(p,'rb').read()); h.update(b'\0')
    return h.hexdigest()

def main():
    global ROOT
    import argparse
    ap=argparse.ArgumentParser(); ap.add_argument('--root', default=ROOT); args=ap.parse_args(); ROOT=os.path.abspath(args.root)
    errors=[]; checks={}
    db=os.path.join(ROOT,'contracts','index','contracts.sqlite')
    if not os.path.isfile(db):
        errors.append('DB missing'); return finish({},errors)
    con=sqlite3.connect('file:'+db+'?mode=ro',uri=True)
    counts={
        'target_profiles':con.execute('SELECT COUNT(*) FROM target_profiles').fetchone()[0],
        'mappings':con.execute('SELECT COUNT(*) FROM mappings').fetchone()[0],
        'workspaces':con.execute('SELECT COUNT(*) FROM workspaces').fetchone()[0],
        'allocations':con.execute('SELECT COUNT(*) FROM allocations').fetchone()[0],
        'evidence_anchors':con.execute('SELECT COUNT(*) FROM evidence_anchors').fetchone()[0],
    }
    if counts!={'target_profiles':2,'mappings':6,'workspaces':3,'allocations':11,'evidence_anchors':counts['evidence_anchors']}:
        errors.append('unexpected counts '+json.dumps(counts,sort_keys=True))
    # deterministic mapping ids + ids contain no paths/extensions
    maps=con.execute('SELECT mapping_id,ms_id,mir_id,target_id FROM mappings ORDER BY mapping_id').fetchall()
    det_ok=True
    for mid,ms,mir,ts in maps:
        want='map:'+hashlib.sha256((ms+'\0'+mir+'\0'+ts).encode()).hexdigest()[:24]
        if mid!=want or any(('/' in x or '\\' in x or '.m' in x) for x in (mid,ms,mir,ts)): det_ok=False
    checks['mapping_ids_deterministic_no_path']=det_ok
    if not det_ok: errors.append('mapping id determinism/path check failed')
    # alias integrity: old maps to a current matlab_symbol and changes id
    aliases=con.execute('SELECT old_id,new_id FROM aliases').fetchall()
    alias_ok=len(aliases)>0 and all(o!=n and con.execute('SELECT 1 FROM matlab_symbols WHERE id=?',(n,)).fetchone() for o,n in aliases)
    checks['alias_rollforward_valid']=alias_ok
    if not alias_ok: errors.append('alias integrity failed')
    # per workspace checks
    ws=con.execute('SELECT id,version,algorithm_id,target_profile_id,target_profile_version FROM workspaces ORDER BY id').fetchall()
    wiki=io.open(os.path.join(ROOT,'contracts','wiki','index.md'),encoding='utf-8').read()
    ids_in_wiki=all(w[0] in wiki for w in ws) and all(m[0] in wiki for m in maps)
    checks['wiki_contains_all_workspaces_and_mappings']=ids_in_wiki
    if not ids_in_wiki: errors.append('wiki missing ids')
    snap=con.execute('SELECT run_id FROM generation_snapshots').fetchall()
    snap_ok=all(s[0] in wiki for s in snap) and len(snap)>0
    checks['wiki_contains_snapshot']=snap_ok
    if not snap_ok: errors.append('wiki missing snapshot')
    tmp=tempfile.mkdtemp(prefix='contract_consistency_')
    csrc=os.path.join(tmp,'dummy.c'); cobj=os.path.join(tmp,'dummy.o')
    io.open(csrc,'w',encoding='utf-8',newline='\n').write('int x=1;\n__attribute__((section(".stack"))) char stk[16];\n__attribute__((section(".scratch"))) char scr[16];\n')
    cc=subprocess.run(['gcc','-c',csrc,'-o',cobj],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
    per_ws={}
    for wid,wver,alg,pid,pver in ws:
        we=[]
        tpath=os.path.join(ROOT,'contracts','workspaces',wid+'.workspace.toml')
        if not os.path.isfile(tpath): errors.append(wid+': TOML missing'); continue
        d=toml.loads(io.open(tpath,encoding='utf-8').read())
        for k,want in [('id',wid),('version',wver),('algorithm_id',alg),('target_profile_id',pid),('target_profile_version',pver)]:
            if d.get(k)!=want: we.append('TOML/DB mismatch '+k)
        gdir=os.path.join(ROOT,'contracts','generated',wid)
        audit_p=os.path.join(gdir,'workspace_audit.json')
        if not os.path.isfile(audit_p): errors.append(wid+': audit missing'); continue
        audit=json.load(io.open(audit_p,encoding='utf-8'))
        if audit.get('workspace_id')!=wid or audit.get('workspace_version')!=wver or audit.get('target_profile')!=pid+':'+pver:
            we.append('audit identity mismatch')
        # budgets + used bytes from DB
        bmap={}; used={}
        for sec,b,sb,hb in con.execute('SELECT section,bytes,stack_bytes,heap_bytes FROM workspace_budgets WHERE workspace_id=? AND workspace_version=?',(wid,wver)):
            bmap[sec]={'section':sec,'bytes':b,'stack_bytes':sb,'heap_bytes':hb}
            if b>0: pass
        if bmap!=audit.get('budgets'): we.append('budgets mismatch')
        for sec,b in con.execute('SELECT section,SUM(bytes) FROM allocations WHERE workspace_id=? AND workspace_version=? GROUP BY section',(wid,wver)):
            used[sec]=used.get(sec,0)+b
        for sec,b in con.execute('SELECT section,SUM(bytes) FROM scratch_pools WHERE workspace_id=? AND workspace_version=? GROUP BY section',(wid,wver)):
            used[sec]=used.get(sec,0)+b
        if used!=audit.get('used_bytes'): we.append('used_bytes mismatch')
        # generated file hashes
        for fn,h in audit.get('generated_sha256_16',{}).items():
            fp=os.path.join(gdir,fn)
            if not os.path.isfile(fp) or h16(fp)!=h: we.append('generated hash mismatch '+fn)
        # manifest binary binding
        mp=os.path.join(gdir,'manifest.mcbc')
        if not os.path.isfile(mp): we.append('manifest.mcbc missing'); continue
        mb=io.open(mp,'rb').read(); msha=hashlib.sha256(mb).hexdigest()
        if msha!=audit.get('manifest_sha256'): we.append('manifest sha mismatch')
        if gen_art_sha(gdir)!=audit.get('generated_artifacts_sha256'): we.append('generated artifacts digest mismatch')
        _cb=os.path.join(ROOT,'flow','fullscale_r1594','runtime_contracts','content_binding.json')
        _bundle_sha=json.load(io.open(_cb,encoding='utf-8')).get('content_sha256','') if os.path.isfile(_cb) else ''
        if audit.get('runtime_bundle_sha256')!=_bundle_sha: we.append('workspace runtime bundle link mismatch')
        _ss=audit.get('same_source_check',{})
        if not isinstance(_ss,dict) or _ss.get('ok') is not True or _ss.get('issues'): we.append('workspace same_source_check not ok')
        m=CM.decode(mb)
        if (m.get('workspace_id')!=wid or m.get('workspace_version')!=wver or m.get('target_profile_id')!=pid or m.get('target_profile_version')!=pver or m.get('rule_set_hash')!=audit.get('rule_set_hash') or m.get('evidence_root')!=audit.get('evidence_root')):
            we.append('manifest meta mismatch')
        if m.get('schema_version')!=TS.SCHEMA_VERSION or m.get('schema_hash')!=TS.SCHEMA_HASH:
            we.append('manifest schema binding mismatch')
        if audit.get('schema_version')!=TS.SCHEMA_VERSION or audit.get('schema_hash')!=TS.SCHEMA_HASH:
            we.append('audit schema binding mismatch')
        pl=m.get('payload',{})
        if pl.get('used_bytes')!=audit.get('used_bytes') or pl.get('budgets')!=audit.get('budgets') or pl.get('generated_sha256_16')!=audit.get('generated_sha256_16') or pl.get('compile_checks')!=audit.get('compile_checks'):
            we.append('manifest payload mismatch')
        if pl.get('allocations')!=d.get('allocations') or pl.get('scratch_pools')!=d.get('scratch_pools',[]):
            we.append('manifest payload vs TOML mismatch')
        # rule/evidence hash recompute from DB for workspace function
        fn=d.get('function')
        mrows=con.execute('SELECT rules_json,evidence_json FROM mappings WHERE ms_id IN (SELECT id FROM matlab_symbols WHERE display_name=?) ORDER BY mapping_id',(fn,)).fetchall()
        rules=sorted({r for rj,_ in mrows for r in json.loads(rj)}); evs=sorted({e for _,ej in mrows for e in json.loads(ej)})
        rsh=hashlib.sha256(json.dumps(rules,separators=(',',':')).encode('utf-8')).hexdigest()
        evr=hashlib.sha256(json.dumps(evs,separators=(',',':')).encode('utf-8')).hexdigest()
        if rsh!=audit.get('rule_set_hash') or evr!=audit.get('evidence_root'): we.append('rule/evidence binding mismatch')
        # tamper rejection on actual manifest bytes
        bad=bytearray(mb); bad[len(bad)//2]^=1; tamper_ok=False
        try: CM.decode(bytes(bad))
        except CM.ManifestError: tamper_ok=True
        if not tamper_ok: we.append('manifest tamper not rejected')
        # real linker validation with host ld
        ld=subprocess.run(['ld','-T',os.path.join(gdir,'linker.ld'),cobj,'-o',os.path.join(tmp,wid+'.out')],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
        lout=ld.stdout.decode('utf-8','replace').lower()
        link_ok=(cc.returncode==0 and ld.returncode==0 and 'not declared' not in lout and 'cannot find' not in lout and 'undefined' not in lout)
        if not link_ok: we.append('linker validation failed rc=%d'%ld.returncode)
        # reverse verification: a linker script referencing an undeclared region must be caught
        ltxt=io.open(os.path.join(gdir,'linker.ld'),encoding='utf-8').read()
        bad_ld=os.path.join(tmp,wid+'_bad.ld'); io.open(bad_ld,'w',encoding='utf-8',newline='\n').write(ltxt.replace('} > ', '} > NOPE_'))
        br=subprocess.run(['ld','-T',bad_ld,cobj,'-o',os.path.join(tmp,wid+'_bad.out')],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
        bout=br.stdout.decode('utf-8','replace').lower()
        linker_red_caught=(br.returncode!=0 or 'not declared' in bout or 'cannot find' in bout)
        if not linker_red_caught: we.append('linker red sample not rejected')
        per_ws[wid]={'checks':we,'used_bytes':used,'manifest_sha16':msha[:16],'generated_artifacts_sha256':audit.get('generated_artifacts_sha256',''),'linker_rc':ld.returncode,'linker_warnings_memory_region':('not declared' in lout),'linker_ok':link_ok,'linker_red_caught':linker_red_caught,'tamper_rejected':tamper_ok}
        if we: errors.append(wid+': '+'; '.join(we))
    selftest=CM.selftest(); checks['manifest_selftest']=selftest
    if not selftest.get('selftest_ok'): errors.append('manifest selftest failed')
    con.close()
    let={'schema':'contracts-consistency/v1','run_id':'FS-R1594-CONTRACTS-CONSISTENCY-20261220','ts':time.strftime('%Y-%m-%d %H:%M:%S'),'counts':counts,'checks':checks,'generated_artifacts':{k:v.get('generated_artifacts_sha256','') for k,v in per_ws.items()},'contracts_bundle_sha256':(json.load(io.open(os.path.join(ROOT,'flow','fullscale_r1594','runtime_contracts','content_binding.json'),encoding='utf-8')).get('content_sha256','') if os.path.isfile(os.path.join(ROOT,'flow','fullscale_r1594','runtime_contracts','content_binding.json')) else ''),'workspaces':per_ws,'errors':errors,'all_green':not errors}
    lp=os.path.join(ROOT,'flow','fullscale_r1594','contracts_consistency_ledger.json'); os.makedirs(os.path.dirname(lp),exist_ok=True)
    io.open(lp,'w',encoding='utf-8',newline='\n').write(json.dumps(let,ensure_ascii=False,indent=2)+'\n')
    print('CONTRACTS-CONSISTENCY:',{'counts':counts,'checks':checks,'workspaces':{k:{'linker_rc':v['linker_rc'],'linker_ok':v['linker_ok'],'manifest_sha16':v['manifest_sha16']} for k,v in per_ws.items()},'errors':len(errors),'all_green':let['all_green']})
    return 0 if let['all_green'] else 1

def finish(checks,errors):
    print('CONTRACTS-CONSISTENCY:',{'errors':errors,'all_green':False}); return 1
if __name__=='__main__': raise SystemExit(main())
