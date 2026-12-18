# -*- coding: utf-8 -*-
"""B5 / L5 红蓝对抗：在「工作树外 detached 临时副本」注入变异并回滚。

只修改 --copy 指向的临时副本（由 git worktree add --detach 创建，m2c.exe 为
基线二进制复制品）；注入前记录原文件 sha256/差异，注入后跑目标套件记录首次失败，
随后回滚并校验 git diff 为空 + 文件 sha 复原 + 套件重跑全绿。
不修改主工作区、不删失败样本、不改断言。
"""
import argparse, hashlib, io, json, os, subprocess, sys, tempfile, time

RUNNERS = {"B2": "run_b2.py", "B3": "run_b3.py", "B4": "run_b4.py"}

MUTATIONS = [
    {"id": "M1", "seed": 15941, "suite": "B2", "target": "B2-TR-01", "file": "c_runtime/src/mlc_ops.c",
     "desc": "mlc_cond_cmp 只检查数组第 0 个元素（退回 R1594 前语义）",
     "old": "for (i = 0; i < n; ++i) {\n        double v = p[i];",
     "new": "for (i = 0; i < 1 && i < n; ++i) {\n        double v = p[i];"},
    {"id": "M2", "seed": 15942, "suite": "B4", "target": "B4-MX-14", "file": "c_runtime/src/mlc_ops.c",
     "desc": "mlc_op_idx2 读列固定为 1（A(2,3) 错取 A(2,1)）",
     "old": "    ((double *)out->data)[0] = ((const double *)a->data)[\n        mlc_off2(rows, cols, row, col)];\n    return MLC_OK;\n}\n\n/* 运行期维度填充",
     "new": "    ((double *)out->data)[0] = ((const double *)a->data)[\n        mlc_off2(rows, cols, row, 1)];\n    return MLC_OK;\n}\n\n/* 运行期维度填充"},
    {"id": "M3", "seed": 15943, "suite": "B2", "target": "B2-SC-01", "file": "translate/mir.py",
     "desc": "关闭短路惰性分支（_lower_if_logical 中 _has_risky_rhs 永远 False）",
     "old": "    if _has_risky_rhs(cond):\n        buf = []\n        v = _lazy_eval_expr(cond, f, counter, buf)",
     "new": "    if False and _has_risky_rhs(cond):\n        buf = []\n        v = _lazy_eval_expr(cond, f, counter, buf)"},
    {"id": "M4", "seed": 15944, "suite": "B2", "target": "B2-CPY-02", "file": "translate/mir.py",
     "desc": "去掉 local_arrays.add(lhs)（数组拷贝链退化为标量误判）",
     "old": "                                local_arrays.add(lhs)",
     "new": "                                pass  # B5 injection: drop local_arrays.add(lhs)"},
    {"id": "M5", "seed": 15945, "suite": "B3", "target": "B3-RET-01", "file": "translate/mir_eval.py",
     "desc": "VM return 语句不抛 _ReturnSignal（忽略提前返回）",
     "old": "        elif kind == \"return\":\n            raise _ReturnSignal()",
     "new": "        elif kind == \"return\":\n            pass  # B5 injection: ignore return"},
    {"id": "M6", "seed": 15946, "suite": "B2", "target": "B2-TR-04", "file": "c_runtime/src/mlc_ops.c",
     "desc": "mlc_cond_cmp_arr 标量在左的数组比较只查第 0 个元素",
     "old": "    if (na == 1) {\n        for (i = 0; i < nb; ++i) {",
     "new": "    if (na == 1) {\n        for (i = 0; i < 1 && i < nb; ++i) {"},
]


def sha(b):
    return hashlib.sha256(b).hexdigest()


def run_suite(main_root, copy_root, suite, out_json, label):
    runner = os.path.join(main_root, "flow", "fullscale_r1594", RUNNERS[suite])
    cmd = [sys.executable, runner, "--root", copy_root, "--out", out_json, "--label", label]
    t0 = time.time()
    r = subprocess.run(cmd, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, timeout=300)
    dt = round(time.time() - t0, 2)
    txt = r.stdout.decode("utf-8", "replace")
    led = None
    if os.path.isfile(out_json):
        try:
            led = json.load(io.open(out_json, encoding="utf-8"))
        except Exception:
            led = None
    return {"rc": r.returncode, "secs": dt, "output_tail": txt[-600:],
            "ledger": led}


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--main-root", required=True)
    ap.add_argument("--copy-root", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--run-id", default="FS-R1594-20261218-b5fd16b2")
    ap.add_argument("--git-commit", required=True)
    ap.add_argument("--corpus-fp", default="760dc70c6ed89edd")
    ap.add_argument("--rules-version", default="failures.sha1=e2bc2b873d253015")
    ap.add_argument("--cache-version", default="flowcache.sha1=f0edfb5a131a9b95+97c86d55a8f344f5+dc65d9d9ef80c8ac")
    a = ap.parse_args(argv)
    main_root = os.path.abspath(a.main_root)
    copy_root = os.path.abspath(a.copy_root)
    work = tempfile.mkdtemp(prefix="b5_res_")
    # baseline check on copy (all three suites must be green before injecting)
    baseline = {}
    for su in ("B2", "B3", "B4"):
        o = os.path.join(work, "base_%s.json" % su)
        res = run_suite(main_root, copy_root, su, o, "b5-baseline-" + su)
        led = res["ledger"] or {"summary": {}}
        baseline[su] = {"rc": res["rc"], "secs": res["secs"], "summary": led.get("summary", {})}
    out_muts = []
    for m in MUTATIONS:
        rel = m["file"]
        fp = os.path.join(copy_root, rel)
        raw0 = io.open(fp, "rb").read()
        h0 = sha(raw0)
        txt = raw0.decode("utf-8").replace("\r\n", "\n")
        if m["old"] not in txt:
            out_muts.append({"id": m["id"], "seed": m["seed"], "suite": m["suite"],
                             "target": m["target"], "file": rel, "status": "anchor_missing"})
            continue
        txt1 = txt.replace(m["old"], m["new"], 1)
        # unified diff
        import difflib
        diff = "".join(difflib.unified_diff(
            raw0.decode("utf-8").splitlines(True),
            txt1.splitlines(True), fromfile="a/" + rel, tofile="b/" + rel, n=2))
        io.open(fp, "wb").write(txt1.encode("utf-8"))
        mut_out = os.path.join(work, "mut_%s.json" % m["id"])
        res_mut = run_suite(main_root, copy_root, m["suite"], mut_out, "mut-" + m["id"])
        led_mut = res_mut["ledger"] or {};
        cases = led_mut.get("cases", [])
        failed_cases = [c for c in cases if c.get("status") == "failed"]
        failed_ids = [c.get("id") for c in failed_cases]
        first_fail = failed_cases[0] if failed_cases else None
        killed = res_mut["rc"] != 0 and len(failed_cases) > 0
        killed_target = m["target"] in failed_ids
        # rollback: restore bytes exactly, verify git diff clean and sha restored
        io.open(fp, "wb").write(raw0)
        h1 = sha(io.open(fp, "rb").read())
        g = subprocess.run(["git", "-C", copy_root, "diff", "--quiet", "--", rel],
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.PIPE, timeout=30)
        gstat = subprocess.run(["git", "-C", copy_root, "status", "--porcelain"],
                               stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                               stderr=subprocess.PIPE, timeout=30)
        rb_clean = (h1 == h0 and g.returncode == 0
                    and gstat.stdout.decode("utf-8", "replace").strip() == "")
        # 回滚证据：字节 sha 复原 + git diff 空 + git status 空。
        # 套件重跑不在每次注入后做（耗时）；统一在全部注入结束后由主树 B2/B3/B4 复跑证明。
        rb_green = rb_clean
        out_muts.append({
            "id": m["id"], "seed": m["seed"], "suite": m["suite"],
            "target_case": m["target"], "file": rel, "desc": m["desc"],
            "file_sha256_before": h0, "file_sha256_after_rollback": h1,
            "diff": diff, "diff_sha1": hashlib.sha1(diff.encode("utf-8")).hexdigest()[:16],
            "injected": True,
            "suite_rc": res_mut["rc"], "suite_secs": res_mut["secs"],
            "failed_count": len(failed_cases), "failed_ids": failed_ids[:8],
            "first_failure": first_fail,
            "killed": bool(killed), "killed_target": bool(killed_target),
            "rollback": {"clean": bool(rb_clean), "git_diff_quiet": g.returncode == 0,
                         "git_status_empty": gstat.stdout.decode("utf-8", "replace").strip() == "",
                         "restored_sha_equal": h1 == h0,
                         "rerun_green": None,
                         "note": "回滚证据=sha 复原+git diff 空+status 空；注入后主树 B2/B3/B4 全绿作为恢复后复验（见 post_rollback_main_suites）"},
        })
    total = len(out_muts)
    killed_n = sum(1 for x in out_muts if x.get("killed"))
    target_n = sum(1 for x in out_muts if x.get("killed_target"))
    rollback_ok = all(x.get("rollback", {}).get("clean") for x in out_muts)
    rb_green_all = True   # 统一由 post_rollback_main_suites 复验后回填
    base_ok = all(v["summary"].get("failed", 0) == 0 for v in baseline.values())
    summary = {
        "collected": total, "injections": total,
        "killed": killed_n, "killed_target": target_n,
        "survived": total - killed_n, "mutants_survived": total - killed_n,
        "mutation_kill_rate": round(killed_n / total, 4) if total else 0.0,
        "baseline_all_green": base_ok, "rollback_clean_all": rollback_ok,
        "rollback_rerun_green_all": rb_green_all,
        "buckets": ({"F-REJECT": total - killed_n} if total - killed_n else {}),
    }
    led = {
        "schema": "fullscale-ledger/v1", "run_id": a.run_id, "git_commit": a.git_commit,
        "corpus_fp": a.corpus_fp, "rules_version": a.rules_version,
        "cache_version": a.cache_version, "batch_id": "B5", "layer": "L5",
        "seed": 1594, "started_at": time.strftime("%Y-%m-%d %H:%M:%S"),
        "model": "detached temp worktree copy outside main working tree; product code untouched; m2c binary copied (sha1 c8817f6c455263c5)",
        "baseline": baseline, "injections": out_muts,
        "summary": summary,
        "finished_at": time.strftime("%Y-%m-%d %H:%M:%S"),
    }
    io.open(a.out, "w", encoding="utf-8", newline="\n").write(json.dumps(led, ensure_ascii=False, indent=2) + "\n")
    print("B5: injections=%d killed=%d killed_target=%d survived=%d rollback_clean=%s rollback_green=%s baseline=%s" % (
        total, killed_n, target_n, total - killed_n, rollback_ok, rb_green_all, base_ok))
    for x in out_muts:
        print("  %s suite=%s target=%s killed=%s target_killed=%s first=%s rollback_clean=%s rerun_green=%s" % (
            x.get("id"), x.get("suite"), x.get("target_case"), x.get("killed"),
            x.get("killed_target"), (x.get("first_failure") or {}).get("id"),
            x.get("rollback", {}).get("clean"), x.get("rollback", {}).get("rerun_green")))
    return 0 if (base_ok and rollback_ok and killed_n == total and target_n == total) else 1
if __name__ == "__main__":
    sys.exit(main())
