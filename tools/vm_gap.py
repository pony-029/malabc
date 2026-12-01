# -*- coding: utf-8 -*-
"""vm_gap.py —— **参考解释器缺哪些算子**：用探针实测，不靠读代码。

## 为什么需要它

压测里有 1,904 个"跳过"，报告上写着"不可驱动"。可实际上是 `OP-MOD` 压根没实现
（R1330 实测：`apply_op("OP-MOD", …)` 恒返回 None）。**归因错了，行动项就一直是错的。**

这里对 56 个算子逐个**真调用**一次 `apply_op`：给几组常用实参（1 维、2 维、标量、
索引），只要有一组算出来就说明"实现了但可能需要特定形态"；**全组都返回 None** 才算缺。

## 输出

    python tools/vm_gap.py            # 表格：算子 / 状态 / 备注
    python tools/vm_gap.py --json     # 机读
    python tools/vm_gap.py --selftest # 两向：已实现的必须判"有"，凭空造的必须判"缺"

`--json` 的产物还会写进 `flow/vm_gap.json`，供报表与控制台引用。
"""
import argparse
import io
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

OUT = os.path.join(ROOT, "flow", "vm_gap.json")
SELFTEST = True


def _ops():
    src = io.open(os.path.join(ROOT, "translate", "operators.py"),
                  encoding="utf-8").read()
    return sorted(set(re.findall(r'"(OP-[A-Z0-9_]+)"', src)))


def _probes(A):
    """几组典型实参：1 维向量 / 2 维矩阵 / 标量 / 索引 / 字符串式下标。"""
    v1 = A([1.0, 2.0, 3.0, 4.0], [4])
    v1b = A([2.0, 3.0, 4.0, 5.0], [4])
    m2 = A([1.0, 2.0, 3.0, 4.0], [2, 2])
    s1 = A([2.0], [1])
    idx = A([2.0], [1])
    # **单参形态必须覆盖 1 维与 2 维**（R1331 实测：`x'` 只对 2 维成立，
    # 只喂 `[v1,v1b]` 会把 OP-TRANSPOSE 误判成"缺"）。
    return [
        (v1,), (m2,), (s1,), (v1, v1b), (m2, m2), (v1, s1), (v1, idx),
        (s1, v1), (m2, s1), (v1, v1, v1),
        # 三维实参：`A(i,j)` 这类（IDX2/SETIDX2）
        (m2, s1, s1),
    ]


#: **不在 `apply_op` 里实现的算子**：它们要读写 env（就地写 / 拷贝），
#: 只在 `exec_block` 里处理。探针打不到它们，但它们是**实现了的**。
SPECIAL = {
    "OP-SETIDX": "在 exec_block 里就地写（需要 env 里的 dst）",
    "OP-SETIDX2": "同上（二维就地写）",
    "OP-COPY": "由 set:/mov: 承担（拷贝语义在语句层）",
}


#: **定制探针**：这些算子的实参含 0..5 的比较码（不是数组），
#: 通用探针喂不进去 —— 但必须**真调用一次**证明它实现了，不能靠"它应该实现"。
#: （R1334：上一轮把 FIND2/FIND3 直接标 SPECIAL 放行，那是自欺。）
TAILORED = {
    "OP-FIND2": lambda A: [A([1.0, 5.0, 2.0, 8.0], [4]), A([0.0, 0.0, 9.0, 0.0], [4]), 0],
    "OP-FIND3": lambda A: [A([1.0, 5.0, 2.0, 8.0], [4]), 0, A([3.0], [1]), 0],
}


def scan():
    """返回 [{op, ok, note}]；ok=False 表示**所有探针**都算不出来。"""
    import translate.mir_eval as E

    rows = []
    for op in _ops():
        hit, note = False, ""
        err = ""
        _argset = ([TAILORED[op](E.Arr)] if op in TAILORED else _probes(E.Arr))
        for args in _argset:
            try:
                out = E.apply_op(op, list(args))
            except Exception as exc:          # noqa: BLE001
                out, err = None, "%s: %s" % (type(exc).__name__, exc)
                continue
            if out is not None:
                hit = True
                if op in TAILORED:
                    note = "定制探针"
                break
        if not hit and op in SPECIAL:
            hit, note = True, SPECIAL[op]
        elif not hit:
            note = err or "全部探针返回 None"
        rows.append({"op": op, "ok": hit, "note": note})
    return rows


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--strict", action="store_true",
                    help="有缺失就以非零退出（默认只报告，收尾链不该被它卡住）")
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest:
        return _selftest()
    rows = scan()
    miss = [r for r in rows if not r["ok"]]
    io.open(OUT, "w", encoding="utf-8", newline="\n").write(
        json.dumps({"total": len(rows), "missing": [r["op"] for r in miss],
                    "rows": rows}, ensure_ascii=False, indent=1) + "\n")
    if ns.json:
        print(json.dumps({"total": len(rows),
                          "missing": [r["op"] for r in miss]},
                         ensure_ascii=False, indent=1))
        return 0
    _sp = [r["op"] for r in rows if r["note"] in SPECIAL.values()]
    _tp = [r["op"] for r in rows if r["note"] == "定制探针"]
    print("算子 %d 个：可用 %d / 缺 %d（其中 %d 个不在 apply_op 里：%s；"
          "%d 个靠定制探针验证：%s）"
          % (len(rows), len(rows) - len(miss), len(miss), len(_sp),
             "、".join(x[3:] for x in _sp), len(_tp),
             "、".join(x[3:] for x in _tp)))
    for r in miss:
        print("  缺  %-12s %s" % (r["op"], r["note"][:60]))
    # 默认**只报告**：缺算子是"待办"不是"坏"；要当判据就加 --strict。
    return (0 if not miss else 1) if ns.strict else 0


def _selftest():
    """两向：已知实现的算子必须判「有」；凭空造的必须判「缺」。"""
    import translate.mir_eval as E

    bad = good = 0
    a = E.Arr([1.0, 2.0, 3.0, 4.0], [4])
    b = E.Arr([2.0, 3.0, 4.0, 5.0], [4])
    _m2 = E.Arr([1.0, 2.0, 3.0, 4.0], [2, 2])
    for op in ("OP-ADD", "OP-SUM", "OP-TRANSPOSE"):
        try:
            # 转置只对 2 维成立 —— 探针要给出**它能算的那一形态**
            ok = (E.apply_op(op, [a, b]) is not None
                  or E.apply_op(op, [a]) is not None
                  or E.apply_op(op, [_m2]) is not None)
        except Exception:                     # noqa: BLE001
            ok = False
        if ok:
            good += 1
        else:
            bad += 1
            print("  [selftest] %s 明明是实现的，却被判缺" % op)
    if E.apply_op("OP-NOT-A-REAL-OP", [a]) is None:
        good += 1
    else:
        bad += 1
        print("  [selftest] 不存在的算子被判成实现了")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
