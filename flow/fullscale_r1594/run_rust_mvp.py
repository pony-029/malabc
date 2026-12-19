# -*- coding: utf-8 -*-
"""S1/S2 Rust MVP runner: MIR -> Cargo project (tools/m2c_rust.py) -> cargo test; VM truth assertions; runtime red-team."""
import argparse, hashlib, io, json, os, re, shutil, subprocess, sys, tempfile, time
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools")); import m2c_rust as RG
SAMPLES = ["plus1", "sumcols", "transit", "sum_by_row", "emptychk", "copyarr", "hcat2", "flit_scale", "diff_basic", "rootabs", "anyv", "for_acc", "while_acc", "pred_vector", "flatit"]
def run(cmd, cwd=None, timeout=300):
    t=time.time(); r=subprocess.run(cmd,cwd=cwd,stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=timeout)
    return r.returncode,r.stdout.decode("utf-8","replace"),round(time.time()-t,2)
def main():
    ap=argparse.ArgumentParser(); ap.add_argument("--root",default=ROOT); ap.add_argument("--out-ledger",required=True); ap.add_argument("--keep-project",default=""); a=ap.parse_args(); root=os.path.abspath(a.root)
    base=os.path.join(root,"translate","examples","numeric"); tmp=tempfile.mkdtemp(prefix="rustmvp_"); mir_parts=[]; per={}
    for nm in SAMPLES:
        src=os.path.join(base,nm+".m"); mf=os.path.join(tmp,nm+".mir")
        rc,out,secs=run([sys.executable,os.path.join(root,"translate","mir.py"),src,"-o",mf],cwd=root,timeout=60)
        if rc==0 and os.path.isfile(mf): mir_parts.append(io.open(mf,encoding="utf-8").read())
        else: per[nm]={"mir_rc":rc,"error":out[-160:]}
    mir="\n".join(mir_parts); mirf=os.path.join(tmp,"combined.mir"); io.open(mirf,"w",encoding="utf-8",newline="\n").write(mir)
    runtime=os.path.join(root,"rust","matlabc-rt"); proj=os.path.join(tmp,"generated")
    fp="8a1289387318441d"
    man=RG.generate(mir,proj,runtime,fp,"numeric-mvp",hashlib.sha256(mir.encode()).hexdigest())
    crc,cout,csecs=run(["cargo","test","--quiet"],cwd=proj,timeout=300)
    rrc,rout,rsecs=run(["cargo","test","--quiet"],cwd=runtime,timeout=300)
    # S3 partial: generated Rust binary outputs vs C legacy analyze_one (same default inputs)
    xrc,xout,xsecs=run(["cargo","run","--quiet"],cwd=proj,timeout=180)
    rust_vals={}
    for ln in xout.splitlines():
        m=re.match(r"^([A-Za-z_]\w*):\s*(.*)$",ln.strip())
        if m:
            toks=m.group(2).split()
            try: rust_vals[m.group(1)]=[float(t) for t in toks]
            except ValueError: pass
    sys.path.insert(0,os.path.join(root,"tools")); sys.path.insert(0,os.path.join(root,"translate"))
    import three_links_report as TLR
    cwork=tempfile.mkdtemp(prefix="rust_clegacy_"); c_cases=[]; c_mismatch=0
    meta_by={f["name"]:f for f in man.get("function_meta",[])}
    for nm in SAMPLES:
        src=os.path.join(base,nm+".m")
        try:
            rec=TLR.analyze_one(src,cwork)
            rtxt=rec.get("run_full") or rec.get("run") or ""
            cvals=None
            for ln in rtxt.replace("\r\n","\n").splitlines():
                m=re.match(r"^([A-Za-z_]\w*):\s*(.*)$",ln.strip())
                if m and m.group(1)!="f":
                    try: cvals=[float(t) for t in m.group(2).split()]
                    except ValueError: cvals=None
                    if cvals is not None: break
            rv=rust_vals.get(nm)
            if cvals is None or rv is None:
                c_cases.append({"sample":nm,"status":"skip_or_missing","note":(rtxt or str(rec.get("note") or ""))[-100:]}); c_mismatch+=1; continue
            rsh=(meta_by.get(nm,{}).get("rets") or [{}])[0].get("shape") or [len(cvals)]
            exp=RG.col_major(cvals,rsh)
            ok=len(exp)==len(rv) and all(abs(a-b)<=1e-7*(1+abs(b)) for a,b in zip(rv,exp))
            if not ok: c_mismatch+=1
            c_cases.append({"sample":nm,"status":"match" if ok else "mismatch","c_len":len(cvals),"rust_len":len(rv)})
        except Exception as e:
            c_cases.append({"sample":nm,"status":"error","note":("%s: %s"%(type(e).__name__,e))[:120]}); c_mismatch+=1
    shutil.rmtree(cwork,ignore_errors=True)
    def passed(out):
        ps=sum(int(x) for x in re.findall(r"test result: ok\. (\d+) passed",out)); fs=sum(int(x) for x in re.findall(r"(\d+) failed",out))
        return ps,fs
    gp,gf=passed(cout); rp,rf=passed(rout); mism=1 if (crc!=0 or gf!=0) else 0
    if a.keep_project and os.path.isdir(proj):
        dst=os.path.abspath(a.keep_project)
        if os.path.isdir(dst): shutil.rmtree(dst)
        shutil.copytree(proj,dst,ignore=shutil.ignore_patterns("target","Cargo.lock"))
        # rewrite dependency path for repo snapshot
        rel=os.path.relpath(runtime,dst).replace("\\","/")
        cp=os.path.join(dst,"Cargo.toml"); s=io.open(cp,encoding="utf-8").read(); s=re.sub(r'path = "[^"]+"','path = "%s"'%rel,s); io.open(cp,"w",encoding="utf-8",newline="\n").write(s)
    try: commit=subprocess.check_output(["git","rev-parse","--short=8","HEAD"],cwd=root).decode().strip()
    except Exception: commit="unknown"
    led={"schema":"rust-mvp-ledger/v1","run_id":"FS-R1594-RUST-MVP-20261219","stage":"S1+S2 MVP","git_commit":commit,"ts":time.strftime("%Y-%m-%d %H:%M:%S"),
         "corpus_fp":fp,"runtime":"matlabc-rt 0.1.0","generator":RG.GEN_VERSION,"samples":SAMPLES,
         "mir_functions":len(mir_parts),"supported":man["supported"],"skipped":man["skipped"],
         "generated_project_test":{"rc":crc,"passed":gp,"failed":gf,"secs":csecs,"tail":cout[-600:]},
         "runtime_cargo_test":{"rc":rrc,"passed":rp,"failed":rf,"secs":rsecs,"redteam_tests":rp,"tail":rout[-400:]},
         "s3_c_legacy": {"rc":xrc,"secs":xsecs,"cases":c_cases,"c_rust_mismatch":c_mismatch,"compared":len(c_cases)},
         "vm_truth_mismatch":mism,"summary":{"run_id":"FS-R1594-RUST-MVP-20261219","stage":"S1+S2 MVP","git_commit":commit,
            "corpus_fp":fp,"runtime":"matlabc-rt 0.1.0","generator":RG.GEN_VERSION,
            "passed":gp+rp,"failed":gf+rf,"skipped":man["skipped_count"],"known":len(man["skipped"]),
            "supported":man["supported_count"],"generator_skipped":man["skipped_count"],
            "truth_tests_passed":gp,"truth_tests_failed":gf,"runtime_tests_passed":rp,"runtime_tests_failed":rf,
            "mismatch":mism,"c_rust_compared":len(c_cases),"c_rust_mismatch":c_mismatch,
            "three_end_subset_mismatch":mism+c_mismatch,
            "all_green":bool(crc==0 and rrc==0 and xrc==0 and gf==0 and rf==0 and gp>0 and rp>0 and c_mismatch==0 and len(c_cases)==len(SAMPLES))},
         "manifest":man}
    io.open(a.out_ledger,"w",encoding="utf-8",newline="\n").write(json.dumps(led,ensure_ascii=False,indent=2)+"\n")
    print("RUST-MVP:",led["summary"],"skipped",[(s["function"],s["reason"][:50]) for s in man["skipped"]])
    shutil.rmtree(tmp,ignore_errors=True)
    return 0 if led["summary"]["all_green"] else 1
if __name__=="__main__": raise SystemExit(main())
