# -*- coding: utf-8 -*-
"""F071 修复：`_lower_expr` 的左脊改迭代 —— 项数不再等于递归深度。"""
import io
import os

P = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                 "translate", "mir.py")
s = io.open(P, encoding="utf-8", newline="").read().replace("\r\n", "\n")

start = s.index("def _lower_expr(lhs, expr, fnames, emit, counter, src_line, shapes=None):")
end = s.index("def _lower_binary(lhs, left, op, right, fnames, emit, counter, src_line=0,")
old = s[start:end]

new = '''def _materialize(side, emit, counter, src_line=None, shapes=None,
                 fnames=None):
    """把一个操作数变成 MIR 里能用的名字。

    裸名/数字原样返回；`zeros(2,3)` / `ones(2,3)` 先落一条 `fill:`；
    还有顶层运算符的，递归降成一个临时量。返回 None 表示"降不了"。
    """
    side = (side or "").strip()
    if not side:
        return None
    if not _split_top(side):
        mc = _CTOR_OPERAND_RE.match(side)
        if mc:
            counter[0] += 1
            t = "__e%d" % counter[0]
            emit("fill:%s:%s,%s:%s" % (t, mc.group(2), mc.group(3),
                                       "0" if mc.group(1) == "zeros" else "1"))
            return t
        return side
    counter[0] += 1
    tmp = "__e%d" % counter[0]
    if not _lower_expr(tmp, side, fnames, emit, counter, src_line, shapes):
        return None
    return tmp


def _lower_expr(lhs, expr, fnames, emit, counter, src_line, shapes=None):
    """把任意表达式降级成若干语句；成功返回 True。

    ⚠ **R1304 / F071：左脊迭代，不再递归。**

    原实现对左结合链每层递归一次：`a+b+c` 先在**最后一个** `+` 处切开，
    再去递归左边 —— 于是递归深度 = 项数。实测 1,200 项就
    `RecursionError`（一条合法的 MATLAB 语句把整个前端打穿）。

    现在先把左脊**拆平成一张表**（每格是一个右操作数 + 运算符），
    再自左向右合并。深度只与**嵌套层数**有关，与项数无关。
    语义与原来逐字等价（左结合、同级取最右）。
    """
    spine, cur = [], expr
    while True:
        sp = _split_top(cur)
        if not sp:
            break
        left, op, right = sp
        spine.append((op, _strip_outer_parens(right)))
        cur = _strip_outer_parens(left)
    if not spine:
        return False

    acc = _materialize(cur, emit, counter, src_line, shapes, fnames)
    if acc is None:
        return False
    terms = list(reversed(spine))
    for i, (op, right) in enumerate(terms):
        term = _materialize(right, emit, counter, src_line, shapes, fnames)
        if term is None:
            return False
        if i == len(terms) - 1:
            return _lower_binary(lhs, acc, op, term, fnames, emit, counter,
                                 src_line, shapes)
        counter[0] += 1
        t = "__e%d" % counter[0]
        if not _lower_binary(t, acc, op, term, fnames, emit, counter,
                             src_line, shapes):
            return False
        acc = t
    return False


'''
s = s[:start] + new + s[end:]
io.open(P, "w", encoding="utf-8", newline="").write(s.replace("\n", "\r\n"))
print("patched _lower_expr (iterative left spine)")
