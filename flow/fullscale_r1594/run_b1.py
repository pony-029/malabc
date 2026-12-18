# -*- coding: utf-8 -*-
"""B1 / L1 定向用例运行器（独立于被测仓库的可复现脚本）。

用法（仓库根）：
    python flow/fullscale_r1594/run_b1.py --root <repo> --out <json>
    python flow/fullscale_r1594/run_b1.py --root <baseline_worktree> --out red_baseline.json

每个用例走真实链路：MIR 生成（link1）→ m2c/gcc/run（link2）→ C 反推 MIR（link3）
→ VM↔C 数值对拍（vm），与 fullflow_classify 同口径。
输出全部绑定 plan.json 的 run_id/git_commit/corpus_fp/rules_version/cache_version。
"""
import argparse
import hashlib
import io
import json
import math
import os
import re
import sys
import tempfile
import time

SEED = 1594
FLAT = "1,2,3,4"  # 文档注释用

# expect: ("values", [...]) | ("empty", []) | ("fail", None)
CASES = []


def C(cid, cat, expect, body, header="function y = f()\n", ann=""):
    """body 是函数体（不含 function/end）；header 可带形参。"""
    CASES.append({
        "id": cid, "category": cat, "expect": expect,
        "src": header + ann + body + "end\n",
    })


# ---- A. 1-based/列主序/线性 vs 下标/A(:) ----
C("L1-LIN-01", "index/linear", ("values", [4.0]),
  "y = A(2);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("L1-FLAT-01", "index/flatten", ("values", [1.0, 4.0, 2.0, 5.0, 3.0, 6.0]),
  "y = A(:);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 6\n")
C("L1-SUB-02", "index/subscript", ("values", [6.0]),
  "y = A(2, 3);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("L1-SUB-03", "index/subscript", ("values", [6.0]),
  "y = A(end, end);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("L1-SUB-04", "index/subscript", ("values", [6.0]),
  "y = A(2, end);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("L1-SUB-05", "index/subscript", ("values", [5.0]),
  "y = A(2, end-1);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("L1-SUB-06", "index/variable", ("values", [6.0]),
  "i = 2;\ny = A(i, 3);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("L1-SUB-07", "index/oob-row", ("fail", None),
  "y = A(3, 1);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("L1-SUB-08", "index/oob-col", ("fail", None),
  "y = A(1, 4);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("L1-SUB-09", "index/oob-var", ("fail", None),
  "i = 3;\ny = A(i, 1);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1\n")
C("L1-SUB-10", "index/end-oob", ("fail", None),
  "y = A(:, end+1);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 2,1\n")
C("L1-COL-01", "slice/col", ("values", [2.0, 5.0]),
  "y = A(:, 2);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 2,1\n")
C("L1-COL-02", "slice/col-end", ("values", [3.0, 6.0]),
  "y = A(:, end);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 2,1\n")
C("L1-COL-03", "slice/col-endk", ("values", [2.0, 5.0]),
  "y = A(:, end-1);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 2,1\n")
C("L1-COL-04", "slice/colrange", ("values", [2.0, 3.0, 5.0, 6.0]),
  "y = A(:, 2:3);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 2,2\n")
C("L1-ROW-01", "slice/row", ("values", [4.0, 5.0, 6.0]),
  "y = A(2, :);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1,3\n")
C("L1-SLICE-01", "slice/end", ("values", [2.0, 3.0, 4.0]),
  "y = a(2:end);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 3\n")
C("L1-SLICE-02", "slice/endk", ("values", [2.0, 3.0]),
  "y = a(2:end-1);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 2\n")
C("L1-SLICE-03", "slice/end-start", ("values", [3.0, 4.0]),
  "y = a(end-1:end);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 2\n")
C("L1-SLICE-04", "slice/var-bound", ("values", [2.0, 3.0, 4.0]),
  "i = 2;\ny = a(i:end);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 3\n")
C("L1-END-01", "slice/index-end", ("values", [4.0]),
  "y = a(end);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 1\n")
C("L1-END-02", "slice/index-endk", ("values", [3.0]),
  "y = a(end-1);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 1\n")
C("L1-IDXL-01", "index/list", ("values", [1.0, 4.0]),
  "y = a([1 end]);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 2\n")
C("L1-IDXL-02", "index/list-order", ("values", [3.0, 1.0]),
  "y = a([3 1]);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 2\n")
C("L1-OOB-01", "index/oob", ("fail", None),
  "y = a(5);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 1\n")
C("L1-OOB-02", "index/oob0", ("fail", None),
  "y = a(0);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 1\n")
C("L1-OOB-03", "slice/oob", ("fail", None),
  "y = a(2:99);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 3\n")
C("L1-VARIDX-01", "index/var", ("values", [2.0]),
  "i = 2;\ny = a(i);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 1\n")
C("L1-UNSUP-01", "unsupported/rowrange", ("fail", None),
  "y = A(2:end, :);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n")
C("L1-UNSUP-02", "unsupported/col-list", ("fail", None),
  "y = A(:, [1 3]);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n")
C("L1-UNSUP-03", "unsupported/step", ("fail", None),
  "y = a(end:-1:1);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n")

# ---- B. 形状/广播/hcat/vcat/混合维度/ND/空 ----
C("L1-BCAST-01", "broadcast/row", ("values", [2.0, 4.0, 6.0, 5.0, 7.0, 9.0]),
  "y = A + v;\n", "function y = f(A, v)\n",
  "% @m2c shape A 2,3\n% @m2c shape v 1,3\n% @m2c shape y 2,3\n")
C("L1-BCAST-02", "broadcast/col", ("values", [2.0, 3.0, 4.0, 6.0, 7.0, 8.0]),
  "y = A + v;\n", "function y = f(A, v)\n",
  "% @m2c shape A 2,3\n% @m2c shape v 2,1\n% @m2c shape y 2,3\n")
C("L1-BCAST-03", "broadcast/illegal", ("fail", None),
  "y = A + v;\n", "function y = f(A, v)\n",
  "% @m2c shape A 2,3\n% @m2c shape v 1,2\n% @m2c shape y 2,3\n")
C("L1-BCAST-04", "broadcast/illegal-len", ("fail", None),
  "y = a + b;\n", "function y = f(a, b)\n",
  "% @m2c shape a 3\n% @m2c shape b 4\n% @m2c shape y 4\n")
C("L1-MIX-01", "mixed-dim/row-col", ("fail", None),
  "y = [1 2 3] + [4; 5; 6];\n")
C("L1-VCAT-01", "concat/vcat", ("values", [1.0, 2.0, 3.0, 4.0, 1.0, 2.0]),
  "y = [a; b];\n", "function y = f(a, b)\n",
  "% @m2c shape a 2,2\n% @m2c shape b 1,2\n% @m2c shape y 3,2\n")
C("L1-VCAT-02", "concat/vcat-bad", ("fail", None),
  "y = [a; b];\n", "function y = f(a, b)\n",
  "% @m2c shape a 2,2\n% @m2c shape b 1,3\n% @m2c shape y 3,3\n")
C("L1-HCAT-01", "concat/hcat", ("values", [1.0, 2.0, 1.0, 2.0, 3.0, 4.0, 3.0, 4.0]),
  "y = [a, b];\n", "function y = f(a, b)\n",
  "% @m2c shape a 2,2\n% @m2c shape b 2,2\n% @m2c shape y 2,4\n")
C("L1-HCAT-02", "concat/hcat-bad", ("fail", None),
  "y = [a, b];\n", "function y = f(a, b)\n",
  "% @m2c shape a 1,2\n% @m2c shape b 2,2\n% @m2c shape y 2,2\n")
C("L1-ND-01", "nd/zeros3d", ("fail", None),
  "y = zeros(2, 2, 2);\n", "function y = f()\n",
  "% @m2c shape y 2\n")
C("L1-ND-02", "nd/ones3d", ("fail", None),
  "y = ones(2, 2, 2);\n", "function y = f()\n",
  "% @m2c shape y 2\n")
C("L1-EMPTY-01", "empty/zeros", ("empty", []),
  "y = zeros(0, 3);\n", "function y = f()\n",
  "% @m2c shape y 0,3\n")
C("L1-EMPTY-02", "empty/copy", ("empty", []),
  "y = a;\n", "function y = f(a)\n",
  "% @m2c shape a 0\n% @m2c shape y 0\n")

# ---- C. zeros 动态维度 / diff / sum dim / slice copy / stride ----
C("L1-ZEROS-01", "zeros/dyn-rows", ("values", [0.0, 0.0]),
  "y = zeros(1, rows(Z));\n", "function y = f(Z)\n",
  "% @m2c shape Z 2,3\n% @m2c shape y 1,2\n")
C("L1-ZEROS-02", "zeros/dyn-both", ("values", [0.0] * 6),
  "y = zeros(rows(Z), columns(Z));\n", "function y = f(Z)\n",
  "% @m2c shape Z 2,3\n% @m2c shape y 2,3\n")
C("L1-DIFF-01", "diff/vec", ("values", [1.0, 1.0, 1.0]),
  "y = diff(a);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 3\n")
C("L1-DIFF-02", "diff/row", ("values", [1.0, 1.0]),
  "y = diff(A);\n", "function y = f(A)\n",
  "% @m2c shape A 1,3\n% @m2c shape y 1,2\n")
C("L1-DIFF-03", "diff/mat", ("values", [2.0, 2.0, 2.0, 2.0]),
  "y = diff(A);\n", "function y = f(A)\n",
  "% @m2c shape A 3,2\n% @m2c shape y 2,2\n")
C("L1-DIFF-04", "diff/1x1", ("empty", []),
  "y = diff(a);\n", "function y = f(a)\n",
  "% @m2c shape a 1\n")
C("L1-SUM-01", "sum/dim1", ("values", [5.0, 7.0, 9.0]),
  "y = sum(A, 1);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1,3\n")
C("L1-SUM-02", "sum/dim2", ("values", [6.0, 15.0]),
  "y = sum(A, 2);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 2,1\n")
C("L1-SUM-03", "sum/default", ("values", [5.0, 7.0, 9.0]),
  "y = sum(A);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 1,3\n")
C("L1-SUM-04", "sum/bad-dim", ("fail", None),
  "y = sum(A, 3);\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n")
C("L1-COPY-01", "slice/copy", ("values", [2.0, 3.0, 4.0]),
  "b = a(2:end);\nb(1) = 99;\ny = a(2:end);\n", "function y = f(a)\n",
  "% @m2c shape a 4\n% @m2c shape y 3\n")
C("L1-STRIDE-01", "slice/transpose", ("values", [1.0, 4.0, 2.0, 5.0, 3.0, 6.0]),
  "y = A.';\n", "function y = f(A)\n",
  "% @m2c shape A 2,3\n% @m2c shape y 3,2\n")
C("L1-INFER-01", "shape/no-input-dyn-end", ("values", [2.0, 3.0, 4.0]),
  "a = [1 2 3 4];\ny = a(2:end);\n")


def _sha(s):
    return hashlib.sha1(s.encode("utf-8")).hexdigest()[:16]


def _parse_run(rec):
    """从 run_full 解析 'f: ...' 行 → (kind, values_or_none)。"""
    txt = rec.get("run_full") or rec.get("run") or ""
    vals_line = None
    for ln in txt.replace("\r\n", "\n").splitlines():
        if ln.startswith("f: "):
            vals_line = ln[3:].strip()
        elif ln == "f:":
            vals_line = ""
    if rec.get("link1") != "ok":
        return "unmapped", None
    if rec.get("link2") != "ok":
        return "runtime-error", None
    if vals_line is None:
        return "no-f-line", None
    low = vals_line.lower()
    if "error" in low:
        return "runtime-error", None
    if "unimplemented" in low:
        return "unimplemented", None
    if "skipped" in low:
        return "skipped", None
    try:
        return "values", [float(x) for x in vals_line.split()]
    except ValueError:
        return "other", None


def _close(a, b):
    if len(a) != len(b):
        return False
    for x, y in zip(a, b):
        if math.isnan(x) and math.isnan(y):
            continue
        if not math.isfinite(x) or not math.isfinite(y):
            if x != y:
                return False
            continue
        if abs(x - y) > 1e-9 * max(1.0, abs(y)):
            return False
    return True


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--run-id", default="FS-R1594-20261218-b5fd16b2")
    ap.add_argument("--git-commit", default="b5fd16b2daf942bb37e783a0e5a9cca9579ae1f3")
    ap.add_argument("--corpus-fp", default="760dc70c6ed89edd")
    ap.add_argument("--rules-version", default="failures.sha1=e2bc2b873d253015")
    ap.add_argument("--cache-version", default="flowcache.sha1=f0edfb5a131a9b95+97c86d55a8f344f5+dc65d9d9ef80c8ac")
    ap.add_argument("--label", default="")
    a = ap.parse_args(argv)

    root = os.path.abspath(a.root)
    for p in (os.path.join(root, "tools"), root, os.path.join(root, "translate")):
        if p not in sys.path:
            sys.path.insert(0, p)
    import three_links_report as tlr
    import fullflow_classify as FC

    work = tempfile.mkdtemp(prefix="b1_")
    t0 = time.time()
    cases_out = []
    buckets = {}
    sumc = {"collected": 0, "passed": 0, "failed": 0, "skipped": 0,
            "known": 0, "rejected": 0, "unrun": 0, "vm_skip": 0}

    for c in CASES:
        src = c["src"]
        fn = c["id"].replace("/", "_") + ".m"
        p = os.path.join(work, fn)
        io.open(p, "w", encoding="utf-8", newline="\n").write(src)
        try:
            rec = tlr.analyze_one(p, work)
        except Exception as e:  # infra/exception recorded, not hidden
            rec = {"link1": "fail", "link2": "skip", "link3": "skip",
                   "note": "exception:%s:%s" % (type(e).__name__, e),
                   "run_full": "", "run": "", "mir": "", "c": ""}
        kind, vals = _parse_run(rec)
        vm = FC._vm_compare(rec) if rec.get("link1") == "ok" else "skip"
        exp_kind, exp_vals = c["expect"]
        ok = False
        bucket = None
        reason = ""
        if exp_kind == "values":
            if kind == "values" and _close(vals, exp_vals):
                if rec.get("link3") == "ok":
                    ok = True
                else:
                    bucket = "F-CODEGEN"
                    reason = "values match but link3=%s (%s)" % (
                        rec.get("link3"), rec.get("note"))
            else:
                bucket = ("F-IDX" if c["category"].startswith(
                    ("index", "slice", "concat", "nd", "zeros", "diff",
                     "sum", "mixed", "empty", "shape", "unsupported"))
                    else "F-SEM")
                reason = "expect %r got %s=%r link=%s/%s/%s note=%r" % (
                    exp_vals, kind, vals, rec.get("link1"), rec.get("link2"),
                    rec.get("link3"), rec.get("note"))
        elif exp_kind == "empty":
            if kind == "values" and vals == [] and rec.get("link3") == "ok":
                ok = True
            else:
                bucket = "F-IDX"
                reason = "expect empty values got %s=%r link3=%s" % (
                    kind, vals, rec.get("link3"))
        elif exp_kind == "fail":
            _reject_fast = (kind == "skipped" and "skipped (reject:" in (rec.get("run_full") or "")
                            and "reject:" in (rec.get("mir") or ""))
            if kind in ("unmapped", "runtime-error") or _reject_fast:
                ok = True
            else:
                bucket = "F-REJECT"
                reason = "expect fail-fast (unmapped/MLC_ERR) got %s vals=%r run=%r note=%r" % (
                    kind, vals, (rec.get("run_full") or "")[:80],
                    rec.get("note"))
        if vm == "mismatch":
            # VM↔C 不一致是硬失败（即使 C 值对）
            ok = False
            bucket = "F-SEM"
            reason = (reason + "; " if reason else "") + "VM mismatch"
        if not ok:
            buckets[bucket] = buckets.get(bucket, 0) + 1
        status = "passed" if ok else "failed"
        if vm == "skip":
            sumc["vm_skip"] += 1
        sumc["collected"] += 1
        sumc[status] += 1
        cases_out.append({
            "id": c["id"], "category": c["category"], "status": status,
            "bucket": bucket, "reason": reason,
            "expect": {"kind": exp_kind, "values": exp_vals},
            "observed": {"kind": kind, "values": vals},
            "link1": rec.get("link1"), "link2": rec.get("link2"),
            "link3": rec.get("link3"), "vm": vm,
            "run": (rec.get("run_full") or rec.get("run") or "")[:200],
            "note": (rec.get("note") or "")[:200],
            "src_sha1": _sha(src),
        })
    executed = sumc["passed"] + sumc["failed"]
    ledger = {
        "schema": "fullscale-ledger/v1",
        "run_id": a.run_id,
        "git_commit": a.git_commit,
        "corpus_fp": a.corpus_fp,
        "rules_version": a.rules_version,
        "cache_version": a.cache_version,
        "batch_id": "B1", "layer": "L1",
        "label": a.label,
        "seed": SEED,
        "started_at": time.strftime("%Y-%m-%d %H:%M:%S"),
        "finished_at": None,
        "summary": {
            "collected": sumc["collected"], "executed": executed,
            "passed": sumc["passed"], "failed": sumc["failed"],
            "skipped": sumc["skipped"], "known": sumc["known"],
            "rejected": sumc["rejected"], "unrun": sumc["unrun"],
            "pass_rate_executed": round(sumc["passed"] / executed, 4) if executed else 0.0,
            "vm_skipped_subchecks": sumc["vm_skip"],
            "buckets": buckets,
        },
        "cases": cases_out,
    }
    ledger["finished_at"] = time.strftime("%Y-%m-%d %H:%M:%S")
    io.open(a.out, "w", encoding="utf-8", newline="\n").write(
        json.dumps(ledger, ensure_ascii=False, indent=2) + "\n")
    print("B1 %s: collected=%d passed=%d failed=%d rate=%.4f vm_skip=%d buckets=%r" % (
        a.label or os.path.basename(a.out), sumc["collected"], sumc["passed"],
        sumc["failed"], ledger["summary"]["pass_rate_executed"], sumc["vm_skip"],
        buckets))
    for c in cases_out:
        if c["status"] == "failed":
            print("  FAIL %-14s [%s] %s" % (c["id"], c["bucket"], c["reason"][:160]))
    return 0 if not buckets else 1


if __name__ == "__main__":
    sys.exit(main())
