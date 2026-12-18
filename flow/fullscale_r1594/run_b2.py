# -*- coding: utf-8 -*-
"""B2 / L2 定向用例运行器：类型/标量/复合条件/数值。

用法：
    python flow/fullscale_r1594/run_b2.py --root <repo> --out <json> --label <label>
独立于被测仓库；每例走 MIR→m2c→gcc→run(link1/2/3)+VM 对拍；数值用 stdout，NaN 归一化，
-0 用 copysign 校验；禁止 exit code 当浮点真值。
"""
import argparse, hashlib, io, json, math, os, re, sys, tempfile, time
SEED = 1594
CASES = []
def C(cid, cat, expect, body, header="function y = f()\n", ann="", special=None):
    CASES.append({"id": cid, "category": cat, "expect": expect,
                  "src": header + ann + body + "end\n", "special": special})

# ---- A. 复合条件/短路/标量真值 ----
C("B2-SC-08", "cond/arith-subscript", ("values", [4.0]),
  "i = 0;\nwhile (i < 4 && a(i+1) > 0)\n  i = i + 1;\nend\ny = i;\n",
  "function y = f(a)\n", "% @m2c shape a 4\n% @m2c shape y 1\n")
C("B2-SCL-11", "scalar/float-literal-add", ("values", [1.5, 2.5, 3.5]),
  "y = a + 0.5;\n", "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 3\n")
C("B2-SCL-12", "scalar/float-literal-mul", ("values", [0.5, 1.0, 1.5]),
  "y = 0.5 * a;\n", "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 3\n")
C("B2-SC-01", "cond/short-circuit-and", ("values", [0.0]),
  "i = 0;\ny = 0;\nif (i > 0 && a(i) > 0)\n  y = 1;\nend\n",
  "function y = f(a)\n", "% @m2c shape a 4\n% @m2c shape y 1\n")
C("B2-SC-02", "cond/short-circuit-or", ("values", [1.0]),
  "i = 0;\ny = 0;\nif (i == 0 || a(i) > 0)\n  y = 1;\nend\n",
  "function y = f(a)\n", "% @m2c shape a 4\n% @m2c shape y 1\n")
C("B2-SC-03", "cond/scalar-loop", ("values", [3.0]),
  "i = 0;\nwhile (i < 3 && i >= 0)\n  i = i + 1;\nend\ny = i;\n",
  "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 1\n")
C("B2-SC-04", "cond/mixed-loop", ("values", [2.0]),
  "i = 0;\nwhile (i < 2 && a < 10)\n  i = i + 1;\nend\ny = i;\n",
  "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 1\n")
C("B2-SC-05", "cond/mixed-if", ("values", [1.0]),
  "i = 2;\ny = 0;\nif (i < 5 && a < 10)\n  y = 1;\nend\n",
  "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 1\n")
C("B2-TR-01", "cond/vector-all-false", ("values", [0.0]),
  "a = [1 20];\ny = 0;\nif (a < 10)\n  y = 1;\nend\n",
  "function y = f()\n", "% @m2c shape y 1\n")
C("B2-TR-02", "cond/vector-all-true", ("values", [1.0]),
  "a = [1 2 3];\ny = 0;\nif (a > 0)\n  y = 1;\nend\n",
  "function y = f()\n", "% @m2c shape y 1\n")
C("B2-TR-03", "cond/vector-bare-zero", ("values", [0.0]),
  "a = [1 0];\ny = 0;\nif (a)\n  y = 1;\nend\n",
  "function y = f()\n", "% @m2c shape y 1\n")

C("B2-TR-05", "cond/vector-scalar-left-true", ("values", [1.0]),
  "a = [20 30];\ny = 0;\nif (10 < a)\n  y = 1;\nend\n",
  "function y = f()\n", "% @m2c shape y 1\n")
C("B2-SC-06", "cond/short-circuit-while", ("values", [5.0]),
  "i = 1;\nwhile (i <= 4 && a(i) > 0)\n  i = i + 1;\nend\ny = i;\n",
  "function y = f(a)\n", "% @m2c shape a 4\n% @m2c shape y 1\n")
C("B2-SC-07", "cond/short-circuit-paren", ("values", [0.0]),
  "i = 0;\ny = 0;\nif ((i > 0) && (a(i) > 0))\n  y = 1;\nend\n",
  "function y = f(a)\n", "% @m2c shape a 4\n% @m2c shape y 1\n")
C("B2-TR-04", "cond/vector-scalar-left", ("values", [0.0]),
  "a = [20 10];\ny = 0;\nif (10 < a)\n  y = 1;\nend\n",
  "function y = f()\n", "% @m2c shape y 1\n")

# ---- B. 标量/数组提升/OP-SCALAR/赋值 ----
C("B2-SCL-01", "scalar/add-int", ("values", [2.0, 3.0, 4.0]),
  "y = a + 1;\n", "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 3\n")
C("B2-SCL-02", "scalar/mul-int", ("values", [2.0, 4.0, 6.0]),
  "y = 2 * a;\n", "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 3\n")
C("B2-SCL-03", "scalar/div-left", ("values", [1.0, 0.5, 1.0/3.0]),
  "y = 1 ./ a;\n", "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 3\n")
C("B2-SCL-04", "scalar/float-var-add", ("values", [1.5, 2.5, 3.5]),
  "x = 0.5;\ny = a + x;\n", "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 3\n")
C("B2-SCL-05", "scalar/float-var-mul", ("values", [0.5, 1.0, 1.5]),
  "x = 0.5;\ny = a * x;\n", "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 3\n")
C("B2-SCL-06", "scalar/array-lhs-i64", ("values", [2.0]),
  "i = 2;\ny = i;\n", "function y = f()\n", "% @m2c shape y 1\n")
C("B2-SCL-07", "scalar/neg-literal", ("values", [-1.0]),
  "y = -1;\n", "function y = f()\n", "% @m2c shape y 1\n")
C("B2-SCL-08", "scalar/ret-300", ("values", [300.0]),
  "y = 300;\n", "function y = f()\n", "% @m2c shape y 1\n")
C("B2-SCL-09", "scalar/ret-257", ("values", [257.0]),
  "y = 257;\n", "function y = f()\n", "% @m2c shape y 1\n")
C("B2-SCL-10", "scalar/big-round", ("values", [9007199254740992.0]),
  "y = 9007199254740993;\n", "function y = f()\n", "% @m2c shape y 1\n")

# ---- C. IEEE 特殊值 ----
C("B2-NUM-01", "num/inf", ("values", [float("inf")]),
  "x = 1.0;\nz = 0.0;\ny = x / z;\n")
C("B2-NUM-02", "num/ninf", ("values", [float("-inf")]),
  "x = -1.0;\nz = 0.0;\ny = x / z;\n")
C("B2-NUM-03", "num/nan", ("values", [float("nan")]),
  "x = 0.0;\ny = x / x;\n")
C("B2-NUM-04", "num/neg-zero", ("values", [0.0]),
  "y = -0.0;\n", special="neg_zero")
C("B2-NUM-05", "num/subnormal", ("values", [5e-324]),
  "y = 5e-324;\n")
C("B2-NUM-06", "num/nan-eq-false", ("values", [0.0]),
  "x = 0.0;\nn = x / x;\ny = (n == n);\n")
C("B2-NUM-07", "num/nan-ne-true", ("values", [1.0]),
  "x = 0.0;\nn = x / x;\ny = n ~= n;\n")
C("B2-NUM-08", "num/isfinite-nan", ("values", [0.0]),
  "x = 0.0;\nn = x / x;\ny = isfinite(n);\n")
C("B2-NUM-09", "num/isinf-divzero", ("values", [1.0]),
  "x = 0.0;\ny = isinf(1 / x);\n")
C("B2-NUM-10", "num/isfinite-vec", ("values", [1.0, 1.0, 1.0]),
  "y = isfinite(a);\n", "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 3\n")

# ---- D. 类型谓词 ----
C("B2-PRD-01", "pred/isscalar-1", ("values", [1.0]),
  "y = isscalar(a);\n", "function y = f(a)\n", "% @m2c shape a 1\n% @m2c shape y 1\n")
C("B2-PRD-02", "pred/isvector-row", ("values", [1.0]),
  "y = isvector(A);\n", "function y = f(A)\n", "% @m2c shape A 1,3\n% @m2c shape y 1\n")
C("B2-PRD-03", "pred/isvector-mat", ("values", [0.0]),
  "y = isvector(A);\n", "function y = f(A)\n", "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("B2-PRD-04", "pred/ismatrix", ("values", [1.0]),
  "y = ismatrix(A);\n", "function y = f(A)\n", "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("B2-PRD-05", "pred/isnumeric", ("values", [1.0]),
  "y = isnumeric(A);\n", "function y = f(A)\n", "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("B2-PRD-06", "pred/ischar", ("values", [0.0]),
  "y = ischar(A);\n", "function y = f(A)\n", "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("B2-PRD-07", "pred/islogical", ("values", [0.0]),
  "y = islogical(A);\n", "function y = f(A)\n", "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("B2-PRD-08", "pred/multi", ("values", [0.0]),
  "p = isvector(A);\nq = isscalar(A);\ny = p + q;\n",
  "function y = f(A)\n", "% @m2c shape A 2,3\n% @m2c shape y 1\n")

# ---- E. OP-COPY / ABI 类型 ----
C("B2-CPY-01", "copy/2d-local", ("values", [1.0, 2.0, 3.0, 4.0, 5.0, 6.0]),
  "b = A;\ny = b;\n", "function y = f(A)\n", "% @m2c shape A 2,3\n% @m2c shape y 2,3\n")
C("B2-CPY-02", "copy/2d-chain", ("values", [1.0, 2.0, 3.0, 4.0, 5.0, 6.0]),
  "b = A;\nc = b;\ny = c;\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 2,3\n")
C("B2-CPY-03", "copy/direct", ("values", [1.0, 2.0, 3.0, 4.0, 5.0, 6.0]),
  "y = A;\n", "function y = f(A)\n", "% @m2c shape A 2,3\n% @m2c shape y 2,3\n")
C("B2-CPY-04", "copy/vector", ("values", [1.0, 2.0, 3.0]),
  "b = a;\ny = b;\n", "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 3\n")


def _sha(s): return hashlib.sha1(s.encode("utf-8")).hexdigest()[:16]

def _parse_run(rec):
    txt = rec.get("run_full") or rec.get("run") or ""
    vals_line = None
    for ln in txt.replace("\r\n", "\n").splitlines():
        if ln.startswith("f: "):
            vals_line = ln[3:].strip()
        elif ln == "f:":
            vals_line = ""
    if rec.get("link1") != "ok": return "unmapped", None
    if rec.get("link2") != "ok": return "runtime-error", None
    if vals_line is None: return "no-f-line", None
    low = vals_line.lower()
    if "error" in low: return "runtime-error", None
    if "unimplemented" in low: return "unimplemented", None
    if "skipped" in low: return "skipped", None
    out = []
    for tok in vals_line.split():
        if re.match(r"^[-+]?nan(\(.*\))?$", tok, re.I):
            out.append(float("nan")); continue
        try: out.append(float(tok))
        except ValueError: return "other", None
    return "values", out

def _close(a, b):
    if len(a) != len(b): return False
    for x, y in zip(a, b):
        if math.isnan(x) and math.isnan(y): continue
        if not math.isfinite(x) or not math.isfinite(y):
            if x != y: return False
            continue
        if abs(x - y) > 1e-9 * max(1.0, abs(y)): return False
    return True

def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", required=True); ap.add_argument("--out", required=True)
    ap.add_argument("--run-id", default="FS-R1594-20261218-b5fd16b2")
    ap.add_argument("--git-commit", default="b5fd16b2daf942bb37e783a0e5a9cca9579ae1f3")
    ap.add_argument("--corpus-fp", default="760dc70c6ed89edd")
    ap.add_argument("--rules-version", default="failures.sha1=e2bc2b873d253015")
    ap.add_argument("--cache-version", default="flowcache.sha1=f0edfb5a131a9b95+97c86d55a8f344f5+dc65d9d9ef80c8ac")
    ap.add_argument("--label", default="")
    a = ap.parse_args(argv)
    root = os.path.abspath(a.root)
    for p in (os.path.join(root, "tools"), root, os.path.join(root, "translate")):
        if p not in sys.path: sys.path.insert(0, p)
    import three_links_report as tlr
    import fullflow_classify as FC
    work = tempfile.mkdtemp(prefix="b2_")
    t0 = time.time(); cases_out = []; buckets = {}
    sumc = {"collected": 0, "passed": 0, "failed": 0, "skipped": 0, "known": 0,
            "rejected": 0, "unrun": 0, "vm_skip": 0}
    for c in CASES:
        src = c["src"]; fn = c["id"].replace("/", "_") + ".m"
        p = os.path.join(work, fn); io.open(p, "w", encoding="utf-8", newline="\n").write(src)
        try:
            rec = tlr.analyze_one(p, work)
        except Exception as e:
            rec = {"link1": "fail", "link2": "skip", "link3": "skip",
                   "note": "exception:%s:%s" % (type(e).__name__, e), "run_full": "", "run": ""}
        kind, vals = _parse_run(rec)
        vm = FC._vm_compare(rec) if rec.get("link1") == "ok" else "skip"
        exp_kind, exp_vals = c["expect"]; ok = False; bucket = None; reason = ""
        if exp_kind == "values":
            if kind == "values" and _close(vals, exp_vals):
                if rec.get("link3") == "ok": ok = True
                else:
                    bucket = "F-CODEGEN"; reason = "values match but link3=%s (%s)" % (rec.get("link3"), rec.get("note"))
            else:
                bucket = "F-SEM" if c["category"].startswith(("cond", "num")) else "F-TYPE"
                reason = "expect %r got %s=%r link=%s/%s/%s note=%r" % (exp_vals, kind, vals,
                    rec.get("link1"), rec.get("link2"), rec.get("link3"), rec.get("note"))
        if ok and c.get("special") == "neg_zero":
            if not (vals and math.copysign(1.0, vals[0]) < 0):
                ok = False; bucket = "F-SEM"; reason = "expected -0 sign, got %r" % (vals,)
        if vm == "mismatch":
            ok = False; bucket = "F-SEM"; reason = (reason + "; " if reason else "") + "VM mismatch"
        if not ok: buckets[bucket] = buckets.get(bucket, 0) + 1
        status = "passed" if ok else "failed"
        if vm == "skip": sumc["vm_skip"] += 1
        sumc["collected"] += 1; sumc[status] += 1
        cases_out.append({"id": c["id"], "category": c["category"], "status": status,
            "bucket": bucket, "reason": reason,
            "expect": {"kind": exp_kind, "values": exp_vals},
            "observed": {"kind": kind, "values": vals},
            "link1": rec.get("link1"), "link2": rec.get("link2"), "link3": rec.get("link3"),
            "vm": vm, "run": (rec.get("run_full") or rec.get("run") or "")[:200],
            "note": (rec.get("note") or "")[:200], "src_sha1": _sha(src)})
    executed = sumc["passed"] + sumc["failed"]
    led = {"schema": "fullscale-ledger/v1", "run_id": a.run_id, "git_commit": a.git_commit,
        "corpus_fp": a.corpus_fp, "rules_version": a.rules_version,
        "cache_version": a.cache_version, "batch_id": "B2", "layer": "L2",
        "label": a.label, "seed": SEED,
        "started_at": time.strftime("%Y-%m-%d %H:%M:%S"),
        "summary": {"collected": sumc["collected"], "executed": executed,
            "passed": sumc["passed"], "failed": sumc["failed"], "skipped": 0,
            "known": 0, "rejected": 0, "unrun": 0,
            "pass_rate_executed": round(sumc["passed"] / executed, 4) if executed else 0.0,
            "vm_skipped_subchecks": sumc["vm_skip"], "buckets": buckets},
        "cases": cases_out}
    led["finished_at"] = time.strftime("%Y-%m-%d %H:%M:%S")
    io.open(a.out, "w", encoding="utf-8", newline="\n").write(json.dumps(led, ensure_ascii=False, indent=2) + "\n")
    print("B2 %s: collected=%d passed=%d failed=%d rate=%.4f vm_skip=%d buckets=%r" % (
        a.label or os.path.basename(a.out), sumc["collected"], sumc["passed"], sumc["failed"],
        led["summary"]["pass_rate_executed"], sumc["vm_skip"], buckets))
    for c in cases_out:
        if c["status"] == "failed": print("  FAIL %-12s [%s] %s" % (c["id"], c["bucket"], c["reason"][:150]))
    return 0 if not buckets else 1

if __name__ == "__main__":
    sys.exit(main())
