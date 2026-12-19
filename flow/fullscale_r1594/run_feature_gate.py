# -*- coding: utf-8 -*-
"""快速功能门禁（B5-random/P1-7）：覆盖新实现语法边界与拒收/未映射路径，供随机变异快速验活。"""
import argparse, io, json, math, os, re, sys, tempfile, time

CASES = [
 ("FEAT-CONT-FOR", "values", [8.0], "function y = f()\n% @m2c shape y 1\ns = 0;\nfor i = 1:4\n  if (i == 2)\n    continue;\n  end\n  s = s + i;\nend\ny = s;\nend\n"),
 ("FEAT-CONT-WHILE", "values", [8.0], "function y = f()\n% @m2c shape y 1\ni = 0; s = 0;\nwhile (i < 4)\n  i = i + 1;\n  if (i == 2)\n    continue;\n  end\n  s = s + i;\nend\ny = s;\nend\n"),
 ("FEAT-FLT-ADD", "values", [1.5, 2.5, 3.5], "function y = f(a)\n% @m2c shape a 3\n% @m2c shape y 3\ny = a + 0.5;\nend\n"),
 ("FEAT-FLT-MUL", "values", [0.5, 1.0, 1.5], "function y = f(a)\n% @m2c shape a 3\n% @m2c shape y 3\ny = 0.5 * a;\nend\n"),
 ("FEAT-SIZE-MOUT", "values", [23.0], "function y = f(A)\n% @m2c shape A 2,3\n% @m2c shape y 1\n[r, c] = size(A);\ny = r * 10 + c;\nend\n"),
 ("FEAT-COND-ARITH", "values", [4.0], "function y = f(a)\n% @m2c shape a 4\n% @m2c shape y 1\ni = 0;\nwhile (i < 4 && a(i+1) > 0)\n  i = i + 1;\nend\ny = i;\nend\n"),
 ("FEAT-REC", "values", [120.0], "function y = f()\n% @m2c shape y 1\ny = rec(5);\nend\nfunction z = rec(n)\n% @m2c shape n 1\n% @m2c shape z 1\nif (n <= 1)\n  z = 1;\nelse\n  z = n * rec(n - 1);\nend\nend\n"),
 ("FEAT-REJ-MATMUL", "reject", ["matmul-shape-mismatch"], "function y = f()\na=[1 2 3;4 5 6];\nb=[1 2;3 4];\ny=a*b;\nend\n"),
 ("FEAT-REJ-BCAST", "reject", ["shape-mismatch"], "function y = f()\na=[1 2 3];\nb=[1 2];\ny=a+b;\nend\n"),
 ("FEAT-REJ-METHOD", "reject", ["method"], "function y = f(x)\ny = obj.method(x);\nend\n"),
 ("FEAT-UNKNOWN-CALL", "unmapped", None, "function y = f()\ny = foo(1);\nend\n"),
]
def parse_f(run):
    vals=None
    for ln in (run or "").replace("\r\n","\n").splitlines():
        if ln.startswith("f: "): vals=ln[3:].strip()
    if vals is None or "error" in vals.lower() or "skipped" in vals.lower() or "unimplemented" in vals.lower(): return None
    out=[]
    for t in vals.split():
        if re.match(r"^[-+]?nan(\(.*\))?$",t,re.I): out.append(float("nan")); continue
        try: out.append(float(t))
        except ValueError: return None
    return out
def close(a,b):
    if len(a)!=len(b): return False
    return all((math.isnan(x) and math.isnan(y)) or abs(x-y)<=1e-9*max(1.0,abs(y)) for x,y in zip(a,b))
def main(argv=None):
    ap=argparse.ArgumentParser(); ap.add_argument("--root",required=True); ap.add_argument("--out",required=True); ap.add_argument("--label",default="")
    a=ap.parse_args(argv); root=os.path.abspath(a.root)
    for p in (os.path.join(root,"tools"), root, os.path.join(root,"translate")):
        if p not in sys.path: sys.path.insert(0,p)
    import three_links_report as tlr, fullflow_classify as FC
    W=tempfile.mkdtemp(prefix="feat_"); cases=[]
    for cid,kind,exp,src in CASES:
        p=os.path.join(W,cid+".m"); io.open(p,"w",encoding="utf-8",newline="\n").write(src)
        rec=tlr.analyze_one(p,W); rec["mir"]=rec.get("mir") or ""
        vm=FC._vm_compare(rec); cls=FC.classify(rec); run=rec.get("run_full") or rec.get("run") or ""
        mir=rec.get("mir") or ""
        if kind=="values":
            vals=parse_f(run); ok=(cls=="通过" and vm=="ok" and vals is not None and close(vals,exp))
        elif kind=="reject":
            ok=cls.startswith("④") and any(("reject:"+w) in mir for w in exp)
        else:
            ok=cls.startswith("①") and rec.get("link1")!="ok"
        cases.append({"id":cid,"status":"passed" if ok else "failed","class":cls,"vm":vm,"run":run[:80],
                      "reject":[l.strip() for l in mir.splitlines() if l.startswith("reject:")][:2],
                      "unmapped":[l.strip() for l in mir.splitlines() if l.startswith("unmapped:")][:2],
                      "expect":exp})
    failed=[c for c in cases if c["status"]!="passed"]
    led={"schema":"feature-gate/v1","label":a.label,"started_at":time.strftime("%Y-%m-%d %H:%M:%S"),
         "summary":{"collected":len(cases),"passed":len(cases)-len(failed),"failed":len(failed),
                    "executed":len(cases),"skipped":0,"known":0,"rejected":0,"unrun":0,
                    "buckets":{"F-SEM":len(failed)} if failed else {}},
         "cases":cases}
    io.open(a.out,"w",encoding="utf-8",newline="\n").write(json.dumps(led,ensure_ascii=False,indent=2)+"\n")
    print("feature-gate:",led["summary"])
    for c in failed: print(" FAIL",c)
    return 0 if not failed else 1
if __name__=="__main__": raise SystemExit(main())
