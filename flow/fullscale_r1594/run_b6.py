# -*- coding: utf-8 -*-
"""B6 / L6：缓存冷/热逐字段、3180 全量重跑对照、规模/确定性/性能基线。

- 缓存：备份 releases/.gate-cache.json，删缓存跑 check_adversarial（冷）→ 再跑（热），
  记录缓存项字段相等/命中标记/耗时差/冷跑写缓存；临时目录验证 gate_cache 指纹对
  代码/规则/corpus_fp 内容逐项敏感；最后恢复原缓存字节。
- 全量：读 flow/fullflow-classify.json 与新备份 before_b6 对比（字段）并核对 corpus_fp。
- 规模：64x64 矩阵 add/transpose/sum(:,2)、32x32 diff、64x64 转置后取末列、500 项下标列表；
  重复编译运行比对 stdout sha；VM↔C 对拍。
- 性能：记录 classify 秒数对比 + check-all-history 最近同 scope 耗时。
"""
import argparse, hashlib, io, json, math, os, re, shutil, subprocess, sys, tempfile, time

def sha_file(p):
    h=hashlib.sha256()
    with io.open(p,"rb") as f:
        for b in iter(lambda: f.read(1<<20), b""): h.update(b)
    return h.hexdigest()

def run_cmd(cmd, cwd=None, timeout=180):
    t0=time.time()
    r=subprocess.run(cmd, cwd=cwd, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                     stderr=subprocess.STDOUT, timeout=timeout)
    return r.returncode, r.stdout.decode("utf-8","replace"), round(time.time()-t0,2)

def cache_test(root, work):
    import importlib.util
    spec=importlib.util.spec_from_file_location("gate_cache", os.path.join(root,"tools","gate_cache.py"))
    gc=importlib.util.module_from_spec(spec); spec.loader.exec_module(gc)
    cp=os.path.join(root,"releases",".gate-cache.json")
    bak=os.path.join(work,"gate-cache.bak.json")
    had=os.path.isfile(cp)
    if had:
        shutil.copyfile(cp,bak)
        bak_sha=sha_file(cp)
        os.remove(cp)
    else:
        bak_sha=None
    def read_items():
        try: return json.loads(io.open(cp,encoding="utf-8").read()).get("items",{})
        except Exception: return {}
    rc_c,out_c,sec_c=run_cmd([sys.executable,os.path.join(root,"tools","check_adversarial.py")], cwd=root, timeout=180)
    item_c=read_items().get("adversarial",{})
    exists_c=os.path.isfile(cp)
    rc_w,out_w,sec_w=run_cmd([sys.executable,os.path.join(root,"tools","check_adversarial.py")], cwd=root, timeout=180)
    item_w=read_items().get("adversarial",{})
    hit_mark=(getattr(gc,"HIT_MARK","增量") in out_w) or ("复用" in out_w) or ("增量" in out_w)
    def line_of(txt):
        ls=[ln.strip() for ln in txt.splitlines() if "check_adversarial" in ln]
        return ls[-1] if ls else ""
    lc, lw = line_of(out_c), line_of(out_w)
    # canonical result fields compare (excluding wall time/timestamps)
    def core(it): return {"fp":it.get("fp"),"rc":it.get("rc"),"info":it.get("info")}
    fields_equal=(core(item_c)==core(item_w) and bool(item_c) and lc==lw)
    # temp binding sensitivity: code/rules/corpus each hash-bound; unrelated free
    tmp=tempfile.mkdtemp(prefix="b6bind_")
    os.makedirs(os.path.join(tmp,"translate")); os.makedirs(os.path.join(tmp,"flow"))
    for rel,txt in (("translate/x.py","x=1\n"),("flow/failures.json",'{"rules":1}\n'),
                    ("flow/fullflow-classify.json",'{"corpus_fp":"760dc70c6ed89edd"}\n'),
                    ("flow/unrelated.txt","u\n")):
        io.open(os.path.join(tmp,rel),"w",encoding="utf-8",newline="\n").write(txt)
    pats=["translate/**/*.py","flow/failures.json","flow/fullflow-classify.json"]
    fp0,n0=gc.fingerprint(tmp,pats,None)
    sens={}
    for rel in ("translate/x.py","flow/failures.json","flow/fullflow-classify.json","flow/unrelated.txt"):
        p=os.path.join(tmp,rel)
        # 每项前重取基线：恢复内容会改 mtime，而 gate_cache 指纹同时含 mtime+内容哈希
        fpb,_=gc.fingerprint(tmp,pats,None)
        old=io.open(p,"rb").read()
        io.open(p,"wb").write(old+b"\n# changed\n")
        fp1,_=gc.fingerprint(tmp,pats,None)
        sens[rel]={"changed_fp":fp1!=fpb}
        io.open(p,"wb").write(old)
    fp_restore,_=gc.fingerprint(tmp,pats,None)
    if had:
        shutil.copyfile(bak,cp)
    cache_restored = (not had) or (sha_file(cp)==bak_sha)
    return {"gate":"check_adversarial","cold_rc":rc_c,"warm_rc":rc_w,
            "cold_secs":sec_c,"warm_secs":sec_w,"warm_faster":sec_w<sec_c,
            "cache_absent_before_cold":True,"cache_written_by_cold":exists_c,
            "warm_hit_marker":bool(hit_mark),
            "fields_equal":bool(fields_equal),"canonical_line_cold":lc[:200],
            "canonical_line_warm":lw[:200],
            "item_core_cold":core(item_c),"item_core_warm":core(item_w),
            "cache_version":getattr(gc,"CACHE_VERSION",None),
            "backup_sha256":bak_sha,"cache_restored":bool(cache_restored),
            "binding_sensitivity":sens,"binding_restored_equal":fp_restore==fp0,
            "real_gate_reads_note":"check_adversarial.READS 绑定 translate/**/*.py + 自身工具；规则/语料绑定由临时目录敏感性试验证明 gate_cache 内容哈希机制（实际门若依赖规则/语料需把它们列入 READS）"}

def classify_compare(root):
    new=json.load(io.open(os.path.join(root,"flow/fullflow-classify.json"),encoding="utf-8"))
    oldp=os.path.join(root,"flow/fullscale_r1594","backup","fullflow-classify.before_b6.json")
    old=json.load(io.open(oldp,encoding="utf-8")) if os.path.isfile(oldp) else {}
    keys=["total","pass","fail","rate","corpus_files","corpus_fp","vm","cats"]
    diffs={k:[old.get(k),new.get(k)] for k in keys if old.get(k)!=new.get(k)}
    c2p=os.path.join(root,"flow","fullscale_r1594","C2_ledger.json")
    exp_fp=json.load(io.open(c2p,encoding="utf-8")).get("corpus_fp") if os.path.isfile(c2p) else "760dc70c6ed89edd"
    return {"old_ts":old.get("ts"),"new_ts":new.get("ts"),"new_secs":new.get("secs"),
            "old_secs":old.get("secs"),"corpus_fp_new":new.get("corpus_fp"),
            "expected_corpus_fp":exp_fp,
            "corpus_fp_ok":new.get("corpus_fp")==exp_fp,
            "total":new.get("total"),"pass":new.get("pass"),"fail":new.get("fail"),
            "vm":new.get("vm"),"field_diffs":diffs,
            "result_fields_equal_except_ts_secs": (all(k in ("total","pass","fail","rate","corpus_files","corpus_fp","vm","cats") for k in keys) and not any(k in diffs for k in ("total","pass","fail","rate","corpus_files","corpus_fp","vm","cats"))),
            "secs_delta_pct": (round((new.get("secs",0)-old.get("secs",0))/old.get("secs",0)*100,1) if old.get("secs") else None),
            "backup_file":"flow/fullscale_r1594/backup/fullflow-classify.before_b6.json"}

def parse_f(run):
    line=None
    for ln in (run or "").replace("\r\n","\n").splitlines():
        if ln.startswith("f: "): line=ln[3:].strip()
        elif ln=="f:": line=""
    if line is None: return None
    vals=[]
    for t in line.split():
        if re.match(r"^[-+]?nan(\(.*\))?$",t,re.I): vals.append(float("nan")); continue
        try: vals.append(float(t))
        except ValueError: return None
    return vals

def scale_test(root, work):
    import sys as _s
    for p in (os.path.join(root,"tools"), root, os.path.join(root,"translate")):
        if p not in _s.path: _s.path.insert(0,p)
    import three_links_report as tlr, fullflow_classify as FC
    cases=[
      ("S1_64x64_add","balance/64x64","x64.add(64,64)",4096,2.0,8192.0,
       "function y = f(A,B)\n% @m2c shape A 64,64\n% @m2c shape B 64,64\n% @m2c shape y 64,64\ny = A + B;\nend\n",2),
      ("S2_64x64_transpose","balance/64x64","T=64x64 transpose",4096,None,None,
       "function y = f(A)\n% @m2c shape A 64,64\n% @m2c shape y 64,64\ny = A.';\nend\n",2),
      ("S3_64x64_sum2","balance/64x64","sum(A,2) 64x64 -> 64x1",64,None,None,
       "function y = f(A)\n% @m2c shape A 64,64\n% @m2c shape y 64,1\ny = sum(A, 2);\nend\n",1),
      ("S4_32x32_diff","balance/32x32","diff(32x32)->31x32",992,None,None,
       "function y = f(A)\n% @m2c shape A 32,32\n% @m2c shape y 31,32\ny = diff(A);\nend\n",1),
      ("S5_stride_col","stride/noncontig","(A.')(:,end) 64x64",64,None,None,
       "function y = f(A)\n% @m2c shape A 64,64\n% @m2c shape y 64,1\nB = A.';\ny = B(:, end);\nend\n",1),
      ("S6_long_idx_list_500","index/long-list","x([1..500]) on shape 500",500,1.0,500.0,
       "function y = f(x)\n% @m2c shape x 500\n% @m2c shape y 500\ny = x(["+" ".join(str(i) for i in range(1,501))+"]);\nend\n",1),
      ("S7_256x256_add","scale/256","256x256 + 256x256 -> 256x256",65536,2.0,131072.0,
       "function y = f(A,B)\n% @m2c shape A 256,256\n% @m2c shape B 256,256\n% @m2c shape y 256,256\ny = A + B;\nend\n",1),
      ("S8_literal24","scale/long-literal","x=[1..24] shape y 24（平衡 HCAT 后 >16 深可推）",24,1.0,24.0,
       "function y = f()\n% @m2c shape y 24\nx = ["+" ".join(str(i) for i in range(1,25))+"];\ny = x;\nend\n",2),
      ("S9_literal_mat17x2","scale/long-literal","a=[17 行×2 列]（平衡 VCAT/HCAT）",34,1.0,34.0,
       "function y = f()\n% @m2c shape y 17,2\na = ["+"; ".join("%d %d"%(2*i+1,2*i+2) for i in range(17))+"];\ny = a;\nend\n",1),
    ]
    out=[]; wd=tempfile.mkdtemp(prefix="b6scale_")
    for cid,cat,desc,explen,expfirst,explast,src,repeats in cases:
        p=os.path.join(wd,cid+".m"); io.open(p,"w",encoding="utf-8",newline="\n").write(src)
        runs=[]; recs=[]; t0=time.time()
        for k in range(repeats):
            wk=tempfile.mkdtemp(prefix="b6w_", dir=work)
            r=tlr.analyze_one(p, wk); recs.append(r)
            runs.append((r.get("run_full") or r.get("run") or ""))
        elapsed=round(time.time()-t0,2)
        vals=parse_f(runs[0])
        vm=FC._vm_compare(recs[0])
        sha=[hashlib.sha256(x.encode("utf-8")).hexdigest()[:16] for x in runs]
        ok=(vals is not None and len(vals)==explen and (expfirst is None or abs(vals[0]-expfirst)<1e-9)
            and (explast is None or abs(vals[-1]-explast)<1e-9)
            and all(s==sha[0] for s in sha) and recs[0].get("link1")=="ok"
            and recs[0].get("link2")=="ok" and recs[0].get("link3")=="ok" and vm=="ok")
        out.append({"id":cid,"category":cat,"desc":desc,"repeats":repeats,"secs":elapsed,
                    "expected_len":explen,"observed_len":(len(vals) if vals is not None else None),
                    "first":(vals[0] if vals else None),"last":(vals[-1] if vals else None),
                    "vm":vm,"deterministic":all(s==sha[0] for s in sha),"output_sha1":sha,
                    "link1":recs[0].get("link1"),"link2":recs[0].get("link2"),
                    "link3":recs[0].get("link3"),"status":"passed" if ok else "failed",
                    "note":(recs[0].get("note") or "")[:120]})
    return out

def perf_test(root):
    hist=os.path.join(root,"flow","check-all-history.jsonl")
    rows=[]
    for ln in io.open(hist,encoding="utf-8"):
        ln=ln.strip()
        if not ln: continue
        try:
            row = json.loads(ln)
        except ValueError:
            continue
        rows.append(row)
    fast=[r for r in rows if r.get("scope")=="fast"]
    last=fast[-1] if fast else {}
    prev=[r.get("total_s") for r in fast[-6:-1] if r.get("total_s")]
    med=sorted(prev)[len(prev)//2] if prev else None
    delta=(round((last.get("total_s",0)-med)/med*100,1) if med else None)
    return {"check_all_fast_last":last,"recent_fast_median_s":med,"delta_pct_vs_median":delta,
            "regression_gt_20pct": bool(delta is not None and delta>20.0),
            "note":"check_all 最近一次 fast 记录与近 5 次同 scope 中位数比较"}

def main(argv=None):
    ap=argparse.ArgumentParser()
    ap.add_argument("--root",required=True); ap.add_argument("--out",required=True)
    ap.add_argument("--git-commit",required=True)
    ap.add_argument("--run-id",default="FS-R1594-20261218-b5fd16b2")
    ap.add_argument("--corpus-fp",default="760dc70c6ed89edd")
    ap.add_argument("--rules-version",default="failures.sha1=e2bc2b873d253015")
    ap.add_argument("--cache-version",default="flowcache.sha1=f0edfb5a131a9b95+97c86d55a8f344f5+dc65d9d9ef80c8ac")
    a=ap.parse_args(argv)
    root=os.path.abspath(a.root); work=tempfile.mkdtemp(prefix="b6_")
    print("B6 cache test...",flush=True); c=cache_test(root,work)
    print("B6 scale test...",flush=True); s=scale_test(root,work)
    cl=classify_compare(root); pf=perf_test(root)
    failed=[x for x in s if x["status"]!="ok" and x["status"]!="passed"]
    led={"schema":"fullscale-ledger/v1","run_id":a.run_id,"git_commit":a.git_commit,
         "corpus_fp":a.corpus_fp,"rules_version":a.rules_version,"cache_version":a.cache_version,
         "batch_id":"B6","layer":"L6","seed":1594,
         "started_at":time.strftime("%Y-%m-%d %H:%M:%S"),
         "cache":c,"classify_3180":cl,"scale":s,"performance":pf,
         "summary":{"cache_fields_equal":c["fields_equal"],"cache_recomputed_proof":c["cache_written_by_cold"] and c["warm_hit_marker"],
                    "classify_total":cl.get("total"),"classify_pass":cl.get("pass"),"classify_fail":cl.get("fail"),
                    "classify_fp_ok":cl.get("corpus_fp_ok"),
                    "scale_cases":len(s),"scale_passed":len(s)-len(failed),"scale_failed":len(failed),
                    "scale_cases_detail":{x["id"]:x["status"] for x in s},
                    "performance_regression_gt_20pct":pf["regression_gt_20pct"],
                    "buckets":({"F-IDX":len(failed)} if failed else {})},
         "finished_at":time.strftime("%Y-%m-%d %H:%M:%S")}
    io.open(a.out,"w",encoding="utf-8",newline="\n").write(json.dumps(led,ensure_ascii=False,indent=2)+"\n")
    print("B6: cache_fields_equal=%s recompute=%s classify=%s/%s fp_ok=%s scale=%d/%d perf_delta=%s%%" % (
        c["fields_equal"], led["summary"]["cache_recomputed_proof"], cl.get("pass"),cl.get("total"),
        cl.get("corpus_fp_ok"), len(s)-len(failed), len(s), pf.get("delta_pct_vs_median")))
    for x in s:
        if x["status"]!="passed": print("  FAIL",x["id"],x["note"])
    return 0 if (c["fields_equal"] and c["cache_restored"] and cl.get("corpus_fp_ok") and not failed and not pf["regression_gt_20pct"]) else 1
if __name__=="__main__":
    sys.exit(main())
