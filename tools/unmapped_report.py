# -*- coding: utf-8 -*-
"""未映射分类报告（UM1–UM2）：把"2.6% 没进映射"说成人能行动的话。

来由
====
`stress_fullflow` 压测 100 万行时只报一个数（`unmapped: 26314`），没人知道
"那是哪些语法"。其实它已经把分类记进了 `flow/stress-fullflow.json` 的
`unmapped_kinds` —— **只是没人读**。这个工具就是那个读者。

判据
----
    UM1 有数才算：没跑过压测 / 文件里没有 `unmapped_kinds` ⇒ 明说"无数据"，不臆造
    UM2 合计要对得上：各类相加必须等于 `counts.unmapped`，对不上就是记录坏了

用法
----
    python tools/unmapped_report.py
    python tools/unmapped_report.py --json
    python tools/unmapped_report.py --selftest

退出码
------
    0 = 已输出（或无数据但如实说明）
    1 = 记录自相矛盾（UM2）
    2 = 缺输入（文件不存在）
"""
from __future__ import print_function

import io
import json
import os
import sys

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
SRC = os.path.join(ROOT, "flow", "stress-fullflow.json")

ROW_SIGNATURE = "UM1–UM2"

#: 已知分类的白话解释（新增分类应在这里补一行，否则会显示"（未收录说明）"）。
GLOSS_FILE = os.path.join(ROOT, "flow", "unmapped-gloss.json")


def gloss():
    """分类 → {text, class}（**数据文件**，R1482/R1484）。"""
    try:
        d = json.loads(io.open(GLOSS_FILE, encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        return {}
    k = d.get("kinds")
    return k if isinstance(k, dict) else {}


POLICY = os.path.join(ROOT, "translate", "check.py")


KIND_SRC = os.path.join(ROOT, "translate", "mir.py")


def advice_keys():
    """`translate/check.py` 的 `ADVICE` 键集（R1489）：分类的第二份清单。

    为什么单独立一条：`ADVICE` 给"分类 → 可行动建议"，而 `KIND_NAMES` 给
    "有哪些分类"。**两份清单必然漂**，所以要能比对。
    """
    try:
        import ast
        tree = ast.parse(io.open(POLICY, encoding="utf-8").read())
    except (IOError, OSError, SyntaxError):
        return None
    for node in tree.body:
        if isinstance(node, ast.Assign):
            for t in node.targets:
                if getattr(t, "id", "") == "ADVICE":
                    try:
                        return set(ast.literal_eval(node.value))
                    except (ValueError, SyntaxError):
                        return None
    return None


def kind_names():
    """真实分类名（R1488）：**优先读 `mir.py` 的 `KIND_NAMES` 字面量**。

    为什么不再靠正则：`("strlit", _has_string_literal)` 这种函数引用写法
    会漏（R1487 实测），而字面量元组可以用 `ast.literal_eval` 稳定读出。
    产品侧有 assert 保证 `KIND_NAMES == _KIND_RULES` 的投影。
    """
    try:
        import ast
        tree = ast.parse(io.open(KIND_SRC, encoding="utf-8").read())
    except (IOError, OSError, SyntaxError):
        return None
    for node in tree.body:
        if isinstance(node, ast.Assign):
            for t in node.targets:
                if getattr(t, "id", "") == "KIND_NAMES":
                    try:
                        return set(ast.literal_eval(node.value))
                    except (ValueError, SyntaxError):
                        return None
    return None


def policy_boundary():
    """从 `translate/check.py` 读 `_BOUNDARY_KINDS`（R1486）。

    为什么不 import：`translate` 是产品代码，导入会拉起整条前端；这里只需要
    那**一个集合**，AST 读常量最稳。找不到就返回 None（判"查不到"，不是"空"）。
    """
    try:
        import ast
        tree = ast.parse(io.open(POLICY, encoding="utf-8").read())
    except (IOError, OSError, SyntaxError):
        return None
    for node in tree.body:
        if isinstance(node, ast.Assign):
            for t in node.targets:
                if getattr(t, "id", "") == "_BOUNDARY_KINDS":
                    try:
                        return set(ast.literal_eval(node.value))
                    except (ValueError, SyntaxError):
                        return None
    return None


def summarize(doc):
    """返回 (total_from_counts, {kind: n}, warnings)。"""
    big = (doc or {}).get("big") or {}
    counts = big.get("counts") or {}
    kinds = big.get("unmapped_kinds") or {}
    warn = []
    tot = counts.get("unmapped")
    s = sum(int(v or 0) for v in kinds.values())
    if tot is not None and s != tot:
        warn.append("UM2 分类合计 %d ≠ counts.unmapped %d —— 记录坏了" % (s, tot))
    return (tot if tot is not None else s), kinds, warn


def selftest():
    import shutil
    import tempfile
    good = bad = 0
    doc = {"big": {"counts": {"unmapped": 30},
                   "unmapped_kinds": {"cell": 20, "strlit": 10}}}
    tot, kinds, warn = summarize(doc)
    if tot == 30 and not warn and sum(kinds.values()) == 30:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 好样本判错：%r %r" % (tot, warn))
    doc2 = {"big": {"counts": {"unmapped": 31},
                    "unmapped_kinds": {"cell": 20, "strlit": 10}}}
    if any("UM2" in x for x in summarize(doc2)[2]):
        good += 1
    else:
        bad += 1
        print("  [FAIL] 合计不一致没被抓到")
    # UM4/UM5：把 policy / mir 指向临时文件，两向各验一次
    tmp = tempfile.mkdtemp(prefix="um_")
    saved = (globals()["POLICY"], globals()["KIND_SRC"], globals()["GLOSS_FILE"])
    try:
        pth = os.path.join(tmp, "check.py")
        io.open(pth, "w", encoding="utf-8").write('_BOUNDARY_KINDS = {"strlit"}\n')
        mt = os.path.join(tmp, "mir.py")
        io.open(mt, "w", encoding="utf-8").write('KIND_NAMES = ("cell", "strlit")\n')
        gl = os.path.join(tmp, "gloss.json")
        io.open(gl, "w", encoding="utf-8").write(json.dumps(
            {"kinds": {"cell": {"text": "", "class": "rewritable"},
                      "strlit": {"text": "", "class": "boundary"}}}))
        globals()["POLICY"], globals()["KIND_SRC"], globals()["GLOSS_FILE"] = pth, mt, gl
        if policy_boundary() == {"strlit"} and kind_names() == {"cell", "strlit"}:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 读不出 policy/kind：%r %r" % (policy_boundary(), kind_names()))
        # 造一个"不存在的分类" → UM5 必须报
        io.open(gl, "w", encoding="utf-8").write(json.dumps(
            {"kinds": {"cell": {"text": "", "class": "rewritable"},
                      "ghost": {"text": "", "class": "rewritable"}}}))
        _ghost = sorted(set(gloss().keys()) - (kind_names() or set()))
        if _ghost == ["ghost"]:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 幽灵分类没被识别：%r" % (_ghost,))
    finally:
        globals()["POLICY"], globals()["KIND_SRC"], globals()["GLOSS_FILE"] = saved
        shutil.rmtree(tmp, ignore_errors=True)
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--selftest" in argv:
        return selftest()
    if not os.path.isfile(SRC):
        print("unmapped_report: 没有 %s —— 先跑 python tools/stress_fullflow.py"
              % SRC)
        return 2
    doc = json.loads(io.open(SRC, encoding="utf-8").read())
    tot, kinds, warn = summarize(doc)
    if not kinds:
        print("unmapped_report: 记录里没有 unmapped_kinds（该轮压测可能没产生未映射）")
        return 0
    _pol = policy_boundary()
    _gb = set(k for k, v in (gloss() or {}).items()
              if (v or {}).get("class") == "boundary")
    if _pol is None:
        warn.append("UM4 读不到 translate/check.py 的 _BOUNDARY_KINDS（判不了）")
    elif _pol != _gb:
        warn.append("UM4 边界集两处不一致：策略 %s / gloss %s"
                    % (sorted(_pol), sorted(_gb)))
    _kinds = kind_names()
    if _kinds is None:
        warn.append("UM5 读不到 translate/mir.py 的 _KIND_RULES（判不了）")
    else:
        _ghost = sorted(set((gloss() or {}).keys()) - _kinds)
        if _ghost:
            warn.append("UM5 gloss 里有**不存在的分类**：%s" % _ghost)
    _adv = advice_keys()
    if _adv is None:
        warn.append("UM6 读不到 translate/check.py 的 ADVICE（判不了）")
    else:
        # **判据只对"用户会看到的分类"**：gloss 里的每个键都必须有 ADVICE 条目，
        # 否则用户拿到 `cell` 却说不出"该怎么改"。ADVICE 里多出的（call2/idx2/
        # shadowed 等）来自别的分析器，与 `_KIND_RULES` 本就不是同一套词表。
        _no_adv = sorted(set((gloss() or {}).keys()) - _adv)
        if _no_adv:
            warn.append("UM6 这些分类没有可行动建议（ADVICE 缺条目）：%s" % _no_adv)
    if "--json" in argv:
        _wc = dict((k, {"n": v,
                       "class": (gloss().get(k) or {}).get("class", "unknown"),
                       "text": (gloss().get(k) or {}).get("text", "")})
                    for k, v in kinds.items())
        print(json.dumps({"total": tot, "kinds": _wc,
                          "boundary": sum(x["n"] for x in _wc.values()
                                          if x["class"] == "boundary"),
                          "problems": warn},
                         ensure_ascii=False, indent=1))
        return 1 if warn else 0
    print("未映射合计 %d；按分类：" % tot)
    _cls = gloss()
    _b = sum(v for k, v in kinds.items() if (_cls.get(k) or {}).get("class") == "boundary")
    _r = tot - _b
    print("  其中 边界类 %d（%.1f%%，改了写法也一样）｜可改写类 %d（%.1f%%）"
          % (_b, (100.0 * _b / tot) if tot else 0.0,
             _r, (100.0 * _r / tot) if tot else 0.0))
    for k, v in sorted(kinds.items(), key=lambda kv: -kv[1]):
        pct = (100.0 * v / tot) if tot else 0.0
        print("  %-14s %8d  %5.1f%%   %s"
              % (k, v, pct, (gloss().get(k) or {}).get("text", "（未收录说明，请补 flow/unmapped-gloss.json）")))
    for w in warn:
        print("  " + w)
    return 1 if warn else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
