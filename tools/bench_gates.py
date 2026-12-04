#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""基准档：把 4 条慢基准集中跑一次，出一张对比表（`M2C_BENCH=1` 才跑用例）。

    python tools/bench_gates.py             # 跑 4 条
    python tools/bench_gates.py --only p77  # 只跑一条

## 为什么单独成命令（R1350）

* 这 4 条（P77 增量 / P210 大仓库 ×2 / C25 大工程）各自 2–12 分钟，混在门禁里
  会把每轮 `check_all` 推到 900 秒边界 —— 于是"跑不完"被误报成"用例收集失败"
  （F116/F118 的现场）。
* 但它们的判据不能删：性能退化只有它们能抓。所以**只改调度**，不改判决：
  日常不跑，发版/改性能时用本命令集中跑（ANE 4.9「能变的只有预算」）。
* 每条结果追加到 `flow/bench-history.jsonl` —— 下次改性能时能对比（ANE 18.3）。
"""
import argparse
import io
import json
import os
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

#: 名字 → pytest `-k` 表达式
BENCHES = (
    ("p77 增量缓存", "test_p77_incremental_perf_benchmark"),
    ("p210 大仓库", "test_p210_benchmark"),
    ("p210 无上限", "test_p210_benchmark_unbounded"),
    ("c25 大工程", "test_c25_large_project"),
)


def _run_one(kexpr):
    env = dict(os.environ)
    env["M2C_BENCH"] = "1"
    env["PYTHONIOENCODING"] = "utf-8"
    t0 = time.time()
    p = subprocess.run([sys.executable, "-m", "pytest", "tests",
                        "-q", "--tb=short", "-p", "no:cacheprovider",
                        "-k", kexpr],
                       cwd=ROOT, stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       env=env, timeout=3600)
    dt = time.time() - t0
    tail = (p.stdout or b"").decode("utf-8", "replace").strip().splitlines()
    return p.returncode, dt, (tail[-1] if tail else "")


def main(argv=None):
    ap = argparse.ArgumentParser(add_help=True)
    ap.add_argument("--only", default="", help="只跑名字里含该串的一条")
    ns = ap.parse_args(argv)

    rows = []
    bad = 0
    for name, kexpr in BENCHES:
        if ns.only and ns.only not in kexpr:
            continue
        print("[bench] %-14s 开始…" % name, flush=True)
        rc, dt, last = _run_one(kexpr)
        ok = rc == 0
        bad += 0 if ok else 1
        rows.append((name, dt, ok, last))
        print("[bench] %-14s %6.1fs  %s  %s"
              % (name, dt, "OK " if ok else "RED", last[:70]), flush=True)

    if not rows:
        print("bench_gates: 没有匹配的基准（--only %r）" % ns.only)
        return 2

    print("\n| 基准 | 耗时 | 结论 |")
    print("|---|---|---|")
    for name, dt, ok, _ in sorted(rows, key=lambda r: -r[1]):
        print("| %s | %.1f s | %s |" % (name, dt, "通过" if ok else "**失败**"))

    try:
        out = os.path.join(ROOT, "flow", "bench-history.jsonl")
        io.open(out, "a", encoding="utf-8", newline="\n").write(
            json.dumps({"ts": time.strftime("%Y-%m-%d %H:%M:%S"),
                        "rows": [{"name": n, "s": round(d, 1), "ok": o}
                                 for n, d, o, _ in rows]},
                       ensure_ascii=False) + "\n")
    except OSError as exc:
        print("bench_gates: 历史没写成（%s）" % type(exc).__name__)
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
