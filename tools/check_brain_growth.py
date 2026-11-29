# -*- coding: utf-8 -*-
"""**大脑成长判据（BG1–BG9）**：让"记录"这件事不再依赖记性。

    python tools/check_brain_growth.py
    python tools/check_brain_growth.py --selftest

## 为什么需要这道门

`flow/failures.json` 是知识库，`brain.py growth` 能追加快照 —— 但**没有任何东西
会要求你去追加**。这个项目里"可选调用"的机制实际使用率曾是 0（R935 已踩过：
留痕写在 CLI 里，而真正的调用走函数）。

所以把它变成门：**没记快照就红、条数倒退就红、快照与知识库不一致就红。**

| 判据 | 拦什么 |
|---|---|
| **BG1** 快照文件存在且非空 | 换机器/清目录后悄悄失效 |
| **BG2** 条数单调不减 | 知识库被误删/回滚而无人发现 |
| **BG3** 最新快照 == 当前条数 | 加了条目却没记快照（机制空转） |
| **BG4** 咨询次数 > 0 | 知识库建了但**没人读过**（= 墓志铭） |
| **BG5** 见证覆盖率 100% | 有登记但没有"会变红的见证" |
| **BG6** 感知不许比事实旧 | 读数文件改过却没重跑 `brain senses` |
| **BG7** 每轮收尾必须留痕 | 加了条目却没跑 `round_close`（用户提过两次"你又忘了"） |
| **BG8** 未闭条目必须带日期 | 绕过 `record()` 直接写库 ⇒ 永远算不出"最老多久" |
| **BG9** 每轮必须带证据 | 只写「做完了」而没有证据指针（用户 2026-11-28 定的规范） |

BG3 是最关键的一条：它把"我加了 3 条错"和"机制记录了这次成长"绑在一起 ——
只做前者会被它抓住。

退出码：
    0 = BG1–BG9 全部成立
    1 = 成长机制失效（没记快照 / 条数倒退 / 快照落后 / 从未咨询 / 见证缺失 / 感知过期 / 轮次没留痕 / 未闭条目没日期）
    2 = 缺输入（flow/failures.json 或 flow/brain-growth.jsonl 不存在）
"""
import io
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REG = os.path.join(ROOT, "flow", "failures.json")
GROWTH = os.path.join(ROOT, "flow", "brain-growth.jsonl")
USAGE = os.path.join(ROOT, "flow", "brain-usage.jsonl")

ROW_SIGNATURE = "BG1–BG9"

#: **无日期未闭条目的登记上限**（R1294 棘轮）。
#: 历史 53 条 open 没有 `since`，且**不回填**（回填等于编日期）；
#: 新条目由 `brain.record()` 落日期，所以这个数只减不增 ——
#: 谁绕过 record 直接写库，它当场红。
KNOWN_UNDATED_OPEN = 53


def _open_age(entries):
    """委托 `brain.open_age()`；模块不可用返回 None（=「算不了」，不是 0）。"""
    try:
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import brain as _b
    except ImportError:
        return None
    return _b.open_age(entries=entries)


def _snaps(path=GROWTH):
    out = []
    if not os.path.isfile(path):
        return out
    for ln in io.open(path, encoding="utf-8"):
        ln = ln.strip()
        if not ln:
            continue
        try:
            out.append(json.loads(ln))
        except ValueError:
            continue
    return out


def _registry(path=REG):
    if not os.path.isfile(path):
        return []
    try:
        return json.load(io.open(path, encoding="utf-8"))["entries"]
    except (ValueError, KeyError, TypeError):
        return []


def _rel(p):
    """相对路径，**跨盘符时退回原路径**。

    `os.path.relpath` 在 Windows 上当两个路径不在同一盘（自证用 C:\\… 临时目录，
    而仓库在 E:）会抛 ValueError: path is on mount 'C:', start on mount 'E:'。
    门不该因为"报告一行路径"而崩掉。
    """
    try:
        return os.path.relpath(p, ROOT)
    except ValueError:
        return p


def audit(reg=REG, growth=GROWTH, usage=USAGE, check_senses=True):
    """返回问题列表；空 = 通过。路径可注入，便于自证。"""
    problems = []
    entries = _registry(reg)
    snaps = _snaps(growth)

    # BG1
    if not snaps:
        problems.append("BG1 没有成长快照（%s）—— 大脑没有被记录过"
                        % _rel(growth))
    # BG2
    for i in range(1, len(snaps)):
        if snaps[i].get("total", 0) < snaps[i - 1].get("total", 0):
            problems.append("BG2 条数倒退：第 %d 次快照 %s -> 第 %d 次 %s"
                            % (i, snaps[i - 1].get("total"), i + 1,
                               snaps[i].get("total")))
            break
    # BG3
    if snaps and entries:
        last = snaps[-1].get("total")
        if last != len(entries):
            problems.append(
                "BG3 快照与知识库不一致：最新快照 %s 条，而 failures.json 有 %d 条"
                " —— 加了条目却没记快照（机制空转）" % (last, len(entries)))
    # BG4
    n_usage = 0
    if os.path.isfile(usage):
        n_usage = sum(1 for ln in io.open(usage, encoding="utf-8") if ln.strip())
    # ⚠ 不用海象运算符：本仓承诺 Python 3.6.5（check_py36_clean 会红）
    snap_usage = snaps[-1].get("usage") if snaps else 0
    if snap_usage and n_usage and n_usage < snap_usage:
        problems.append("BG4 咨询次数倒退：快照记 %d 次，实际 %d 条"
                        % (snap_usage, n_usage))
    if n_usage == 0:
        problems.append("BG4 大脑从未被咨询过（%s 为空）—— 知识库没人读等于墓志铭"
                        % _rel(usage))
    # BG5
    missing = [e.get("id") for e in entries
               if not (e.get("witness") or "").strip()
               or not os.path.exists(os.path.join(
                   ROOT, (e.get("witness") or "").strip()))]
    if missing:
        problems.append("BG5 %d 条没有成立的见证：%r" % (len(missing), missing[:4]))
    # BG7：**每轮收尾必须留痕**（用户提过两次"你又忘了"）。
    # 判据：flow/rounds.jsonl 最后一条的 entries == 当前条数，且带
    # goal/result 与脑状态三段。不跑 round_close → 库变了而记录没变 → 红。
    rp = os.path.join(ROOT, "flow", "rounds.jsonl")
    if check_senses:                       # 自证用临时目录，跳过真实路径检查
        last = None
        if os.path.isfile(rp):
            for ln in io.open(rp, encoding="utf-8"):
                ln = ln.strip()
                if not ln:
                    continue
                try:
                    last = json.loads(ln)
                except ValueError:
                    continue
        if last is None:
            problems.append("BG7 没有轮次记录（%s）—— 收尾必须跑 "
                            "tools/round_close.py" % _rel(rp))
        else:
            if entries and last.get("entries") != len(entries):
                problems.append(
                    "BG7 轮次记录落后：最后一条记 %s 条，实际 %d 条 —— "
                    "加了条目却没跑 round_close" % (last.get("entries"),
                                                   len(entries)))
            for k in ("goal", "result"):
                if not (last.get(k) or "").strip():
                    problems.append("BG7 轮次记录缺 %s（记了什么必须能读出来）" % k)
            br = last.get("brief") or {}
            if not all((br.get(k) or "").strip()
                       for k in ("senses", "knowledge", "growth")):
                problems.append("BG7 轮次记录里没有完整的脑状态三段"
                                "（感知/知识/成长）")

    # BG6：**感知不许比事实旧**。知识库管"以前踩过什么"，感知管"现在什么状态"；
    # 读数文件改过却没重跑 `brain senses`，小脑就会拿旧感觉做判断。
    if check_senses:
        try:
            sys.path.insert(0, os.path.join(ROOT, "tools"))
            import brain as _b
            stale = _b.stale_senses()
        except Exception as e:                   # noqa: BLE001
            stale = ["感知模块不可用：%s" % e]
        if stale:
            problems.append("BG6 " + stale[0])
    # BG8：**未闭条目的日期棘轮**（R1294）。
    #
    # 历史 53 条 open 没有 since，且**不回填**；新条目由 record() 落日期，
    # 所以「无日期」只能减少。超过登记上限 ⇒ 有人绕过 record 写库。
    _age = _open_age(entries)
    if _age is None:
        problems.append("BG8 算不出未闭年龄（tools/brain.py 的 open_age 不可用）")
    elif _age["undated"] > KNOWN_UNDATED_OPEN:
        problems.append(
            "BG8 有 %d 条未闭条目没有登记日期（上限 %d）—— "
            "新条目必须带 since；历史缺失单独报，不许回填"
            % (_age["undated"], KNOWN_UNDATED_OPEN))
    # BG9（R1319，用户定的规范）：**每轮必须带证据指针**。
    # 只写「做完了」而没有证据，等于把"可核对"退化成"信任"。老轮次不追溯，
    # 从本轮开始 —— 所以只看**最后一条**轮次记录（棘轮从今天起）。
    # 自证里 `last` 可能是合成样本（不是 dict）—— 那种情况不判 BG9（不是真实轮次）。
    if isinstance(last, dict):
        _last = last
        # 棘轮（R1322）：不只看最后一轮，而是**最近 3 轮**都要带证据。
        # 老轮次不追溯 —— 只取"带 evidence 键的那些"里的最后 3 条。
        _rp = os.path.join(ROOT, "flow", "rounds.jsonl")
        _recs = []
        if os.path.isfile(_rp):
            for _ln in io.open(_rp, encoding="utf-8", errors="replace"):
                if _ln.strip():
                    try:
                        _recs.append(json.loads(_ln))
                    except ValueError:
                        continue
        _with = [r for r in _recs if isinstance(r, dict) and "evidence" in r][-3:]
        for _r in (_with or [_last]):
            if not (_r.get("evidence") or []):
                problems.append("BG9 轮次 %r 没有证据指针（--evidence）—— "
                                "「做完了」必须能指到东西" % (_r.get("ts"),))
                break
        if ((_last.get("lessons_added") or 0) <= 0
                and not _last.get("no_lessons")):
            problems.append("BG9 最近一轮既没有新教训，也没有显式声明 "
                            "`no_lessons` —— 分不清是「没有」还是「忘了」")
    return problems


def _selftest():
    """**双向自证**：好样本通过、坏样本必须红（只验前者等于没验）。"""
    import tempfile

    bad = good = 0
    d = tempfile.mkdtemp(prefix="bg-probe-")
    try:
        reg = os.path.join(d, "f.json")
        gro = os.path.join(d, "g.jsonl")
        use = os.path.join(d, "u.jsonl")

        def _entry(i):
            return {"id": "F%03d" % i, "title": "t", "symptom": "s",
                    "root_cause": "r", "rule": "u",
                    "witness": "tools/check_brain_growth.py",
                    "status": "fixed", "commit": "x"}

        def _setup(n, snaps, usage_lines=1):
            io.open(reg, "w", encoding="utf-8", newline="\n").write(
                json.dumps({"version": 1,
                            "entries": [_entry(i + 1) for i in range(n)]}))
            io.open(gro, "w", encoding="utf-8", newline="\n").write(
                "".join(json.dumps(s) + "\n" for s in snaps))
            io.open(use, "w", encoding="utf-8", newline="\n").write(
                "".join("{}\n" for _ in range(usage_lines)))

        # ① 干净：3 条、两次快照递增、咨询 2 次
        _setup(3, [{"total": 2, "usage": 1}, {"total": 3, "usage": 2}], 2)
        probs = audit(reg, gro, use, check_senses=False)
        if not probs:
            good += 1
        else:
            bad += 1
            print("  [selftest] 干净样本被误伤：%r" % probs[:2])

        # ② 快照与知识库不一致 → BG3 必红
        _setup(3, [{"total": 2, "usage": 2}], 2)
        if any("BG3" in p for p in audit(reg, gro, use, check_senses=False)):
            good += 1
        else:
            bad += 1
            print("  [selftest] 快照落后没红")

        # ③ 条数倒退 → BG2 必红
        _setup(3, [{"total": 5, "usage": 1}, {"total": 3, "usage": 2}], 2)
        if any("BG2" in p for p in audit(reg, gro, use, check_senses=False)):
            good += 1
        else:
            bad += 1
            print("  [selftest] 条数倒退没红")

        # ④ 从未咨询 → BG4 必红
        _setup(3, [{"total": 3, "usage": 0}], 0)
        if any("BG4" in p for p in audit(reg, gro, use, check_senses=False)):
            good += 1
        else:
            bad += 1
            print("  [selftest] 零咨询没红")

        # ⑤ BG8 棘轮两侧：未日期条数 ≤ 上限 ⇒ 绿；超一条 ⇒ 红
        def _open_entries(n, dated):
            out = []
            for i in range(n):
                e = {"id": "F%03d" % (i + 1), "title": "t", "symptom": "s",
                     "root_cause": "r", "rule": "u",
                     "witness": "tools/check_brain_growth.py",
                     "status": "open", "commit": ""}
                if i < dated:
                    e["since"] = "2026-11-01"
                out.append(e)
            return out

        for _n, _dated, _want_red, _w in (
                (3, 3, False, "三条都有日期"),
                (KNOWN_UNDATED_OPEN + 1, 0, True, "无日期超上限")):
            io.open(reg, "w", encoding="utf-8", newline="\n").write(
                json.dumps({"version": 1,
                            "entries": _open_entries(_n, _dated)}))
            io.open(gro, "w", encoding="utf-8", newline="\n").write(
                json.dumps({"total": _n, "usage": 2}) + "\n")
            io.open(use, "w", encoding="utf-8", newline="\n").write("{}\n")
            _hit = any("BG8" in p
                       for p in audit(reg, gro, use, check_senses=False))
            if _hit == _want_red:
                good += 1
            else:
                bad += 1
                print("  [selftest] BG8 样本「%s」判反" % _w)
    finally:
        import shutil
        shutil.rmtree(d, ignore_errors=True)
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    if "--selftest" in sys.argv:
        return _selftest()
    # 缺输入（知识库/快照文件都不在）→ 2；机制失效 → 1
    if not os.path.isfile(REG) and not os.path.isfile(GROWTH):
        print("check_brain_growth: 缺输入（%s 与 %s 都不存在）" % (REG, GROWTH))
        return 2
    problems = audit()
    if problems:
        for p in problems:
            print("- %s" % p)
        print("check_brain_growth: %d 处问题（%s）" % (len(problems), ROW_SIGNATURE))
        return 1
    s = _snaps()[-1]
    _a = _open_age(_registry()) or {}
    print("check_brain_growth: OK（%s 全绿：%d 条、见证 100%%、咨询 %d 次、"
          "快照 %d 次；未闭 %d 条，有日期 %d / 无日期 %d≤%d）"
          % (ROW_SIGNATURE, s.get("total", 0), s.get("usage", 0),
             len(_snaps()), _a.get("open", 0), _a.get("dated", 0),
             _a.get("undated", 0), KNOWN_UNDATED_OPEN))
    return 0


if __name__ == "__main__":
    sys.exit(main())
