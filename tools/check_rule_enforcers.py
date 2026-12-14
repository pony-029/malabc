# -*- coding: utf-8 -*-
"""check_rule_enforcers（RE1–RE2）。

判据
----
    RE1 CONTRIBUTING 的「规矩与执行者」表里点到的门与工具，文件都必须真实存在
        （表会陈旧：门改名/删除后表还点着它的名字 —— 那就成了"写了却没有执行者"）
    RE2 表里点到的 `dashboard` / `check_trend` 也必须存在（夹具守的规矩同样要活着）

退出码
------
    0 = RE1–RE2 全绿
    1 = 有问题
    2 = 缺输入
"""
from __future__ import print_function

import io
import re
import os
import sys

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

ROW_SIGNATURE = "RE1–RE2"


def scan():
    """返回 (problems, rows)。"""
    doc = os.path.join(ROOT, "CONTRIBUTING.md")
    if not os.path.isfile(doc):
        return ["RE1 缺输入：CONTRIBUTING.md 不存在"], []
    text = io.open(doc, encoding="utf-8", errors="replace").read()
    m = re.search(r"## 规矩与执行者.*?(?=\n## |\Z)", text, re.S)
    if not m:
        return ["RE1 找不到「规矩与执行者」小节（被删或改名了）"], []
    sect = m.group(0)
    rows = [ln for ln in sect.splitlines() if ln.startswith("|")]
    problems = []
    n = 0
    for ln in rows:
        for name in re.findall(r"check_[a-z0-9_]+", ln):
            n += 1
            if not os.path.isfile(os.path.join(HERE, name + ".py")):
                problems.append("RE1 规矩表点到了不存在的门：%s" % name)
        for tool in re.findall(r"`([a-z_]+)`", ln):
            if tool in ("dashboard", "check_trend"):
                n += 1
                if not os.path.isfile(os.path.join(HERE, tool + ".py")):
                    problems.append("RE2 规矩表点到了不存在的工具：%s" % tool)
    if n == 0:
        problems.append("RE1 规矩表里一个执行者都没点到（表空了）")
    return problems, [{"rows": len(rows), "pointed": n}]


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
    # 2 = 缺输入（CONTRIBUTING 不在 / 「规矩与执行者」小节被删）：没东西可查，
    # 与 1 = 表陈旧/点空 不同 —— 看到 2 应先补文档，而不是改表。
    if [x for x in problems if "缺输入" in x or "找不到" in x]:
        return 2
    if problems:
        return 1
    print("%s: OK（%s 全绿）" % (os.path.basename(__file__)[:-3], ROW_SIGNATURE))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
