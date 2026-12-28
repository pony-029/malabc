# -*- coding: utf-8 -*-
import hmac
import datetime
"""Single entry for contracts verification: validate -> mappings -> workspaces -> wiki -> consistency.
Optional --with-runtime also runs cargo tests and CoreVM parity, printing all key readings."""
import argparse, hashlib, io, json, os, shutil, subprocess, sys, tempfile
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0,os.path.join(ROOT,'contracts')); import typed_schema as TS; import contract_manifest as CM; import boundary_buckets as BB; import capability_matrix as CPM; import external_dependencies as EDP; import review_plan as RVP
def load(p):
    fp=os.path.join(ROOT,p)
    return json.load(io.open(fp,encoding='utf-8'))
def selftest_red():
    tmp=tempfile.mkdtemp(prefix='verify_all_red_')
    try:
        shutil.copytree(os.path.join(ROOT,'contracts'),os.path.join(tmp,'contracts'))
        os.makedirs(os.path.join(tmp,'flow','fullscale_r1594'),exist_ok=True)
        tb_src=os.path.join(ROOT,'flow','fullscale_r1594','runtime_contracts','content_binding.json')
        tb_dst=os.path.join(tmp,'flow','fullscale_r1594','runtime_contracts','content_binding.json')
        if os.path.isfile(tb_src):
            os.makedirs(os.path.dirname(tb_dst),exist_ok=True); shutil.copyfile(tb_src,tb_dst)
        cmd=[sys.executable,os.path.join(ROOT,'contracts','verify_consistency.py'),'--root',tmp]
        def run(): return subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
        clean=run()
        mp=os.path.join(tmp,'contracts','generated','pilot_plus1','manifest.mcbc'); orig=io.open(mp,'rb').read()
        b=bytearray(orig); b[len(b)//2]^=1; io.open(mp,'wb').write(bytes(b)); bad_m=run(); io.open(mp,'wb').write(orig)
        hp=os.path.join(tmp,'contracts','generated','pilot_plus1','workspace_config.h'); oh=io.open(hp,'rb').read()
        io.open(hp,'wb').write(oh+b'\n'); bad_h=run(); io.open(hp,'wb').write(oh)
        lp=os.path.join(tmp,'contracts','generated','pilot_plus1','linker.ld'); ol=io.open(lp,encoding='utf-8').read()
        io.open(lp,'w',encoding='utf-8',newline='\n').write(ol.replace('} > ','} > NOPE_')); bad_l=run(); io.open(lp,'w',encoding='utf-8',newline='\n').write(ol)
        ap=os.path.join(tmp,'contracts','generated','pilot_plus1','workspace_audit.json'); ao=io.open(ap,'rb').read()
        aj=json.loads(ao.decode('utf-8')); aj['generated_artifacts_sha256']='0'*64; io.open(ap,'w',encoding='utf-8',newline='\n').write(json.dumps(aj,ensure_ascii=False,indent=2)+'\n'); bad_a=run(); io.open(ap,'wb').write(ao)
        aj=json.loads(ao.decode('utf-8')); aj['runtime_bundle_sha256']='0'*64; io.open(ap,'w',encoding='utf-8',newline='\n').write(json.dumps(aj,ensure_ascii=False,indent=2)+'\n'); bad_wb=run(); io.open(ap,'wb').write(ao)
        aj=json.loads(ao.decode('utf-8')); aj['same_source_check']={'ok':False,'issues':['tampered-same-source']}; io.open(ap,'w',encoding='utf-8',newline='\n').write(json.dumps(aj,ensure_ascii=False,indent=2)+'\n'); bad_ss=run(); io.open(ap,'wb').write(ao)
        clean=run()
        wled=os.path.join(tmp,'flow','fullscale_r1594','workspace_pilot_ledger.json'); shutil.copyfile(os.path.join(ROOT,'flow','fullscale_r1594','workspace_pilot_ledger.json'),wled)
        clean_gen,_=generated_artifacts_check(tmp)
        ccp=os.path.join(tmp,'flow','fullscale_r1594','contracts_consistency_ledger.json'); cco=io.open(ccp,'rb').read()
        cj=json.loads(cco.decode('utf-8')); cj['generated_artifacts']['pilot_plus1']='0'*64; io.open(ccp,'w',encoding='utf-8',newline='\n').write(json.dumps(cj,ensure_ascii=False,indent=2)+'\n')
        ledger_tamper,_=generated_artifacts_check(tmp); io.open(ccp,'wb').write(cco)
        wao=io.open(wled,'rb').read(); wj=json.loads(wao.decode('utf-8'))
        for x in wj.get('workspaces',[]):
            if x.get('workspace')=='pilot_plus1': x['generated_artifacts_sha256']='0'*64
        io.open(wled,'w',encoding='utf-8',newline='\n').write(json.dumps(wj,ensure_ascii=False,indent=2)+'\n')
        wsledger_tamper,_=generated_artifacts_check(tmp); io.open(wled,'wb').write(wao)
        mpl=os.path.join(tmp,'flow','fullscale_r1594','mapping_pilot_ledger.json'); shutil.copyfile(os.path.join(ROOT,'flow','fullscale_r1594','mapping_pilot_ledger.json'),mpl)
        mc_clean,_=mapping_conflicts_check(tmp)
        mo=io.open(mpl,'rb').read(); mj=json.loads(mo.decode('utf-8')); mj['conflict_samples'][0]['caught']=False
        io.open(mpl,'w',encoding='utf-8',newline='\n').write(json.dumps(mj,ensure_ascii=False,indent=2)+'\n'); mc_caught=not mapping_conflicts_check(tmp)[0]; io.open(mpl,'wb').write(mo)
        wc_clean,_=workspace_constraints_check(tmp)
        wj=json.loads(wao.decode('utf-8')); wj['constraint_selftest']['nested_cell_peak_sample']=1
        io.open(wled,'w',encoding='utf-8',newline='\n').write(json.dumps(wj,ensure_ascii=False,indent=2)+'\n'); wc_caught=not workspace_constraints_check(tmp)[0]; io.open(wled,'wb').write(wao)
        sd=parity_source_digest(); bd=runtime_binary_digest()
        fresh_ok=fresh_digests_match({'source_digest':sd,'runtime_binary_sha256':bd},sd,bd)
        stale_src_caught=not fresh_digests_match({'source_digest':'0'*64,'runtime_binary_sha256':bd},sd,bd)
        stale_bin_caught=not fresh_digests_match({'source_digest':sd,'runtime_binary_sha256':'0'*64},sd,bd)
        for rel in ('rust/matlabc-runtime/Cargo.toml','rust/matlabc-contracts/Cargo.toml','flow/fullscale_r1594/runtime_contracts/failure_samples.json','flow/fullscale_r1594/runtime_contracts/unsupported.registry.json','flow/fullscale_r1594/runtime_contracts/value_boundary.json','flow/fullscale_r1594/runtime_contracts/content_binding.json'):
            dst=os.path.join(tmp,rel); os.makedirs(os.path.dirname(dst),exist_ok=True); shutil.copyfile(os.path.join(ROOT,rel),dst)
        fresh={k:True for k in ('runtime_unit_tests','contracts_tests','corevm_parity_ledger')}
        pl=os.path.join(tmp,'flow','fullscale_r1594','corevm_parity_ledger.json')
        pj=json.load(io.open(os.path.join(ROOT,'flow','fullscale_r1594','corevm_parity_ledger.json'),encoding='utf-8'))
        pj['all_green']=True; pj['source_digest']=sd; pj['runtime_binary_sha256']=bd
        tmp_bundle=json.load(io.open(os.path.join(tmp,'flow','fullscale_r1594','runtime_contracts','content_binding.json'),encoding='utf-8'))
        pj['contracts_bundle_sha256']=tmp_bundle.get('content_sha256','')
        io.open(pl,'w',encoding='utf-8',newline='\n').write(json.dumps(pj,ensure_ascii=False,indent=2)+'\n')
        fresh_clean,_=samples_verifier_check(fresh,tmp,sd,bd)
        pj['source_digest']='0'*64; io.open(pl,'w',encoding='utf-8',newline='\n').write(json.dumps(pj,ensure_ascii=False,indent=2)+'\n')
        fresh_real_src,_=samples_verifier_check(fresh,tmp,sd,bd)
        pj['source_digest']=sd; pj['runtime_binary_sha256']='0'*64; io.open(pl,'w',encoding='utf-8',newline='\n').write(json.dumps(pj,ensure_ascii=False,indent=2)+'\n')
        fresh_real_bin,_=samples_verifier_check(fresh,tmp,sd,bd)
        pj['source_digest']=sd; pj['runtime_binary_sha256']=bd; pj['all_green']=True; pj['passed']=114; pj['unsupported']=0
        io.open(pl,'w',encoding='utf-8',newline='\n').write(json.dumps(pj,ensure_ascii=False,indent=2)+'\n')
        boundary_clean,_=value_boundary_check(tmp)
        vbp=os.path.join(tmp,'flow','fullscale_r1594','runtime_contracts','value_boundary.json'); vbo=io.open(vbp,'rb').read(); vj=json.loads(vbo.decode('utf-8'))
        for e in vj.get('entries',[]):
            if e.get('id')=='V-Alignment-Cellstr': e['evidence_samples']=['MISSING-SAMPLE']
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_ev,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        vj=json.loads(vbo.decode('utf-8'))
        for e in vj.get('entries',[]):
            if e.get('status')=='guarded_unsupported': e['registry_id']='NOPE-REGISTRY'; break
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_reg,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        vj=json.loads(vbo.decode('utf-8')); vj['summary']['entries']=999
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_sum,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        vj=json.loads(vbo.decode('utf-8')); vj['entries'][0]['status']='bogus-status'
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_status,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        vj=json.loads(vbo.decode('utf-8'))
        for e in vj.get('entries',[]):
            if e.get('id')=='V-Guard-StrsplitEmptyDelim': e['registry_id']='U-CELL-PAREN-READ'
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_type,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        vj=json.loads(vbo.decode('utf-8')); vj['registry_allowlist']['U-SYN-CLASSDEF']['reason']=''
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_areason,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        vj=json.loads(vbo.decode('utf-8')); vj['registry_allowlist']['U-OP-MATDIV']['evidence']={'samples':['MISSING-ALLOW-SAMPLE']}
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_aev,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        vj=json.loads(vbo.decode('utf-8')); del vj['registry_allowlist']['U-SYN-CLASSDEF']
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_acov,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        vj=json.loads(vbo.decode('utf-8')); vj['registry_allowlist']['U-CORE-STRCELL']['evidence']['ledger_checks']['passed_min']=999
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_aledger,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        vj=json.loads(vbo.decode('utf-8')); vj['string_array_design']['sample_id']='MISSING'
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_design,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        vj=json.loads(vbo.decode('utf-8')); vj['registry_allowlist']['U-CORE-STRCELL']['evidence']['ledger_checks']['compared_min']=999
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_aledger_content,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        pjo=io.open(pl,'rb').read(); pjt=json.loads(pjo.decode('utf-8')); pjt['passed']=0
        io.open(pl,'w',encoding='utf-8',newline='\n').write(json.dumps(pjt,ensure_ascii=False,indent=2)+'\n'); boundary_ledger_thresh,_=value_boundary_check(tmp); io.open(pl,'wb').write(pjo)
        pjo=io.open(pl,'rb').read(); pjt=json.loads(pjo.decode('utf-8')); pjt['sample_set_fp']='deadbeefdeadbeef'
        io.open(pl,'w',encoding='utf-8',newline='\n').write(json.dumps(pjt,ensure_ascii=False,indent=2)+'\n'); boundary_ledger_canon,_=value_boundary_check(tmp); io.open(pl,'wb').write(pjo)
        vj=json.loads(vbo.decode('utf-8')); vj['content_sha256']='0'*64
        io.open(vbp,'w',encoding='utf-8',newline='\n').write(json.dumps(vj,ensure_ascii=False,indent=2)+'\n'); boundary_csha,_=value_boundary_check(tmp); io.open(vbp,'wb').write(vbo)
        urp=os.path.join(tmp,'flow','fullscale_r1594','runtime_contracts','unsupported.registry.json'); uro=io.open(urp,'rb').read(); uj=json.loads(uro.decode('utf-8'))
        uj['entries'][0]['reason']=uj['entries'][0].get('reason','')+' tampered'
        io.open(urp,'w',encoding='utf-8',newline='\n').write(json.dumps(uj,ensure_ascii=False,indent=2)+'\n'); registry_csha,_=value_boundary_check(tmp); io.open(urp,'wb').write(uro)
        fsp=os.path.join(tmp,'flow','fullscale_r1594','runtime_contracts','failure_samples.json'); fso=io.open(fsp,'rb').read(); fj=json.loads(fso.decode('utf-8'))
        fj['content_sha256']='0'*64
        io.open(fsp,'w',encoding='utf-8',newline='\n').write(json.dumps(fj,ensure_ascii=False,indent=2)+'\n'); fs_csha,_=value_boundary_check(tmp); io.open(fsp,'wb').write(fso)
        bp=os.path.join(tmp,'flow','fullscale_r1594','runtime_contracts','content_binding.json'); bo=io.open(bp,'rb').read(); bj=json.loads(bo.decode('utf-8'))
        bj['files']['failure_samples.json']='0'*64
        io.open(bp,'w',encoding='utf-8',newline='\n').write(json.dumps(bj,ensure_ascii=False,indent=2)+'\n'); bundle_csha,_=value_boundary_check(tmp); io.open(bp,'wb').write(bo)
        bj=json.loads(bo.decode('utf-8')); bj['content_sha256']='0'*64
        io.open(bp,'w',encoding='utf-8',newline='\n').write(json.dumps(bj,ensure_ascii=False,indent=2)+'\n'); bundle_self,_=value_boundary_check(tmp); io.open(bp,'wb').write(bo)
        uj2=json.loads(uro.decode('utf-8'))
        for e in uj2.get('entries',[]):
            if e.get('id')=='U-STRUCT': e['re_eval_date']='2000-01-01'
        _ub={k:v for k,v in uj2.items() if k!='content_sha256'}
        uj2['content_sha256']=hashlib.sha256(json.dumps(_ub,ensure_ascii=False,sort_keys=True,separators=(',',':')).encode('utf-8')).hexdigest()
        io.open(urp,'w',encoding='utf-8',newline='\n').write(json.dumps(uj2,ensure_ascii=False,indent=2)+'\n')
        bj2=json.loads(bo.decode('utf-8')); bj2['files']['unsupported.registry.json']=uj2['content_sha256']
        _bb={k:v for k,v in bj2.items() if k!='content_sha256'}
        bj2['content_sha256']=hashlib.sha256(json.dumps(_bb,ensure_ascii=False,sort_keys=True,separators=(',',':')).encode('utf-8')).hexdigest()
        io.open(bp,'w',encoding='utf-8',newline='\n').write(json.dumps(bj2,ensure_ascii=False,indent=2)+'\n')
        _ovok,_ovinfo=value_boundary_check(tmp); overdue_caught=(not _ovok) and any('overdue' in str(x) for x in _ovinfo.get('errors',[]))
        io.open(urp,'wb').write(uro); io.open(bp,'wb').write(bo)
        ccp=os.path.join(tmp,'flow','fullscale_r1594','contracts_consistency_ledger.json'); cco=io.open(ccp,'rb').read(); cj=json.loads(cco.decode('utf-8'))
        cj['contracts_bundle_sha256']='0'*64
        io.open(ccp,'w',encoding='utf-8',newline='\n').write(json.dumps(cj,ensure_ascii=False,indent=2)+'\n'); consistency_link,_=value_boundary_check(tmp); io.open(ccp,'wb').write(cco)
        pjo2=io.open(pl,'rb').read(); pjt2=json.loads(pjo2.decode('utf-8')); pjt2['contracts_bundle_sha256']='0'*64
        io.open(pl,'w',encoding='utf-8',newline='\n').write(json.dumps(pjt2,ensure_ascii=False,indent=2)+'\n'); parity_link,_=value_boundary_check(tmp); io.open(pl,'wb').write(pjo2)
        bbs_ok,bbs_checks=BB.selftest_red(ROOT)
        cpm_ok,cpm_checks=CPM.selftest_red(ROOT)
        edp_ok,edp_checks=EDP.selftest_red(ROOT)
        rvp_ok,rvp_checks=RVP.selftest_red(ROOT)
        cin={'bundle_self_sha256':'x','failure_samples':'y','value_boundary':'z'}; cinp=os.path.join(tmp,'chain_test.json')
        h1=chain_digest(cin,''); cind={'schema':'runtime-verify-chain/v1','prev_chain_sha256':'','inputs':cin,'chain_sha256':h1}
        io.open(cinp,'w',encoding='utf-8',newline='\n').write(json.dumps(cind,ensure_ascii=False,indent=2)+'\n'); chain_clean=verify_chain_ledger(cinp,cin,'')
        c2={'schema':'runtime-verify-chain/v1','prev_chain_sha256':h1,'inputs':cin,'chain_sha256':chain_digest(cin,h1)}
        io.open(cinp,'w',encoding='utf-8',newline='\n').write(json.dumps(c2,ensure_ascii=False,indent=2)+'\n'); chain_prev_clean=verify_chain_ledger(cinp,cin,h1)
        c2p=dict(c2); c2p['prev_chain_sha256']='0'*64; c2p['chain_sha256']=chain_digest(cin,'0'*64)
        io.open(cinp,'w',encoding='utf-8',newline='\n').write(json.dumps(c2p,ensure_ascii=False,indent=2)+'\n'); chain_prev_bad=verify_chain_ledger(cinp,cin,h1)
        c2b=dict(c2); c2b['chain_sha256']='0'*64
        io.open(cinp,'w',encoding='utf-8',newline='\n').write(json.dumps(c2b,ensure_ascii=False,indent=2)+'\n'); chain_bad=verify_chain_ledger(cinp,cin,h1)
        hpath=os.path.join(tmp,'hist_test.jsonl')
        rec1={'generation':1,'schema':'runtime-verify-chain/v1','prev_chain_sha256':'','inputs':cin,'chain_sha256':chain_digest(cin,''),'all_green':True}
        rec2={'generation':2,'schema':'runtime-verify-chain/v1','prev_chain_sha256':rec1['chain_sha256'],'inputs':cin,'chain_sha256':chain_digest(cin,rec1['chain_sha256']),'all_green':True}
        def wh(recs): io.open(hpath,'w',encoding='utf-8',newline='\n').write('\n'.join(json.dumps(r,separators=(',',':'),sort_keys=True) for r in recs)+'\n')
        wh([rec1,rec2]); hh_ok,hh_last,hh_gen,hh_n=verify_chain_history(hpath)
        r2d=dict(rec2); r2d['chain_sha256']='0'*64; wh([rec1,r2d]); hh_digest=not verify_chain_history(hpath)[0]
        r2p=dict(rec2); r2p['prev_chain_sha256']='0'*64; r2p['chain_sha256']=chain_digest(cin,'0'*64); wh([rec1,r2p]); hh_prev=not verify_chain_history(hpath)[0]
        r3=dict(rec2); r3['generation']=3; wh([rec1,r3]); hh_fork=not verify_chain_history(hpath)[0]
        for wid in ('pilot_hcat2','pilot_plus1','pilot_sum_by_row'):
            ap=os.path.join(tmp,'contracts','generated',wid,'workspace_audit.json'); ad=json.load(io.open(ap,encoding='utf-8'))
            ad['verify_chain_anchor']={'generation':1,'chain_sha256':'a'*64,'prev_chain_sha256':''}
            io.open(ap,'w',encoding='utf-8',newline='\n').write(json.dumps(ad,ensure_ascii=False,indent=2)+'\n')
        anchor_clean,nanch=verify_chain_anchors(tmp,1,'a'*64)
        ap=os.path.join(tmp,'contracts','generated','pilot_plus1','workspace_audit.json'); ad=json.load(io.open(ap,encoding='utf-8'))
        ad['verify_chain_anchor']['chain_sha256']='b'*64
        io.open(ap,'w',encoding='utf-8',newline='\n').write(json.dumps(ad,ensure_ascii=False,indent=2)+'\n')
        anchor_rollback=verify_chain_anchors(tmp,1,'a'*64)[0]
        anf=os.path.join(tmp,'anchor_test.json')
        io.open(anf,'w',encoding='utf-8',newline='\n').write(json.dumps({'schema':'runtime-verify-chain-anchor/v1','generation':1,'chain_sha256':'a'*64,'prev_chain_sha256':''},indent=2)+'\n')
        anchor_file_clean,_=verify_anchor_path(anf,1,'a'*64)
        io.open(anf,'w',encoding='utf-8',newline='\n').write(json.dumps({'schema':'runtime-verify-chain-anchor/v1','generation':1,'chain_sha256':'b'*64,'prev_chain_sha256':''},indent=2)+'\n')
        anchor_file_tamper=verify_anchor_path(anf,1,'a'*64)[0]
        daf=os.path.join(tmp,'doc_anchor_test.md')
        io.open(daf,'w',encoding='utf-8',newline='\n').write('text\n<!-- CHAIN-ANCHOR generation=1 sha='+'a'*64+' -->\n'); doc_anchor_clean=verify_doc_anchor_file(daf,1,'a'*64)[0]
        io.open(daf,'w',encoding='utf-8',newline='\n').write('text\n<!-- CHAIN-ANCHOR generation=1 sha='+'b'*64+' -->\n'); doc_anchor_tamper=verify_doc_anchor_file(daf,1,'a'*64)[0]
        rap=os.path.join(tmp,'accept_test.json'); write_acceptance_path(rap,1,'a'*64,'',True); rep_clean=verify_acceptance_path(rap,1,'a'*64)[0]
        rd=json.load(io.open(rap,encoding='utf-8')); rd['signature']='0'*64
        io.open(rap,'w',encoding='utf-8',newline='\n').write(json.dumps(rd,indent=2)+'\n'); rep_sig=verify_acceptance_path(rap,1,'a'*64)[0]
        write_acceptance_path(rap,1,'a'*64,'',False); rep_false_valid=verify_acceptance_path(rap,1,'a'*64)[0]
        rd=json.load(io.open(rap,encoding='utf-8')); rd['all_green']=True
        io.open(rap,'w',encoding='utf-8',newline='\n').write(json.dumps(rd,indent=2)+'\n'); rep_false_tamper=verify_acceptance_path(rap,1,'a'*64)[0]
        write_acceptance_path(rap,2,'b'*64,'',True); rep_link=verify_acceptance_path(rap,1,'a'*64)[0]
        k1=b'old-key'; k2=b'new-key'; kid1=hashlib.sha256(k1).hexdigest()[:16]; kid2=hashlib.sha256(k2).hexdigest()[:16]
        write_acceptance_path(rap,3,'c'*64,'',True,key=k2,key_id=kid2)
        rot_ok=verify_acceptance_path(rap,3,'c'*64,[(kid2,k2),(kid1,k1)])[0]
        rot_wrong=verify_acceptance_path(rap,3,'c'*64,[(kid1,k1)])[0]
        fbk=hashlib.sha256(ACCEPT_FALLBACK).hexdigest()[:16]
        write_acceptance_path(rap,4,'d'*64,'',True,key=ACCEPT_FALLBACK,key_id=fbk)
        k_new=b'prod-file-key'; kid_new=hashlib.sha256(k_new).hexdigest()[:16]
        trans_ok=verify_acceptance_path(rap,4,'d'*64,[(kid_new,k_new),(fbk,ACCEPT_FALLBACK)])[0]
        write_acceptance_path(rap,4,'d'*64,'',True,key=k_new,key_id=kid_new)
        trans_after=verify_acceptance_path(rap,4,'d'*64,[(kid_new,k_new)])[0]
        fbk=hashlib.sha256(ACCEPT_FALLBACK).hexdigest()[:16]
        write_acceptance_path(rap,4,'d'*64,'',True,key=ACCEPT_FALLBACK,key_id=fbk)
        k_new=b'prod-file-key'; kid_new=hashlib.sha256(k_new).hexdigest()[:16]
        trans_ok=verify_acceptance_path(rap,4,'d'*64,[(kid_new,k_new),(fbk,ACCEPT_FALLBACK)])[0]
        write_acceptance_path(rap,4,'d'*64,'',True,key=k_new,key_id=kid_new)
        trans_after=verify_acceptance_path(rap,4,'d'*64,[(kid_new,k_new)])[0]
        _env_save={n:os.environ.get(n) for n in ('MATLABC_ACCEPTANCE_MODE','MATLABC_ACCEPTANCE_PROFILE','MATLABC_ACCEPTANCE_KEY','MATLABC_ACCEPTANCE_KEY_PREV','MATLABC_ACCEPTANCE_KEY_FILE')}
        for n in _env_save: os.environ.pop(n,None)
        os.environ['MATLABC_ACCEPTANCE_MODE']='external'; ext_nokey=(len(acceptance_key_entries())==0 and verify_acceptance_path(os.path.join(tmp,'no_such_report.json'),1,'a'*64)[0]==False)
        os.environ.pop('MATLABC_ACCEPTANCE_MODE',None); os.environ['MATLABC_ACCEPTANCE_PROFILE']='release'; ext_profile=(len(acceptance_key_entries())==0)
        os.environ['MATLABC_ACCEPTANCE_KEY']='env-secret-key'; ext_envkey=(len(acceptance_key_entries())==1 and acceptance_key_entries()[0][0]!=hashlib.sha256(ACCEPT_FALLBACK).hexdigest()[:16])
        os.environ.pop('MATLABC_ACCEPTANCE_KEY',None); kfp=os.path.join(tmp,'acceptance.key'); io.open(kfp,'wb').write(b'file-secret\n'); os.environ['MATLABC_ACCEPTANCE_KEY_FILE']=kfp
        ext_keyfile=(len(acceptance_key_entries())==1 and acceptance_key_entries()[0][0]==hashlib.sha256(b'file-secret').hexdigest()[:16])
        for n,v in _env_save.items():
            os.environ.pop(n,None)
            if v is not None: os.environ[n]=v
        checks={'clean_rc':clean.returncode,'bad_manifest_rc':bad_m.returncode,'bad_hash_rc':bad_h.returncode,'bad_linker_rc':bad_l.returncode,'bad_artifacts_rc':bad_a.returncode,'bad_workspace_bundle_rc':bad_wb.returncode,'bad_same_source_rc':bad_ss.returncode,'chain_clean':chain_clean,'chain_prev_clean':chain_prev_clean,'chain_prev_link_caught':not chain_prev_bad,'chain_digest_caught':not chain_bad,'chain_history_clean':hh_ok and hh_gen==2 and hh_n==2 and hh_last==rec2['chain_sha256'],'chain_anchor_clean':anchor_clean and nanch==3,'chain_anchor_rollback_caught':not anchor_rollback,'anchor_file_clean':anchor_file_clean,'anchor_file_tamper_caught':not anchor_file_tamper,'doc_anchor_clean':doc_anchor_clean,'doc_anchor_tamper_caught':not doc_anchor_tamper,'report_clean':rep_clean,'report_signature_caught':not rep_sig,'report_false_valid':rep_false_valid,'report_false_tamper_caught':not rep_false_tamper,'mapping_conflict_clean':mc_clean,'mapping_conflict_tamper_caught':mc_caught,'workspace_constraints_clean':wc_clean,'workspace_constraints_tamper_caught':wc_caught,'report_link_caught':not rep_link,'report_key_rotation_ok':rot_ok,'report_key_wrong_caught':not rot_wrong,'report_release_transition_ok':trans_ok and trans_after,'report_release_transition_ok':trans_ok and trans_after,'acceptance_external_nokey_rejected':ext_nokey,'acceptance_external_envkey_ok':ext_envkey,'acceptance_release_profile_rejected':ext_profile,'acceptance_key_file_ok':ext_keyfile,'chain_history_digest_caught':hh_digest,'chain_history_prev_caught':hh_prev,'chain_history_fork_caught':hh_fork,'clean_generated_check':clean_gen,'ledger_digest_caught':not ledger_tamper,'workspace_ledger_digest_caught':not wsledger_tamper,'fresh_digests_match':fresh_ok,'stale_source_digest_caught':stale_src_caught,'stale_binary_digest_caught':stale_bin_caught,'fresh_check_clean':fresh_clean,'fresh_ledger_source_caught':not fresh_real_src,'fresh_ledger_binary_caught':not fresh_real_bin,'boundary_clean':boundary_clean,'boundary_evidence_caught':not boundary_ev,'boundary_registry_caught':not boundary_reg,'boundary_summary_caught':not boundary_sum,'boundary_status_caught':not boundary_status,'boundary_type_caught':not boundary_type,'boundary_allow_reason_caught':not boundary_areason,'boundary_allow_evidence_caught':not boundary_aev,'boundary_allow_coverage_caught':not boundary_acov,'boundary_allow_ledger_caught':not boundary_aledger,'boundary_ledger_content_caught':not boundary_aledger_content,'boundary_design_caught':not boundary_design,'boundary_ledger_threshold_caught':not boundary_ledger_thresh,'boundary_ledger_canonical_caught':not boundary_ledger_canon,'boundary_content_sha_caught':not boundary_csha,'registry_content_sha_caught':not registry_csha,'registry_overdue_caught':overdue_caught,'failure_samples_content_sha_caught':not fs_csha,'bundle_content_binding_caught':not bundle_csha,'bundle_self_sha_caught':not bundle_self,'consistency_bundle_link_caught':not consistency_link,'parity_bundle_link_caught':not parity_link,'boundary_buckets_selftest_ok':bbs_ok,'bb_clean':bbs_checks['clean_ok'],'bb_overdue_caught':bbs_checks['overdue_caught'],'bb_bad_bucket_caught':bbs_checks['bad_bucket_caught'],'bb_missing_meta_caught':bbs_checks['missing_meta_caught'],'bb_content_sha_caught':bbs_checks['content_sha_caught'],'bb_doc_counts_caught':bbs_checks['doc_counts_caught'],'bb_days_left_reported':bbs_checks['days_left_reported'],'bb_registry_gap_caught':bbs_checks['registry_gap_caught'],'bb_duplicate_id_caught':bbs_checks['duplicate_id_caught'],'bb_clean_restored':bbs_checks['clean_restored'],'capability_matrix_selftest_ok':cpm_ok,'cm_clean':cpm_checks['clean_ok'],'cm_layer_tamper_caught':cpm_checks['layer_tamper_caught'],'cm_coverage_gap_caught':cpm_checks['coverage_gap_caught'],'cm_clean_restored':cpm_checks['clean_restored'],'edp_selftest_ok':edp_ok,'edp_clean':edp_checks['clean_ok'],'edp_counted_numeric_caught':edp_checks['counted_numeric_caught'],'edp_coverage_gap_caught':edp_checks['coverage_gap_caught'],'edp_clean_restored':edp_checks['clean_restored'],'rvp_selftest_ok':rvp_ok,'rvp_clean':rvp_checks['clean_ok'],'rvp_date_tamper_caught':rvp_checks['date_tamper_caught'],'rvp_coverage_gap_caught':rvp_checks['coverage_gap_caught'],'rvp_clean_restored':rvp_checks['clean_restored']}
        ok=clean.returncode==0 and chain_clean and chain_prev_clean and chain_prev_bad==False and chain_bad==False and hh_ok and hh_gen==2 and hh_digest and hh_prev and hh_fork and anchor_clean and nanch==3 and (not anchor_rollback) and anchor_file_clean and (not anchor_file_tamper) and doc_anchor_clean and (not doc_anchor_tamper) and rep_clean and (not rep_sig) and rep_false_valid and (not rep_false_tamper) and (not rep_link) and mc_clean and mc_caught and wc_clean and wc_caught and rot_ok and (not rot_wrong) and trans_ok and trans_after and ext_nokey and ext_envkey and ext_profile and ext_keyfile and clean_gen and (not ledger_tamper) and (not wsledger_tamper) and fresh_ok and stale_src_caught and stale_bin_caught and fresh_clean and (not fresh_real_src) and (not fresh_real_bin) and boundary_clean and (not boundary_ev) and (not boundary_reg) and (not boundary_sum) and (not boundary_status) and (not boundary_type) and (not boundary_areason) and (not boundary_aev) and (not boundary_acov) and (not boundary_aledger) and (not boundary_aledger_content) and (not boundary_design) and (not boundary_ledger_thresh) and (not boundary_ledger_canon) and (not boundary_csha) and (not registry_csha) and overdue_caught and (not fs_csha) and (not bundle_csha) and (not bundle_self) and (not consistency_link) and (not parity_link) and bbs_ok and bbs_checks['clean_ok'] and bbs_checks['overdue_caught'] and bbs_checks['bad_bucket_caught'] and bbs_checks['missing_meta_caught'] and bbs_checks['content_sha_caught'] and bbs_checks['doc_counts_caught'] and bbs_checks['days_left_reported'] and bbs_checks['registry_gap_caught'] and bbs_checks['duplicate_id_caught'] and bbs_checks['clean_restored'] and cpm_ok and cpm_checks['clean_ok'] and cpm_checks['layer_tamper_caught'] and cpm_checks['coverage_gap_caught'] and cpm_checks['clean_restored'] and edp_ok and edp_checks['clean_ok'] and edp_checks['counted_numeric_caught'] and edp_checks['coverage_gap_caught'] and edp_checks['clean_restored'] and rvp_ok and rvp_checks['clean_ok'] and rvp_checks['date_tamper_caught'] and rvp_checks['coverage_gap_caught'] and rvp_checks['clean_restored'] and all(checks[k]!=0 for k in ('bad_manifest_rc','bad_hash_rc','bad_linker_rc','bad_artifacts_rc','bad_workspace_bundle_rc','bad_same_source_rc'))
        return ok,checks
    finally:
        shutil.rmtree(tmp,ignore_errors=True)
def runtime_binary_digest():
    p=os.path.join(ROOT,'rust','matlabc-runtime','target','debug','matlabc-runtime'+('.exe' if os.name=='nt' else ''))
    return hashlib.sha256(io.open(p,'rb').read()).hexdigest() if os.path.isfile(p) else ''
def fresh_digests_match(lj, src_d, bin_d):
    return lj.get('source_digest')==src_d and lj.get('runtime_binary_sha256')==bin_d
def parity_source_digest():
    rels=["rust/matlabc-runtime/src/lib.rs","rust/matlabc-rt/src/lib.rs","rust/matlabc-runtime/Cargo.toml","rust/matlabc-rt/Cargo.toml","translate/mir.py","translate/mir_eval.py","translate/hir_ops.py","flow/fullscale_r1594/run_corevm_parity.py"]
    h=hashlib.sha256()
    for rel in rels:
        p=os.path.join(ROOT,rel); h.update(rel.encode('utf-8')); h.update(b'\0'); h.update(io.open(p,'rb').read().replace(b'\r\n', b'\n')); h.update(b'\0')
    return h.hexdigest()
def samples_verifier_check(fresh, root=None, src_digest=None, bin_digest=None):
    root=root or ROOT; src_digest=parity_source_digest() if src_digest is None else src_digest; bin_digest=runtime_binary_digest() if bin_digest is None else bin_digest
    try:
        doc=json.load(io.open(os.path.join(root,'flow','fullscale_r1594','runtime_contracts','failure_samples.json'),encoding='utf-8')); vers=doc.get('verifiers',{}); used=set(); ok=True; cases=0; stale=[]; not_run=[]; fresh_ok={}
        for c in doc.get('cases',[]):
            if not c.get('implemented'): continue
            if c.get('check_kind') in ('tool_suite','runtime_unit','registry_behavior','integration_test','corevm_executable'):
                cases+=1; vid=c.get('verifier_id'); used.add(vid)
                v=vers.get(vid)
                if not v: ok=False; stale.append(str(vid)+':missing'); fresh_ok[vid]=False; continue
                if v.get('kind')=='cargo_test':
                    if not fresh.get(vid): ok=False; not_run.append(vid); fresh_ok[vid]=False
                    else: fresh_ok[vid]=True
                    if not os.path.isfile(os.path.join(root,v.get('manifest',''))): ok=False; stale.append(vid+':manifest')
                elif v.get('kind')=='ledger_all_green':
                    ptxt=v.get('path',''); p=os.path.join(root,ptxt)
                    if not os.path.isfile(p): ok=False; stale.append(vid+':missing'); fresh_ok[vid]=False; continue
                    lj=json.load(io.open(p,encoding='utf-8'))
                    digest_ok=lj.get('source_digest')==src_digest if v.get('fresh')=='parity_source_digest' else True
                    bin_ok=lj.get('runtime_binary_sha256')==bin_digest if v.get('fresh')=='parity_source_digest' else True
                    if not lj.get('all_green'): ok=False; stale.append(vid+':not_green')
                    if not digest_ok: ok=False; stale.append(vid+':stale_digest')
                    if not bin_ok: ok=False; stale.append(vid+':stale_binary')
                    fresh_ok[vid]=bool(lj.get('all_green') and digest_ok and bin_ok)
                else: ok=False; stale.append(vid+':kind'); fresh_ok[vid]=False
        return ok,{'classified_cases':cases,'verifiers_used':sorted(x for x in used if x),'fresh':{k:fresh_ok.get(k) for k in sorted(used) if k in fresh_ok},'stale_or_missing':sorted(set(stale)),'tests_not_run':sorted(set(not_run))}
    except Exception as e:
        return False, {'error':str(e)}
def mapping_conflicts_check(root=None):
    root=root or ROOT
    try:
        mp=json.load(io.open(os.path.join(root,'flow','fullscale_r1594','mapping_pilot_ledger.json'),encoding='utf-8'))
        mcs=mp.get('conflict_samples',[])
        cgs=mp.get('call_graph_samples',[])
        ok=bool(mp.get('all_green')) and mp.get('checks',{}).get('conflict_ok') is True and len(mcs)>=8 and all(x.get('caught') and x.get('expected') in x.get('got',[]) for x in mcs) and isinstance(mp.get('call_graph'),dict) and len(cgs)>=1 and all(x.get('caught') is True for x in cgs)
        return ok,{'conflict_samples':len(mcs),'caught':sum(1 for x in mcs if x.get('caught')),'call_graph_samples':len(cgs)}
    except Exception as e:
        return False,{'error':str(e)}
def workspace_constraints_check(root=None):
    root=root or ROOT
    try:
        ws=json.load(io.open(os.path.join(root,'flow','fullscale_r1594','workspace_pilot_ledger.json'),encoding='utf-8'))
        wcs=ws.get('red_samples',[]); wsel=ws.get('constraint_selftest',{})
        wos=ws.get('workspaces',[])
        ok=bool(ws.get('all_green')) and len(wcs)>=12 and all(x.get('caught') and x.get('expected') in x.get('got',[]) for x in wcs) and wsel.get('dma_isr_positive_ok') is True and wsel.get('dma_isr_negative_caught') is True and wsel.get('nested_cell_peak_sample')==784 and wsel.get('nested_cell_struct_peak_sample')==784 and len(wos)>=3 and all(w.get('same_source_ok') is True for w in wos)
        return ok,{'red_samples':len(wcs),'caught':sum(1 for x in wcs if x.get('caught')),'dma_isr_positive_ok':wsel.get('dma_isr_positive_ok'),'nested_cell_peak_sample':wsel.get('nested_cell_peak_sample'),'nested_cell_struct_peak_sample':wsel.get('nested_cell_struct_peak_sample'),'same_source_ok':all(w.get('same_source_ok') is True for w in wos)}
    except Exception as e:
        return False,{'error':str(e)}
def value_boundary_check(root=None):
    root=root or ROOT
    try:
        vb=json.load(io.open(os.path.join(root,'flow','fullscale_r1594','runtime_contracts','value_boundary.json'),encoding='utf-8'))
        fs=json.load(io.open(os.path.join(root,'flow','fullscale_r1594','runtime_contracts','failure_samples.json'),encoding='utf-8'))
        ur=json.load(io.open(os.path.join(root,'flow','fullscale_r1594','runtime_contracts','unsupported.registry.json'),encoding='utf-8'))
        cases={c.get('id'):c for c in fs.get('cases',[])}
        regs={e.get('id'):e.get('identifier') for e in ur.get('entries',[])}
        bundle=json.load(io.open(os.path.join(root,'flow','fullscale_r1594','runtime_contracts','content_binding.json'),encoding='utf-8'))
        errs=[]; ok=True
        if bundle.get('schema')!='runtime-contracts-bundle/v1': ok=False; errs.append('content_binding:schema')
        for label,obj,fname in (('value_boundary',vb,'value_boundary.json'),('unsupported_registry',ur,'unsupported.registry.json'),('failure_samples',fs,'failure_samples.json'),('content_binding',bundle,'content_binding.json')):
            claimed=obj.get('content_sha256'); copy={k:v for k,v in obj.items() if k!='content_sha256'}
            h=hashlib.sha256(json.dumps(copy,ensure_ascii=False,sort_keys=True,separators=(',',':')).encode('utf-8')).hexdigest()
            if claimed!=h: ok=False; errs.append(label+':content_sha256_mismatch')
            if fname!='content_binding.json' and bundle.get('files',{}).get(fname)!=claimed: ok=False; errs.append(label+':bundle_binding_mismatch')
        for lname,lrel in (('parity_ledger','flow/fullscale_r1594/corevm_parity_ledger.json'),('consistency_ledger','flow/fullscale_r1594/contracts_consistency_ledger.json')):
            lp=os.path.join(root,lrel)
            if not os.path.isfile(lp): ok=False; errs.append(lname+':missing')
            else:
                lj=json.load(io.open(lp,encoding='utf-8'))
                if lj.get('contracts_bundle_sha256')!=bundle.get('content_sha256'): ok=False; errs.append(lname+':bundle_link_mismatch')
        entries=vb.get('entries',[]); counts={}; guarded=0; guarded_ids=set()
        today=datetime.date.today().isoformat()
        for e in ur.get('entries',[]):
            eid=e.get('id')
            for k in ('reason','owner','re_eval_date'):
                if not e.get(k): ok=False; errs.append('registry_meta:'+str(eid)+':missing_'+k)
            rd=e.get('re_eval_date')
            if rd and rd < today: ok=False; errs.append('registry_meta:'+str(eid)+':overdue_'+str(rd))
        for e in entries:
            eid=e.get('id'); st=e.get('status'); counts[st]=counts.get(st,0)+1
            if st not in ('value_migrated','guarded_unsupported','md_core','implementation_detail'): ok=False; errs.append(str(eid)+':status')
            ev=e.get('evidence_samples',[])
            if not ev: ok=False; errs.append(str(eid)+':no_evidence')
            for sid in ev:
                if sid not in cases: ok=False; errs.append(str(eid)+':missing_sample:'+str(sid))
            if st=='guarded_unsupported':
                guarded+=1; rid=e.get('registry_id'); ident=regs.get(rid)
                if not ident: ok=False; errs.append(str(eid)+':missing_registry:'+str(rid))
                else:
                    guarded_ids.add(rid)
                    if not any(cases.get(sid,{}).get('expect_error')==ident for sid in ev): ok=False; errs.append(str(eid)+':no_matching_sample')
        allow=vb.get('registry_allowlist',{})
        owners={e.get('id'):{'owner':e.get('owner',''),'re_eval_date':e.get('re_eval_date','')} for e in ur.get('entries',[])}
        for rid,item in allow.items():
            if not isinstance(item,dict): ok=False; errs.append('allowlist:'+str(rid)+':not_object'); continue
            reason=item.get('reason')
            if not isinstance(reason,str) or not reason: ok=False; errs.append('allowlist:'+str(rid)+':empty_reason')
            if rid not in regs: ok=False; errs.append('allowlist:'+str(rid)+':not_in_registry')
            if rid in guarded_ids: ok=False; errs.append('allowlist:'+str(rid)+':also_guarded')
            ev=item.get('evidence',{})
            if not isinstance(ev,dict): ok=False; errs.append('allowlist:'+str(rid)+':evidence_not_object'); continue
            has=False
            if 'samples' in ev:
                smp=ev.get('samples',[])
                if not isinstance(smp,list) or not smp: ok=False; errs.append('allowlist:'+str(rid)+':empty_samples')
                else:
                    has=True
                    for sid in smp:
                        if sid not in cases: ok=False; errs.append('allowlist:'+str(rid)+':missing_sample:'+str(sid))
            if 'ledger' in ev:
                has=True; lp=os.path.join(root,ev.get('ledger',''))
                if not os.path.isfile(lp): ok=False; errs.append('allowlist:'+str(rid)+':missing_ledger')
                else:
                    try:
                        lj=json.load(io.open(lp,encoding='utf-8'))
                        lc=ev.get('ledger_checks')
                        if not isinstance(lc,dict): ok=False; errs.append('allowlist:'+str(rid)+':missing_ledger_checks')
                        else:
                            if lc.get('all_green') is not True: ok=False; errs.append('allowlist:'+str(rid)+':ledger_checks_all_green')
                            if not lj.get('all_green'): ok=False; errs.append('allowlist:'+str(rid)+':ledger_not_green')
                            pmin=lc.get('passed_min'); umax=lc.get('unsupported_max')
                            if not isinstance(pmin,int) or lj.get('passed',-1)<pmin: ok=False; errs.append('allowlist:'+str(rid)+':ledger_passed_threshold')
                            if not isinstance(umax,int) or lj.get('unsupported',10**9)>umax: ok=False; errs.append('allowlist:'+str(rid)+':ledger_unsupported_threshold')
                            cmin=lc.get('compared_min'); fmax=lc.get('failed_max'); mmax=lc.get('mismatch_max')
                            if not isinstance(cmin,int) or lj.get('compared',-1)<cmin: ok=False; errs.append('allowlist:'+str(rid)+':ledger_compared_threshold')
                            if not isinstance(fmax,int) or lj.get('failed',10**9)>fmax: ok=False; errs.append('allowlist:'+str(rid)+':ledger_failed_threshold')
                            if not isinstance(mmax,int) or lj.get('mismatch',10**9)>mmax: ok=False; errs.append('allowlist:'+str(rid)+':ledger_mismatch_threshold')
                            if lc.get('match_current_digests') is not True: ok=False; errs.append('allowlist:'+str(rid)+':ledger_checks_digest_binding')
                            elif not fresh_digests_match(lj,parity_source_digest(),runtime_binary_digest()): ok=False; errs.append('allowlist:'+str(rid)+':ledger_digest_mismatch')
                            cf=lc.get('canonical_fields'); cd=lc.get('canonical_digest')
                            if not isinstance(cf,list) or not cf or not isinstance(cd,str) or len(cd)!=64: ok=False; errs.append('allowlist:'+str(rid)+':ledger_canonical_fields')
                            else:
                                try:
                                    obj={k:lj[k] for k in cf}
                                    h=hashlib.sha256(json.dumps(obj,separators=(',',':'),sort_keys=True).encode()).hexdigest()
                                    if h!=cd: ok=False; errs.append('allowlist:'+str(rid)+':ledger_canonical_digest')
                                except Exception: ok=False; errs.append('allowlist:'+str(rid)+':ledger_canonical_missing_field')
                    except Exception: ok=False; errs.append('allowlist:'+str(rid)+':ledger_unreadable')
            if 'registry_cycle' in ev:
                has=True; cyc=ev.get('registry_cycle')
                own=owners.get(rid,{})
                if not cyc or cyc not in str(own.get('owner','')): ok=False; errs.append('allowlist:'+str(rid)+':owner_mismatch')
                if not own.get('re_eval_date'): ok=False; errs.append('allowlist:'+str(rid)+':missing_re_eval_date')
            if not has: ok=False; errs.append('allowlist:'+str(rid)+':no_verifiable_evidence')
        for rid in regs:
            if rid not in guarded_ids and rid not in allow: ok=False; errs.append('registry_uncovered:'+str(rid))
        for rid in guarded_ids:
            if rid not in regs: ok=False; errs.append('guarded_not_in_registry:'+str(rid))
        expected={'entries':len(entries),'value_migrated':counts.get('value_migrated',0),'guarded_unsupported':counts.get('guarded_unsupported',0),'md_core':counts.get('md_core',0),'implementation_detail':counts.get('implementation_detail',0),'registry_total':len(regs),'registry_guarded':len(guarded_ids),'registry_allowlisted':len(allow)}
        summary=vb.get('summary',{})
        for k,v in expected.items():
            if summary.get(k)!=v: ok=False; errs.append('summary:'+k+':expected_'+str(v)+'_got_'+str(summary.get(k)))
        des=vb.get('string_array_design',{})
        for k in ('status','registry_id','sample_id','rationale','candidate_variant'):
            if not des.get(k): ok=False; errs.append('string_array_design:missing:'+k)
        if des.get('status') and des.get('status') not in ('designed_not_implemented','implemented_minimal_rows'): ok=False; errs.append('string_array_design:status')
        if des.get('registry_id') and des.get('registry_id') not in regs: ok=False; errs.append('string_array_design:registry_missing')
        if des.get('sample_id') and des.get('sample_id') not in cases: ok=False; errs.append('string_array_design:sample_missing')
        nd=vb.get('nested_cell_design',{})
        for k in ('status','registry_id','rationale','candidate_variant','staged_plan'):
            if not nd.get(k): ok=False; errs.append('nested_cell_design:missing:'+k)
        if nd.get('status') and nd.get('status') not in ('designed_not_implemented','stage1_value_tree_implemented','stage2_nested_literal_eval_implemented','stage3_nested_assignment_env_implemented','stage3b_nested_read_disp_implemented','stage3c_nested_mutation_implemented','stage4_canonical_tree_adapter_implemented','stage4_env_celltree_unified_implemented','stage5_cell_literal_celltree_implemented'): ok=False; errs.append('nested_cell_design:status')
        if nd.get('status') in ('stage1_value_tree_implemented','stage2_nested_literal_eval_implemented','stage3_nested_assignment_env_implemented','stage3b_nested_read_disp_implemented','stage3c_nested_mutation_implemented','stage4_canonical_tree_adapter_implemented','stage4_env_celltree_unified_implemented','stage5_cell_literal_celltree_implemented'):
            for k in ('stage1_type','stage1_evidence','stage1_scope'):
                if not nd.get(k): ok=False; errs.append('nested_cell_design:missing:'+k)
        if nd.get('status') in ('stage2_nested_literal_eval_implemented','stage3_nested_assignment_env_implemented'):
            for k in ('stage2_type','stage2_evidence','stage2_scope'):
                if not nd.get(k): ok=False; errs.append('nested_cell_design:missing:'+k)
        if nd.get('status') in ('stage3_nested_assignment_env_implemented','stage3b_nested_read_disp_implemented'):
            for k in ('stage3_type','stage3_evidence','stage3_scope'):
                if not nd.get(k): ok=False; errs.append('nested_cell_design:missing:'+k)
        if nd.get('status') in ('stage3b_nested_read_disp_implemented','stage3c_nested_mutation_implemented'):
            for k in ('stage3b_type','stage3b_evidence','stage3b_scope'):
                if not nd.get(k): ok=False; errs.append('nested_cell_design:missing:'+k)
        if nd.get('status') in ('stage3c_nested_mutation_implemented','stage4_canonical_tree_adapter_implemented'):
            for k in ('stage3c_type','stage3c_evidence','stage3c_scope'):
                if not nd.get(k): ok=False; errs.append('nested_cell_design:missing:'+k)
        if nd.get('status') in ('stage4_canonical_tree_adapter_implemented','stage4_env_celltree_unified_implemented'):
            for k in ('stage4_type','stage4_evidence','stage4_scope'):
                if not nd.get(k): ok=False; errs.append('nested_cell_design:missing:'+k)
        if nd.get('status') in ('stage4_env_celltree_unified_implemented','stage5_cell_literal_celltree_implemented'):
            for k in ('stage4_unify_type','stage4_unify_evidence','stage4_unify_scope'):
                if not nd.get(k): ok=False; errs.append('nested_cell_design:missing:'+k)
        if nd.get('status')=='stage5_cell_literal_celltree_implemented':
            for k in ('stage5_type','stage5_evidence','stage5_scope'):
                if not nd.get(k): ok=False; errs.append('nested_cell_design:missing:'+k)
        if nd.get('registry_id') and nd.get('registry_id') not in regs: ok=False; errs.append('nested_cell_design:registry_missing')
        for sid in nd.get('sample_ids',[]):
            if sid not in cases: ok=False; errs.append('nested_cell_design:sample_missing:'+str(sid))
        return ok,{'entries':len(entries),'statuses':counts,'guarded':guarded,'registry_total':len(regs),'registry_guarded':len(guarded_ids),'registry_allowlisted':len(allow),'summary_ok':all(summary.get(k)==v for k,v in expected.items()),'string_array_design':bool(des),'nested_cell_design':bool(nd),'errors':errs}
    except Exception as e:
        return False, {'error':str(e)}
def file_sha_rel(rel, root=None):
    p=os.path.join(root or ROOT,rel); b=io.open(p,'rb').read().replace(b'\r\n',b'\n'); return hashlib.sha256(b).hexdigest()
def chain_digest(inp, prev=''):
    return hashlib.sha256(json.dumps({'inputs':inp,'prev_chain_sha256':prev},separators=(',',':'),sort_keys=True).encode('utf-8')).hexdigest()
def chain_inputs(root=None):
    root=root or ROOT
    files=[('content_binding','flow/fullscale_r1594/runtime_contracts/content_binding.json'),('failure_samples','flow/fullscale_r1594/runtime_contracts/failure_samples.json'),('value_boundary','flow/fullscale_r1594/runtime_contracts/value_boundary.json'),('unsupported_registry','flow/fullscale_r1594/runtime_contracts/unsupported.registry.json'),('corevm_parity_ledger','flow/fullscale_r1594/corevm_parity_ledger.json'),('contracts_consistency_ledger','flow/fullscale_r1594/contracts_consistency_ledger.json'),('workspace_pilot_ledger','flow/fullscale_r1594/workspace_pilot_ledger.json'),('wiki_compile_pilot_ledger','flow/fullscale_r1594/wiki_compile_pilot_ledger.json'),('rust_language_runtime_ledger','flow/fullscale_r1594/rust_language_runtime_ledger.json'),('rust_language_runtime_plan','flow/fullscale_r1594/rust_language_runtime_plan.json')]
    inp={name:file_sha_rel(rel,root) for name,rel in files if os.path.isfile(os.path.join(root,rel))}
    cb=os.path.join(root,'flow/fullscale_r1594/runtime_contracts/content_binding.json')
    if os.path.isfile(cb): inp['bundle_self_sha256']=json.load(io.open(cb,encoding='utf-8')).get('content_sha256','')
    return inp
def verify_chain_ledger(path, inputs, prev=None):
    try:
        d=json.load(io.open(path,encoding='utf-8'))
        if d.get('schema')!='runtime-verify-chain/v1' or d.get('inputs')!=inputs: return False
        if 'prev_chain_sha256' not in d:
            legacy=hashlib.sha256(json.dumps(inputs,separators=(',',':'),sort_keys=True).encode('utf-8')).hexdigest()
            return d.get('chain_sha256')==legacy
        pv=d.get('prev_chain_sha256','')
        if prev is not None and pv!=prev: return False
        return d.get('chain_sha256')==chain_digest(inputs,pv)
    except Exception:
        return False
def verify_chain_history(path):
    if not os.path.isfile(path): return True,'',0,0
    try:
        lines=[l for l in io.open(path,encoding='utf-8').read().splitlines() if l.strip()]
        prev=None; last_sha=''; last_gen=0; count=0
        for i,line in enumerate(lines):
            rec=json.loads(line); gen=rec.get('generation'); count+=1
            if gen!=last_gen+1: return False,last_sha,last_gen,len(lines)
            if rec.get('schema')!='runtime-verify-chain/v1': return False,last_sha,last_gen,len(lines)
            rp=rec.get('prev_chain_sha256','')
            if i>0 and rp!=prev: return False,last_sha,last_gen,len(lines)
            if rec.get('chain_sha256')!=chain_digest(rec.get('inputs',{}),rp): return False,last_sha,last_gen,len(lines)
            prev=rec.get('chain_sha256'); last_sha=prev; last_gen=gen
        return True,last_sha,last_gen,len(lines)
    except Exception:
        return False,'',0,0
ACCEPT_FALLBACK=b'matlabc-acceptance-v1'
def acceptance_external_required():
    return os.environ.get('MATLABC_ACCEPTANCE_MODE','dev').strip().lower()=='external' or os.environ.get('MATLABC_ACCEPTANCE_PROFILE','dev').strip().lower() in ('release','acceptance')
def acceptance_key_entries():
    entries=[]
    for envn in ('MATLABC_ACCEPTANCE_KEY','MATLABC_ACCEPTANCE_KEY_PREV'):
        v=os.environ.get(envn,'').strip()
        if v: entries.append((hashlib.sha256(v.encode()).hexdigest()[:16],v.encode()))
    kf=os.environ.get('MATLABC_ACCEPTANCE_KEY_FILE','').strip()
    if kf and os.path.isfile(kf):
        kb=io.open(kf,'rb').read().strip()
        if kb: entries.append((hashlib.sha256(kb).hexdigest()[:16],kb))
    if not entries:
        if acceptance_external_required(): return []
        entries.append((hashlib.sha256(ACCEPT_FALLBACK).hexdigest()[:16],ACCEPT_FALLBACK))
    return entries
def accept_core(gen,sha,prev,ag):
    return json.dumps({'generation':gen,'chain_sha256':sha,'prev_chain_sha256':prev,'all_green':bool(ag)},separators=(',',':'),sort_keys=True)
def accept_vals(gen,sha,prev,ag,key=None,key_id=None):
    core=accept_core(gen,sha,prev,ag); entries=acceptance_key_entries()
    if key is None: key_id,key=entries[0]
    if key_id is None: key_id=hashlib.sha256(key).hexdigest()[:16]
    return hashlib.sha256(core.encode()).hexdigest(),hmac.new(key,core.encode(),hashlib.sha256).hexdigest(),key_id
def verify_acceptance_path(path,gen,sha,keys=None):
    if not os.path.isfile(path): return (not acceptance_external_required()),False
    try:
        d=json.load(io.open(path,encoding='utf-8'))
        if d.get('schema')!='runtime-verify-acceptance/v1' or d.get('generation')!=gen or d.get('chain_sha256')!=sha or not isinstance(d.get('all_green'),bool): return False,True
        core=accept_core(d.get('generation'),d.get('chain_sha256'),d.get('prev_chain_sha256',''),d.get('all_green'))
        if d.get('report_sha256')!=hashlib.sha256(core.encode()).hexdigest(): return False,True
        entries=keys if keys is not None else acceptance_key_entries(); kid=d.get('key_id'); sig=d.get('signature','')
        if not entries: return False,True
        for ek,key in entries:
            if kid and ek!=kid: continue
            if hmac.new(key,core.encode(),hashlib.sha256).hexdigest()==sig: return True,True
        return False,True
    except Exception:
        return False,True
def write_acceptance_path(path,gen,sha,prev,ag,key=None,key_id=None):
    if key is None:
        entries=acceptance_key_entries()
        if not entries: raise RuntimeError('acceptance external mode requires key')
        key_id,key=entries[0]
    rs,sig,kid=accept_vals(gen,sha,prev,ag,key=key,key_id=key_id)
    io.open(path,'w',encoding='utf-8',newline='\n').write(json.dumps({'schema':'runtime-verify-acceptance/v1','generation':gen,'chain_sha256':sha,'prev_chain_sha256':prev,'all_green':bool(ag),'report_sha256':rs,'signature_algorithm':'hmac-sha256','key_id':kid,'signature':sig},ensure_ascii=False,indent=2)+'\n')
def verify_doc_anchor_file(path, gen, sha):
    import re
    if not os.path.isfile(path): return True,False
    try:
        txt=io.open(path,encoding='utf-8').read()
        m=re.search(r'<!-- CHAIN-ANCHOR generation=(\d+) sha=([0-9a-f]{64}) -->',txt)
        if not m: return True,False
        return (int(m.group(1))==gen and m.group(2)==sha),True
    except Exception:
        return False,True
def update_doc_anchor(gen, sha):
    import re
    p=os.path.join(ROOT,'docs','RUNTIME_CONTRACT.md')
    txt=io.open(p,encoding='utf-8').read()
    marker='<!-- CHAIN-ANCHOR generation=%d sha=%s -->'%(gen,sha)
    if re.search(r'<!-- CHAIN-ANCHOR generation=\d+ sha=[0-9a-f]{64} -->',txt): txt=re.sub(r'<!-- CHAIN-ANCHOR generation=\d+ sha=[0-9a-f]{64} -->',marker,txt,count=1)
    else: txt=txt.rstrip()+'\n'+marker+'\n'
    io.open(p,'w',encoding='utf-8',newline='\r\n').write(txt)
def verify_anchor_path(path, gen, sha):
    if not os.path.isfile(path): return True,False
    try:
        d=json.load(io.open(path,encoding='utf-8'))
        return (d.get('schema')=='runtime-verify-chain-anchor/v1' and d.get('generation')==gen and d.get('chain_sha256')==sha),True
    except Exception:
        return False,True
def verify_anchor_file(root, gen, sha):
    return verify_anchor_path(os.path.join(root,'flow','fullscale_r1594','verify_chain_anchor.json'),gen,sha)
def write_anchor_file(gen, sha, prev):
    p=os.path.join(ROOT,'flow','fullscale_r1594','verify_chain_anchor.json')
    io.open(p,'w',encoding='utf-8',newline='\n').write(json.dumps({'schema':'runtime-verify-chain-anchor/v1','generation':gen,'chain_sha256':sha,'prev_chain_sha256':prev,'ts':__import__('time').strftime('%Y-%m-%d %H:%M:%S')},ensure_ascii=False,indent=2)+'\n')
def verify_chain_anchors(root, gen, sha):
    found=0; ok=True
    try:
        for wid in ('pilot_hcat2','pilot_plus1','pilot_sum_by_row'):
            p=os.path.join(root,'contracts','generated',wid,'workspace_audit.json')
            if not os.path.isfile(p): continue
            a=json.load(io.open(p,encoding='utf-8')).get('verify_chain_anchor')
            if not isinstance(a,dict): continue
            found+=1
            if a.get('generation')!=gen or a.get('chain_sha256')!=sha: ok=False
        return ok,found
    except Exception:
        return False,found
def update_chain_anchors(gen, sha, prev):
    for wid in ('pilot_hcat2','pilot_plus1','pilot_sum_by_row'):
        p=os.path.join(ROOT,'contracts','generated',wid,'workspace_audit.json')
        d=json.load(io.open(p,encoding='utf-8'))
        d['verify_chain_anchor']={'generation':gen,'chain_sha256':sha,'prev_chain_sha256':prev}
        io.open(p,'w',encoding='utf-8',newline='\n').write(json.dumps(d,ensure_ascii=False,indent=2)+'\n')
def generated_artifacts_sha(wid, root=None):
    root=root or ROOT
    gdir=os.path.join(root,'contracts','generated',wid); h=hashlib.sha256()
    for f in ('manifest.mcbc','workspace_config.h','linker.ld','config.rs'):
        h.update(f.encode()); h.update(b'\0'); h.update(io.open(os.path.join(gdir,f),'rb').read()); h.update(b'\0')
    return h.hexdigest()
def generated_artifacts_check(root=None):
    root=root or ROOT; res={}
    try:
        cc=json.load(io.open(os.path.join(root,'flow','fullscale_r1594','contracts_consistency_ledger.json'),encoding='utf-8'))
        wsl=json.load(io.open(os.path.join(root,'flow','fullscale_r1594','workspace_pilot_ledger.json'),encoding='utf-8'))
        wmap={x.get('workspace'):x.get('generated_artifacts_sha256') for x in wsl.get('workspaces',[])}
        for wid in ('pilot_hcat2','pilot_plus1','pilot_sum_by_row'):
            audit=json.load(io.open(os.path.join(root,'contracts','generated',wid,'workspace_audit.json'),encoding='utf-8'))
            actual=generated_artifacts_sha(wid,root)
            asha=audit.get('generated_artifacts_sha256'); csha=cc.get('generated_artifacts',{}).get(wid); wsha=wmap.get(wid)
            res[wid]=(asha==actual and csha==actual and wsha==actual)
        return all(res.values()),res
    except Exception as e:
        return False,{'error':str(e)}
def python_encoder_parity():
    res={}
    try:
        for wid in ('pilot_hcat2','pilot_plus1','pilot_sum_by_row'):
            raw=io.open(os.path.join(ROOT,'contracts','generated',wid,'manifest.mcbc'),'rb').read()
            m=CM.decode(raw)
            meta={k:m[k] for k in ('target_profile_id','target_profile_version','workspace_id','workspace_version','rule_set_hash','evidence_root','schema_version','schema_hash')}
            en=CM.encode(meta,m['payload'])
            res[wid]=(en==raw)
        return all(res.values()), res
    except Exception as e:
        return False, {'error':str(e)}
def cross_check_runtime():
    try:
        par=load('flow/fullscale_r1594/corevm_parity_ledger.json'); led=load('flow/fullscale_r1594/rust_language_runtime_ledger.json'); plan=load('flow/fullscale_r1594/rust_language_runtime_plan.json')
        c=led.get('corevm_python_parity',{}); p=plan.get('corevm_python_parity',{})
        keys=['compared','passed','failed','unsupported','mismatch','bytecode_fps_unique']
        pm=all(c.get(k)==par.get(k) for k in keys); plm=all(p.get(k)==par.get(k) for k in keys)
        return pm and plm, {'parity_ledger':par.get('passed'),'runtime_ledger':c.get('passed'),'plan':p.get('passed'),'parity_match':pm,'plan_match':plm}
    except Exception as e:
        return False, {'error':str(e)}
def rust_contract_checks():
    mp=os.path.join(ROOT,'rust','matlabc-contracts','Cargo.toml')
    def cargo_run(sub):
        r=None
        for extra in (['--offline'],[]):
            r=subprocess.run(['cargo',sub,'--manifest-path',mp,'--quiet']+extra,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
            if r.returncode==0: return r,extra
        return r,None
    t,tmode=cargo_run('test')
    if t.returncode!=0: return False,{'cargo_test_rc':t.returncode,'tail':t.stdout.decode('utf-8','replace')[-300:]}
    b,bmode=cargo_run('build')
    if b.returncode!=0: return False,{'cargo_build_rc':b.returncode,'tail':b.stdout.decode('utf-8','replace')[-300:]}
    exe=os.path.join(ROOT,'rust','matlabc-contracts','target','debug','matlabc-contracts'+('.exe' if os.name=='nt' else ''))
    if not os.path.isfile(exe): return False,{'error':'binary missing '+exe}
    def run(*args): return subprocess.run([exe,*args],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
    sh=run('schema-hash'); h=sh.stdout.decode('utf-8','replace').strip(); hash_ok=sh.returncode==0 and h==TS.SCHEMA_HASH
    man={}; rts={}; gen={}
    for wid in ('pilot_hcat2','pilot_plus1','pilot_sum_by_row'):
        mp2=os.path.join(ROOT,'contracts','generated',wid,'manifest.mcbc')
        r=run('verify-manifest',mp2)
        man[wid]=r.returncode==0 and r.stdout.decode('utf-8','replace').startswith('MANIFEST-OK '+wid)
        r2=run('roundtrip-manifest',mp2)
        rts[wid]=r2.returncode==0 and r2.stdout.decode('utf-8','replace').startswith('MANIFEST-ROUNDTRIP-OK '+wid)
        audit=json.load(io.open(os.path.join(ROOT,'contracts','generated',wid,'workspace_audit.json'),encoding='utf-8'))
        with tempfile.TemporaryDirectory() as td:
            out=os.path.join(td,wid+'.mcbc')
            rg=run('generate-manifest',os.path.join(ROOT,'contracts','workspaces',wid+'.workspace.toml'),os.path.join(ROOT,'contracts','generated',wid),audit['rule_set_hash'],audit['evidence_root'],out)
            gen[wid]=rg.returncode==0 and os.path.isfile(out) and io.open(out,'rb').read()==io.open(mp2,'rb').read()
    valid=run('validate-workspace',os.path.join(ROOT,'contracts','workspaces','pilot_plus1.workspace.toml'))
    bu=run('validate-workspace',os.path.join(ROOT,'contracts','workspaces','invalid','bad_unknown.workspace.toml'))
    bt=run('validate-workspace',os.path.join(ROOT,'contracts','workspaces','invalid','bad_type.workspace.toml'))
    sel=run('selftest')
    invalid_ok=bu.returncode!=0 and bt.returncode!=0
    try:
        wsl=load('flow/fullscale_r1594/workspace_pilot_ledger.json'); writers={x['workspace']:x.get('manifest_writer','') for x in wsl['workspaces']}; writer_ok=all(v=='rust' for v in writers.values())
    except Exception: writers={}; writer_ok=False
    ok=hash_ok and all(man.values()) and all(rts.values()) and all(gen.values()) and valid.returncode==0 and invalid_ok and sel.returncode==0 and writer_ok
    return ok,{'cargo_test_ok':True,'cargo_mode':tmode or 'online','schema_hash':h[:16],'hash_match':hash_ok,'manifests':man,'roundtrip_manifests':rts,'generated_manifests_match':gen,'manifest_writers':writers,'rust_writer_ok':writer_ok,'valid_ws_rc':valid.returncode,'invalid_rejected':invalid_ok,'selftest_ok':sel.returncode==0}
def main():
    ap=argparse.ArgumentParser(); ap.add_argument('--with-runtime',action='store_true'); ap.add_argument('--selftest-red',action='store_true'); ap.add_argument('--release',action='store_true'); a=ap.parse_args()
    if a.release:
        os.environ['MATLABC_ACCEPTANCE_PROFILE']='release'; print('VERIFY-ALL-MODE:',{'profile':'release','acceptance':'external_required'})
        os.environ['MATLABC_ACCEPTANCE_PROFILE']='release'; print('VERIFY-ALL-MODE:',{'profile':'release','acceptance':'external_required'})
    r=subprocess.run([sys.executable,os.path.join(ROOT,'contracts','export_wiki.py')])
    if r.returncode!=0: print('VERIFY-ALL: contracts pipeline FAILED'); return r.returncode
    ledgers=[('mapping_workspace_pilot_ledger.json',None),('mapping_pilot_ledger.json',None),('workspace_pilot_ledger.json',None),('wiki_compile_pilot_ledger.json',None),('contracts_consistency_ledger.json',None)]
    good=True; summary={}
    for fn,_ in ledgers:
        d=load('flow/fullscale_r1594/'+fn)
        ok=bool(d.get('all_green')); good=good and ok
        summary[fn]=ok
    ws=load('flow/fullscale_r1594/workspace_pilot_ledger.json')
    cc=load('flow/fullscale_r1594/contracts_consistency_ledger.json')
    counts=cc.get('counts',{})
    red=sum(1 for x in ws.get('red_samples',[]) if x.get('caught'))
    print('VERIFY-ALL:',{'ledgers':summary,'workspaces':counts.get('workspaces'),'mappings':counts.get('mappings'),'allocations':counts.get('allocations'),'red_caught':str(red)+'/'+str(len(ws.get('red_samples',[]))),'consistency':cc.get('all_green'),'all_green':good})
    mc_ok,mc_info=mapping_conflicts_check(); print('VERIFY-ALL-MAPPING-CONFLICTS:',dict(mc_info,ok=mc_ok)); good=good and mc_ok
    wc_ok,wc_info=workspace_constraints_check(); print('VERIFY-ALL-WORKSPACE-CONSTRAINTS:',dict(wc_info,ok=wc_ok)); good=good and wc_ok
    bb_ok,bb_info,_=BB.check(ROOT); print('VERIFY-ALL-BOUNDARY-BUCKETS:',dict(bb_info,ok=bb_ok)); good=good and bb_ok
    cpm_ok,cpm_info,_=CPM.check(ROOT); print('VERIFY-ALL-CAPABILITY-MATRIX:',dict(cpm_info,ok=cpm_ok)); good=good and cpm_ok
    edp_ok,edp_info,_=EDP.check(ROOT); print('VERIFY-ALL-EXTERNAL-DEPS:',dict(edp_info,ok=edp_ok)); good=good and edp_ok
    sm_ok,sm_info=EDP.optional_gate(ROOT); print('VERIFY-ALL-EXTERNAL-DEPS-SCAN:',dict(sm_info,ok=sm_ok)); good=good and sm_ok
    rvp_ok,rvp_info,_=RVP.check(ROOT); print('VERIFY-ALL-REVIEW-PLAN:',dict(rvp_info,ok=rvp_ok)); good=good and rvp_ok
    fresh={'runtime_unit_tests':False,'contracts_tests':False,'corevm_parity_ledger':False}
    if a.with_runtime:
        t=subprocess.run(['cargo','test','--manifest-path',os.path.join(ROOT,'rust','matlabc-runtime','Cargo.toml'),'--quiet'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
        out=t.stdout.decode('utf-8','replace')
        import re
        m=re.search(r'test result: ok\. (\d+) passed; (\d+) failed',out)
        rt_ok=t.returncode==0 and m is not None and m.group(2)=='0'
        rb=subprocess.run(['cargo','build','--manifest-path',os.path.join(ROOT,'rust','matlabc-runtime','Cargo.toml'),'--quiet'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
        rt_ok=rt_ok and rb.returncode==0
        cl=subprocess.run(['cargo','clippy','--manifest-path',os.path.join(ROOT,'rust','matlabc-runtime','Cargo.toml'),'--offline','--quiet','--','-D','warnings'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
        cl_ok=cl.returncode==0
        print('VERIFY-ALL-CLIPPY:',{'clippy_ok':cl_ok,'tail':cl.stdout.decode('utf-8','replace')[-200:] if not cl_ok else ''})
        good=good and cl_ok
        cl_rt=subprocess.run(['cargo','clippy','--manifest-path',os.path.join(ROOT,'rust','matlabc-rt','Cargo.toml'),'--offline','--quiet','--','-D','warnings'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
        cl_cp=subprocess.run(['cargo','clippy','--manifest-path',os.path.join(ROOT,'rust','matlabc-contracts','Cargo.toml'),'--offline','--quiet','--','-D','warnings'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=300)
        cl_extra_ok=(cl_rt.returncode==0 and cl_cp.returncode==0)
        print('VERIFY-ALL-CLIPPY-EXTRA:',{'rt_ok':cl_rt.returncode==0,'contracts_ok':cl_cp.returncode==0,'ok':cl_extra_ok})
        good=good and cl_extra_ok
        pr=subprocess.run([sys.executable,os.path.join(ROOT,'flow','fullscale_r1594','run_corevm_parity.py')],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,stdin=subprocess.DEVNULL,timeout=900)
        pout=pr.stdout.decode('utf-8','replace').strip().splitlines()
        print('VERIFY-ALL-RUNTIME:',{'runtime_tests':m.group(0) if m else 'none','runtime_ok':rt_ok,'parity_ok':pr.returncode==0,'parity':pout[-1] if pout else ''})
        good=good and rt_ok and pr.returncode==0
        r_ok,r_info=rust_contract_checks(); print('VERIFY-ALL-RUST-CONTRACTS:',{'checks':r_info,'ok':r_ok}); good=good and r_ok
        fresh={'runtime_unit_tests':rt_ok,'contracts_tests':r_ok,'corevm_parity_ledger':pr.returncode==0}
    else:
        rmp=os.path.join(ROOT,'rust','matlabc-runtime','Cargo.toml')
        subprocess.run(['cargo','build','--manifest-path',rmp,'--quiet'],stdout=subprocess.DEVNULL,stderr=subprocess.STDOUT)
        rt_t=subprocess.run(['cargo','test','--manifest-path',rmp,'--quiet'],stdout=subprocess.DEVNULL,stderr=subprocess.STDOUT)
        cpath=os.path.join(ROOT,'rust','matlabc-contracts','Cargo.toml')
        ct_t=subprocess.run(['cargo','test','--manifest-path',cpath,'--offline','--quiet'],stdout=subprocess.DEVNULL,stderr=subprocess.STDOUT)
        if ct_t.returncode!=0: ct_t=subprocess.run(['cargo','test','--manifest-path',cpath,'--quiet'],stdout=subprocess.DEVNULL,stderr=subprocess.STDOUT)
        fresh={'runtime_unit_tests':rt_t.returncode==0,'contracts_tests':ct_t.returncode==0,'corevm_parity_ledger':False}
        print('VERIFY-ALL-FRESH-TESTS:',{'runtime_unit_tests':fresh['runtime_unit_tests'],'contracts_tests':fresh['contracts_tests']})
    if a.selftest_red:
        ok,checks=selftest_red(); print('VERIFY-ALL-SELFTEST-RED:',{'checks':checks,'ok':ok}); good=good and ok
    pyok,pyd=python_encoder_parity(); print('VERIFY-ALL-PY-ENCODER-PARITY:',{'checks':pyd,'ok':pyok}); good=good and pyok
    bdok,bdd=value_boundary_check(); print('VERIFY-ALL-VALUE-BOUNDARY:',{'checks':bdd,'ok':bdok}); good=good and bdok
    gaok,gad=generated_artifacts_check(); print('VERIFY-ALL-GENERATED-ARTIFACTS:',{'checks':gad,'ok':gaok}); good=good and gaok
    svok,svd=samples_verifier_check(fresh); print('VERIFY-ALL-SAMPLES-VERIFIERS:',{'checks':svd,'ok':svok}); good=good and svok
    xok,xinfo=cross_check_runtime(); print('VERIFY-ALL-CROSSCHECK:',{'checks':xinfo,'ok':xok}); good=good and xok
    cpath=os.path.join(ROOT,'flow','fullscale_r1594','verify_chain_ledger.json')
    hpath=os.path.join(ROOT,'flow','fullscale_r1594','verify_chain_history.jsonl')
    old_prev=''; prev_ok=True; oldd=None
    if os.path.isfile(cpath):
        try:
            oldd=json.load(io.open(cpath,encoding='utf-8')); old_prev=oldd.get('chain_sha256','')
            prev_ok=bool(old_prev) and verify_chain_ledger(cpath,oldd.get('inputs',{}),oldd.get('prev_chain_sha256',''))
        except Exception:
            prev_ok=False; old_prev=''; oldd=None
    hist_ok,hist_last,hist_gen,hist_count=verify_chain_history(hpath)
    if not os.path.isfile(hpath):
        if oldd is not None and old_prev:
            rec={'generation':1,'schema':'runtime-verify-chain/v1','generated_at':oldd.get('generated_at',''),'prev_chain_sha256':oldd.get('prev_chain_sha256',''),'inputs':oldd.get('inputs',{}),'chain_sha256':old_prev,'all_green':bool(oldd.get('all_green'))}
            io.open(hpath,'a',encoding='utf-8',newline='\n').write(json.dumps(rec,separators=(',',':'),sort_keys=True)+'\n')
            hist_ok,hist_last,hist_gen,hist_count=verify_chain_history(hpath)
        else:
            hist_ok=True; hist_last=''; hist_gen=0; hist_count=0
    elif oldd is not None and hist_last!=old_prev:
        hist_ok=False
    elif oldd is None and hist_count>0:
        hist_ok=False
    print('VERIFY-ALL-CHAIN-PREV:',{'prev_chain_sha256':old_prev[:16],'ok':prev_ok}); good=good and prev_ok
    print('VERIFY-ALL-CHAIN-HISTORY:',{'records':hist_count,'generation':hist_gen,'last_chain_sha256':hist_last[:16],'ok':hist_ok}); good=good and hist_ok
    anch_ok,anch_n=verify_chain_anchors(ROOT,hist_gen,hist_last) if hist_gen>0 else (True,0)
    af_ok,af_present=verify_anchor_file(ROOT,hist_gen,hist_last) if hist_gen>0 else (True,False)
    doc_ok,doc_present=verify_doc_anchor_file(os.path.join(ROOT,'docs','RUNTIME_CONTRACT.md'),hist_gen,hist_last) if hist_gen>0 else (True,False)
    rep_path=os.path.join(ROOT,'flow','fullscale_r1594','verify_acceptance_report.json')
    rep_ok,rep_present=verify_acceptance_path(rep_path,hist_gen,hist_last) if hist_gen>0 else (True,False)
    print('VERIFY-ALL-CHAIN-ANCHOR:',{'anchors':anch_n,'anchor_file':af_present,'doc_anchor':doc_present,'acceptance_report':rep_present,'generation':hist_gen,'ok':anch_ok and af_ok and doc_ok and rep_ok}); good=good and anch_ok and af_ok and doc_ok and rep_ok
    cin=chain_inputs(); cd=chain_digest(cin,old_prev); gen_at=__import__('time').strftime('%Y-%m-%d %H:%M:%S')
    io.open(cpath,'w',encoding='utf-8',newline='\n').write(json.dumps({'schema':'runtime-verify-chain/v1','generated_at':gen_at,'prev_chain_sha256':old_prev,'inputs':cin,'chain_sha256':cd,'all_green':good},ensure_ascii=False,indent=2)+'\n')
    rec={'generation':hist_gen+1,'schema':'runtime-verify-chain/v1','generated_at':gen_at,'prev_chain_sha256':old_prev,'inputs':cin,'chain_sha256':cd,'all_green':good}
    io.open(hpath,'a',encoding='utf-8',newline='\n').write(json.dumps(rec,separators=(',',':'),sort_keys=True)+'\n')
    cok=verify_chain_ledger(cpath,cin,old_prev); hok2,hlast2,hgen2,hn2=verify_chain_history(hpath)
    update_chain_anchors(hgen2,cd,old_prev); write_anchor_file(hgen2,cd,old_prev); update_doc_anchor(hgen2,cd)
    anch2_ok,anch2_n=verify_chain_anchors(ROOT,hgen2,cd); af2_ok,_=verify_anchor_file(ROOT,hgen2,cd); doc2_ok,_=verify_doc_anchor_file(os.path.join(ROOT,'docs','RUNTIME_CONTRACT.md'),hgen2,cd)
    print('VERIFY-ALL-CHAIN:',{'schema':'runtime-verify-chain/v1','prev_chain_sha256':old_prev[:16],'inputs':len(cin),'generation':hgen2,'chain_sha256':cd[:16],'anchors':anch2_n,'anchor_file':af2_ok,'doc_anchor':doc2_ok,'ok':cok and hok2 and hlast2==cd and anch2_ok and af2_ok and doc2_ok}); good=good and cok and hok2 and hlast2==cd and anch2_ok and af2_ok and doc2_ok
    if acceptance_key_entries():
        write_acceptance_path(rep_path,hgen2,cd,old_prev,good); rep2_ok,_=verify_acceptance_path(rep_path,hgen2,cd); rsha,rsig,rkid=accept_vals(hgen2,cd,old_prev,good)
        print('VERIFY-ALL-ACCEPTANCE-REPORT:',{'schema':'runtime-verify-acceptance/v1','generation':hgen2,'report_sha256':rsha[:16],'key_id':rkid,'signature':rsig[:16],'ok':rep2_ok})
    else:
        rep2_ok=False; print('VERIFY-ALL-ACCEPTANCE-REPORT:',{'ok':False,'error':'external mode requires acceptance key'})
    good=good and rep2_ok
    print('VERIFY-ALL-RESULT:',{'all_green':good})
    return 0 if good else 1
if __name__=='__main__': raise SystemExit(main())
