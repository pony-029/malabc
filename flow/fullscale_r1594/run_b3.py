# -*- coding: utf-8 -*-
"""B3 / L3 定向用例运行器：控制流 / 函数 / ABI / CALL / 拒收边界。"""
import argparse, hashlib, io, json, math, os, re, sys, tempfile, time
SEED = 1594
CASES = []
def C(cid, cat, expect, body, header="function y = f()\n", ann="", special=None):
    CASES.append({"id": cid, "category": cat, "expect": expect,
                  "src": header + ann + body + "end\n", "special": special})
C("B3-IF-01", "if/elseif", ("values", [11.0]),
  "a = 5;\nif (a > 3)\n  y = 11;\nelseif (a > 1)\n  y = 12;\nelse\n  y = 13;\nend\n",
  ann="% @m2c shape y 1\n")
C("B3-IF-02", "if/elseif", ("values", [12.0]),
  "a = 2;\nif (a > 3)\n  y = 11;\nelseif (a > 1)\n  y = 12;\nelse\n  y = 13;\nend\n",
  ann="% @m2c shape y 1\n")
C("B3-IF-03", "if/else", ("values", [13.0]),
  "a = 0;\nif (a > 3)\n  y = 11;\nelseif (a > 1)\n  y = 12;\nelse\n  y = 13;\nend\n",
  ann="% @m2c shape y 1\n")
C("B3-FOR-01", "for/sum", ("values", [10.0]),
  "s = 0;\nfor i = 1:4\n  s = s + i;\nend\ny = s;\n", ann="% @m2c shape y 1\n")
C("B3-FOR-02", "for/index", ("values", [6.0]),
  "s = 0;\nfor i = 1:3\n  s = s + a(i);\nend\ny = s;\n",
  "function y = f(a)\n", "% @m2c shape a 3\n% @m2c shape y 1\n")
C("B3-FOR-03", "for/nested", ("values", [18.0]),
  "s = 0;\nfor i = 1:2\n  for j = 1:3\n    s = s + i * j;\n  end\nend\ny = s;\n", ann="% @m2c shape y 1\n")
C("B3-FOR-04", "for/break", ("values", [3.0]),
  "s = 0;\nfor i = 1:5\n  if (i == 3)\n    break;\n  end\n  s = s + i;\nend\ny = s;\n", ann="% @m2c shape y 1\n")
C("B3-WH-01", "while/break", ("values", [2.0]),
  "i = 0;\nwhile (i < 4)\n  i = i + 1;\n  if (i == 2)\n    break;\n  end\nend\ny = i;\n", ann="% @m2c shape y 1\n")
C("B3-WH-02", "while/count", ("values", [15.0]),
  "i = 1;\ns = 0;\nwhile (i <= 5)\n  s = s + i;\n  i = i + 1;\nend\ny = s;\n", ann="% @m2c shape y 1\n")
C("B3-SW-01", "switch/case1", ("values", [10.0]),
  "a = 1;\nswitch a\n  case 1\n    y = 10;\n  case 2\n    y = 20;\n  otherwise\n    y = 30;\nend\n",
  ann="% @m2c shape y 1\n")
C("B3-SW-02", "switch/case2", ("values", [20.0]),
  "a = 2;\nswitch a\n  case 1\n    y = 10;\n  case 2\n    y = 20;\n  otherwise\n    y = 30;\nend\n",
  ann="% @m2c shape y 1\n")
C("B3-SW-03", "switch/otherwise", ("values", [30.0]),
  "a = 9;\nswitch a\n  case 1\n    y = 10;\n  case 2\n    y = 20;\n  otherwise\n    y = 30;\nend\n",
  ann="% @m2c shape y 1\n")
C("B3-RET-01", "return/early-true", ("values", [1.0]),
  "a = 5;\ny = 1;\nif (a > 0)\n  return;\nend\ny = 2;\n", ann="% @m2c shape y 1\n")
C("B3-RET-02", "return/early-false", ("values", [2.0]),
  "a = 0;\ny = 1;\nif (a > 0)\n  return;\nend\ny = 2;\n", ann="% @m2c shape y 1\n")
C("B3-STR-01", "struct/local", ("values", [5.0]),
  "s.a = 5;\ny = s.a;\n", ann="% @m2c shape y 1\n")
C("B3-REJ-01", "reject/varargin", ("reject", "varargin"),
  "y = 1;\n", "function y = f(varargin)\n", "% @m2c shape y 1\n")
C("B3-REJ-02", "reject/cell", ("reject", "cell"),
  "c = {x};\ny = c{1};\n", "function y = f(x)\n")
C("B3-UNSUP-01", "control/continue-for", ("values", [8.0]),
  "s = 0;\nfor i = 1:4\n  if (i == 2)\n    continue;\n  end\n  s = s + i;\nend\ny = s;\n",
  ann="% @m2c shape y 1\n")
C("B3-CONT-02", "control/continue-while", ("values", [8.0]),
  "i = 0;\ns = 0;\nwhile (i < 4)\n  i = i + 1;\n  if (i == 2)\n    continue;\n  end\n  s = s + i;\nend\ny = s;\n",
  ann="% @m2c shape y 1\n")
C("B3-UNSUP-02", "multi-output/size-sum", ("values", [5.0]),
  "y = 1;\n[r, c] = size(A);\ny = r + c;\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("B3-UNSUP-03", "call/recursion-base", ("values", [1.0]),
  "if (n <= 1)\n  y = 1;\nelse\n  y = n * f(n - 1);\nend\n",
  "function y = f(n)\n", "% @m2c shape n 1\n% @m2c shape y 1\n")
C("B3-UNSUP-04", "reject/method", ("reject", "method"),
  "y = obj.method(x);\n", "function y = f(x)\n")
C("B3-REC-01", "call/recursion", ("values", [120.0]),
  "y = rec(5);\nend\nfunction z = rec(n)\n% @m2c shape n 1\n% @m2c shape z 1\nif (n <= 1)\n  z = 1;\nelse\n  z = n * rec(n - 1);\nend\n",
  "function y = f()\n", "% @m2c shape y 1\n")
C("B3-MOUT-01", "multi-output/size", ("values", [23.0]),
  "[r, c] = size(A);\ny = r * 10 + c;\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")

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
    work = tempfile.mkdtemp(prefix="b3_")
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
        mir_txt = rec.get("mir") or ""
        rej_lines = [l.strip() for l in mir_txt.splitlines() if l.startswith("reject:")]
        if exp_kind == "fail":
            if kind in ("unmapped", "runtime-error"):
                ok = True
            else:
                bucket = "F-REJECT"
                reason = "expect fail-fast got %s vals=%r note=%r" % (kind, vals, rec.get("note"))
        elif exp_kind == "reject":
            want_reason = exp_vals or ""
            if any(want_reason in r for r in rej_lines) and (
                    kind in ("skipped", "values") or rec.get("link1") != "ok"):
                if " skipped (reject:" in (" " + (rec.get("run_full") or rec.get("run") or "")) or kind == "unmapped":
                    ok = True
                elif kind == "values" and rec.get("link1") == "ok":
                    ok = True
                else:
                    bucket = "F-REJECT"; reason = "reject line found but run=%r" % ((rec.get("run_full") or "")[:80],)
            else:
                bucket = "F-REJECT"; reason = "expect reject:%s got rej=%r kind=%s link1=%s" % (want_reason, rej_lines[:1], kind, rec.get("link1"))
        elif exp_kind == "values":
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
        if exp_kind == "values" and vm != "ok":
            ok = False; bucket = "F-CODEGEN"
            reason = (reason + "; " if reason else "") + "VM value subcheck=%s" % vm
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
        "cache_version": a.cache_version, "batch_id": "B3", "layer": "L3",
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
    print("B3 %s: collected=%d passed=%d failed=%d rate=%.4f vm_skip=%d buckets=%r" % (
        a.label or os.path.basename(a.out), sumc["collected"], sumc["passed"], sumc["failed"],
        led["summary"]["pass_rate_executed"], sumc["vm_skip"], buckets))
    for c in cases_out:
        if c["status"] == "failed": print("  FAIL %-12s [%s] %s" % (c["id"], c["bucket"], c["reason"][:150]))
    return 0 if not buckets else 1

if __name__ == "__main__":
    sys.exit(main())
