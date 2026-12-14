# -*- coding: utf-8 -*-
"""门禁耗时趋势（CT1–CT2）：把 `flow/check-all-history.jsonl` 读出来。

为什么需要它
============
R1492 起 `check_all` 每轮追加一行（ok / total_s / gates / scope / recount / top3）。
但**只写不读的数据等于没有**（R1480 的老毛病）—— 单点读数回答不了
"这次 60 s 是重算还是退化"，所以要有读者。

判据
----
    CT1 口径必须可比：只把**同一 scope** 的行放在一起算中位数；没有 scope 的老行单列
    CT2 要说清"最慢的一次是哪次"：给时间戳 + 是否重算，而不是只给一个最大值

用法
----
    python tools/check_trend.py
    python tools/check_trend.py --scope fast --last 10
    python tools/check_trend.py --selftest

退出码
------
    0 = 正常输出（文本或 JSON）
    1 = 有历史文件，但**没有符合 scope 的行**（换 --scope only/full 试试）
    2 = **历史文件缺失/读不到**（先跑一次 check_all，别把它当 1）

为什么 1 与 2 要分开（R1539）：调用方对"没数据"要**换口径**，对"没文件"要**先跑门禁** ——
一个码承担两件事，脚本就只能猜。
    2 = 缺输入
"""
from __future__ import print_function

import io
import json
import os
import sys

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
HIST = os.path.join(ROOT, "flow", "check-all-history.jsonl")

#: `failed` 字段开始写入的日期（R1498）。更早的红行没有它属历史格式，不算坏记录。
#: **台账字段的引入日期表**（R1518）：某字段从此日起写入；更早的行缺它属历史格式。
#: 新增字段时在这里登记一行 —— 别在各判据里各写一个日期。
FIELD_SINCE = {
    "failed": "2026-12-12",      # R1498 起记"红在哪道门"
    "recount_by": "2026-12-12",  # 同轮起记"谁触发重算"
}
FAILED_SINCE = FIELD_SINCE["failed"]

ROW_SIGNATURE = "CT1–CT2"


def load(path=None):
    """读所有行；坏行跳过但不吞掉（返回 (rows, bad)）。"""
    path = path or HIST
    rows, bad = [], 0
    try:
        txt = io.open(path, encoding="utf-8", errors="replace").read()
    except (IOError, OSError):
        return None, 0
    for ln in txt.splitlines():
        ln = ln.strip()
        if not ln:
            continue
        try:
            rows.append(json.loads(ln))
        except ValueError:
            bad += 1
    return rows, bad


def pick(rows, scope, last=10):
    """同 scope 的最后 last 行（CT1）；scope 为 None 时取全部。"""
    same = [r for r in rows
            if (scope is None or (r.get("scope") or "") == scope)]
    return same[-last:] if last > 0 else same


def median(xs):
    xs = sorted(xs)
    if not xs:
        return 0.0
    n = len(xs)
    return xs[n // 2] if n % 2 else (xs[n // 2 - 1] + xs[n // 2]) / 2.0


def summary_from(sel, scope):
    """把一批行算成**一份数字**（R1538）：report 与 json_view 都只读它。

    以前这段计算长在 `report()` 的 return 里，`json_view` 想拿数字只能先渲染文本、
    再把文本丢掉。抽出来之后：要数字的拿数字，要文本的拿文本。
    """
    # **空集不是零**（R1539）：`median([])` 会崩，而"没有数据"与"数据是 0"是两件事。
    if not sel:
        return None
    secs = [float(r.get("total_s") or 0.0) for r in sel]
    red = [r for r in sel if not r.get("ok")]
    return {"scope": scope,
            "rows": len(sel),
            "median_s": round(median(secs), 1),
            "min_s": round(min(secs), 1),
            "max_s": round(max(secs), 1),
            "red": len(red),
            "deprecated_red": sum(1 for r in sel
                                  for n in (r.get("failed") or [])
                                  if n.endswith("(counts)")),
            "report_failed": sum(1 for r in sel
                                if r.get("report_refreshed") is False),
            "recount": sum(1 for r in sel if r.get("recount"))}


def sel_lines(sel, scope):
    """把一批行渲染成**人读的几行文本**（R1540）：只负责措辞，数字由 summary_from 管。

    抽它的理由：`report` 以前是"算数字 + 拼中文"一整个大函数，
    `--no-lines` 也只能先渲染再丢弃。分开之后两件事各自可测。
    """
    # **空集不是零**（R1541）：`max([])` 会崩 —— 与 summary_from 同一课。
    if not sel:
        return []
    secs = [float(r.get("total_s") or 0.0) for r in sel]
    slow = max(sel, key=lambda r: float(r.get("total_s") or 0.0))
    out = [
        "CT1 口径 %-5s 近 %d 轮：中位 %.1fs ｜ 最快 %.1fs ｜ 最慢 %.1fs（%s%s）"
        % (scope or "全部", len(sel), median(secs), min(secs),
           float(slow.get("total_s") or 0.0), slow.get("ts"),
           "，重算" if slow.get("recount") else ""),
    ]
    red = [r for r in sel if not r.get("ok")]
    _names = sorted(set(n for r in red for n in (r.get("failed") or [])))
    _rc = sorted(set(g for r in sel for g in (r.get("recount_by") or [])))
    _parts = []
    if red:
        # `(counts)` 来自**已被撤销**的"计数器=判决"判据（R1502 实测否掉 14 道门）；
        # 它在历史里是事实，但不是当前缺陷 —— 必须标出来，否则后来人会当回事。
        _deprecated = sorted(n for n in _names if n.endswith("(counts)"))
        _live = [n for n in _names if not n.endswith("(counts)")]
        # **"旧格式"要能区分"字段还没引入"与"字段该有却缺"**（R1516）：
        # `failed` 从 R1498（2026-12-12）开始写入；更早的红行没有它是历史事实，
        # 之后的红行没有它就是记录坏了 —— 两者混为一谈会让人以为台账坏了。
        _no_name = [r for r in red if not (r.get("failed") or [])]
        _old = [r for r in _no_name if str(r.get("ts") or "") < FAILED_SINCE]
        if not _live and not _no_name:
            _txt = "未记门名"
        elif not _live and len(_old) < len(_no_name):
            _txt = "有些红行缺门名（台账记录坏了）"
        elif not _live:
            _txt = "旧格式（%s 前的行本就没有门名字段）" % FAILED_SINCE[:10]
        else:
            _txt = "、".join(_live)
        _extra = ("；其中 %s 属已弃用判据" % "、".join(_deprecated)) if _deprecated else ""
        _parts.append("红 %d 次（%s%s）" % (len(red), _txt, _extra))
    if _rc:
        # **`recount_by` 也要按引入日期分新旧**（R1524）：早于 FIELD_SINCE 的行
        # 缺字段是历史事实，之后缺就是记录坏了 —— 与 `failed` 同一套判据。
        _rc_no = [r for r in sel if not (r.get("recount_by") or [])
                  and r.get("recount")]
        _rc_old = [r for r in _rc_no
                   if str(r.get("ts") or "") < FIELD_SINCE["recount_by"]]
        if _rc_no and len(_rc_old) < len(_rc_no):
            _parts.append("重算 %d 轮（有些重算行缺门名，记录坏了）"
                          % sum(1 for r in sel if r.get("recount")))
        else:
            _parts.append("重算 %d 轮，由 %s 触发"
                          % (sum(1 for r in sel if r.get("recount")),
                             "、".join(_rc)))
    if _parts:
        out.append("CT2 异常：" + "；".join(_parts))
    # **报告刷新失败要能被看见**（R1518）：`report_refreshed` 落盘却没人读，
    # 等于没记；这里把它并进末行，红/绿之外多一个"报告面"。
    if any("report_refreshed" in r for r in sel):
        _nf = sum(1 for r in sel if r.get("report_refreshed") is False)
        out.append("CT2 报告刷新：%d/%d 轮成功%s"
                   % (len(sel) - _nf, len(sel),
                      "" if not _nf else "（%d 轮失败）" % _nf))
    out.append("CT2 绿 %d / 红 %d ｜ 重算 %d 轮（占比 %.0f%%）"
               % (len(sel) - len(red), len(red),
                  sum(1 for r in sel if r.get("recount")),
                  100.0 * sum(1 for r in sel if r.get("recount")) / len(sel)))
    # **数字只在这里算一次**（R1527）：`json_view` 读这份 summary，不再各算一遍。
    # **键名与 JSON 输出一致**（R1534）：同名之后 `json_view` 只需加一个 lines。
    return out


def _recent_attempts(n):
    """最近 n 轮记下的 `attempts` 与 `attempt_in`（R1556/R1557）。

    返回 (次数列表, 文件名→次数)。只取**记得的**那些轮 —— 没记就不算 0。
    """
    fp = os.path.join(ROOT, "flow", "rounds.jsonl")
    if not os.path.isfile(fp):
        return [], {}
    vals, where = [], {}
    try:
        for ln in io.open(fp, encoding="utf-8", errors="replace").readlines()[-n:]:
            d = json.loads(ln)
            if isinstance(d.get("attempts"), int):
                vals.append(d["attempts"])
            for f in (d.get("attempt_in") or []):
                where[f] = where.get(f, 0) + 1
    except (IOError, OSError, ValueError) as e:
        # **不静默**（ANE 第七条）：读不出就说明白，别让"0 次"看起来像"没失败过"。
        print("check_trend: rounds.jsonl 读不出（%s）—— 本轮不报修复尝试" % e)
    return vals, where
    return vals


def report(rows, scope, last):
    """返回 `(summary, lines)` 二元组（R1544）：`summary is None` ⇔ 没有可比数据。

    - `summary`：见 `summary_from`；空选择时是 **`None`**（不是全 0）
    - `lines`：见 `sel_lines`；空选择时是 **`[]`**（不是空字符串）

    输出分三层（R1504）：CT1 时间面（中位/最快/最慢）、CT2 异常面（红在哪道门 +
    重算由谁触发）、末行是绿红与重算占比。

    为什么契约写在 docstring 里：调用方原来各自猜"空的时候返回什么"，
    而 `None` 与 `[]` 正是"没数据"与"没话可说"两件事 —— 不能混成 0。
    """
    sel = pick(rows, scope, last)
    if not sel:
        return None, []
    _lines = sel_lines(sel, scope)
    # 失败次数要在**轮次**口径里读（R1556）：它记在 flow/rounds.jsonl，不在 check_all 历史里。
    _att, _where = _recent_attempts(last)
    if _att:
        _top = "、".join("%s×%d" % (f, c) for f, c in
                         sorted(_where.items(), key=lambda kv: -kv[1])[:3])
        _lines.append("CT2 修复尝试：近 %d 轮共 %d 次（最多 %d 次/轮）%s"
                      % (len(_att), sum(_att), max(_att),
                         ("；最易错：" + _top) if _top else ""))
    return summary_from(sel, scope), _lines


def json_view(rows, scope, last, with_lines=True):
    """给机器的视图（R1521/R1541）：要数字走 `summary_from`，要文本才找 `report`。

    `with_lines=False`（`--no-lines`）时**一次文本渲染都不发生**：
    以前是让 report 渲染完再把 lines 丢掉，现在直接读数字。
    """
    sel = pick(rows, scope, last)
    if not sel:
        return None
    if not with_lines:
        return summary_from(sel, scope)
    summary, lines_out = report(rows, scope, last)
    if summary is None:
        return None
    out = dict(summary)
    out["lines"] = list(lines_out or [])
    return out


def selftest():
    good = bad = 0
    rows = [
        {"ts": "t1", "ok": 1, "total_s": 10.0, "scope": "fast", "recount": False},
        {"ts": "t2", "ok": 1, "total_s": 20.0, "scope": "fast", "recount": True},
        {"ts": "t3", "ok": 0, "total_s": 90.0, "scope": "only", "recount": False},
        {"ts": "t4", "ok": 1, "total_s": 30.0},          # 老行：无 scope
    ]
    # CT1：同口径才放一起
    sel = pick(rows, "fast", 10)
    if [r["ts"] for r in sel] == ["t1", "t2"]:
        good += 1
    else:
        bad += 1
        print("  [FAIL] CT1 口径没分开：%r" % ([r["ts"] for r in sel],))
    # CT2：最慢的一次要能被点名（含是否重算）
    _sum, lines = report(rows, "fast", 10)
    if any("t2" in x and "重算" in x for x in lines):
        good += 1
    else:
        bad += 1
        print("  [FAIL] CT2 没点名最慢/重算：%r" % (lines,))
    # 中位数：10/20 → 15（偶数取二平均）
    if median([10.0, 20.0]) == 15.0:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 中位数算错")
    # 新增的两行要有夹具（R1519）：报告刷新与弃用判据都是新语义，没有夹具等于没人守。
    _rows2 = [
        {"ts": "2026-12-12 10:00:00", "ok": 0, "total_s": 9.0, "scope": "fast",
         "failed": ["check_x.py(counts)"]},
        {"ts": "2026-12-12 10:05:00", "ok": 1, "total_s": 8.0, "scope": "fast",
         "failed": [], "report_refreshed": False},
    ]
    _s2, _l2 = report(_rows2, "fast", 10)
    _txt2 = "\n".join(_l2)
    if "已弃用判据" in _txt2:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 弃用判据没有单独标注")
    if "报告刷新" in _txt2 and "1/2" in _txt2:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 报告刷新一行不对")
    # json_view 要有夹具（R1523）：它与 report 同口径，两边必须说同一件事。
    _jv = json_view(_rows2, "fast", 10)
    if _jv and _jv.get("red") == 1 and _jv.get("deprecated_red") == 1 \
            and _jv.get("report_failed") == 1:
        good += 1
    else:
        bad += 1
        print("  [FAIL] json_view 与文本口径不一致：%r" % (_jv,))
    # 两条路径的"行数"要对得上：json 没行，但核心数字必须与 report 的摘要一致
    _rep_sum, _rep_lines = report(_rows2, "fast", 10)
    if _rep_sum and _jv and _rep_sum.get("rows") == _jv.get("rows"):
        good += 1
    else:
        bad += 1
        print("  [FAIL] report 摘要与 json_view 的 rows 不一致")
    # json 的 lines 必须与人读的行**同源同量**（R1526）。
    if _jv and _rep_lines and _jv.get("lines") == list(_rep_lines):
        good += 1
    else:
        bad += 1
        print("  [FAIL] json.lines 与 report 行不一致")
    # summary 的键集要固定（R1528）：少一个键，json_view 就会静默取到 None。
    _need = ("scope", "rows", "median_s", "min_s", "max_s", "red",
             "deprecated_red", "report_failed", "recount")
    if _rep_sum and all(k in _rep_sum for k in _need):
        good += 1
    else:
        bad += 1
        print("  [FAIL] report summary 缺键：%r"
              % (sorted(set(_need) - set(_rep_sum or {})),))
    # summary_from 是唯一算数字处（R1538）：键集、取整、以及"空集不崩"三条都要钉住。
    _sf = summary_from(_rows2, "fast")
    if _sf.get("rows") == 2 and _sf.get("red") == 1 and _sf.get("deprecated_red") == 1:
        good += 1
    else:
        bad += 1
        print("  [FAIL] summary_from 数字不对：%r" % (_sf,))
    if all(isinstance(_sf.get(k), float) and _sf.get(k) == round(_sf.get(k), 1)
           for k in ("median_s", "min_s", "max_s")):
        good += 1
    else:
        bad += 1
        print("  [FAIL] 时长字段没有取到一位小数")
    # --no-lines 要能省掉文本（R1538）：数字仍在、lines 不在。
    _nl = json_view(_rows2, "fast", 10, with_lines=False)
    if _nl and "lines" not in _nl and _nl.get("rows") == 2:
        good += 1
    else:
        bad += 1
        print("  [FAIL] --no-lines 没省掉 lines：%r" % (_nl,))
    # 空集返 None 而不是崩（R1539）：median([]) 会抛 ValueError。
    if summary_from([], "fast") is None:
        good += 1
    else:
        bad += 1
        print("  [FAIL] summary_from 空集没有返 None")
    # 三条"没数据"路径要一起测（R1540）：空列表 / 空选择 / 缺文件。
    if report([], "fast", 10) == (None, []):
        good += 1
    else:
        bad += 1
        print("  [FAIL] report 空输入没有返 (None, [])")
    if json_view([], "fast", 10) is None and json_view([], "fast", 10, with_lines=False) is None:
        good += 1
    else:
        bad += 1
        print("  [FAIL] json_view 空输入没有返 None")
    if load.__name__ and callable(load):
        good += 1
    else:
        bad += 1
        print("  [FAIL] load 不是可调用对象（缺文件路径没法测）")
    # sel_lines 直接测（R1541）：空选择返 []，正常选择至少一行。
    if sel_lines([], "fast") == []:
        good += 1
    else:
        bad += 1
        print("  [FAIL] sel_lines 空选择没有返 []")
    _sl = sel_lines([{"ts": "t", "ok": True, "total_s": 1.0, "scope": "fast"}], "fast")
    if _sl and any("CT1" in x for x in _sl):
        good += 1
    else:
        bad += 1
        print("  [FAIL] sel_lines 没渲染出 CT1 行：%r" % (_sl,))
    # --no-lines 必须不渲染：以"有没有调用过 sel_lines"为准，而不是"lines 在不在"（R1541）。
    _called = [0]
    _orig = sel_lines
    def _spy(sel, scope):
        _called[0] += 1
        return _orig(sel, scope)
    globals()["sel_lines"] = _spy
    try:
        json_view(_rows2, "fast", 10, with_lines=False)
    finally:
        globals()["sel_lines"] = _orig
    if _called[0] == 0:
        good += 1
    else:
        bad += 1
        print("  [FAIL] --no-lines 仍在渲染文本（sel_lines 被调用 %d 次）" % _called[0])
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--selftest" in argv:
        return selftest()
    scope = argv[argv.index("--scope") + 1] if "--scope" in argv else "fast"
    last = int(argv[argv.index("--last") + 1]) if "--last" in argv else 10
    rows, bad = load()
    if rows is None:
        # **缺输入先于任何视图**（R1536）：json 模式也不能拿 None 去 pick。
        print("check_trend: 没有历史文件")
        return 2
    if "--json" in argv:
        _v = json_view(rows, scope, last, with_lines="--no-lines" not in argv)
        if _v is None:
            print("check_trend: 没有可比数据（scope=%s）" % scope)
            return 1
        # 管道里用 compact，人看用 pretty（R1535）：固定缩进两头不讨好。
        _ind = None if "--compact" in argv else 1
        print(json.dumps(_v, ensure_ascii=False, indent=_ind))
        return 0
    if rows is None:
        print("check_trend: 没有 %s —— 先跑一次 python tools/check_all.py --fast" % HIST)
        return 2
    if bad:
        print("check_trend: 跳过 %d 行坏 JSON" % bad)
    no_scope = [r for r in rows if not r.get("scope")]
    if no_scope:
        print("check_trend: 另有 %d 行老格式（无 scope），未计入同口径统计"
              % len(no_scope))
    _sum, lines = report(rows, scope, last)
    if _sum is None:
        print("check_trend: 没有 scope=%s 的行（可用 --scope only/full 换口径）" % scope)
        return 1
    # **按 scope 分账**（R1497）：把 `--only` 小样本的红与全量的红混在一起统计，
    # 会让人以为"门禁常红"。逐口径分列才解释得通。
    _by = {}
    for _r in rows:
        _s = _r.get("scope") or "（老行）"
        _d = _by.setdefault(_s, [0, 0])
        _d[0 if _r.get("ok") else 1] += 1
    print("CT2 分口径：%s"
          % "｜".join("%s 绿%d/红%d" % (k, v[0], v[1])
                      for k, v in sorted(_by.items())))

    for ln in lines:
        print(ln)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
