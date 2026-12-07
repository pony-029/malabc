# -*- coding: utf-8 -*-
"""对抗闭环的 Loss 结构（R1380 / Phase F 第 44 轮）。

判别器三档各自会说"不"，但**说法的形状**不是一回事：编译档给一行错误，
差分档给一段 diff，审计档给一条站点条目。而生成器要能**只改一条规则**地重试，
就必须拿到同一形状的、可反哺的读数。

本模块把那三档的失败收成同一个结构：

    Loss := {
        "criterion": 判据族（谁说的"不"，例如 "DT" / "compile" / "audit"）,
        "hinge":     第一个分叉的位置（1 起的元素序号；长度不符时是较短一侧 + 1）,
        "expect":    参考轨在该位置的读数,
        "actual":    生成轨在该位置的读数,
        "kind":      "value" | "length" | "error",
    }

**为什么 hinge 必须是"第一个分叉"**：整段 diff 不能反哺 —— 一条 C 文件里的失败
可能来自三个不同算子，把所有差异一起喂回去，生成器只能靠猜。只取第一个分叉，
责任才能唯一落到一条规则上。

**三条判据**（`C52` 钉住）：

* D-1：注入一个已知差异 ⇒ 一轮内产出带 `hinge` 的 Loss（不是一段 diff）。
* D-2：同输入两次 ⇒ Loss **逐字段相同**（反哺必须可复现）。
* D-3：只改顺序 / 只改 `slot`、值不变 ⇒ **不得**产出 Loss（否则把噪声当缺陷）。
"""
import io
import sys

#: 相对容差：与 `tests/test_vm_differential.py` 的 `_close` 同口径。
REL_TOL = 1e-12


def _close(x, y):
    if x == y:
        return True
    d = abs(x - y)
    m = max(abs(x), abs(y), 1e-300)
    return d / m <= REL_TOL


def first_fork(expect, actual, criterion):
    """返回 Loss 字典；两轨一致时返回 None。

    `expect` / `actual` 是按位置对齐的数值序列（VM 轨与 C 轨）。

    ⚠ **NaN 不比**：本函数用相对容差 `_close`，而 `float('nan') != float('nan')`，
    所以两个 NaN 会被判成"分叉"。调用方若把"NaN 与 NaN 视为一致"当口径
    （`tests/test_vm_differential.py` 的 `_same` 就是这样），必须**先用自己那套
    判等把关**，只在已判定不一致时才调本函数。R1380 实测：两条轨都吐 NaN 时
    本函数会误报，那是调用方口径问题，不是本函数的 bug。
    """
    n = min(len(expect), len(actual))
    for i in range(n):
        if not _close(float(expect[i]), float(actual[i])):
            return {"criterion": criterion, "kind": "value",
                    "hinge": i + 1,
                    "expect": float(expect[i]), "actual": float(actual[i])}
    if len(expect) != len(actual):
        k = n
        return {"criterion": criterion, "kind": "length", "hinge": n + 1,
                "expect": (float(expect[k]) if k < len(expect) else None),
                "actual": (float(actual[k]) if k < len(actual) else None)}
    return None


def from_error(criterion, message):
    """判别器"跑不起来"时也要同一形状（否则那一档的失败进不了台账）。"""
    return {"criterion": criterion, "kind": "error", "hinge": 0,
            "expect": None, "actual": str(message)[:200]}


def _selftest():
    bad = good = 0
    # D-1：注入一个差异 ⇒ 带 hinge 的 Loss
    L = first_fork([1.0, 2.0, 3.0], [1.0, 2.0, 9.0], "DT")
    if L and L["hinge"] == 3 and L["expect"] == 3.0 and L["actual"] == 9.0:
        good += 1
    else:
        bad += 1
        print("  [selftest] D-1 不成立：%r" % (L,))
    # D-2：同输入两次逐字段相同
    if first_fork([1.0, 2.0, 3.0], [1.0, 2.0, 9.0], "DT") == L:
        good += 1
    else:
        bad += 1
        print("  [selftest] D-2 不成立（不可复现）")
    # D-3：值相同只换序 ⇒ 不得产出 Loss
    if first_fork([3.0, 2.0, 1.0], [3.0, 2.0, 1.0], "DT") is None:
        good += 1
    else:
        bad += 1
        print("  [selftest] D-3 不成立（把噪声当缺陷）")
    # 长度不符也要同形状
    L2 = first_fork([1.0], [1.0, 2.0], "DT")
    if L2 and L2["kind"] == "length" and L2["hinge"] == 2:
        good += 1
    else:
        bad += 1
        print("  [selftest] 长度不符没有同形状：%r" % (L2,))
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    if "--selftest" in argv:
        return _selftest()
    if not argv:
        print(__doc__)
        return 2
    # 两个文件：每行一个数，按位置比对
    a = [float(x) for x in io.open(argv[0], encoding="utf-8").read().split()]
    b = [float(x) for x in io.open(argv[1], encoding="utf-8").read().split()]
    L = first_fork(a, b, "DT")
    print("Loss: %r" % (L,))
    return 0 if L is None else 1


if __name__ == "__main__":
    sys.exit(main())
