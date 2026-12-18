# -*- coding: utf-8 -*-
"""B5-extra：扩变异覆盖（缓存绑定 corpus/rules/ts、前端 reject 原因、不可广播形状、拒绝分类），
在 tree 外 detached 临时副本注入→跑 CACHE/P1 门禁→回滚 sha/diff 校验；与历史 B5 6/6 合并为 12/12。"""
import argparse, difflib, hashlib, io, json, os, subprocess, sys, tempfile, time
RUNNERS={"CACHE":"run_cache_gate.py","P1":"run_p1_audit.py"}
MUT=[
 {"id":"M7","seed":15947,"suite":"CACHE","target":"CACHE_BIND_CORPUS","file":"tools/gate_cache.py",
  "desc":"缓存指纹 corpus_fp 绑定置 missing（语料变化不失效）",
  "old":'b.append("corpus=" + str(obj.get("corpus_fp") or "missing"))',"new":'b.append("corpus=missing")'},
 {"id":"M8","seed":15948,"suite":"CACHE","target":"CACHE_BIND_RULES","file":"tools/gate_cache.py",
  "desc":"缓存指纹 rules 绑定置 missing（规则变化不失效）",
  "old":'b.append("rules=" + hashlib.sha256(blob).hexdigest()[:16])',"new":'b.append("rules=missing")'},
 {"id":"M9","seed":15949,"suite":"P1","target":"old_sample_frontend_reject","file":"translate/mir.py",
  "desc":"matmul 非法形状 reject 原因被改写（诊断前缀丢失）",
  "old":"reject:matmul-shape-mismatch(","new":"reject:bad-matmul(","all":True},
 {"id":"M10","seed":15950,"suite":"P1","target":"nonbroadcast_frontend_reject","file":"translate/mir.py",
  "desc":"关闭不可广播前端 reject（退回运行时错误）",
  "old":"        if da != db and da != 1 and db != 1:\n            return False",
  "new":"        if False://n            return False"},
 {"id":"M11","seed":15951,"suite":"P1","target":"invalid_matmul_frontend_reject","file":"tools/fullflow_classify.py",
  "desc":"策略拒收被误归为通过（口径污染）",
  "old":'        return "④ 策略拒收（前端拒绝/不支持特性）"',"new":'        return "通过"'},
 {"id":"M12","seed":15952,"suite":"CACHE","target":"CACHE_TS_STABLE","file":"tools/gate_cache.py",
  "desc":"缓存指纹错误改用 ts 而非 corpus_fp（时间戳抖动失效 / 语料不绑定）",
  "old":'b.append("corpus=" + str(obj.get("corpus_fp") or "missing"))',
  "new":'b.append("corpus=" + str(obj.get("ts") or "missing"))'},
]
def run_suite(main_root,copy_root,suite,out_json,label):
    cmd=[sys.executable,os.path.join(main_root,"flow","fullscale_r1594",RUNNERS[suite]),"--root",copy_root,"--out",out_json,"--label",label]
    t=time.time(); r=subprocess.run(cmd,stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=180)
    led=None
    if os.path.isfile(out_json):
        try: led=json.load(io.open(out_json,encoding="utf-8"))
        except Exception: led=None
    failed=[]
    if led:
        if "cases" in led:
            failed=[c["id"] for c in led["cases"] if c.get("status")!="passed"]
        elif "checks" in led:
            failed=[k for k,v in led["checks"].items() if not v]
    return {"rc":r.returncode,"secs":round(time.time()-t,2),"failed":failed,"checks":(led or {}).get("checks"),"tail":r.stdout.decode("utf-8","replace")[-300:]}
def sha(b): return hashlib.sha256(b).hexdigest()
def main(argv=None):
    ap=argparse.ArgumentParser(); ap.add_argument("--main-root",required=True); ap.add_argument("--copy-root",required=True); ap.add_argument("--out",required=True); ap.add_argument("--git-commit",required=True)
    a=ap.parse_args(argv); main_root=os.path.abspath(a.main_root); copy_root=os.path.abspath(a.copy_root)
    work=tempfile.mkdtemp(prefix="b5x_"); base={}
    for su in ("CACHE","P1"):
        base[su]=run_suite(main_root,copy_root,su,os.path.join(work,"base_%s.json"%su),"base-"+su)
    muts=[]; buckets={}
    for m in MUT:
        fp=os.path.join(copy_root,m["file"]); raw0=io.open(fp,"rb").read(); h0=sha(raw0)
        txt=raw0.decode("utf-8").replace("\r\n","\n")
        if m["old"] not in txt:
            muts.append({"id":m["id"],"seed":m["seed"],"suite":m["suite"],"target":m["target"],"file":m["file"],"status":"anchor_missing"}); continue
        txt1=txt.replace(m["old"],m["new"]) if m.get("all") else txt.replace(m["old"],m["new"],1)
        diff="".join(difflib.unified_diff(txt.splitlines(True),txt1.splitlines(True),fromfile="a/"+m["file"],tofile="b/"+m["file"],n=2))
        # 保留原文件行尾
        raw_b=raw0
        crlf=b"\r\n" in raw_b
        outb=txt1.encode("utf-8")
        if crlf: outb=outb.replace(b"\n",b"\r\n")
        io.open(fp,"wb").write(outb)
        res=run_suite(main_root,copy_root,m["suite"],os.path.join(work,"mut_%s.json"%m["id"]),"mut-"+m["id"])
        killed=bool(res["rc"]!=0 and m["target"] in res["failed"])
        io.open(fp,"wb").write(raw0); h1=sha(io.open(fp,"rb").read())
        g=subprocess.run(["git","-C",copy_root,"diff","--quiet","--",m["file"]],stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=30)
        gs=subprocess.run(["git","-C",copy_root,"status","--porcelain"],stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=30)
        clean=(h1==h0 and g.returncode==0 and gs.stdout.decode("utf-8","replace").strip()=="" and not os.path.exists(os.path.join(work,"x")))
        if not killed: buckets["F-REJECT"]=buckets.get("F-REJECT",0)+1
        muts.append({"id":m["id"],"seed":m["seed"],"suite":m["suite"],"target":m["target"],"file":m["file"],"desc":m["desc"],
                     "diff":diff,"diff_sha1":hashlib.sha1(diff.encode()).hexdigest()[:16],"file_sha256_before":h0,"file_sha256_after":h1,
                     "suite_rc":res["rc"],"failed":res["failed"],"killed":killed,"first_failure":res["failed"][0] if res["failed"] else None,
                     "rollback_clean":bool(clean)})
    base_after={su:run_suite(main_root,copy_root,su,os.path.join(work,"after_%s.json"%su),"after-"+su) for su in ("CACHE","P1")}
    killed_n=sum(1 for x in muts if x.get("killed"))
    extra={"injections":len(muts),"killed":killed_n,"survived":len(muts)-killed_n,"kill_rate":round(killed_n/len(muts),4) if muts else 0.0,
           "baseline_green":all(v["rc"]==0 and not v["failed"] for v in base.values()),
           "rollback_clean_all":all(x.get("rollback_clean") for x in muts),
           "post_rollback_green":all(v["rc"]==0 and not v["failed"] for v in base_after.values())}
    led={"schema":"fullscale-b5-extra/v1","git_commit":a.git_commit,"seed":1594,"generated_at":time.strftime("%Y-%m-%d %H:%M:%S"),
         "model":"detached temp worktree copy outside main tree; CACHE/P1 suites; mutations restored by bytes+sha+git clean",
         "baseline":base,"mutations":muts,"baseline_after_rollback":base_after,"summary":extra}
    io.open(a.out,"w",encoding="utf-8",newline="\n").write(json.dumps(led,ensure_ascii=False,indent=2)+"\n")
    print("B5-extra:",extra,[(x["id"],x.get("killed"),x.get("rollback_clean")) for x in muts])
    return 0 if (extra["baseline_green"] and extra["rollback_clean_all"] and extra["post_rollback_green"] and killed_n==len(muts)) else 1
if __name__=="__main__": raise SystemExit(main())
