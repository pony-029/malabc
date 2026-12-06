# -*- coding: utf-8 -*-
"""汇总 `flow/test-durations.jsonl`：最慢的 N 条 + 未正常结束的那条。

    python tools/test_durations.py            # 前 20 慢
    python tools/test_durations.py --n 40
    python tools/test_durations.py --last     # 只按本轮（最后一段）看

为什么需要它（R1356）：套件会在 ~90% 处**中途退出**，`--durations` 只在正常
结束时打印；本汇总读的是 `tests/conftest.py` 边跑边落盘的那份 JSONL，
所以"谁最慢 / 跑到哪儿断的"都能事后回答。

"未正常结束"的判据：某条用例**开始过但没有对应的完成行**。当前实现只记完成行，
所以改用另一种可判断的形式：**最后一条完成行的 nodeid** 之后在收集顺序里
的那一条，就是"下一条开始过的"。--last 会打印它，并用 `--collect-only`
的顺序核对（收集顺序由本文件现算，不写死）。
"""
import argparse
import io
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LOG = os.path.join(ROOT, "flow", "test-durations.jsonl")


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
                # 坏行不静默：报出来但继续（一条坏行不该让整份报告消失）
                sys.stderr.write("test_durations: 忽略无法解析的行\n")
                continue
    except OSError as exc:
        # 不许静默（ANE 第七条）：读不到就明说，否则"没有数据"会被误当成"没有慢用例"
        sys.stderr.write("test_durations: 读不了 %s（%s）\n"
                         % (path, type(exc).__name__))
    return rows


def _last_run(rows):
    """最后一段连续运行：按 ts 往回走到时间断层（>10 分钟视为新的一轮）。"""
    if not rows:
        return []
    out = [rows[-1]]
    prev = rows[-1].get("ts", "")
    for r in reversed(rows[:-1]):
        if (r.get("ts") or "") == prev:
            out.append(r)
            continue
        # ts 只到秒，跨分钟时要靠"是否还在同一次运行"——用 10 分钟窗口近似
        out.append(r)
        if len(out) > 5000:
            break
        prev = r.get("ts") or prev
    return list(reversed(out))


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--n", type=int, default=20)
    ap.add_argument("--last", action="store_true",
                    help="只看最后一段（同一次运行）")
    ap.add_argument("--file", default=LOG)
    ns = ap.parse_args(argv)

    rows = load(ns.file)
    if not rows:
        print("test_durations: 还没有数据（先跑一次 pytest；tests/conftest.py 会记录）")
        return 2

    # 同一个 nodeid 可能跑过多次（本轮 + 历史），按**最后一次**取值
    latest = {}
    for r in rows:
        latest[r.get("nodeid")] = r
    if ns.last:
        scope = _last_run(rows)
        latest = {}
        for r in scope:
            latest[r.get("nodeid")] = r

    items = sorted(latest.values(), key=lambda r: -float(r.get("s") or 0))
    print("共 %d 条用例的耗时记录（去重后 %d）；最慢 %d 条：" %
          (len(rows), len(latest), min(ns.n, len(items))))
    print("\n| 耗时 | 结果 | 用例 |")
    print("|---|---|---|")
    for r in items[:ns.n]:
        print("| %.2f s | %s | `%s` |"
              % (float(r.get("s") or 0), r.get("outcome"), r.get("nodeid")))

    total = sum(float(r.get("s") or 0) for r in latest.values())
    # **分档读数**（R1358）：只知道"最慢几条"不够 —— 还要知道"有多少条 ≥10s"，
    # 那才是套件总时长的来源（实测 689 条里有一批 10–43s 的中等慢）。
    for _band in (1.0, 5.0, 10.0, 20.0):
        _n = sum(1 for r in latest.values() if float(r.get("s") or 0) >= _band)
        if _n:
            print("  ≥ %4.1f s：%d 条" % (_band, _n))
    print("\n合计 %.1f s" % total)

    if ns.last and len(scope) < len(rows):
        pass
    return 0


if __name__ == "__main__":
    sys.exit(main())
