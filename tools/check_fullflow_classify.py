# -*- coding: utf-8 -*-
"""check_fullflow_classify（QF1–QF2）。

判据
----
    QF1 `flow/fullflow-classify.json` 必须是 0 未过（3180 例三段 100%）：
        形状规则退化（OP-VCAT / 2-D OP-HCAT）会立刻重新冒出 mat4x4 失败。
    QF2 该文件要写清 total / pass / by_shape，且每个形状族 fail == 0（防数字被改小）；
        并带 `vm.checked > 0` 且 `vm.skip == 0`（VM↔C 数值对拍覆盖全量；R1577 收紧）。
    QF1 另外要求 `vm.mismatch == 0`（R1575 补的数值关：能跑不等于跑对）。

退出码
------
    0 = QF1–QF2 全绿
    1 = 有问题
    2 = 缺输入
"""
from __future__ import print_function

import os
import sys

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

ROW_SIGNATURE = "QF1–QF2"


def scan():
    """返回 (problems, rows)。"""
    import io as _io
    import json as _json

    fp = os.path.join(ROOT, "flow", "fullflow-classify.json")
    if not os.path.isfile(fp):
        return ["缺输入：flow/fullflow-classify.json 不存在（先跑 fullflow_classify.py）"], []
    try:
        d = _json.load(_io.open(fp, encoding="utf-8"))
    except ValueError as e:
        return ["QF1 fullflow-classify.json 不是合法 JSON：%s" % e], []

    problems = []
    total = d.get("total") or 0
    fail = d.get("fail")
    passed = d.get("pass")
    if total <= 0:
        problems.append("QF2 total 不是正数：%r" % (total,))
    if fail != 0:
        problems.append("QF1 回归：%d 个未过（total %d）—— 见 cats %r"
                        % (fail if fail is not None else -1, total,
                           d.get("cats")))
    if passed != total:
        problems.append("QF1 pass != total：pass=%r total=%r" % (passed, total))
    shapes = d.get("by_shape") or {}
    if not shapes:
        problems.append("QF2 by_shape 为空：无法知道哪个形状族退化了")
    for k, v in sorted(shapes.items()):
        if not isinstance(v, dict) or v.get("fail", 0) != 0:
            problems.append("QF2 形状族 %s 有未过：%r" % (k, v))
    # R1575：VM↔C 数值对拍也进门 —— mismatch 已在总 fail 里；这里还防"全 skip"假绿
    vm = d.get("vm")
    if not isinstance(vm, dict):
        problems.append("QF1 缺 vm 字段：数值对拍没跑（旧产物？）")
    else:
        if vm.get("mismatch") != 0:
            problems.append("QF1 VM/C 数值不一致：%r" % (vm,))
        if not vm.get("checked"):
            problems.append("QF2 vm.checked == 0：数值对拍全是 skip（VM 没真跑）")
        if vm.get("skip", 0) != 0:
            problems.append("QF2 vm.skip=%r：有 VM 算不了的用例（数值对拍没全覆盖）"
                            % (vm.get("skip"),))
            # R1594/C2：skip 不能只是一个数——必须逐条有理由/桶别/复评条件；
            # QF2 永不以 skip 视为通过（skip>0 即红；细节缺失再追加红项）。
            det = vm.get("skip_details")
            if not isinstance(det, list) or len(det) != vm.get("skip"):
                problems.append("QF2 vm.skip_details 缺失或数量不符（skip=%r details=%r）"
                                % (vm.get("skip"), len(det) if isinstance(det, list) else None))
            else:
                for d in det:
                    if not isinstance(d, dict) or not (d.get("reason") and d.get("bucket")
                                                       and d.get("re_eval_cond")):
                        problems.append("QF2 vm.skip 条目缺 reason/bucket/re_eval_cond：%r" % (d,))
                        break
    return problems, [{"total": total, "fail": fail, "shapes": len(shapes),
                       "vm_checked": (vm or {}).get("checked", 0)
                       if isinstance(vm, dict) else 0}]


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
    # 2 = 缺输入（文件不在 / 读不了）；1 = 基线回归 —— 两者要分开（R1539）。
    if problems and [x for x in problems if x.startswith("缺输入")]:
        return 2
    if problems:
        return 1
    print("%s: OK（%s 全绿）" % (os.path.basename(__file__)[:-3], ROW_SIGNATURE))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
