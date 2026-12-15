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


def scan():
    """返回 (problems, rows)。"""
    fp = os.path.join(ROOT, "flow", "gap.json")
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
    details = d.get("details") or {}
    for k in _DETAIL_KEYS:
        if not details.get(k):
            problems.append("GA2 details 缺 %s 的明细（空或未生成）" % k)
    rows = [{"total": total, "cats": len(cats),
             "details": sum(len(details.get(k) or []) for k in _DETAIL_KEYS)}]
    return problems, rows


def selftest():
    good = bad = 0
    if not scan()[0]:
        good += 1
    else:
        bad += 1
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
