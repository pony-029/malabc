# -*- coding: utf-8 -*-
"""F072 修复：实参不是原子（`-x(i)` 这种源码表达式）时整条透传，不硬折进 HIR。"""
import io
import os

P = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                 "translate", "hir.py")
s = io.open(P, encoding="utf-8", newline="").read().replace("\r\n", "\n")

old = '''_TEMP_RE = re.compile(r"^__(?:h|c|t)\\d+$")'''
new = '''_TEMP_RE = re.compile(r"^__(?:h|c|t)\\d+$")
#: 能作为 HIR 表达式的**原子**实参：变量名或数。
#:
#: 为什么要有它（F072）：`OP-SETIDX` 的实参可以是**源码文本**（`-x(i)`、`x(i) * 2`）。
#: 硬折进 `mem.setidx(-x(i), i)` 之后，HIR 的词法只认变量/数字，回降到 MIR 时
#: 报「无法解析此处」—— 抬升成功、回降失败，等价性直接丢掉（压测实测 1.56%）。
_ATOM_ARG = re.compile(r"^[A-Za-z_]\\w*$|^-?\\d+(?:\\.\\d+)?$")'''
assert s.count(old) == 1, s.count(old)
s = s.replace(old, new)

old2 = '''        m = _OP_LINE.match(l)
        if m:
            oid, dst, args = m.group(1), m.group(2), m.group(3).split(":")
            nodes = [env.pop(a, {"var": a}) for a in args]'''
new2 = '''        m = _OP_LINE.match(l)
        if m:
            oid, dst, args = m.group(1), m.group(2), m.group(3).split(":")
            if any(a and not _ATOM_ARG.match(a) for a in args):
                # 实参里有源码表达式 —— 按本文件既有纪律「宁可弱，不可错」：
                # 这一条**整条透传**（raw），而不是折成一个回不去的表达式。
                # 透传后算子行原样回到 MIR，`hir_gate` 的算子多重集仍然相等。
                env.pop(dst, None)
                if cur_src:
                    emitted.append("raw # src:%s" % cur_src)
                    cur_src = None
                emitted.append("raw " + l)
                continue
            nodes = [env.pop(a, {"var": a}) for a in args]'''
assert s.count(old2) == 1, s.count(old2)
s = s.replace(old2, new2)

io.open(P, "w", encoding="utf-8", newline="").write(s.replace("\n", "\r\n"))
print("patched hir.py (atom guard)")
