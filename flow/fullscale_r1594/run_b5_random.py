# -*- coding: utf-8 -*-
"""B5-random：固定种子 1594 从 10 个功能守卫变异池随机抽 8 个，临时副本注入→feature-gate→回滚校验。
不计假活；若变异未被 feature-gate 杀死则存活并记入 P1/账本。"""
import argparse, difflib, hashlib, io, json, os, random, subprocess, sys, tempfile, time
POOL = [
 {"file":"translate/mir.py","desc":"多输出 size 两维取反（:1→:2）",
  "old":'out.append("op:OP-SIZE:%s:%s:1" % (_msz.group(1), _msz.group(3)))',
  "new":'out.append("op:OP-SIZE:%s:%s:2" % (_msz.group(1), _msz.group(3)))'},
 {"file":"translate/mir.py","desc":"method 拒收标签被改名","old":'why.append("method")',"new":'why.append("other")',"all":True},
 {"file":"translate/mir.py","desc":"不可广播 reject 原因前缀破坏","old":'out.append("reject:shape-mismatch(%s*%s)"',"new":'out.append("reject:shape-bad(%s*%s)"'},
 {"file":"translate/mir.py","desc":"递归调用实参算术回退被关","old":'if _mc and "," not in _mc.group(2) and _mc.group(2).strip():',"new":'if False and _mc and "," not in _mc.group(2) and _mc.group(2).strip():'},
 {"file":"translate/mir.py","desc":"continue 前端语句关闭","old":'if _kwstmt == "continue":',"new":'if False and _kwstmt == "continue":'},
 {"file":"translate/mir.py","desc":"浮点/科学字面量二元侧失效","old":'r"|(-?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)|([A-Za-z_]\w*))$")',"new":'r"|(-?\d+)|([A-Za-z_]\w*))$")'},
 {"file":"translate/mir_eval.py","desc":"VM call/call2 字面量实参变 None","old":'                    v = Arr([float(n)], [1])',"new":'                    v = None',"all":True},
 {"file":"translate/mir_eval.py","desc":"VM continue 标志关闭","old":'        elif kind == "continue":\n            env["__continue__"] = True',"new":'        elif kind == "continue":\n            pass'},
 {"file":"translate/mir.py","desc":"matmul 非法形状 reject 原因破坏","old":'out.append("reject:matmul-shape-mismatch(%s*%s)"',"new":'out.append("reject:matmul-shape-bad(%s*%s)"',"all":True},
 {"file":"translate/mir.py","desc":"条件/表达式算术下标降级关闭","old":'if not re.match(r"^(?:[A-Za-z_]\w*|-?\d+|end(?:\s*[+-]\s*\d+)?)$", _a0):',"new":'if False:'},
]
def sha(b): return hashlib.sha256(b).hexdigest()
def run_gate(main_root,copy_root,out,label):
    cmd=[sys.executable,os.path.join(main_root,"flow","fullscale_r1594","run_feature_gate.py"),"--root",copy_root,"--out",out,"--label",label]
    t=time.time(); r=subprocess.run(cmd,stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=180)
    led=None
    if os.path.isfile(out):
        try: led=json.load(io.open(out,encoding="utf-8"))
        except Exception: led=None
    failed=[c["id"] for c in (led or {}).get("cases",[]) if c.get("status")!="passed"]
    return {"rc":r.returncode,"secs":round(time.time()-t,2),"failed":failed,"tail":r.stdout.decode("utf-8","replace")[-260:]}
def main(argv=None):
    ap=argparse.ArgumentParser(); ap.add_argument("--main-root",required=True); ap.add_argument("--copy-root",required=True); ap.add_argument("--out",required=True); ap.add_argument("--git-commit",required=True); ap.add_argument("--seed", type=int, default=1594); ap.add_argument("--count", type=int, default=8)
    a=ap.parse_args(argv); main_root=os.path.abspath(a.main_root); copy_root=os.path.abspath(a.copy_root); work=tempfile.mkdtemp(prefix="b5r_")
    seed = a.seed
    cnt=max(1,min(int(a.count), len(POOL)))
    rng=random.Random(seed); chosen=rng.sample(list(range(len(POOL))), cnt); rng.shuffle(chosen)
    base=run_gate(main_root,copy_root,os.path.join(work,"base.json"),"base"); muts=[]; buckets={}
    for pos,idx in enumerate(chosen):
        m=POOL[idx]; fp=os.path.join(copy_root,m["file"]); raw0=io.open(fp,"rb").read(); h0=sha(raw0)
        crlf=b"\r\n" in raw0; txt=raw0.decode("utf-8","replace").replace("\r\n","\n")
        if m["old"] not in txt:
            muts.append({"id":"R%d"%(pos+1),"seed":seed,"pool_idx":idx,"status":"anchor_missing","file":m["file"],"desc":m["desc"]}); continue
        txt1=txt.replace(m["old"],m["new"]) if m.get("all") else txt.replace(m["old"],m["new"],1)
        diff="".join(difflib.unified_diff(txt.splitlines(True),txt1.splitlines(True),fromfile="a/"+m["file"],tofile="b/"+m["file"],n=2))
        outb=txt1.encode("utf-8")
        if crlf: outb=outb.replace(b"\n",b"\r\n")
        io.open(fp,"wb").write(outb)
        res=run_gate(main_root,copy_root,os.path.join(work,"mut%d.json"%pos),"mut-R%d"%(pos+1))
        killed=bool(res["rc"]!=0 and res["failed"])
        io.open(fp,"wb").write(raw0); h1=sha(io.open(fp,"rb").read())
        g=subprocess.run(["git","-C",copy_root,"diff","--quiet","--",m["file"]],stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=30)
        gs=subprocess.run(["git","-C",copy_root,"status","--porcelain"],stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=30)
        clean=(h1==h0 and g.returncode==0 and gs.stdout.decode("utf-8","replace").strip()=="")
        if not killed: buckets["F-REJECT"]=buckets.get("F-REJECT",0)+1
        muts.append({"id":"R%d"%(pos+1),"seed":seed,"pool_idx":idx,"file":m["file"],"desc":m["desc"],"diff":diff,
                     "diff_sha1":hashlib.sha1(diff.encode()).hexdigest()[:16],"sha_before":h0,"sha_after":h1,
                     "suite_rc":res["rc"],"failed":res["failed"],"first_failure":res["failed"][0] if res["failed"] else None,
                     "killed":killed,"rollback_clean":bool(clean)})
    after=run_gate(main_root,copy_root,os.path.join(work,"after.json"),"after")
    killed_n=sum(1 for x in muts if x.get("killed")); surv=len(muts)-killed_n
    summary={"collected":len(muts),"injections":len(muts),"killed":killed_n,"survived":surv,
             "kill_rate":round(killed_n/len(muts),4) if muts else 0.0,
             "seed":seed,"selected_pool_indices":chosen,"baseline_green":base["rc"]==0 and not base["failed"],
             "post_rollback_green":after["rc"]==0 and not after["failed"],
             "rollback_clean_all":all(x.get("rollback_clean") for x in muts),"buckets":buckets}
    led={"schema":"fullscale-b5-random/v1","git_commit":a.git_commit,"generated_at":time.strftime("%Y-%m-%d %H:%M:%S"),
         "pool_size":len(POOL),"baseline":base,"baseline_after_rollback":after,"mutations":muts,"summary":summary}
    io.open(a.out,"w",encoding="utf-8",newline="\n").write(json.dumps(led,ensure_ascii=False,indent=2)+"\n")
    print("B5-random:",summary,[(x["id"],x.get("desc"),x.get("killed")) for x in muts])
    return 0 if (summary["baseline_green"] and summary["post_rollback_green"] and summary["rollback_clean_all"]) else 1
if __name__=="__main__": raise SystemExit(main())
