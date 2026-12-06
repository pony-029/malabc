# -*- coding: utf-8 -*-
"""汇总 `flow/gate-timing-history.jsonl`：每道门的趋势 + 本轮 vs 中位数。

    python tools/gate_timing_report.py            # 前 15 慢（按中位数）
    python tools/gate_timing_report.py --gate check_translate_port.py

为什么需要它（R1366）：`gate-timing.json` 只有**一份快照**，"这道门是不是在
悄悄变慢"没法回答。`check_all` 每轮追加一行到历史，本命令把历史读成趋势。
"""
import argparse
import io
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LOG = os.path.join(ROOT, "flow", "gate-timing-history.jsonl")


def load(path):
    rows = []
    try:
        for line in io.open(path, encoding="utf-8"):
            line = line.strip()
            if not line:
                continue
            try:
                rows.append(json.loads(line))
            except ValueError:
                sys.stderr.write("gate_timing_report: 忽略无法解析的行\n")
    except OSError as exc:
        sys.stderr.write("gate_timing_report: 读不了 %s（%s）\n"
                         % (path, type(exc).__name__))
    return rows


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--gate", default="")
    ap.add_argument("--n", type=int, default=15)
    ap.add_argument("--file", default=LOG)
    ns = ap.parse_args(argv)

    rows = load(ns.file)
    if not rows:
        print("gate_timing_report: 还没有历史（跑一次 check_all 就会追加）")
        return 2

    series = {}
    for r in rows:
        for g, s in (r.get("gates") or {}).items():
            series.setdefault(g, []).append(float(s))

    def med(v):
        v = sorted(v)
        return v[len(v) // 2] if v else 0.0

    items = [(g, med(v), v[-1], len(v)) for g, v in series.items()]
    if ns.gate:
        items = [x for x in items if ns.gate in x[0]]
    items.sort(key=lambda x: -x[1])

    print("历史 %d 轮（%s → %s）" % (len(rows), rows[0].get("ts"), rows[-1].get("ts")))
    print("\n| 中位耗时 | 本轮 | 采样 | 门 |")
    print("|---|---|---|---|")
    for g, m, last, n in items[:ns.n]:
        print("| %.1f s | %.1f s | %d | `%s` |" % (m, last, n, g))
    return 0


if __name__ == "__main__":
    sys.exit(main())
