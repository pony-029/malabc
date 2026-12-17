# -*- coding: utf-8 -*-
"""check_gap_attrib（GA1–GA2）：守 `flow/gap.json` 的缺口归因与子类明细。

判据
----
    GA1 `flow/gap.json` 必须存在、total>0、`cats` 非空（重扫过语料才有数）。
    GA2 `details` 里 `call-unknown` / `project-call` / `condition-logical` 三张明细榜
        都必须非空 —— 它们把"未知函数 / 工程内函数 / 比较逻辑"分开，
        没有明细，`other` 或 `call-unknown` 又会退回一个没法报价的大桶。

退出码
------
    0 = GA1–GA2 全绿
    1 = 有问题
    2 = 缺输入（flow/gap.json 不存在或读不出）
"""
from __future__ import print_function

import io
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

ROW_SIGNATURE = "GA1–GA2"

_DETAIL_KEYS = ("call-unknown", "project-call", "condition-logical")


def scan(fp=None):
    """返回 (problems, rows)。`fp` 可传别的路径（自证的反例用）。"""
    fp = fp or os.path.join(ROOT, "flow", "gap.json")
    if not os.path.isfile(fp):
        return ["缺输入：flow/gap.json 不存在（先跑 tools/gap_attrib.py <语料目录>）"], []
    try:
        d = json.load(io.open(fp, encoding="utf-8"))
    except (IOError, OSError, ValueError) as e:
        return ["缺输入：flow/gap.json 读不出：%s" % e], []

    problems = []
    total = d.get("total") or 0
    cats = d.get("cats") or []
    if total <= 0 or not cats:
        problems.append("GA1 total=%r cats=%d：缺总数或分类为空"
                        % (d.get("total"), len(cats)))
    # R1585：reject 函数内的 unmapped 必须单独计数（否则 1858 噪声混进真缺口，R1584 实测）
    if "rejected_unmapped" not in d:
        problems.append("GA1 缺 rejected_unmapped 字段（旧产物？重跑 gap_attrib）")
    elif not isinstance(d.get("rejected_unmapped"), int) \
            or d.get("rejected_unmapped") < 0:
        problems.append("GA1 rejected_unmapped 不是非负整数：%r"
                        % (d.get("rejected_unmapped"),))
    # R1578：解析抛异常不得静默跳过 —— 记录在 parse_errors，必须为空（R1576 的 1209 虚降教训）
    if "parse_errors" not in d:
        problems.append("GA1 缺 parse_errors 字段（旧产物？重跑 gap_attrib）")
    elif d.get("parse_errors"):
        pe = d.get("parse_errors")
        problems.append("GA1 parse_errors 非空：%d 个文件解析抛异常（%r）"
                        % (len(pe), pe[:3]))
    details = d.get("details") or {}
    for k in _DETAIL_KEYS:
        if not details.get(k):
            problems.append("GA2 details 缺 %s 的明细（空或未生成）" % k)
    rows = [{"total": total, "cats": len(cats),
             "details": sum(len(details.get(k) or []) for k in _DETAIL_KEYS)}]
    return problems, rows


def selftest():
    """GA1/GA2 的反例自证（R1571）：不止"当前仓库绿"，还要证明"坏数据会被抓"。"""
    import shutil
    import tempfile
    good = bad = 0

    def chk(cond, name):
        nonlocal good, bad
        if cond:
            good += 1
        else:
            bad += 1
            print("  [selftest] 失败：%s" % name)

    if not scan()[0]:
        good += 1
    else:
        bad += 1

    d = tempfile.mkdtemp(prefix="ga_")
    try:
        okp = os.path.join(d, "ok.json")
        io.open(okp, "w", encoding="utf-8").write(json.dumps({
            "total": 10, "cats": [{"kind": "a", "n": 10}], "parse_errors": [],
            "rejected_unmapped": 0,
            "details": {"call-unknown": [["x", 1]], "project-call": [["y", 1]],
                        "condition-logical": [["z", 1]]}}))
        chk(scan(okp)[0] == [], "合格数据应全绿")

        bad1 = os.path.join(d, "bad1.json")
        io.open(bad1, "w", encoding="utf-8").write(json.dumps({
            "total": 10, "cats": [{"kind": "a", "n": 10}],
            "details": {"call-unknown": [["x", 1]]}}))
        chk(any("GA2" in p for p in scan(bad1)[0]),
            "details 缺 project-call/condition-logical 应报 GA2")

        bad2 = os.path.join(d, "bad2.json")
        io.open(bad2, "w", encoding="utf-8").write(json.dumps({
            "total": 0, "cats": [], "details": {}}))
        chk(any("GA1" in p for p in scan(bad2)[0]), "total=0/cats 空应报 GA1")

        bad3 = os.path.join(d, "bad3.json")
        io.open(bad3, "w", encoding="utf-8").write(json.dumps({
            "total": 10, "cats": [{"kind": "a", "n": 10}],
            "parse_errors": ["x.m: RecursionError"],
            "details": {"call-unknown": [["x", 1]], "project-call": [["y", 1]],
                        "condition-logical": [["z", 1]]}}))
        chk(any("parse_errors 非空" in p for p in scan(bad3)[0]),
            "parse_errors 非空应报 GA1")

        miss = os.path.join(d, "nope.json")
        chk(any(p.startswith("缺输入") for p in scan(miss)[0]),
            "缺文件应报缺输入（退出码 2）")
    finally:
        shutil.rmtree(d, ignore_errors=True)

    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--selftest" in argv:
        return selftest()
    problems, _rows = scan()
    for p in problems:
        print("  - " + p)
    # 2 = 缺输入（读不到文件）；1 = 内容不达判据（R1539 的三分约定）
    if problems and [x for x in problems if x.startswith("缺输入")]:
        return 2
    if problems:
        return 1
    print("%s: OK（%s 全绿）" % (os.path.basename(__file__)[:-3], ROW_SIGNATURE))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
