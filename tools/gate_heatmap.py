# -*- coding: utf-8 -*-
"""门的热/冷画像（GH1–GH2）：哪道门一直在吃时间？

`check_all` 每轮往 `flow/gate-timing-history.jsonl` 追加一行：
`{"ts":…, "total_s":…, "scope_ran":N, "gates":{门:秒}, "cached":{门:bool}}`。
（`cached` 是 R1459 起才有的；老行没有它 —— 那时只能看耗时，不能判冷热。）

判据
----
    GH1 缺字段就说不知道：老行没有 `cached` ⇒ 计 unknown，**不算冷跑**
    GH2 全 unknown 时只报耗时：不打印"冷跑率"，因为那只是"未知"的另一种写法

用法
----
    python tools/gate_heatmap.py            # 人看的表
    python tools/gate_heatmap.py --json     # 机器可读
    python tools/gate_heatmap.py --selftest

退出码
------
    0 = 已输出画像（报表，不是判据）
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


def load(path=None, since=None):
    """摊平成 [{gate, seconds, cached: True|False|None}]。"""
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
                if not isinstance(gates, dict):
                    if "gate" in d:
                        rows.append({"gate": d["gate"],
                                     "seconds": float(d.get("seconds") or 0.0),
                                     "cached": d.get("cached")})
                    continue
                cmap = d.get("cached")
                for name, sec in gates.items():
                    if isinstance(cmap, dict) and name in cmap:
                        val = bool(cmap[name])
                    else:
                        val = None          # **老行没有命中信息 ⇒ 未知**
                    ts = str(d.get("ts") or "")
                    if since and ts[:10] < since:
                        continue
                    rows.append({"gate": name,
                                 "ts": ts,
                                 "seconds": float(sec or 0.0),
                                 "cached": val})
    except (IOError, OSError):
        return []
    return rows


def summarize(rows):
    """{门: {runs, cached, cold_n, unknown, cold_s, cold_median, cold_rate}}。"""
    out = {}
    for r in rows:
        name = r.get("gate") or "?"
        sec = float(r.get("seconds") or 0.0)
        hit = r.get("cached")
        d = out.setdefault(name, {"runs": 0, "cached": 0, "cold_n": 0,
                                  "unknown": 0, "cold_s": 0.0})
        d["runs"] += 1
        if hit is None:
            d["unknown"] += 1
            d["cold_s"] += sec
        elif hit:
            d["cached"] += 1
        else:
            d["cold_n"] += 1
            d["cold_s"] += sec
    for d in out.values():
        d["cold_median"] = (d["cold_s"] / d["cold_n"]) if d["cold_n"] else 0.0
        d["cold_rate"] = (d["cold_n"] / float(d["runs"])) if d["runs"] else 0.0
    return out


def selftest():
    good = bad = 0
    rows = [{"gate": "a", "seconds": 1.0, "cached": False},
            {"gate": "a", "seconds": 2.0, "cached": False},
            {"gate": "a", "seconds": 0.1, "cached": True},
            {"gate": "b", "seconds": 0.3, "cached": None}]
    s = summarize(rows)
    if s["a"]["cold_n"] == 2 and abs(s["a"]["cold_median"] - 1.5) < 1e-9:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 冷跑统计错：%r" % (s["a"],))
    if s["b"]["unknown"] == 1 and s["b"]["cold_n"] == 0:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 缺字段被算成冷跑：%r" % (s["b"],))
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
    since = ""
    if "--since" in argv:
        since = argv[argv.index("--since") + 1]
    rows = load(since=since)
    if "--compare" in argv:
        # **趋势**要能对照（R1473）：`--since` 只切一段，看不出"变好还是变坏"。
        cut = argv[argv.index("--compare") + 1]
        _all = load()
        now = summarize([r for r in _all if (r.get("ts") or "")[:10] >= cut])
        old = summarize([r for r in _all if (r.get("ts") or "")[:10] < cut])
        print("%-30s %9s %9s" % ("门", "切点前", "切点后"))
        names = sorted(now, key=lambda n: -now[n]["runs"])[:12]
        for n in names:
            print("%-30s %8.0f%% %8.0f%%" % (n,
                  old.get(n, {}).get("cold_rate", 0.0) * 100,
                  now[n]["cold_rate"] * 100))
        _u_old = sum(d["unknown"] for d in old.values())
        print("（切点 %s；前段缺命中信息 %d 行，0%% 只表示'不知道'，不是'没冷跑'）" % (cut, _u_old))
        return 0
        old = summarize(load(since=since))   # 对照也只取同一段（缺省=全部，仍含老行）
        # **此前段默认也走 --since**（R1474）：混入老格式会把冷跑率稀释成 1%，误导方向。
        print("%-32s %8s %8s" % ("门", "此前冷跑率", "此后"))
        names = sorted(now, key=lambda n: -now[n]["runs"])[:12]
        for n in names:
            print("%-32s %7.0f%% %7.0f%%" % (n,
                  old.get(n, {}).get("cold_rate", 0.0) * 100,
                  now[n]["cold_rate"] * 100))
        print("（对照切点：%s；此前含老格式行，仅作方向参考）" % cut)
        return 0
    if "--json" in argv:
        print(json.dumps({"n": len(rows), "rows": summarize(rows)},
                         ensure_ascii=False, indent=1))
        return 0
    if len(rows) < 2:
        print("gate_heatmap: 样本不足（%d 行）—— 多跑几轮 check_all 再看" % len(rows))
        return 0
    s = summarize(rows)
    unknown = sum(d["unknown"] for d in s.values())
    known = sum(d["cold_n"] + d["cached"] for d in s.values())
    if unknown and known == 0:
        # **全都不知道就别下结论**（GH1）：只按耗时排。
        print("gate_heatmap: 历史缺少命中信息（%d 行都是老格式）—— 只能看耗时，不判冷热"
              % unknown)
        for name, d in sorted(s.items(), key=lambda kv: -kv[1]["cold_s"])[:10]:
            print("  %-32s 累计 %6.1fs  ×%d" % (name, d["cold_s"], d["runs"]))
        return 0
    print("%-32s %5s %5s %5s %8s %6s" % ("门", "run", "hit", "cold", "中位s", "冷跑率"))
    for name, d in sorted(s.items(), key=lambda kv: -kv[1]["cold_s"])[:30]:
        print("%-32s %5d %5d %5d %8.2f %5.0f%%"
              % (name, d["runs"], d["cached"], d["cold_n"], d["cold_median"],
                 d["cold_rate"] * 100))
    if unknown:
        print("gate_heatmap: 另有 %d 行缺命中信息（老格式），未计入冷跑率" % unknown)
    always = [n for n, d in s.items()
              if d["runs"] >= 5 and d["cold_rate"] >= 0.8 and d["unknown"] == 0]
    if always:
        print("gate_heatmap: 常年冷跑（>=5 次、冷跑率>=80%%）：%s" % "、".join(always[:8]))
    else:
        print("gate_heatmap: 没有常年冷跑的门（要求 >=5 次且无未知行）")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
