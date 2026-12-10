# -*- coding: utf-8 -*-
"""门的热/冷画像（GH1–GH2）：哪道门一直在吃冷跑的时间？

`check_all` 每轮都会往 `flow/gate-timing-history.jsonl` 写一行（门名 + 秒 + 是否命中缓存）。
但那份历史**没人读** —— 于是"某道门忽然从热跑变冷跑"只能靠肉眼。

判据
----
    GH1 有数据才算：历史行数 < 2 时明确说"样本不足"，不臆造结论
    GH2 冷跑率可解释：每道门给出 hits/misses 和冷跑中位耗时；**常年冷跑**要能被点名

用法
----
    python tools/gate_heatmap.py            # 人看的表
    python tools/gate_heatmap.py --json     # 机器可读
    python tools/gate_heatmap.py --selftest

退出码
------
    0 = 已输出画像（无论有没有"常年冷跑"的门 —— 它是报表，不是判据）
    2 = 缺输入（没有历史文件）
"""
from __future__ import print_function

import io
import json
import os
import sys

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
HIST = os.path.join(ROOT, "flow", "gate-timing-history.jsonl")

ROW_SIGNATURE = "GH1–GH2"


def load(path=None):
    """把历史行**摊平**成 [{gate, seconds, cached}]。

    真实格式是 `{"ts":..,"total_s":..,"gates":{"check_x.py":0.2}}`（R1458 实测），
    不是"一行一道门" —— 所以先摊平再统计。
    """
    path = path or HIST
    rows = []
    try:
        with io.open(path, encoding="utf-8", errors="replace") as fh:
            for ln in fh:
                ln = ln.strip()
                if not ln:
                    continue
                try:
                    d = json.loads(ln)
                except ValueError:
                    continue
                gates = d.get("gates")
                if isinstance(gates, dict):
                    for name, sec in gates.items():
                        rows.append({"gate": name,
                                     "seconds": float(sec or 0.0),
                                     "cached": bool(d.get("cached"))})
                    continue
                if "gate" in d or "name" in d:
                    rows.append(d)
    except (IOError, OSError):
        return []
    return rows


def summarize(rows):
    """返回 {门名: {"runs", "cached", "cold_s", "cold_n"}}。"""
    out = {}
    for r in rows:
        name = r.get("gate") or r.get("name") or "?"
        sec = float(r.get("seconds") or r.get("s") or 0.0)
        hit = bool(r.get("cached") or r.get("hit"))
        d = out.setdefault(name, {"runs": 0, "cached": 0, "cold_s": 0.0,
                                  "cold_n": 0})
        d["runs"] += 1
        if hit:
            d["cached"] += 1
        else:
            d["cold_s"] += sec
            d["cold_n"] += 1
    for d in out.values():
        d["cold_median"] = (d["cold_s"] / d["cold_n"]) if d["cold_n"] else 0.0
        d["cold_rate"] = (d["cold_n"] / float(d["runs"])) if d["runs"] else 0.0
    return out


def selftest():
    good = bad = 0
    rows = [{"gate": "a", "seconds": 1.0, "cached": False},
            {"gate": "a", "seconds": 2.0, "cached": False},
            {"gate": "a", "seconds": 0.1, "cached": True},
            {"gate": "b", "seconds": 0.2, "cached": True}]
    s = summarize(rows)
    if s["a"]["cold_n"] == 2 and abs(s["a"]["cold_median"] - 1.5) < 1e-9:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 冷跑统计错：%r" % (s["a"],))
    if s["b"]["cold_n"] == 0 and s["b"]["cold_rate"] == 0.0:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 全热的门被算成冷跑")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def _write_help(text):
    try:
        sys.stdout.write(text)
        sys.stdout.flush()
        return True
    except Exception:                                  # noqa: BLE001
        return False


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--help" in argv or "-h" in argv:
        if not _write_help(__doc__):
            return 2
        return 0
    if "--selftest" in argv:
        return selftest()
    rows = load()
    if "--json" in argv:
        print(json.dumps({"rows": rows and summarize(rows), "n": len(rows)},
                         ensure_ascii=False, indent=1))
        return 0
    if len(rows) < 2:
        print("gate_heatmap: 样本不足（%d 行）—— 多跑几轮 check_all 再看" % len(rows))
        return 0
    s = summarize(rows)
    print("%-34s %5s %5s %6s %8s %s" % ("门", "run", "hit", "cold", "中位s", "冷跑率"))
    for name, d in sorted(s.items(), key=lambda kv: -kv[1]["cold_s"])[:30]:
        print("%-34s %5d %5d %6d %8.2f %5.0f%%"
              % (name, d["runs"], d["cached"], d["cold_n"],
                 d["cold_median"], d["cold_rate"] * 100))
    _u = sum(d.get("unknown", 0) for d in s.values())
    _total = sum(d.get("runs", 0) for d in s.values())
    if _u and _u == _total:
        # **全都不知道就别下结论**（R1458）：历史没有缓存字段时，"100% 冷跑"
        # 只是"100% 未知"的另一种写法。
        print("gate_heatmap: 历史里没有'是否命中缓存'字段 —— 只能看耗时，不能判冷跑率")
        print("gate_heatmap: 最慢的三道（按累计耗时）：%s"
              % "、".join("%s %.1fs" % (n, d["cold_s"])
                          for n, d in sorted(s.items(),
                                             key=lambda kv: -kv[1]["cold_s"])[:3]))
        return 0
    if _u:
        print("gate_heatmap: 注意 %d 行历史没有'是否命中缓存'字段 —— 冷跑率按'耗时'理解，不是命中率" % _u)
    always = [n for n, d in s.items() if d["runs"] >= 5 and d["cold_rate"] >= 0.8]
    if always:
        print("gate_heatmap: 常年冷跑（>=5 次、冷跑率>=80%%）：%s" % "、".join(always[:8]))
    else:
        print("gate_heatmap: 没有常年冷跑的门（≥5 次样本）")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
