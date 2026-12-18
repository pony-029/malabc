# -*- coding: utf-8 -*-
"""B4 / L4：同一 MIR 的 Python VM ↔ C(emit.rs 生成) 三端对拍（数值/形状/错误语义）。

严格编译：-std=c99 -O1 -Wall -Wextra -Werror=implicit-function-declaration
-Werror=incompatible-pointer-types -Werror=int-conversion -Werror=return-type
ASan/UBSan：本机 MinGW 缺 libasan/libubsan，按 skipped + 复评条件记录（见 ledger）。
"""
import argparse, hashlib, io, json, math, os, re, shutil, subprocess, sys, tempfile, time
SEED = 1594
CASES = []
def C(cid, cat, expect, body, header="function y = f()\n", ann=""):
    CASES.append({"id": cid, "category": cat, "expect": expect,
                  "src": header + ann + body + "end\n"})

def V(cid, cat, vals, body, header="function y = f()\n", ann=""):
    C(cid, cat, ("values", list(vals)), body, header, ann)

def E(cid, cat, body, header="function y = f()\n", ann=""):
    C(cid, cat, ("error", None), body, header, ann)

# ---- 一元逐元素 ----
V("B4-UN-01","sqrt",[2.0,3.0,4.0],"a = [4 9 16];\ny = sqrt(a);\n")
V("B4-UN-02","abs",[1.0,2.0,3.0],"a = [-1 -2 3];\ny = abs(a);\n")
V("B4-UN-03","exp",[1.0,math.exp(1.0)],"a = [0 1];\ny = exp(a);\n")
V("B4-UN-04","log",[0.0,math.log(2.0)],"a = [1 2];\ny = log(a);\n")
V("B4-UN-05","sin",[0.0,math.sin(1.0)],"a = [0 1];\ny = sin(a);\n")
V("B4-UN-06","cos",[1.0,1.0],"a = [0 0];\ny = cos(a);\n")
V("B4-UN-07","tan",[0.0,0.0],"a = [0 0];\ny = tan(a);\n")
V("B4-UN-08","floor",[-2.0,2.0],"a = [-1.5 2.5];\ny = floor(a);\n")
V("B4-UN-09","ceil",[-1.0,3.0],"a = [-1.5 2.5];\ny = ceil(a);\n")
V("B4-UN-10","round",[-2.0,3.0],"a = [-1.5 2.5];\ny = round(a);\n")
V("B4-UN-11","log2",[0.0,2.0,3.0],"a = [1 4 8];\ny = log2(a);\n")
V("B4-UN-12","log10",[0.0,1.0,2.0],"a = [1 10 100];\ny = log10(a);\n")
V("B4-UN-13","isinf",[1.0,1.0],"a = [8 9];\nx = 0.0;\ny = isinf(a / x);\n")
V("B4-UN-14","isnan",[1.0],"x = 0.0;\nn = x / x;\ny = isnan(n);\n")
V("B4-UN-15","prod",[24.0],"a = [2 3 4];\ny = prod(a);\n")

# ---- 二元逐元素/比较/逻辑 ----
V("B4-BI-01","add",[5.0,7.0,9.0],"a=[1 2 3];\nb=[4 5 6];\ny=a+b;\n")
V("B4-BI-02","sub",[-3.0,-3.0,-3.0],"a=[1 2 3];\nb=[4 5 6];\ny=a-b;\n")
V("B4-BI-03","mul",[4.0,10.0,18.0],"a=[1 2 3];\nb=[4 5 6];\ny=a.*b;\n")
V("B4-BI-04","div",[0.25,0.4,0.5],"a=[1 2 3];\nb=[4 5 6];\ny=a./b;\n")
V("B4-BI-05","pow",[1.0,32.0,729.0],"a=[1 2 3];\nb=[4 5 6];\ny=a.^b;\n")
V("B4-BI-06","gt",[0.0,0.0,0.0],"a=[1 2 3];\nb=[4 5 6];\ny=a>b;\n")
V("B4-BI-07","ge",[0.0,0.0,0.0],"a=[1 2 3];\nb=[4 5 6];\ny=a>=b;\n")
V("B4-BI-08","lt",[1.0,1.0,1.0],"a=[1 2 3];\nb=[4 5 6];\ny=a<b;\n")
V("B4-BI-09","le",[1.0,1.0,1.0],"a=[1 2 3];\nb=[4 5 6];\ny=a<=b;\n")
V("B4-BI-10","eq",[0.0,0.0,0.0],"a=[1 2 3];\nb=[4 5 6];\ny=a==b;\n")
V("B4-BI-11","ne",[1.0,1.0,1.0],"a=[1 2 3];\nb=[4 5 6];\ny=a~=b;\n")
V("B4-BI-12","and",[0.0,0.0,1.0],"a=[0 1 2];\nb=[1 0 3];\ny=a & b;\n")
V("B4-BI-13","or",[1.0,1.0,1.0],"a=[0 1 2];\nb=[1 0 0];\ny=a | b;\n")
V("B4-BI-14","scalar-add",[3.0,4.0,5.0],"a=[1 2 3];\ny=a+2;\n")
V("B4-BI-15","scalar-mul",[2.0,4.0,6.0],"a=[1 2 3];\ny=2*a;\n")

# ---- 矩阵/拼接/归约/切片 ----
V("B4-MX-01","matmul",[19.0,22.0,43.0,50.0],"a=[1 2;3 4];\nb=[5 6;7 8];\ny=a*b;\n",
  "function y = f()\n", "% @m2c shape a 2,2\n% @m2c shape b 2,2\n% @m2c shape y 2,2\n")
V("B4-SEM-01","matmul-unannotated",[19.0,22.0,43.0,50.0],"a=[1 2;3 4];\nb=[5 6;7 8];\ny=a*b;\n")
V("B4-MX-02","transpose",[1.0,3.0,2.0,4.0],"a=[1 2;3 4];\ny=a.';\n")
V("B4-MX-03","hcat2d",[1.0,2.0,5.0,6.0,3.0,4.0,7.0,8.0],"a=[1 2;3 4];\nb=[5 6;7 8];\ny=[a b];\n")
V("B4-MX-04","vcat2d",[1.0,2.0,3.0,4.0,5.0,6.0,7.0,8.0],"a=[1 2;3 4];\nb=[5 6;7 8];\ny=[a; b];\n")
V("B4-MX-05","sum-vec",[10.0],"a=[1 2 3 4];\ny=sum(a);\n")
V("B4-MX-06","mean-vec",[2.5],"a=[1 2 3 4];\ny=mean(a);\n")
V("B4-MX-07","max-vec",[4.0],"a=[1 2 3 4];\ny=max(a);\n")
V("B4-MX-08","min-vec",[1.0],"a=[1 2 3 4];\ny=min(a);\n")
V("B4-MX-09","sum2",[6.0,15.0],"A=[1 2 3;4 5 6];\ny=sum(A,2);\n")
V("B4-MX-10","diff",[1.0,2.0],"a=[1 2 4];\ny=diff(a);\n")
V("B4-MX-11","col",[2.0,5.0],"A=[1 2 3;4 5 6];\ny=A(:,2);\n")
V("B4-MX-12","row",[4.0,5.0,6.0],"A=[1 2 3;4 5 6];\ny=A(2,:);\n")
V("B4-MX-13","flatten",[1.0,4.0,2.0,5.0,3.0,6.0],"A=[1 2 3;4 5 6];\ny=A(:);\n")
V("B4-MX-14","idx2",[6.0],"y=A(2,3);\n","function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
V("B4-MX-15","mask",[5.0,8.0],"x=[1 5 2 8];\ny=x(x>2);\n")
V("B4-MX-16","prefix-size",[6.0],"A=[1 2 3;4 5 6];\ny=numel(A);\n")

# ---- 错误语义（VM 应报错且 C 应 runtime error，不得给值/桩） ----
C("B4-ERR-01","nonbroadcast",("reject","shape-mismatch"),
  "a=[1 2 3];\nb=[1 2];\ny=a+b;\n")
C("B4-ERR-02","matmul-shape",("reject","matmul-shape-mismatch"),
  "a=[1 2 3;4 5 6];\nb=[1 2;3 4];\ny=a*b;\n")
E("B4-ERR-03","idx2-oob","y=A(3,1);\n","function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
E("B4-ERR-04","slice-oob","a=[1 2 3 4];\ny=a(2:5);\n")

# strict compile flags
STRICT = ["-std=c99", "-O1", "-Wall", "-Wextra",
          "-Werror=implicit-function-declaration", "-Werror=incompatible-pointer-types",
          "-Werror=int-conversion", "-Werror=return-type",
          "-Werror=unused-function", "-Werror=unused-variable", "-Werror=unused-parameter"]

def _sha(s): return hashlib.sha1(s.encode("utf-8")).hexdigest()[:16]
def _close(a,b):
    if len(a)!=len(b): return False
    for x,y in zip(a,b):
        if math.isnan(x) and math.isnan(y): continue
        if not math.isfinite(x) or not math.isfinite(y):
            if x!=y: return False
            continue
        if abs(x-y) > 1e-9*max(1.0,abs(y)): return False
    return True

def _parse_f(stdout):
    line=None
    for ln in stdout.replace("\r\n","\n").splitlines():
        if ln.startswith("f: "): line=ln[3:].strip()
        elif ln=="f:": line=""
    if line is None: return ("missing", None)
    low=line.lower()
    if "error" in low: return ("error", None)
    if "unimplemented" in low: return ("unimplemented", None)
    toks=[]
    for t in line.split():
        if re.match(r"^[-+]?nan(\(.*\))?$", t, re.I): toks.append(float("nan")); continue
        try: toks.append(float(t))
        except ValueError: return ("other", None)
    return ("values", toks)

def _run(cmd, cwd=None, timeout=60):
    return subprocess.run(cmd, cwd=cwd, stdin=subprocess.DEVNULL,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=timeout)

def _vm(mir_text, root, arr):
    try:
        sys.path.insert(0, os.path.join(root,"translate"))
        from translate import mir_eval as E
    except Exception:
        from translate import mir_eval as E
    try:
        funcs=E.parse(mir_text)
        if not funcs: return None, None
        out=E.run_all(funcs, shapeless=arr).get(funcs[0].name)
        if not out: return None, None
        vals=[]
        for x in out:
            if x is None or not hasattr(x,"data"): return None, None
            vals.extend(x.data)
        return vals, True
    except Exception:
        return None, None

def main(argv=None):
    ap=argparse.ArgumentParser()
    ap.add_argument("--root", required=True); ap.add_argument("--out", required=True)
    ap.add_argument("--run-id", default="FS-R1594-20261218-b5fd16b2")
    ap.add_argument("--git-commit", default="b5fd16b2daf942bb37e783a0e5a9cca9579ae1f3")
    ap.add_argument("--corpus-fp", default="760dc70c6ed89edd")
    ap.add_argument("--rules-version", default="failures.sha1=e2bc2b873d253015")
    ap.add_argument("--cache-version", default="flowcache.sha1=f0edfb5a131a9b95+97c86d55a8f344f5+dc65d9d9ef80c8ac")
    ap.add_argument("--label", default="")
    ap.add_argument("--warnings-out", default="")
    a=ap.parse_args(argv)
    root=os.path.abspath(a.root)
    for p in (os.path.join(root,"tools"), root, os.path.join(root,"translate")):
        if p not in sys.path: sys.path.insert(0,p)
    import mir_eval as E
    m2c=os.path.join(root,"rust","m2c","target","release","m2c.exe")
    work=tempfile.mkdtemp(prefix="b4_")
    arr=E.Arr([1.0,2.0,3.0,4.0],[4])
    env={}
    # sanitizer probe
    probe=os.path.join(work,"probe.c"); io.open(probe,"w",encoding="utf-8",newline="\n").write("int main(void){return 0;}\n")
    asan=_run(["gcc","-fsanitize=address",probe,"-o",os.path.join(work,"p_asan.exe")])
    ubsan=_run(["gcc","-fsanitize=undefined",probe,"-o",os.path.join(work,"p_ubsan.exe")])
    env["asan"]={"available": asan.returncode==0, "probe_rc": asan.returncode,
                 "reason": None if asan.returncode==0 else asan.stdout.decode("utf-8","replace")[-200:]}
    env["ubsan"]={"available": ubsan.returncode==0, "probe_rc": ubsan.returncode,
                  "reason": None if ubsan.returncode==0 else ubsan.stdout.decode("utf-8","replace")[-200:]}
    env["strict_flags"]=" ".join(STRICT)
    cases_out=[]; buckets={}; warn_baseline=[]; warn_cat={}
    sumc={"collected":0,"passed":0,"failed":0,"vm_err_expected":0,"warnings":0,"bit_exact":0}
    for c in CASES:
        src=c["src"]; stem=c["id"].replace("/","_"); mfile=os.path.join(work,stem+".m")
        io.open(mfile,"w",encoding="utf-8",newline="\n").write(src)
        mirfile=os.path.join(work,stem+".mir")
        r1=_run([sys.executable, os.path.join(root,"translate","mir.py"), mfile,"-o",mirfile], cwd=root, timeout=120)
        mir=io.open(mirfile,encoding="utf-8").read() if os.path.isfile(mirfile) else ""
        l1err = (r1.returncode!=0 or not mir or "unmapped:" in mir)
        vm_vals, vm_ok = (_vm(mir, root, arr) if not l1err else (None, None))
        gen=os.path.join(work,"g_"+stem)
        r2=_run([m2c,"build","--mir",mirfile,"--out",gen,"--name",stem], cwd=root, timeout=120) if not l1err else None
        cpath=None
        if r2 is not None and r2.returncode==0:
            for dp,_dn,fs in os.walk(os.path.join(gen,"src")):
                for f in fs:
                    if f.endswith(".c") and f not in ("main.c","selftest.c"):
                        cpath=os.path.join(dp,f); break
                if cpath: break
        exe=os.path.join(work,"exe_"+stem+".exe"); compile_ok=False; compile_out=""; warn=0; warn_lines=[]
        if cpath:
            cmd=["gcc"]+STRICT+["-I",os.path.join(gen,"include"),"-I",os.path.join(root,"c_runtime","include"),
                 os.path.join(gen,"src","gen.c"),os.path.join(gen,"src","main.c"),
                 os.path.join(root,"c_runtime","src","mlc_runtime.c"),
                 os.path.join(root,"c_runtime","src","mlc_ops.c"),"-o",exe,"-lm"]
            rc=_run(cmd, cwd=root, timeout=120)
            compile_out=rc.stdout.decode("utf-8","replace"); warn=compile_out.lower().count("warning:")
            warn_lines=[l.strip() for l in compile_out.splitlines() if "warning:" in l.lower()]
            for wl in warn_lines:
                mw=re.search(r"warning://s*(.*)", wl, re.I)
                msg=(mw.group(1) if mw else wl).strip()
                msg=re.sub(r"[‘'`][^’'`]*[’'`]", "'X'", msg)[:140]
                warn_cat[msg]=warn_cat.get(msg,0)+1
            compile_ok=(rc.returncode==0)
        kind, cvals=("missing",None); run_out=""
        if compile_ok and os.path.isfile(exe):
            rr=_run([exe], cwd=work, timeout=30); run_out=rr.stdout.decode("utf-8","replace")[:300]
            kind,cvals=_parse_f(run_out)
        exp_kind, exp_vals = c["expect"]
        ok=False; bucket=None; reason=""
        if l1err:
            bucket="F-CODEGEN"; reason="MIR link1 fail/unmapped rc=%s" % r1.returncode
        elif not compile_ok:
            bucket="F-CODEGEN"; reason="strict compile fail: %s" % compile_out[-200:]
        elif exp_kind=="values":
            if kind=="values" and cvals is not None and vm_vals is not None:
                if not _close(cvals, exp_vals):
                    bucket="F-SEM"; reason="C vals %r != expected %r" % (cvals, exp_vals)
                elif not _close(vm_vals, exp_vals):
                    bucket="F-SEM"; reason="VM vals %r != expected %r" % (vm_vals, exp_vals)
                elif not _close(cvals, vm_vals):
                    bucket="F-SEM"; reason="VM/C mismatch %r vs %r" % (vm_vals, cvals)
                else:
                    ok=True
                    _fpart = run_out.split("f:")[-1].split() if "f:" in run_out else []
                    if _fpart and all(re.match(r"^-?\d+$", t) for t in _fpart):
                        sumc["bit_exact"] += 1
            else:
                bucket="F-SEM" if kind=="values" else "F-CODEGEN"
                reason="expect values got run=%r vm=%r" % ((run_out[:80],), (vm_vals is not None))
        elif exp_kind == "reject":
            want = exp_vals if isinstance(exp_vals, str) else "matmul-shape"
            _mir = mir or ""
            _run_txt = run_out or ""
            if ("reject:" + want) in _mir and "skipped (reject:" in _run_txt:
                ok = True
            else:
                bucket = "F-REJECT"
                reason = "expect front-end reject:%s got mir_reject=%r run=%r" % (
                    want, [l for l in _mir.splitlines() if l.startswith("reject:")][:2], (_run_txt or "")[:100])
        else: # expected error
            sumc["vm_err_expected"]+=1
            if kind=="error" and vm_vals is None:
                ok=True
            elif kind=="unimplemented":
                bucket="F-REJECT"; reason="C returned unimplemented stub instead of error"
            else:
                bucket="F-SEM" if kind=="values" else "F-CODEGEN"
                reason="expect both error; C run=%r vm_ok=%r" % ((run_out[:80],), (vm_vals is not None))
        if not ok: buckets[bucket]=buckets.get(bucket,0)+1
        sumc["collected"]+=1; sumc["passed" if ok else "failed"]+=1; sumc["warnings"]+=warn
        if warn_lines:
            warn_baseline.append({"id":c["id"],"warnings":warn_lines[:20]})
        cases_out.append({"id":c["id"],"category":c["category"],"status":"passed" if ok else "failed",
                          "bucket":bucket,"reason":reason,"expect":c["expect"],
                          "vm":{"ok": vm_vals is not None, "values": vm_vals},
                          "c":{"kind":kind,"values":cvals,"run":run_out},
                          "compile":{"strict_ok":compile_ok,"warnings":warn},
                          "link1_ok": not l1err, "src_sha1":_sha(src)})
    executed=sumc["passed"]+sumc["failed"]
    led={"schema":"fullscale-ledger/v1","run_id":a.run_id,"git_commit":a.git_commit,
         "corpus_fp":a.corpus_fp,"rules_version":a.rules_version,"cache_version":a.cache_version,
         "batch_id":"B4","layer":"L4","label":a.label,"seed":SEED,
         "started_at":time.strftime("%Y-%m-%d %H:%M:%S"),"env":env,
         "summary":{"collected":sumc["collected"],"executed":executed,"passed":sumc["passed"],
                    "failed":sumc["failed"],"skipped":0,"known":0,"rejected":0,"unrun":0,
                    "pass_rate_executed":round(sumc["passed"]/executed,4) if executed else 0.0,
                    "compile_warnings":sumc["warnings"],
                    "vm_err_expected_cases":sumc["vm_err_expected"],"buckets":buckets},
         "cases":cases_out}
    led["finished_at"]=time.strftime("%Y-%m-%d %H:%M:%S")
    io.open(a.out,"w",encoding="utf-8",newline="\n").write(json.dumps(led,ensure_ascii=False,indent=2)+"\n")
    if a.warnings_out:
        wb={"ts":time.strftime("%Y-%m-%d %H:%M:%S"),"git_commit":a.git_commit,"total":sumc["warnings"],
            "cases_with_warnings":len(warn_baseline),"categories":dict(sorted(warn_cat.items(),key=lambda kv:-kv[1])[:20]),
            "cases":warn_baseline}
        io.open(a.warnings_out,"w",encoding="utf-8",newline="\n").write(json.dumps(wb,ensure_ascii=False,indent=2)+"\n")
    print("B4 %s: collected=%d passed=%d failed=%d rate=%.4f warnings=%d buckets=%r asan=%s ubsan=%s" % (
        a.label or os.path.basename(a.out), sumc["collected"], sumc["passed"], sumc["failed"],
        led["summary"]["pass_rate_executed"], sumc["warnings"], buckets,
        env["asan"]["available"], env["ubsan"]["available"]))
    for c in cases_out:
        if c["status"]=="failed": print("  FAIL %-12s [%s] %s" % (c["id"], c["bucket"], c["reason"][:150]))
    return 0 if not buckets else 1
if __name__ == "__main__":
    sys.exit(main())
