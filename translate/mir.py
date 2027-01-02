# -*- coding: utf-8 -*-
"""MATLAB 源码 → MIR 文本（R434 / Week1）。

职责边界（刻意划清）：
  * 本模块**不翻译**任何语句。它只做两件事：
      ① 把源码切成「函数 / 参数 / 返回值 / 语句行」；
      ② 逐行调用 `translate/operators.py` 的 `parse_line`，把命中的行写成
         `op:` 行，没命中的原样写成 `unmapped:` 行。
  * 真正的代码生成在 Rust 侧（`rust/m2c`）：MIR → C。

为什么用行式文本而不是 JSON：零依赖约束下，Rust 侧自己写 JSON 解析器是负债；
MIR 只被这台机器的两个程序读写，行式格式足够，而且 diff 可读。

类型标注（**不猜**）：默认所有参数/返回都是 `f64`（`mlc_array`）。
需要 `int64_t` 标量（例如下标）时，在 .m 里显式写一行注释：

    % @m2c i64 i          # 把参数 i 声明成 int64 标量

没有这行标注，`mlc_op_index` 的索引参数就不是 i64 —— 发射器会发
`TODO(OP-INDEX)` 而不是替你猜一个类型。

用法：
    python translate/mir.py <file.m>            # 打到 stdout
    python translate/mir.py <file.m> -o out.mir
"""
from __future__ import absolute_import

import argparse

try:
    from . import guard
except (ImportError, ValueError):
    import guard
import hashlib
import io
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

from translate import operators  # noqa: E402

#: `function [a, b] = name(x, y)` / `function y = name(x)` / `function name(x)`
_FUNC_RE = re.compile(
    r"^\s*function\s+(?:\[(?P<outs>[^\]]*)\]\s*=\s*|(?P<out1>[A-Za-z_]\w*)\s*=\s*)?"
    r"(?P<name>[A-Za-z_]\w*)\s*\((?P<args>[^)]*)\)")
#: `% @m2c i64 i` —— 显式类型标注
_ANNO_RE = re.compile(r"^\s*%\s*@m2c\s+(?P<type>i64|f64)\s+(?P<names>[A-Za-z_][\w\s,]*)$")
#: `if i > 1` —— 只认「标量与整数字面量/变量」的六种比较；其余进 unmapped。
#: 右值可以是标识符/调用，也可以是**带符号的数字字面量**。
#: 早前用 `[A-Za-z_\w]+`，`\w` 不含 `-`，于是 `if x <= -1` 整句落进 unmapped ——
#: 而这是真实代码里最常见的边界写法之一（实测 YALMIP 有上百条）。
_RHS = r"(?:[A-Za-z_]\w*(?:\([^()]*\))?|[-+]?\d+(?:\.\d+)?(?:[eE][-+]?\d+)?)"
_NEST = r"(?:[^()]*(?:\([^()]*\)[^()]*)*)"
_IF_RE = re.compile(r"^if\s+(?P<var>[A-Za-z_]\w*\s*(?:\(%s\))?)\s*" % _NEST
                    + r"(?P<cmp>==|~=|<=|>=|<|>)\s*(?P<rhs>%s)$" % _RHS)
#: `while i < 3` —— 与 if 同一套条件语法。
#:
#: ⚠ 本版**没有标量赋值语句**，所以 while 的循环变量无法在体内改变：
#: 真实 .m 里的 while 多半会变成死循环。因此样例故意不含 while，
#: 它只在 MIR 层被支持并自证（见 rust/m2c --selftest）。
_WHILE_RE = re.compile(r"^while\s+(?P<var>[A-Za-z_]\w*\s*(?:\([^()]*\))?)\s*"
                       r"(?P<cmp>==|~=|<=|>=|<|>)\s*(?P<rhs>%s)$" % _RHS)
_CMP = {"==": "eq", "~=": "ne", "<": "lt", "<=": "le", ">": "gt", ">=": "ge"}

#: `for i = 1:3` —— 只认整数边界（变量名或字面量），复杂形式进 unmapped。
_FOR_RE = re.compile(r"^for\s+(?P<var>[A-Za-z_]\w*)\s*=\s*(?P<a>[\w]+)\s*:\s*(?P<b>[\w]+)\s*$")

#: `% @m2c shape x 3` / `% @m2c shape x 3,3` —— 形状必须**显式**说明。
#: 没有它，发射器不知道 `mlc_array_init` 该给多大，只能发 TODO。
#: 形状注解允许**带点**的名字（`% @m2c shape s.a 3`）—— 参数 struct 展开后
#: 字段就是独立形参 `s_a`，形状自然要能按字段声明。
_SHAPE_RE = re.compile(
    r"^\s*%\s*@m2c\s+shape\s+(?P<name>[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)?)\s+(?P<dims>[\d,\s]+)$")

#: `% @m2c fields s.a s.b` —— **显式声明**某个形参是"一组标量"（参数 struct）。
#:
#: 为什么必须显式：`x.basis` 在 MATLAB 里既可能是结构体字段，也可能是对象属性，
#: 解析器看不到类型。声明之后，`s.a` 可以无损展开成独立形参 `s_a`，
#: C 签名随之变成 `f(s_a, s_b)`。实测 YALMIP 有 115 个函数"只差 struct"，
#: 而那些 struct 全是形参 —— 这是阶段 3 的真正杠杆。
_FIELDS_RE = re.compile(
    r"^\s*%\s*@m2c\s+fields\s+(?P<host>[A-Za-z_]\w*)\s*\.\s*(?P<field>[A-Za-z_]\w*)\s*$")
#: `% @m2c local n i64` —— 声明一个局部 i64 标量（数组临时由算子输出隐式产生）
_LOCAL_RE = re.compile(r"^\s*%\s*@m2c\s+local\s+(?P<name>[A-Za-z_]\w*)\s+i64$")
#: `lhs = rhs` 的通用形状（算子识别失败后才会走到这里）
_ASSIGN_SPLIT = re.compile(r"^([A-Za-z_]\w*)\s*=\s*(.+)$")
#: 纯整数或纯名字
_ATOM = re.compile(r"^(-?\d+|[A-Za-z_]\w*)$")
#: 浮点字面量（R1582）：`0.02` / `.5` / `1e-3` / `-2.5e4` 赋值此前全部 unmapped
#: （`_ATOM` 只认整数与名字）。
_FLOAT_LIT = re.compile(
    r"^-?(?:(?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)$")
#: 标量二元：`a + 1`
_BIN = re.compile(r"^([A-Za-z_]\d*\w*|\d+)\s*([+\-*/])\s*([A-Za-z_]\w*|\d+)$")
_BIN_OP = {"+": "add", "-": "sub", "*": "mul", "/": "div", ".^": "pow"}
#: `zeros(3)` / `ones(2,3)` —— 多维常量
_FILL_RE = re.compile(r"^(zeros|ones)\s*\(\s*([\d,\s]+)\s*\)$")
_FILL_VAL = {"zeros": "0", "ones": "1"}

#: 带调用/下标的二元式：`r + v(1)` / `sum(v) + w`
_EXPR_BIN = re.compile(r"^(\S.*?)\s*([+\-*/])\s*(\S.*?)$")
_CALL = re.compile(r"^([A-Za-z_]\w*)\s*\((.*)\)$")



def _has_string_literal(t):
    """`'` 既可能是字符串起点，也可能是**转置**。

    `A'` / `A(1)'` / `A.'` 里的 `'` 紧跟标识符或右括号 —— 那是转置，不是字符串。
    误判会让整条语句被标成 `strlit` 而进 unmapped（实测 YALMIP 上百条）。
    """
    for i, ch in enumerate(t):
        if ch != "'":
            continue
        prev = t[i - 1] if i > 0 else ""
        if prev and (prev.isalnum() or prev in ")]}_.'"):
            continue                     # 转置
        return True                      # 字符串起点
    return False

def _strip_outer_parens(s):
    """若一对括号正好包住整段，剥掉一层；否则原样返回。

    `if (n == 0)` -> `n == 0`（Octave/老式写法）；
    `if (a) && (b)` -> 原样（括号没有覆盖整段，剥了会破坏语法）。
    """
    s = (s or "").strip()
    if len(s) < 3 or not s.startswith("(") or not s.endswith(")"):
        return s
    depth = 0
    for i, ch in enumerate(s):
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
            if depth == 0 and i != len(s) - 1:
                return s          # 提前闭合，说明括号没包住整段
    return s[1:-1].strip()


_COMMENT_CH = re.compile(r"[%#]")


def _clean(line):
    """去掉行内注释：MATLAB 用 `%`，**Octave 还用 `#` / `##`**。

    R968：原来只截 `%`，于是 Octave 风格的整行注释（`## Check number of
    input arguments`）被当成**语句**，落进 `unmapped:other` ——
    在真实工程（gnu-octave/statistics，777 个函数）上，这类"注释当语句"
    占了未映射的 **52%**。修这一处，未映射立刻少一半。
    """
    # R1314：原来是**逐字符**拼一遍（长行上很贵）。语义完全一样：
    # 第一个 `%` 或 `#` 之后的全部丢弃（本仓从不支持字符串里的 `%` 不被截断，
    # 所以这不是新口径）。用 `search` 交给 C 层做。
    m = _COMMENT_CH.search(line)
    return (line[:m.start()] if m else line).rstrip()


def split_functions(source):
    """粗切函数块。返回 [{name, args, rets, lines}]。

    只处理「顶层 function」，不处理嵌套/局部函数（本版明确不支持，
    遇到就整体进 unmapped —— 之后由更细的解析器接手）。
    """
    funcs = []
    cur = None
    depth = 0
    carry = ""                          # `...` 续行拼接（R1564）
    for raw_no, raw in enumerate((source or "").splitlines(), 1):
        if carry:
            raw = carry + " " + raw
            carry = ""
        _c0 = _clean(raw).rstrip()
        if _c0.endswith("..."):
            # MATLAB 的续行：行尾 `...` 把下一行接成**同一条语句**。
            # 不接的话每一半都是独立的未映射行（实测 `y = a + ...` 两行全落 unmapped）。
            carry = _c0[:-3].rstrip()
            continue
        m = _FUNC_RE.match(raw)
        # **顶格的 `function` 永远是新的函数开头**（R928）。
        #
        # 原来只认 `depth == 0`，而 MATLAB 允许一个文件里的函数**省略 `end`**
        # （yalmiptest.m 就是这样：主函数有 `end`，后面 15 个辅助函数没有）。
        # 于是一个没有 `end` 的函数把 depth 卡在 1，**后面所有 `function` 都被
        # 当成当前函数体内的语句吞掉** —— 实测 18 个函数只解析出 3 个
        # （yalmiptest:1、test_core:308、test_semidefinite_programming:400），
        # 进而 yalmip 全工程 2781 个函数只生成 1206 个。
        #
        # 判据用"顶格"（行首无空白）：MATLAB 的嵌套函数惯例缩进，顶格的
        # `function` 一定是新函数的开始。这是启发式，但它与真实写法一致，
        # 且比"永远不切"更接近正确。
        at_col0 = raw[:1] not in (" ", "\t")
        if m and (depth == 0 or at_col0):
            outs = m.group("outs")
            if outs is not None:
                rets = [x.strip() for x in outs.split(",") if x.strip()]
            elif m.group("out1"):
                rets = [m.group("out1").strip()]
            else:
                rets = []
            args = [x.strip() for x in (m.group("args") or "").split(",")
                    if x.strip()]
            cur = {"name": m.group("name"), "args": args, "rets": rets,
                   "lines": [], "line_nos": [], "line0": raw_no,
                   "types": {}, "shapes": {}, "locals": []}
            funcs.append(cur)
            depth = 1
            continue
        if cur is None:
            continue
        code = _clean(raw).strip()
        # `full(x)` 在稠密表示下是**恒等**（YALMIP 出现 84 次）：
        # 在语句级剥掉，别让它挡住里面真正的语义（`full(max(degrees))` -> `max(degrees)`）。
        code = _strip_full_call(code)
        # 块关键字后面可能带分号：`end;`（YALMIP 实测 35 处）。
        # 不归一化的话：既多一条 unmapped，又让深度记账不降 -> 后续语句嵌错块。
        cb = code.rstrip(";").strip()
        # 块开始/结束要按**深度**记账：第一版直接在第一处 `end` 就把函数收掉，
        # 于是 while/if/for 之后的语句被整段丢弃（生成的函数悄悄变短）。
        # 2027-01-02：**switch / try / parfor 也是块**（此前漏计 ⇒ `switch…end`
        # 的 `end` 被当成函数结尾，switch 之后的语句被**静默丢弃**；
        # computeFFT 等真实函数因此只剩前半段）。
        if re.match(r"^(?:for|parfor|while|if|switch|try)(?:\s|\(|$)", cb):
            depth += 1
            if depth > guard.MAX_BLOCK_DEPTH:
                # 深层嵌套是"挂住"的常见来源（也常意味着源文件本身有语法问题）
                continue
            cur["lines"].append(raw)
            cur["line_nos"].append(raw_no)
            continue
        if cb.rstrip(";").strip() == "end" or cb.startswith("end "):
            depth -= 1
            if depth <= 0:
                depth = 0
                cur = None
            else:
                cur["lines"].append(raw)
                cur["line_nos"].append(raw_no)
            continue
        lm = _LOCAL_RE.match(raw)
        if lm:
            cur["locals"].append(lm.group("name"))
            continue
        sm = _SHAPE_RE.match(raw)
        if sm:
            dims = [d.strip() for d in sm.group("dims").split(",") if d.strip()]
            # 带点的形状按展开后的形参名存（`s.a` -> `s_a`）
            cur["shapes"][sm.group("name").replace(".", "_")] = dims
            continue
        fm = _FIELDS_RE.match(raw)
        if fm:
            cur.setdefault("struct_fields", {}).setdefault(fm.group("host"), [])
            cur["struct_fields"][fm.group("host")].append(fm.group("field"))
            continue
        am = _ANNO_RE.match(raw)
        if am:
            for n in re.split(r"[,\s]+", am.group("names").strip()):
                if n:
                    cur["types"][n] = am.group("type")
            continue
        if len(cur["lines"]) > guard.MAX_STMTS_PER_FUNC:
            cur.setdefault("reject", "too_many_stmts")
            continue
        for piece in _split_stmts(raw):
            cur["lines"].append(piece)
            cur["line_nos"].append(raw_no)
    return funcs



def _split_stmts(raw):
    """把一行按**括号深度 0** 的分号切成多条语句。

    只在确实切成多段时返回多段；其余原样返回 `[raw]`。
    理由：`A = [A;temp];` 的分号在 `[]` 里，是拼接不是语句分隔。
    """
    out, cur, depth = [], [], 0
    in_str = False
    for ch in raw:
        if ch == "%" and not in_str:
            break                       # 行尾注释：后面不再切
        if ch == "'":
            in_str = not in_str
        if not in_str:
            if ch in "([{":
                depth += 1
            elif ch in ")]}":
                depth -= 1
            elif ch == ";":
                if depth == 0:
                    seg = "".join(cur).strip()
                    if seg:
                        out.append(seg)
                    cur = []
                    continue
        cur.append(ch)
    seg = "".join(cur).strip()
    if seg:
        out.append(seg)
    return out if len(out) > 1 else [raw]

def _var_line(kind, name, f):
    """`arg:x:f64:3` —— 形状已知就写出来，不知道就不写（发射器会发 TODO）。"""
    dt = f["types"].get(name, "f64")
    dims = f["shapes"].get(name) or []
    if dims:
        return "%s:%s:%s:%s" % (kind, name, dt, ",".join(dims))
    return "%s:%s:%s" % (kind, name, dt)


#: 表达式里的一个"原子"：名字 / 整数 / 调用或下标
_EXPR_SIDE = re.compile(
    r"^(?:([A-Za-z_]\w*)\s*\(\s*([A-Za-z_]\w*|\d+)\s*"
    r"(?:,\s*([A-Za-z_]\w*|\d+)\s*)?\)"
    # R1594/P1-5：浮点/负/科学计数法字面量可作二元表达式的一侧
    # （早前只有 `\d+`，`a + 0.5` 落到 unmapped）。
    r"|(-?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)|([A-Za-z_]\w*))$")


def _side_atom(text):
    """把表达式的一侧解析成 ('call', fname, arg) / ('num', n) / ('name', n)。"""
    m = _EXPR_SIDE.match(text.strip())
    if not m:
        # R1594/P1-7：递归/调用实参可以是算术表达式 `f(n - 1)`（原 regex 只认名字/数字，
        # 于是递归自调用整句 unmapped）。单实参在这里保留原表达式，由 _lower_binary
        # 在调用前先降成临时量；双参下标仍走 _EXPR_SIDE。
        _mc = re.match(r"^([A-Za-z_]\w*)\s*\((.*)\)$", text.strip())
        if _mc and "," not in _mc.group(2) and _mc.group(2).strip():
            return ("call", _mc.group(1), _mc.group(2).strip(), None)
        return None
    if m.group(1):
        # 第三组是**第二个下标**（2-D 下标 `A(i,j)`）；没有就是 None
        return ("call", m.group(1), m.group(2), m.group(3))
    if m.group(4):
        return ("num", m.group(4))
    if m.group(5):
        return ("name", m.group(5))
    return None


#: **热路径上的三个字面量模式**（R1315）。它们每次算子/条件都要跑一遍，
#: `re.match(r"...")` 每次都要走一遍 "查缓存 + 组 key"，实测占 to_mir 的 6%。
#: 预编译成常量后只剩一次 `.match()` 调用（语义逐字不变）。
_CALL_TOK = re.compile(r"^([A-Za-z_]\w*)\s*\((.*)\)$")
_ATOM_TOK = re.compile(r"^[A-Za-z_]\w*$|^[-+]?\d+(\.\d+)?$")
_CALL_ONLY = re.compile(r"^[A-Za-z_]\w*\s*\(.*\)$")


def _cond_side(text, shapes, counter, out):
    """条件的一侧 → 可直接参与比较的名字/字面量。

    `A(i,2)` 这类先降成临时量；降不了返回 None（调用方如实记 unmapped）。
    """
    t = (text or "").strip()
    m = _CALL_TOK.match(t)
    if not m:
        return t if _ATOM_TOK.match(t) else None
    # R1581：谓词别名调用（isvector/isscalar/rows/isscalar/isfinite/...）可作条件一侧 ——
    # 单条件 `if (! isvector(x))` / `while (isscalar(a))` 原先走 parse_line 找不到算子。
    if (re.match(r"^(?:%s)$" % _PRED_FNS, m.group(1))
            and re.match(r"^\s*[A-Za-z_]\w*\s*$", m.group(2))):
        counter[0] += 1
        tmp = "__c%d" % counter[0]
        if _lower_pred_alias(
                out, "%s = %s(%s);" % (tmp, m.group(1), m.group(2).strip()),
                counter):
            return tmp
        counter[0] -= 1
    # **实参里的子调用先降级**（自底向上）：
    # `if prod(size(value)) == 1` 的内层 `size(value)` 必须先变临时量，
    # 否则整个条件降不了 —— 这类形态占 `cond` 的 1/3。
    raw = _split_args_top(m.group(2))
    lowered = []
    for a in raw:
        # 单元素括号字面量：`isequal(x(1), [0])` 的 `[0]` 等价于标量 0（2027-01-02）
        _lit = re.match(r"^\[\s*(-?\d+(?:\.\d+)?)\s*\]$", a.strip())
        if _lit:
            lowered.append(_lit.group(1))
            continue
        if _CALL_ONLY.match(a):
            sub = _cond_side(a, shapes, counter, out)
            if sub is None:
                return None
            lowered.append(sub)
        else:
            lowered.append(a)
    counter[0] += 1
    tmp = "__c%d" % counter[0]
    # `size(x)` 单参：`parse_line` 会退化成 OP-INDEX（OP-SIZE 的 sample 是双参），
    # 这里直接发算子。
    if m.group(1) == "size" and len(lowered) == 1:
        out.append("op:OP-SIZE:%s:%s" % (tmp, lowered[0]))
        return tmp
    use = operators.parse_line("%s = %s(%s);" % (tmp, m.group(1), ",".join(lowered)))
    if use is not None and use["operator"] != "OP-INDEX":
        out.append("op:%s:%s:%s" % (use["operator"], tmp, ":".join(use["args"])))
        return tmp
    counter[0] -= 1
    # **严格性**：只有括号前的名字确实是本函数的变量，才当"取下标"。
    # 否则（`prod` / `isinf` 这类未实现的库函数）必须返回 None ——
    # 早前会发 `op:OP-INDEX:__c:prod:__c1`，**假算子会静默算错**。
    if not _is_known_var(_CUR_F or {}, m.group(1)):
        return None
    return _index_operand(m.group(1), lowered, shapes, counter, out.append)


def _split_args_top(s):
    """按**顶层逗号**拆实参（括号内的逗号不算）。"""
    parts, depth, cur = [], 0, []
    for ch in s:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append("".join(cur))
            cur = []
            continue
        cur.append(ch)
    parts.append("".join(cur))
    return [p.strip() for p in parts if p.strip()]


def _lin_token(ia, ib, rows, counter, emit):
    """`A(ia, ib)` 的**列优先线性下标**：返回可直接用于 OP-INDEX 的 token。

    唯一实现：单独赋值 / 表达式操作数 / 条件 三处都调这里。
    双字面量在生成期算成常量；含变量则发 setb 链。
    """
    if ia.isdigit() and ib.isdigit():
        return str(int(ia) + (int(ib) - 1) * rows)
    if not (re.match(r"^[A-Za-z_]\w*$|^\d+$", ia)
            and re.match(r"^[A-Za-z_]\w*$|^\d+$", ib)):
        return None
    counter[0] += 1
    t1 = "__j%d" % counter[0]
    counter[0] += 1
    t2 = "__l%d" % counter[0]
    emit("var:%s:i64" % t1)
    emit("var:%s:i64" % t2)
    emit("setb:%s:sub:%s:1" % (t1, ib))
    emit("setb:%s:mul:%s:%d" % (t2, t1, rows))
    emit("setb:%s:add:%s:%s" % (t1, ia, t2))
    return t1


#: 条件取反（`while c` → `if (!c) break`）
_CMP_INV = {"le": "gt", "lt": "ge", "ge": "lt", "gt": "le",
            "eq": "ne", "ne": "eq"}


def _while_with_expr(wm, shapes, counter, out):
    """把需要降级的 while 条件改写成循环内重算；成功返回 True。"""
    lhs = _cond_side(wm.group("var"), shapes, counter, out)
    rhs = _cond_side(wm.group("rhs"), shapes, counter, out)
    if lhs is None or rhs is None:
        return False
    out.append("if:%s:%s:%s" % (lhs, _CMP_INV[_CMP[wm.group("cmp")]], rhs))
    out.append("break")
    out.append("end")            # 收束上面这个 if（它不进 blocks，故不 pop）
    return True


#: 裸条件：`if <expr>`（无比较运算符）
_IF_BARE = re.compile(r"^if\s+(?P<expr>~?\s*[A-Za-z_]\w*\s*(?:\(.*\))?|[^()\s]+)\s*$")
_WHILE_BARE = re.compile(r"^while\s+(?P<expr>~?\s*[A-Za-z_]\w*\s*(?:\(.*\))?|[^()\s]+)\s*$")


def _emit_bare_cond(kw, m, shapes, counter, out):
    """`if expr` -> `if:tmp:ne:0`；`if ~expr` -> `if:tmp:eq:0`。

    expr 可以是名字或 `f(x)`。取反是**必要**的：真实代码里 `~isempty(x)`
    远比 `isempty(x)` 常见（YALMIP 里 26 处 isempty 全是取反形态）。
    """
    expr = m.group("expr").strip()
    neg = False
    if expr.startswith("~"):
        neg = True
        expr = expr[1:].strip()
    elif expr.startswith("not "):
        neg = True
        expr = expr[4:].strip()
    tok = _cond_side(expr, shapes, counter, out)
    if tok is None:
        return False
    out.append("%s:%s:%s:0" % (kw, tok, "eq" if neg else "ne"))
    return True


#: 比较符 -> MIR 算子 id（R1573：条件原子降成 0/1 临时量用）
_CMP_OP_ID = {"==": "OP-EQ", "~=": "OP-NE", "<": "OP-LT", "<=": "OP-LE",
              ">": "OP-GT", ">=": "OP-GE"}


def _strip_wrapping_parens(t):
    """剥掉**正好包住整段**的冗余括号；`(a) && (b)` 不会被剥。"""
    t = (t or "").strip()
    while len(t) >= 2 and t[0] == "(" and t[-1] == ")":
        d, ok = 0, True
        for i, ch in enumerate(t):
            if ch == "(":
                d += 1
            elif ch == ")":
                d -= 1
                if d == 0 and i != len(t) - 1:
                    ok = False
                    break
        if not ok or d != 0:
            break
        t = t[1:-1].strip()
    return t


def _split_top_logical(cond):
    """按**顶层**（括号深度 0）的 `&&` / `||` 切成 [(atom, sep_after)]。"""
    tokens = []
    d, buf, i, n = 0, [], 0, len(cond)
    while i < n:
        ch = cond[i]
        if ch == "(":
            d += 1
        elif ch == ")":
            d -= 1
        if d == 0 and cond.startswith(("&&", "||"), i):
            tokens.append(("".join(buf).strip(), cond[i:i + 2]))
            buf = []
            i += 2
            continue
        buf.append(ch)
        i += 1
    tokens.append(("".join(buf).strip(), None))
    return tokens


def _split_top_cmp(a):
    """找**顶层**（括号外）的比较符；返回 (lhs, cmp, rhs) 或 None。"""
    d, i, n = 0, 0, len(a)
    while i < n:
        ch = a[i]
        if ch == "(":
            d += 1
        elif ch == ")":
            d -= 1
        elif d == 0:
            two = a[i:i + 2]
            if two in ("==", "~=", "<=", ">="):
                return a[:i].strip(), two, a[i + 2:].strip()
            if ch in "<>":
                return a[:i].strip(), ch, a[i + 1:].strip()
        i += 1
    return None


def _cond_operand_tok(text, f, counter, out):
    """条件里比较的一侧 → 可作算子实参的 token（数字落 const 临时量）。

    支持名字、数字与 `f(x)`（走 `_cond_side` —— 与单比较条件同一入口）。
    **i64 标量操作数拒绝**（R1574）：`op:OP-LT` 只收 `mlc_array`，拿 `int64_t`
    去编 C 会 `gcc` 失败（实测 `while (i < 5 && a < 10)`）；这档如实返回 None
    让调用方退回 `if:0:eq:1` + unmapped，而不是吐出不编译的 C。
    """
    shapes = f.get("shapes") or {}
    mark = len(out)
    # 谓词别名作原子（R1580）：`if (isvector(a) && ...)` / `if (rows(a) == 1 || ...)`
    am = _PRED_CALL_RE.match(text or "")
    if am:
        counter[0] += 1
        tmp = "m2c_r%d" % counter[0]
        if _lower_pred_alias(out, "%s = %s(%s);" % (tmp, am.group(1), am.group(2)),
                             counter):
            return tmp
        del out[mark:]
        return None
    tok = _cond_side(text, shapes, counter, out)
    if tok is None:
        del out[mark:]
        return None
    if re.match(r"^-?\d+(?:\.\d+)?$", tok):
        counter[0] += 1
        k = "m2c_k%d" % counter[0]
        out.append("const:%s:%s" % (k, tok))
        return k
    types = f.get("types") or {}
    is_i64 = (types.get(tok) == "i64"
              or tok in (f.get("_scalars") or ())
              or tok in (f.get("locals") or [])
              or tok in (f.get("loopvars") or ())
              or any(re.match(r"^for\s+%s\s*=" % re.escape(tok), ln.strip())
                     for ln in (f.get("lines") or [])))
    if is_i64 and not tok.startswith(("__", "m2c_")):
        # R1593：`while (i < 5 && a < 10)` —— i64 标量操作数经 OP-SCALAR 包成
        # 1×1 f64 数组，就能走既有 OP-LT/OP-AND 链（此前整句拒成 unmapped）。
        counter[0] += 1
        w = "m2c_w%d" % counter[0]
        out.append("op:OP-SCALAR:%s:%s" % (w, tok))
        return w
    return tok


def _cond_atom_to_bool(atom, f, counter, out):
    """条件原子 -> 0/1 临时量名；降不了返回 None。

    原子可以是：比较（两侧都可含调用，如 `sum(a) > 2`）· 裸表达式（`isempty(x)`）·
    取反（`~名字` / `~调用`）。R1574：相比 R1573 只认"标识符/数字比较"，扩展为
    与单比较条件同一套 `_cond_side` 入口。
    """
    a = _strip_wrapping_parens(atom)
    if not a:
        return None
    # 括号里的复合条件（如 `(a > 1 || b > 2) && c > 3` 的原子）：递归降级（R1576）
    # 注意��只有**顶层**真有 `&&`/`||` 才递归；否则 `x > (a && b)` 里剥括号后
    # split 不出顶层分隔符，会把同一个串再喂回来 → RecursionError（R1576 踩过）。
    if ("&&" in a or "||" in a) and not a.startswith(("~", "!")):
        _tk = _split_top_logical(a)
        if any(sep is not None for _, sep in _tk):
            mark = len(out)
            v = _lower_logical_chain(a, f, counter, out)
            if v is None:
                del out[mark:]
                return None
            return v
    neg = False
    if a.startswith(("~", "!")):
        neg = True
        a = _strip_wrapping_parens(a[1:])
        if not a:
            return None
    sp = _split_top_cmp(a)
    if sp is not None:
        lhs, cmp_, rhs = sp
        op = _CMP_OP_ID[cmp_]
        lt = _cond_operand_tok(lhs, f, counter, out)
        if lt is None:
            return None
        rt = _cond_operand_tok(rhs, f, counter, out)
        if rt is None:
            return None
        counter[0] += 1
        t = "m2c_c%d" % counter[0]
        out.append("op:%s:%s:%s:%s" % (op, t, lt, rt))
    else:
        tok = _cond_operand_tok(a, f, counter, out)
        if tok is None:
            return None
        counter[0] += 1
        k = "m2c_k%d" % counter[0]
        counter[0] += 1
        t = "m2c_c%d" % counter[0]
        out.append("const:%s:0" % k)
        out.append("op:%s:%s:%s:%s"
                   % ("OP-EQ" if neg else "OP-NE", t, tok, k))
        neg = False
    if neg:
        counter[0] += 1
        k = "m2c_k%d" % counter[0]
        counter[0] += 1
        t2 = "m2c_c%d" % counter[0]
        out.append("const:%s:0" % k)
        out.append("op:OP-EQ:%s:%s:%s" % (t2, t, k))
        t = t2
    return t


def _lower_logical_chain(cond, f, counter, out, final_lhs=None):
    """把含 `&&` / `||` 的条件表达式降成 0/1 临时量；降不了返回 None。

    `final_lhs`（R1583）：最后一次合并的结果直接写进这个名字（赋值右侧用），
    不再建临时量 —— 也就不用再补一条 OP-COPY/set。
    """
    cond = _strip_wrapping_parens(cond)
    if "&&" not in cond and "||" not in cond:
        return None
    tokens = _split_top_logical(cond)
    if any(not atom for atom, _ in tokens):
        return None
    if not any(sep is not None for _, sep in tokens):
        return None            # 顶层没有分隔符：别把原串再当原子递归回来
    # 按顶层 `||` 分组；组内都是 `&&`
    groups = []
    cur_atoms, cur_ops = [], []
    for atom, sep in tokens:
        cur_atoms.append(atom)
        cur_ops.append(sep)
        if sep == "||" or sep is None:
            groups.append((cur_atoms, cur_ops[:-1]))
            cur_atoms, cur_ops = [], []

    total_combines = sum(len(g_ops) for _, g_ops in groups) + (len(groups) - 1)
    done = [0]

    def _dst():
        done[0] += 1
        if final_lhs is not None and done[0] == total_combines:
            return final_lhs
        counter[0] += 1
        return "m2c_c%d" % counter[0]

    vals = []
    for g_atoms, g_ops in groups:
        v = _cond_atom_to_bool(g_atoms[0], f, counter, out)
        if v is None:
            return None
        for op_raw, atom in zip(g_ops, g_atoms[1:]):
            if op_raw != "&&":
                return None
            w = _cond_atom_to_bool(atom, f, counter, out)
            if w is None:
                return None
            t = _dst()
            out.append("op:OP-AND:%s:%s:%s" % (t, v, w))
            v = t
        vals.append(v)

    v = vals[0]
    for w in vals[1:]:
        t = _dst()
        out.append("op:OP-OR:%s:%s:%s" % (t, v, w))
        v = t
    return v


#: `lhs = <含 && / || 的表达式>`（R1583）：赋值右侧的逻辑组合
_LOGICAL_ASSIGN_RE = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*(.+?)\s*;?\s*$")


def _lower_logical_assign(out, code, f, counter):
    """`istab = isnumeric(T) && ~ isvector(T);` → 与条件同一套原子降级，结果直接写 lhs。"""
    m = _LOGICAL_ASSIGN_RE.match(code)
    if not m:
        return False
    lhs, rhs = m.group(1), m.group(2).strip().rstrip(";").strip()
    if "&&" not in rhs and "||" not in rhs:
        return False
    if lhs in (f.get("_scalars") or ()):      # i64 标量左值不走 0/1 数组链
        return False
    mark = len(out)
    v = _lower_logical_chain(rhs, f, counter, out, final_lhs=lhs)
    if v is None:
        del out[mark:]
        return False
    return True


_SAFE_CALLS = frozenset((
    "rows", "columns", "isscalar", "isvector", "ismatrix", "isfloat",
    "islogical", "isnumeric", "ischar", "isreal", "isfinite", "isempty",
    "isinf", "isnan", "numel", "length", "size", "sum", "mean", "max",
    "min", "prod", "any", "all", "nnz"))


def _has_risky_rhs(cond):
    """R1594/B3：短路只对「后续原子含调用/下标」这类可能运行期出错的 RHS 做惰性块；
    纯比较/取反（无调用或只含安全谓词/归约）继续走既有 OP-AND/OR 化简 ——
    无副作用，语义等价，同时保持既有 MIR 形状（自证/夹具稳定）。"""
    toks = _split_top_logical(_strip_wrapping_parens(cond))
    atoms = [a for a, _ in toks]
    for a in atoms[1:]:
        for m in re.finditer(r"([A-Za-z_]\w*)\s*\(", a):
            if m.group(1) not in _SAFE_CALLS:
                return True
    return False


def _lazy_atom_truth(atom, f, counter, out):
    """原子 → i64 0/1 标量临时量（若原子本身是括号内复合逻辑则递归惰性求值）。"""
    inner = _strip_wrapping_parens(atom)
    tk = _split_top_logical(inner)
    if any(sep is not None for _, sep in tk):
        return _lazy_eval_expr(inner, f, counter, out)
    v = _cond_atom_to_bool(atom, f, counter, out)
    if v is None:
        return None
    counter[0] += 1
    r = "m2c_l%d" % counter[0]
    out.append("var:%s:i64" % r)
    out.append("set:%s:0" % r)
    out.append("if:%s:ne:0" % v)
    out.append("set:%s:1" % r)
    out.append("end")
    return r


def _lazy_and_group(atoms, f, counter, out):
    """AND 组惰性求值：前一个原子为假时，后续原子的 `op:` 被包在 if 块内不执行。"""
    counter[0] += 1
    r = "m2c_l%d" % counter[0]
    out.append("var:%s:i64" % r)
    out.append("set:%s:0" % r)

    def chain(i):
        v = _lazy_atom_truth(atoms[i], f, counter, out)
        if v is None:
            return False
        out.append("if:%s:ne:0" % v)
        if i + 1 < len(atoms):
            if not chain(i + 1):
                return False
        else:
            out.append("set:%s:1" % r)
        out.append("end")
        return True

    return r if chain(0) else None


def _lazy_eval_expr(expr, f, counter, out):
    """惰性短路条件求值：`A && B || C` 按优先级/括号尽量从左到右短路。"""
    e = _strip_wrapping_parens(expr)
    tks = _split_top_logical(e)
    if not any(sep is not None for _, sep in tks):
        return _lazy_atom_truth(e, f, counter, out)
    atoms = [a for a, _ in tks]
    seps = [s for _, s in tks[:-1]]
    groups = []
    cur = [atoms[0]]
    for i, sep in enumerate(seps):
        if sep == "&&":
            cur.append(atoms[i + 1])
        else:
            groups.append(cur)
            cur = [atoms[i + 1]]
    groups.append(cur)
    buf = []
    if len(groups) == 1:
        rr = _lazy_and_group(groups[0], f, counter, buf)
        if rr is not None:
            out.extend(buf)
        return rr
    first = _lazy_and_group(groups[0], f, counter, buf)
    if first is None:
        return None
    counter[0] += 1
    r = "m2c_l%d" % counter[0]
    buf.append("var:%s:i64" % r)
    buf.append("set:%s:0" % r)
    buf.append("if:%s:ne:0" % first)
    buf.append("set:%s:1" % r)
    buf.append("end")
    for g in groups[1:]:
        buf.append("if:%s:eq:0" % r)
        gg = _lazy_and_group(g, f, counter, buf)
        if gg is None:
            return None
        buf.append("if:%s:ne:0" % gg)
        buf.append("set:%s:1" % r)
        buf.append("end")
        buf.append("end")
    out.extend(buf)
    return r


def _lower_if_logical(code, f, counter, out):
    """`if (a > 2 && sum(a) < 5)` → 0/1 链 + `if:<tmp>:ne:0`（R1573/R1574）。"""
    m = re.match(r"^if\s+(.+)$", code.strip())
    if not m:
        return False
    raw_cond = m.group(1)
    cond = _strip_wrapping_parens(raw_cond)
    mark = len(out)
    if _has_risky_rhs(cond):
        buf = []
        v = _lazy_eval_expr(cond, f, counter, buf)
        if v is not None:
            out.extend(buf)
            out.append("if:%s:ne:0" % v)
            return True
        # 惰性路径失败：退回既有 eager 链（可能也失败，保持原行为）
    v = _lower_logical_chain(raw_cond, f, counter, out)
    if v is None:
        del out[mark:]          # 失败不留半截条件码
        return False
    out.append("if:%s:ne:0" % v)
    return True


def _lower_while_logical(code, f, counter, out):
    """`while (<含 && / ||>)` → `while:1:eq:1` + 循环体首行重算条件 + 假则 break。

    与单比较 while 的 `_while_with_expr` 同一形态：条件每轮在循环体内重算，
    不能在循环外只算一次（否则是旧值）。失败返回 False（调用方走占位 + unmapped）。
    """
    m = re.match(r"^while\s+(.+)$", code.strip())
    if not m:
        return False
    cond = _strip_wrapping_parens(m.group(1))
    if "&&" not in cond and "||" not in cond:
        return False
    mark = len(out)
    if _has_risky_rhs(cond):
        buf = []
        v = _lazy_eval_expr(cond, f, counter, buf)
        if v is not None:
            out.extend(buf)
            counter[0] += 1
            k = "m2c_k%d" % counter[0]
            out.append("const:%s:0" % k)
            out.append("if:%s:eq:%s" % (v, k))
            out.append("break")
            out.append("end")
            return True
    v = _lower_logical_chain(cond, f, counter, out)
    if v is None:
        del out[mark:]
        return False
    counter[0] += 1
    k = "m2c_k%d" % counter[0]
    out.append("const:%s:0" % k)
    out.append("if:%s:eq:%s" % (v, k))
    out.append("break")
    out.append("end")          # 收束上面这个 if（它不进 blocks，故不 pop）
    return True


def _emit_cond(kw, m, shapes, counter, out, allow_lower=True):
    """`if` / `while` 共用的条件发射；降不了返回 False（调用方记 unmapped）。

    唯一入口：条件两侧都走 `_cond_side`（它负责把 `A(i,2)` 降成临时量）。

    `allow_lower=False`（while 用）：降级语句只会被发射到循环**之前**，
    只求值一次 —— 循环里就是旧值。宁可拒绝，也不静默算错。
    """
    if not allow_lower:
        for side in (m.group("var"), m.group("rhs")):
            t = (side or "").strip()
            if "(" in t:
                return False
    lhs = _cond_side(m.group("var"), shapes, counter, out)
    rhs = _cond_side(m.group("rhs"), shapes, counter, out)
    if lhs is None or rhs is None:
        return False
    out.append("%s:%s:%s:%s" % (kw, lhs, _CMP[m.group("cmp")], rhs))
    return True


#: `A = []` —— 空数组（numel 0）
_EMPTY_RE = re.compile(r"^([A-Za-z_]\w*)\s*=\s*\[\s*\]\s*;?$")


def _index_operand(name, args, shapes, counter, emit):
    """把 `name(a[,b])` 降到临时量，返回临时名；降不了返回 None。

    **唯一的**下标降级入口：单独赋值 / 表达式操作数 / 条件，三处都走这里。
    """
    if len(args) == 1:
        # R1594/P1-6：条件/表达式里的算术下标 `a(i+1)`：先经 _compile_arith 降成
        # i64 临时量，再交给 OP-INDEX（早前直接塞 `i+1` 裸 token → TODO(arg)）。
        _a0 = (args[0] or "").strip()
        if not re.match(r"^(?:[A-Za-z_]\w*|-?\d+|end(?:\s*[+-]\s*\d+)?)$", _a0):
            _buf = []
            _at = _compile_arith(_a0, _buf, counter)
            if _at is None:
                return None
            for _ln in _buf:
                emit(_ln)
            _a0 = _at
        counter[0] += 1
        tmp = "__t%d" % counter[0]
        # 先问算子表：`isempty(x)` / `sum(x)` 是**算子**，不是「对名为 isempty 的数组取下标」
        use = operators.parse_line("%s = %s(%s);" % (tmp, name, _a0))
        if use is not None and use["operator"] != "OP-INDEX":
            emit("op:%s:%s:%s" % (use["operator"], tmp,
                                  ":".join(use["args"])))
            return tmp
        emit("op:OP-INDEX:%s:%s:%s" % (tmp, name, _a0))
        return tmp
    if len(args) == 2:
        shp = (shapes or {}).get(name)
        if not shp or len(shp) != 2:
            return None
        lin = _lin_token(args[0], args[1], int(shp[0]), counter, emit)
        if lin is None:
            return None
        counter[0] += 1
        tmp = "__t%d" % counter[0]
        emit("op:OP-INDEX:%s:%s:%s" % (tmp, name, lin))
        return tmp
    return None


#: 纯输出/计时类调用：不产生数据，丢弃安全（`error` 不在此列 —— 它是控制流）
_SIDE_EFFECT_OK = frozenset((
    "disp", "display", "fprintf", "printf", "sprintf", "clc", "clear",
    "close", "close all", "more", "more on", "more off", "tic", "toc",
    "drawnow", "pause", "warning", "format", "echo", "beep",
    "fclose", "frewind",
    # 显式绘图 side-effect 策略：嵌入数值切片不产生绘图语义，独立调用丢弃并记录 dropped
    "figure", "plot", "title", "xlabel", "ylabel", "subplot", "sgtitle",
    "axis", "grid", "hold", "legend", "xlim", "ylim", "semilogx", "semilogy",
    "stem", "bar", "scatter", "surf", "mesh", "shading", "view",
    "colormap", "colorbar", "zlabel", "lighting", "material",
    "camlight", "rotate3d",
))

#: 无括号绘图命令（`shading interp` / `colormap hot` / `hold on` / `grid on`）：
#: 只在语句以 `命令 + 非赋值参数` 形态出现时丢弃，避免误伤变量/赋值。
_PLOT_CMD_OK = frozenset((
    "shading", "colormap", "view", "hold", "grid", "axis",
    "lighting", "material", "camlight", "rotate3d",
))


def _fix_scalar_array_conflict(out):
    """把「同一名字既当数组又当 i64 标量」修正为**只当数组**。

    判据保守：
      * 数组名 = 出现在 fill: / call: / call2: / op: 的**左值**位置
      * 对这些名字：删掉 `var:<n>:i64`；把 `set:<n>:<数字>` 改成 `const:<n>:<数字>`
        （const 的语义正是"把 1x1 的值写进数组"）
      * `setb:` 涉及表达式，遇到就**保留不动**（宁可让它在那条语句上失败，也不猜）
    """
    array_names = set()
    for ln in out:
        if ln.startswith("fill:"):
            array_names.add(ln.split(":")[1])
        elif ln.startswith("call:"):
            array_names.add(ln.split(":")[1])
        elif ln.startswith("call2:"):
            for n in ln.split(":")[1].split(","):
                array_names.add(n.strip())
        elif ln.startswith("op:"):
            parts = ln.split(":")
            if len(parts) > 2:
                array_names.add(parts[2])
        elif ln.startswith(("arg:", "ret:")):
            # 形参 / 返回值永远是 mlc_array（不是 i64 标量）
            parts = ln.split(":")
            if len(parts) > 1:
                array_names.add(parts[1])
    # **传递闭包**：`set:X:Y`（Y 是数组）=> X 也是数组。
    # 缺这一条时，`last_monoms = all_monoms` 会被留成 i64，
    # 生成的 C 是 `int64_t x = <mlc_array>` —— 编译期才炸（YALMIP 实测）。
    changed = True
    while changed:
        changed = False
        for ln in out:
            if not ln.startswith("set:"):
                continue
            parts = ln.split(":")
            if len(parts) < 3:
                continue
            lhs, rhs = parts[1], parts[2]
            if lhs in array_names:
                continue
            if re.match(r"^-?\d+(\.\d+)?$", rhs):
                continue                      # 字面量：仍是标量
            if rhs in array_names or rhs in ("true", "false"):
                array_names.add(lhs)
                changed = True
    if not array_names:
        return
    op_dst = set()
    for ln in out:
        if ln.startswith("op:"):
            _p = ln.split(":")
            if len(_p) > 2:
                op_dst.add(_p[2])     # `op:OP-SUB:<dst>:...` —— 左值在第 3 段
    fixed = []
    for ln in out:
        if ln.startswith("var:"):
            parts = ln.split(":")
            if len(parts) >= 3 and parts[1] in array_names and parts[2] == "i64":
                continue                      # 不再声明成 i64
        if ln.startswith("set:"):
            parts = ln.split(":")
            if len(parts) >= 3 and parts[1] in array_names and re.match(
                    r"^-?\d+(\.\d+)?$", parts[2]):
                if parts[1] in op_dst:
                    fixed.append("mov:%s:%s" % (parts[1], parts[2]))
                else:
                    fixed.append("const:%s:%s" % (parts[1], parts[2]))
                continue
        fixed.append(ln)
    out[:] = fixed


def _split_top(expr):
    """按**优先级**选顶层运算符切分（同级取最右，左结合）。

    返回 (左, 运算符, 右)，找不到返回 None。
    带 `.` 的运算符（`.*` `.\` `.'`）一律不处理 —— 交给调用方放弃，
    避免把元素级运算误当成标量运算。
    """
    if "." in expr and (".*" in expr or "./" in expr or ".\\" in expr):
        return None
    depth = 0
    best = None          # (优先级, 位置, 运算符, 宽度)
    i = 0
    n = len(expr)
    while i < n:
        ch = expr[i]
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif depth == 0 and i > 0:
            if expr.startswith(".^", i):
                # 元素级幂 `.^`（R1568）：优先级高于 * /（MATLAB：.^ 先于乘除）
                if best is None or 3 <= best[0]:
                    best = (3, i, ".^", 2)
                i += 2
                continue
            if ch in "+-*/":
                prev = expr[i - 1]
                if prev in "+-*/(":      # 一元 +/- 或紧跟左括号
                    i += 1
                    continue
                prec = 1 if ch in "+-" else 2
                if best is None or prec <= best[0]:
                    best = (prec, i, ch, 1)
        i += 1
    if best is None:
        return None
    _, i, ch, w = best
    return expr[:i].strip(), ch, expr[i + w:].strip()


def _top_colons(expr):
    """顶层（括号外）冒号位置：范围表达式 `lo:hi` 的冒号优先级低于加减。"""
    pos, d = [], 0
    for i, ch in enumerate(expr):
        if ch in "([":
            d += 1
        elif ch in ")]":
            d -= 1
        elif ch == ":" and d == 0:
            pos.append(i)
    return pos


#: `zeros(2,3)` / `ones(2,3)` —— 只认字面量维度（变量维度要运行期才知道，另说）
_CTOR_OPERAND_RE = re.compile(r"^(zeros|ones)\s*\(\s*(\d+)\s*,\s*(\d+)\s*\)$")


def _strip_outer_parens(e):
    """剥掉**包住整个表达式**的冗余括号；`(a)+(b)` 这种不剥。"""
    e = (e or "").strip()
    while len(e) >= 2 and e[0] == "(" and e[-1] == ")":
        depth = 0
        wraps = True
        for i, ch in enumerate(e):
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0 and i != len(e) - 1:
                    wraps = False      # 括号在中途就闭合 -> 不是整体包裹
                    break
        if not wraps:
            break
        e = e[1:-1].strip()
    return e


def _materialize(side, emit, counter, src_line=None, shapes=None,
                 fnames=None):
    """把一个操作数变成 MIR 里能用的名字。

    裸名/数字原样返回；`zeros(2,3)` / `ones(2,3)` 先落一条 `fill:`；
    还有顶层运算符的，递归降成一个临时量。返回 None 表示"降不了"。
    """
    side = (side or "").strip()
    if not side:
        return None
    # **`(lo:hi)'` 作为操作数**（2027-01-02）：`win = 0.5*(1 - cos(2*pi*(0:N-1)'/(N-1)))`
    # 这类把"生成序列并转置"嵌在表达式里的写法。此前只有整句 `y = (lo:hi)'`
    # 有专门分支（`_lower_paren_range_transpose`），一旦嵌进乘/除/函数实参就落
    # call2。这里把它当成一个普通操作数先物化成临时量（OP-RANGE + OP-TRANSPOSE），
    # 外层算术/调用照常降级。端点须无括号/冒号（与整句分支同一边界）。
    mrt = re.match(r"^\(\s*([^():]+?)\s*:\s*([^():]+?)\s*\)'\s*$", side)
    if mrt:
        lo = _materialize(mrt.group(1), emit, counter, src_line, shapes, fnames)
        hi = _materialize(mrt.group(2), emit, counter, src_line, shapes, fnames)
        if lo is None or hi is None:
            return None
        counter[0] += 1
        rng = "__rng%d" % counter[0]
        emit("op:OP-RANGE:%s:%s:%s" % (rng, lo, hi))
        counter[0] += 1
        tr = "__tr%d" % counter[0]
        emit("op:OP-TRANSPOSE:%s:%s" % (tr, rng))
        return tr
    # `(lo:hi)` 作为操作数（非转置）：`tVec = ((0:N-1) * hopSize) / fs` 等。
    mrg = re.match(r"^\(\s*([^():]+?)\s*:\s*([^():]+?)\s*\)\s*$", side)
    if mrg and not side.rstrip().endswith("'"):
        lo = _materialize(mrg.group(1), emit, counter, src_line, shapes, fnames)
        hi = _materialize(mrg.group(2), emit, counter, src_line, shapes, fnames)
        if lo is None or hi is None:
            return None
        counter[0] += 1
        rng = "__rng%d" % counter[0]
        emit("op:OP-RANGE:%s:%s:%s" % (rng, lo, hi))
        return rng
    # 顶层单冒号 `lo:hi`（括号已剥后）：`(0:k-1) * 2` 的操作数物化成 OP-RANGE。
    # 多冒号（`a:step:b` 三段 range）保持显式边界：不在这里猜步长。
    if ":" in side and not side.rstrip().endswith("'"):
        _cp = _top_colons(side)
        if len(_cp) == 1:
            lo = _materialize(side[:_cp[0]], emit, counter, src_line, shapes, fnames)
            hi = _materialize(side[_cp[0] + 1:], emit, counter, src_line, shapes, fnames)
            if lo is None or hi is None or lo == "" or hi == "":
                return None
            counter[0] += 1
            rng = "__rng%d" % counter[0]
            emit("op:OP-RANGE:%s:%s:%s" % (rng, lo, hi))
            return rng
    if not _split_top(side):
        mc = _CTOR_OPERAND_RE.match(side)
        if mc:
            counter[0] += 1
            t = "__e%d" % counter[0]
            emit("fill:%s:%s,%s:%s" % (t, mc.group(2), mc.group(3),
                                       "0" if mc.group(1) == "zeros" else "1"))
            return t
        # 函数调用作为操作数（单/多参）：`size(A,2)-1`、`mod(a,b)+1`、`abs(x)` 等
        mc2 = re.match(r"^([A-Za-z_]\w*)\s*\((.*)\)\s*$", side)
        if mc2 and mc2.group(2).strip():
            atxt = _split_args_top(mc2.group(2))
            ams = []
            for a in atxt:
                am = _materialize(a, emit, counter, src_line, shapes, fnames)
                if am is None:
                    ams = None
                    break
                ams.append(am)
            if ams is None:
                return None
            counter[0] += 1
            t = "__t%d" % counter[0]
            use = operators.parse_line(
                "%s = %s(%s);" % (t, mc2.group(1), ",".join(ams)))
            if use is not None and use["operator"] != "OP-INDEX":
                emit("op:%s:%s:%s" % (use["operator"], t, ":".join(use["args"])))
                return t
            if len(ams) in (1, 2) and _is_known_var(_CUR_F or {}, mc2.group(1)):
                # 统一下标入口：含 `A(i,2)` 的二维线性下标（此前这里只认 1 参，
                # 把 colsum_loop 的 `y = y + A(i,2)` 整句打回 unmapped）
                r_idx = _index_operand(mc2.group(1), ams, shapes or {},
                                       counter, emit)
                if r_idx is not None:
                    return r_idx
            if fnames and mc2.group(1) in fnames:
                emit("call:%s:%s:%s" % (t, mc2.group(1), ":".join(ams)))
                return t
            counter[0] -= 1
            return None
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
        if _top_colons(cur):
            # 冒号（范围）优先级低于加减：`0:k-1` 是 0:(k-1)，不能按减法拆
            break
        sp = _split_top(cur)
        if not sp:
            break
        left, op, right = sp
        spine.append((op, _strip_outer_parens(right)))
        cur = _strip_outer_parens(left)
    if not spine:
        # 单个函数调用但实参不是裸名/数字：`y = cos(2*pi*(0:N-1)'/(N-1))`。
        # 先把实参整体物化成临时量（支持嵌套括号/转置/范围），再按单参算子发射。
        # 此前 _split_top 为空 ⇒ 直接 False ⇒ 整句落 call2 unmapped。
        mc = re.match(r"^([A-Za-z_]\w*)\s*\((.*)\)\s*$", expr.strip())
        if mc:
            fname, arg = mc.group(1), mc.group(2).strip()
            _pool = (fname in fnames) if fnames else False
            if not _pool:
                _probe = operators.parse_line("%s = %s(__p);" % (lhs, fname))
                _pool = (_probe is not None and _probe["operator"] != "OP-INDEX")
            if _pool and arg and not re.match(
                    r"^(?:[A-Za-z_]\w*|-?\d+(?:\.\d+)?)$", arg):
                tmp = _materialize(arg, emit, counter, src_line, shapes, fnames)
                if tmp is not None:
                    use = operators.parse_line("%s = %s(%s);" % (lhs, fname, tmp))
                    if use is not None and use["operator"] != "OP-INDEX":
                        emit("op:%s:%s:%s"
                             % (use["operator"], lhs, ":".join(use["args"])))
                        return True
                    if fnames and fname in fnames:
                        emit("call:%s:%s:%s" % (lhs, fname, tmp))
                        return True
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


_BOOL_CMP_OP = {">=": "OP-GE", "<=": "OP-LE", "==": "OP-EQ",
                 "~=": "OP-NE", ">": "OP-GT", "<": "OP-LT"}


def _top_bool_op(expr):
    """顶层布尔/比较运算符（按优先级 | < & < 比较 < 算术）。返回 (pos, op, width) 或 None。"""
    d = 0
    or_pos = and_pos = None
    cmp = None
    i, n = 0, len(expr)
    while i < n:
        ch = expr[i]
        if ch in "([":
            d += 1
        elif ch in ")]":
            d -= 1
        elif d == 0:
            two = expr[i:i + 2]
            if ch == "|" and two != "||":
                or_pos = i
            elif ch == "&" and two != "&&":
                and_pos = i
            elif two in ("==", "~=", "<=", ">="):
                if cmp is None:
                    cmp = (i, two, 2)
                i += 2
                continue
            elif ch in "<>":
                if cmp is None:
                    cmp = (i, ch, 1)
            elif two in ("||", "&&"):
                return None            # 顶层短路算子暂不走布尔表达式降级
        i += 1
    if or_pos is not None:
        return (or_pos, "|", 1)
    if and_pos is not None:
        return (and_pos, "&", 1)
    return cmp


def _bool_operand(dst, s, fnames, emit, counter, src_line, shapes):
    """布尔/比较表达式的操作数 → 可直接作算子实参的 token（字面量落 const）。"""
    s = _strip_outer_parens((s or "").strip())
    if not s:
        return None
    if _top_bool_op(s) is not None:
        if _lower_bool_to(s, dst, fnames, emit, counter, src_line, shapes):
            return dst
        return None
    if re.match(r"^-?\d+(?:\.\d+)?$", s):
        counter[0] += 1
        k = "m2c_k%d" % counter[0]
        emit("const:%s:%s" % (k, s))
        return k
    if re.match(r"^[A-Za-z_]\w*$", s):
        return s
    # 算术表达式（含范围/调用）：物化成临时量
    if _lower_expr(dst, s, fnames, emit, counter, src_line, shapes):
        return dst
    # 单层算子调用（abs(x)/sum(x)）
    mc = re.match(r"^([A-Za-z_]\w*)\s*\(([^()]*)\)\s*$", s)
    if mc:
        use = operators.parse_line("%s = %s(%s);" % (dst, mc.group(1), mc.group(2)))
        if use is not None and use["operator"] != "OP-INDEX":
            emit("op:%s:%s:%s" % (use["operator"], dst, ":".join(use["args"])))
            return dst
    return None


def _lower_bool_to(expr, dst, fnames, emit, counter, src_line, shapes):
    """布尔/比较表达式赋值：`mask = (a >= 1 & a <= 2) | (a >= 5 & a <= 6)`。"""
    expr = _strip_outer_parens((expr or "").strip())
    top = _top_bool_op(expr)
    if top is None:
        return _lower_expr(dst, expr, fnames, emit, counter, src_line, shapes)
    pos, op, w = top
    left, right = expr[:pos].strip(), expr[pos + w:].strip()
    if not left or not right:
        return False
    if op in ("|", "&"):
        counter[0] += 1
        ta = "__b%d" % counter[0]
        a = _bool_operand(ta, left, fnames, emit, counter, src_line, shapes)
        if a is None:
            return False
        counter[0] += 1
        tb = "__b%d" % counter[0]
        b = _bool_operand(tb, right, fnames, emit, counter, src_line, shapes)
        if b is None:
            return False
        emit("op:%s:%s:%s:%s" % ("OP-OR" if op == "|" else "OP-AND", dst, a, b))
        return True
    counter[0] += 1
    ta = "__b%d" % counter[0]
    a = _bool_operand(ta, left, fnames, emit, counter, src_line, shapes)
    if a is None:
        return False
    counter[0] += 1
    tb = "__b%d" % counter[0]
    b = _bool_operand(tb, right, fnames, emit, counter, src_line, shapes)
    if b is None:
        return False
    emit("op:%s:%s:%s:%s" % (_BOOL_CMP_OP[op], dst, a, b))
    return True


def _lower_char_literal_assign(code, out, idx_counter):
    """`x = 'abc';` -> const + OP-HCAT 链（legacy C 切片用 ASCII 码向量物化）。

    返回 True 表示已处理；空字符串/含非常规引号等返回 False 走原 unmapped。
    """
    m = re.match(r"^([A-Za-z_]\w*)\s*=\s*([\'\"])(.*)\2\s*;?$", code)
    if not m:
        return False
    q, inner = m.group(2), m.group(3)
    cur = _CUR_F or {}
    # 仅支持“给函数入参赋字符串默认值”这一小形态（如 plotType='none'）；
    # 局部变量/返回值里的字符串字面量仍保持显式边界，避免把字符串误报为已支持。
    if m.group(1) not in (cur.get("args") or []):
        return False
    text = inner.replace(q + q, q)
    if not text:
        return False
    codes = [ord(ch) for ch in text]
    prev = None
    for cp in codes:
        idx_counter[0] += 1
        cn = "m2c_ch%d" % idx_counter[0]
        out.append("const:%s:%d" % (cn, cp))
        if prev is None:
            prev = cn
        else:
            idx_counter[0] += 1
            tmp = "m2c_chs%d" % idx_counter[0]
            out.append("op:OP-HCAT:%s:%s:%s" % (tmp, prev, cn))
            prev = tmp
    out.append("op:OP-ABS:%s:%s" % (m.group(1), prev))
    return True


def _char_const_vec(text, emit, counter):
    """字符字面量 -> const+OP-HCAT 临时量（1xN ASCII 数值向量），返回临时名。"""
    codes = [ord(ch) for ch in text]
    prev = None
    for cp in codes:
        counter[0] += 1
        cn = "m2c_ch%d" % counter[0]
        emit("const:%s:%d" % (cn, cp))
        if prev is None:
            prev = cn
        else:
            counter[0] += 1
            tmp = "m2c_chs%d" % counter[0]
            emit("op:OP-HCAT:%s:%s:%s" % (tmp, prev, cn))
            prev = tmp
    return prev


def _lower_lower_var(name, emit, counter):
    """ASCII `lower(name)` 展开：H = (name>=65)&(name<=90); out = name + 32*H。

    用已有逐元素算子（GE/LE/AND/MUL/ADD）表达，不引入新算子；小写字母与数字/符号原样。
    """
    def _bin(oid, a, b):
        counter[0] += 1
        t = "__lo%d" % counter[0]
        emit("op:%s:%s:%s:%s" % (oid, t, a, b))
        return t

    ks = []
    for val in (65, 90, 32):
        counter[0] += 1
        k = "__lo%d" % counter[0]
        emit("const:%s:%d" % (k, val))
        ks.append(k)
    ge = _bin("OP-GE", name, ks[0])
    le = _bin("OP-LE", name, ks[1])
    hit = _bin("OP-AND", ge, le)
    addv = _bin("OP-MUL", hit, ks[2])
    counter[0] += 1
    outn = "__lo%d" % counter[0]
    emit("op:OP-ADD:%s:%s:%s" % (outn, name, addv))
    return outn


def _lower_binary(lhs, left, op, right, fnames, emit, counter, src_line=0,
                  shapes=None):
    """把 `lhs = left op right` 降级；两侧都可以是 调用/下标。

    为什么要降级：MIR 是**语句级**的，没有嵌套表达式。真实代码里
    `r = r + v(1)`、`s = sum(v) + w` 到处都是 —— 直接在 MIR 里塞表达式，
    等于把"求值顺序"这个语义问题藏进发射器。拆成两条语句，顺序就写明了。

    `src_line` 会写到**每一条**派生语句前：同一条 MATLAB 语句拆成三条 C
    语句时，三条都应能回到同一行，不能只有第一条有映射。
    """
    def _emit(line):
        if src_line:
            emit("# src:%d" % src_line)
        emit(line)

    sides = []
    for text in (left, right):
        side = _side_atom(text)
        if side is None:
            return False
        sides.append(side)

    # **两侧都是 i64 标量 → 走 `setb:`，不要发 `op:OP-SUB`**（R946）。
    #
    # `lo = i - w`（i 是循环变量、w 被 `% @m2c i64` 标注）发成
    # `op:OP-SUB:lo:i:w` 后，`lo` 是个**算子产物**：既没有 `var:lo:i64`，
    # 也就不会被当成标量。于是紧接着的
    #     if lo < 1 … / k = lo / while k <= i
    # 全被判成"数组 vs 整数比较"，整个函数残缺（kern 的 moving_avg 就是这样，
    # 实测 9/10 里唯一的那一个）。
    #
    # 判据：左值两侧都是**已知的 i64**（`types` 标注或 `locals`），
    # 或一侧是整数字面量。数组参与的算术不走这条（那才是 OP-*）。
    def _is_i64(name):
        f = _CUR_F or {}
        if (f.get("types") or {}).get(name) == "i64":
            return True
        if name in (f.get("locals") or []):
            return True
        # `for i = 1:n` 的循环变量（R947）：它是 i64，但不在 `locals` 里
        # （在那里会与 `for (int64_t i = …)` 重复声明）。
        if name in (f.get("loopvars") or ()):
            return True
        # **不能只靠 `loopvars`**：它是"发射 `for:` 那一趟"才填的，而
        # `lo = i - w` 的降级发生在**更早**的一趟 —— 那时 `loopvars` 还是空的，
        # 于是这条 setb 路径永远不触发（R947 实测：读数一动不动）。
        # 直接从函数语句表里认循环变量。
        pat = r"^for\s+%s\s*=" % re.escape(name)
        for ln in (f.get("lines") or []):
            if re.match(pat, ln.strip()):
                return True
        return False

    def _side_is_i64(side):
        if side[0] == "num":
            return re.match(r"^-?\d+$", side[1]) is not None
        if side[0] == "name":
            return _is_i64(side[1])
        return False

    if op in ("+", "-", "*", "/") and all(_side_is_i64(s) for s in sides):
        _emit("var:%s:i64" % lhs)          # 先声明：否则发射器不知道它是标量
        _emit("setb:%s:%s:%s:%s"
              % (lhs, _BIN_OP[op], sides[0][1], sides[1][1]))
        return True

    operands = []
    for side in sides:
        if side[0] == "call":
            _, fname, arg, arg2 = side
            if arg2 is None and not re.match(r"^(?:[A-Za-z_]\w*|-?\d+(?:\.\d+)?)$", (arg or "").strip()):
                counter[0] += 1
                _at = "__arg%d" % counter[0]
                if not _lower_expr(_at, (arg or "").strip(), fnames, _emit,
                                   counter, src_line, shapes):
                    return False
                arg = _at
            if arg2 is not None:
                # `A(i,j)` 当操作数：先降成线性下标的临时量
                shp = (shapes or {}).get(fname)
                if not shp or len(shp) != 2:
                    return False       # 没有二维形状就算不出列偏移，如实放弃
                rows = int(shp[0])
                if arg.isdigit() and arg2.isdigit():
                    lin = str(int(arg) + (int(arg2) - 1) * rows)
                else:
                    # 两侧都可以是名字或数字（setb 的参数接受字面量）
                    if not (re.match(r"^[A-Za-z_]\w*$|^\d+$", arg)
                            and re.match(r"^[A-Za-z_]\w*$|^\d+$", arg2)):
                        return False
                    counter[0] += 1
                    t1 = "__j%d" % counter[0]
                    t2 = "__l%d" % counter[0]
                    _emit("var:%s:i64" % t1)
                    _emit("var:%s:i64" % t2)
                    _emit("setb:%s:sub:%s:1" % (t1, arg2))
                    _emit("setb:%s:mul:%s:%d" % (t2, t1, rows))
                    _emit("setb:%s:add:%s:%s" % (t1, arg, t2))
                    lin = t1
                counter[0] += 1
                tmp = "__t%d" % counter[0]
                _emit("op:OP-INDEX:%s:%s:%s" % (tmp, fname, lin))
                operands.append(tmp)
                continue
            counter[0] += 1
            tmp = "__t%d" % counter[0]
            # **算子优先**：`sum(z)` / `numel(z)` 是算子，即使工程里有同名 .m
            _use = operators.parse_line("%s = %s(%s);" % (tmp, fname, arg))
            if _use is not None and _use["operator"] != "OP-INDEX":
                _emit("op:%s:%s:%s"
                      % (_use["operator"], tmp, ":".join(_use["args"])))
            elif fname in fnames:
                _emit("call:%s:%s:%s" % (tmp, fname, arg))
            else:
                use = _use
                if use is not None and use["operator"] != "OP-INDEX":
                    _emit("op:%s:%s:%s"
                          % (use["operator"], tmp, ":".join(use["args"])))
                else:
                    _emit("op:OP-INDEX:%s:%s:%s" % (tmp, fname, arg))
            operands.append(tmp)
        elif side[0] == "num":
            # 立即数 → 形状 [1] 的 mlc_array（MATLAB 里标量就是 1×1）
            counter[0] += 1
            # **不要用 `__k%d`**（R1138）：GCC 在 x86-64 上把 `__k8` 及以后
            # 当作 AVX-512 mask 寄存器名保留，而 `__k1`..`__k7` 恰好可用 ——
            # 于是"前 7 个常量没事、第 8 个编译报 expected identifier before
            # numeric constant"。实测 144/300 个合成用例的 gcc 失败全因这一处。
            # 双下划线开头本就是保留区，换普通前缀。
            tmp = "m2c_k%d" % counter[0]
            _emit("const:%s:%s" % (tmp, side[1]))
            operands.append(tmp)
        else:
            operands.append(side[1])

    # 算子 ID 是 `OP-ADD`（与 operators.py 的目录一致），不是 C 函数名的 `add`
    _emit("op:OP-%s:%s:%s:%s"
          % (_BIN_OP[op].upper(), lhs, operands[0], operands[1]))
    return True


def oid0_is_slice(oid):
    return oid == "OP-SLICE"


#: unmapped 的原因分类（顺序即优先级：先判更"硬"的语义）。
#: 可安全丢弃的空操作语句（R969）：参数个数断言与环境指令。
#: 它们不产生计算、不影响结果，而 C 的签名已把元数固定在编译期。
_NOOP_RE = re.compile(
    r"^(narginchk|nargoutchk|pkg\s+load|more\s+off|format\s+\w+|beep|clc)")


_KIND_RULES = (
    ("cell", lambda t: "{" in t or "}" in t),
    # 结构体：`a.b` / `a.(e)`；排除 `.*` `./` `.\\` `.'` 与小数（它们也带点）
    ("struct", lambda t: _has_struct_ref(t)),
    # 字符串字面量：MATLAB 用单引号，C 里没有对应语义（且易与转置混淆）
    ("strlit", _has_string_literal),
    ("control", lambda t: t.startswith(("switch", "case", "try", "catch",
                                        "break", "continue", "return"))),
    # 块标记：上一层的 if 没被识别时，else/otherwise 会落到这里
    ("blockmarker", lambda t: t.strip() in ("else", "end", "otherwise")),
    # 纯副作用调用：不产生数据，移植时可安全降级为注释
    ("sideeffect", lambda t: t.split("(")[0].strip() in (
        "clc", "clear", "clear all", "close all", "more on", "more off",
        "disp", "display", "fprintf", "printf", "error", "warning", "assert",
        "tic", "toc", "drawnow", "pause")),
    ("cond", lambda t: t.startswith(("if ", "if(", "while ", "while("))),
    ("pc_form", lambda t: "(" in t and ("," in t or ":" in t)),
    ("nested", lambda t: t.count("(") >= 2),
)

#: 分类名的**字面量副本**（R1488）：外部工具要读它，而"读源码正则"太脆
#: （`("strlit", _has_string_literal)` 这种函数引用写法就漏了）。
KIND_NAMES = ("cell", "struct", "strlit", "control", "blockmarker",
              "sideeffect", "cond", "pc_form", "nested")
#: 副本与真表必须一致；不一致就是有人只改了一边。
assert KIND_NAMES == tuple(n for n, _ in _KIND_RULES), \
    "KIND_NAMES 与 _KIND_RULES 不同步"



def _fix_scalar_conflicts_per_func(lines):
    """按 `func:` 分块应用 `_fix_scalar_array_conflict`（名字是函数作用域）。"""
    res = []
    cur = []

    def flush():
        if cur:
            _fix_scalar_array_conflict(cur)
            res.extend(cur)

    for ln in lines:
        if ln.startswith("func:"):
            flush()
            cur = [ln]
        else:
            cur.append(ln)
    flush()
    return res

def _drop_shadowed_indices(lines):
    """`OP-INDEX` 的目标名若在函数内从未声明 -> 改写为 unmapped。

    为什么必须这么做：真实代码不会对"从未赋值过的数组"取下标；
    出现这种形态只可能是**内置函数名被当成了数组**（`find(x)`/`any(v)`…）。
    保留它 = 生成一份能跑但算错的 C。宁可如实报未实现。
    """
    out = []
    declared = set()
    for ln in lines:
        if ln.startswith("func:"):
            declared = set()
            out.append(ln)
            continue
        if ln.startswith(("arg:", "ret:")):
            parts = ln.split(":")
            if len(parts) > 1:
                declared.add(parts[1])
            out.append(ln)
            continue
        if ln.startswith("var:"):
            declared.add(ln[4:].split(":")[0])
            out.append(ln)
            continue
        if ln.startswith("op:"):
            parts = ln.split(":")
            if len(parts) > 3 and parts[1] == "OP-INDEX":
                arr = parts[3]
                if arr not in declared:
                    # R1594/P1-9：未知库函数调用 `y=foo(1)` 被降成 OP-INDEX 后不能误报
                    # shadowed（[A-Za-z_]\w*）—— 基名未声明且实参为字面量时明确归 unknown-call。
                    _why = "shadowed"
                    if len(parts) > 4 and re.match(r"^-?\d+(?:\.\d+)?$", parts[4] or ""):
                        _why = "unknown-call"
                    out.append("# why:%s" % _why)
                    out.append("unmapped:%s" % ln)
                    continue
                declared.add(parts[2])
                out.append(ln)
                continue
            if len(parts) > 2:
                declared.add(parts[2])
            out.append(ln)
            continue
        if ln.startswith(("fill:", "set:", "setb:", "const:")):
            parts = ln.split(":")
            if len(parts) > 1:
                declared.add(parts[1])
            out.append(ln)
            continue
        if ln.startswith(("call:", "call2:")):
            parts = ln.split(":")
            if len(parts) > 1:
                for x in parts[1].split(","):
                    declared.add(x.strip())
            out.append(ln)
            continue
        out.append(ln)
    return out


def reject_reason(f, srcfile=""):
    """整函数被拒的原因（逗号分隔）；空串表示未拒。

    唯一实现：`translate` 主流程与 `tools/shape_suggest.py` 都调这里，
    避免"四条规则写两遍、改一处漏一处"。
    """
    why = []
    va = [n for n in list(f["args"]) + list(f["rets"])
          if n in ("varargin", "varargout")]
    if va:
        why.append(",".join(va))
    # @类目录里的 .m 是**方法**：语义是分派，不是同名运算
    if srcfile and "@" in srcfile:
        why.append("method")
    if any(("{" in ln or "}" in ln) for ln in f["lines"]):
        why.append("cell")
    # R1594/P1-6：`obj.method(x)` 未声明对象方法调用 → 显式 reject:method 标签
    # （早前只落 unmapped ①，无拒收分类）。
    _mcall = re.compile(r"\b[A-Za-z_]\w*\s*\.\s*[A-Za-z_]\w*\s*\(")
    if any((not ln.lstrip().startswith("%")) and _mcall.search(ln)
           for ln in f["lines"]):
        why.append("method")
    # **已声明的**参数 struct 不算拒绝理由：它们会被展开成独立形参。
    # 未声明的一律拒绝 —— 解析器分不清"结构体字段"和"对象属性"。
    # **可扁平化的局部 struct 不应导致整函数被拒**（R985）。
    # `_collect_struct_hosts` 已经算出了"只以 `host.field` 形式出现、从不整体流转"
    # 的那些 host —— 它们会被 `_rewrite_struct_fields` 无损改写成 `host_field`。
    # 但这里原先只查 `struct_fields`（显式声明的），于是**局部 struct 全被判死**：
    # 实测 `s.a = 3; s.b = x; y = s.b + s.a;` 的 MIR 里扁平化其实已经成功
    # （`s_a` / `s_b` / `op:OP-ADD`），却仍多出一行 `reject:struct`，
    # 发射器据此把整个函数写成 `return MLC_UNIMPLEMENTED`。
    _sf = set(f.get("struct_fields") or {}) | set(_collect_struct_hosts(f) or ())
    if _sf:
        # 占位符**不能带点**：`X.` 本身还是"字段访问"，会被 _has_struct_ref 再抓一次。
        _pat = re.compile(r"\b(?:%s)\s*\." % "|".join(sorted(_sf)))
        _bad = any(_has_struct_ref(_pat.sub("S_", ln)) for ln in f["lines"])
    else:
        _bad = any(_has_struct_ref(ln) for ln in f["lines"])
    if _bad:
        why.append("struct")
    return ",".join(why)


def _has_struct_ref(t):
    """判断是否引用了结构体字段：`a.b` / `a.(e)`，但排除点运算与小数。

    **注释不算**：`% 见 foo.m` 里的 `foo.m` 长得和字段访问一模一样，
    但它不是代码 —— 一条注释不该把整个函数判成结构体。
    """
    import re as _re
    if (t or "").lstrip().startswith("%"):
        return False
    cleaned = (t.replace(".*", " ").replace("./", " ")
                .replace(".\\", " ").replace(".'", " "))
    cleaned = _re.sub(r"\d\.\d", " ", cleaned)          # 3.14 -> 空格
    return _re.search(r"[A-Za-z_]\w*\s*\.\s*(\w|\()", cleaned) is not None


#: 当前正在降级的函数（供 `_unmapped_kind` 判断"这个名字是不是变量"）。
#: 只用于**归因**，不影响任何语义；为空时退化为纯形式判断。
_CUR_F = None


def _split_paren_form(text, f=None):
    """把"含逗号的调用"细分成 `idx2`（真下标）与 `call2`（双参调用）。

    判据只有一条：括号前的名字是不是**本函数的变量/参数/返回值**。
    这不是语义猜测 —— 名字能否作为数组，本来就只有符号表知道。
    """
    m = re.match(r"^\s*([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*\(", text or "")
    if m is None:
        return "call2"                    # 裸调用 / 表达式里的调用
    callee = m.group(2)
    if f is not None and _is_known_var(f, callee):
        return "idx2"
    return "call2"


def _unmapped_kind(text):
    """给一条未映射语句归因；判不出来就老实写 other。"""
    t = (text or "").strip()
    for name, pred in _KIND_RULES:
        try:
            if pred(t):
                if name == "pc_form":
                    return _split_paren_form(t, _CUR_F)
                return name
        except Exception:      # noqa: BLE001 - 归因失败不该影响转换
            continue
    return "other"


#: 当前行的"原文"与"归一化文本"（R978）。
#:
#: 这两者必须分开：**解析**用归一化文本（`if (n == 0)` → `if n == 0`），
#: **诊断**用原文（用户按行号回看时，报告里的那句话必须和源码逐字一致）。
#: R970 只做了前者，GX2 的 `test_blocked_file_points_at_real_lines` 立刻红；
#: R972 于是整体回退 —— 代价是真实工程 45% 的未映射（`if (n == 0)` 这类）
#: 又回来了。这一版把两套文本分开，两头都满足。
_CUR_LINE = {"raw": "", "norm": ""}


def _emit_unmapped(out, kinds, text):
    """写一条 unmapped。分类用归一化文本，**展示用原文**。"""
    kind = _unmapped_kind(text)
    shown = text
    if (_CUR_LINE["norm"] and text == _CUR_LINE["norm"]
            and _CUR_LINE["raw"]):
        shown = _CUR_LINE["raw"]
    out.append("# why:%s" % kind)
    kinds[kind] = kinds.get(kind, 0) + 1
    out.append("unmapped:%s" % shown)


#: 比较赋值：`y = a > b` / `y = a >= 2` / `y = 2 == a`（R1570）
_CMP_ASSIGN_RE = re.compile(
    r"^\s*([A-Za-z_]\w*)\s*=\s*(\S+?)\s*(==|~=|<=|>=|<|>)\s*(\S+?)\s*;?\s*$")
_CMP_ASSIGN_OP = {">": "OP-GT", ">=": "OP-GE", "<": "OP-LT", "<=": "OP-LE",
                  "==": "OP-EQ", "~=": "OP-NE"}


def _lower_cmp_assign(out, code, counter):
    """把 `y = a cmp b` 降成 `op:OP-GT:y:a:b`（两侧是名字或数字）。成功返回 True。"""
    m = _CMP_ASSIGN_RE.match(code)
    if not m:
        return False
    lhs, a, cmp_, b = m.groups()
    op = _CMP_ASSIGN_OP.get(cmp_)
    if op is None:
        return False
    if not all(re.match(r"^[A-Za-z_]\w*$|^-?\d+(?:\.\d+)?$", x) for x in (a, b)):
        return False
    tmp = []
    for side in (a, b):
        if re.match(r"^-?\d+(?:\.\d+)?$", side):
            counter[0] += 1
            k = "m2c_k%d" % counter[0]
            out.append("const:%s:%s" % (k, side))
            tmp.append(k)
        else:
            tmp.append(side)
    out.append("op:%s:%s:%s:%s" % (op, lhs, tmp[0], tmp[1]))
    return True


#: 谓词别名（R1579）：`rows/columns/isscalar/isvector/isfinite` → 既有算子的组合，
#: 不新增算子（复用 OP-SIZE/OP-NUMEL/OP-ISINF/OP-ISNAN/OP-ADD/OP-EQ/OP-OR）。
_PRED_FNS = ("rows|columns|isscalar|isvector|isfinite"
             "|ismatrix|isfloat|ndims|ischar|islogical|iscell|isstruct")
_PRED_ALIAS_RE = re.compile(
    r"^\s*([A-Za-z_]\w*)\s*=\s*(" + _PRED_FNS + r")"
    r"\s*\(\s*([A-Za-z_]\w*)\s*\)\s*;?\s*$")
_PRED_CALL_RE = re.compile(
    r"^\s*(" + _PRED_FNS + r")\s*\(\s*([A-Za-z_]\w*)\s*\)\s*$")
# 恒值谓词（f64-only 引擎里语义确定；R1580）
#   ismatrix: 所有形状 ≤2-D（向量按 1×n 行向量）→ 1
#   isfloat : 只有 f64 → 1        ndims: ≤2-D → 2
#   ischar / islogical / iscell / isstruct：值都是 double 数组 → 0
_PRED_CONST = {"ismatrix": "1", "isfloat": "1", "ndims": "2",
               "ischar": "0", "islogical": "0", "iscell": "0",
               "isstruct": "0"}


def _lower_pred_alias(out, code, counter):
    """`y = rows(a);` 等形状/谓词别名 → 既有算子组合或常量。成功返回 True。"""
    m = _PRED_ALIAS_RE.match(code)
    if not m:
        return False
    lhs, fn, arg = m.groups()
    if fn in _PRED_CONST:
        out.append("const:%s:%s" % (lhs, _PRED_CONST[fn]))
        return True
    if fn == "rows":
        out.append("op:OP-SIZE:%s:%s:1" % (lhs, arg))
    elif fn == "columns":
        out.append("op:OP-SIZE:%s:%s:2" % (lhs, arg))
    elif fn == "isscalar":
        counter[0] += 1
        t = "m2c_p%d" % counter[0]
        counter[0] += 1
        k = "m2c_k%d" % counter[0]
        out.append("op:OP-NUMEL:%s:%s" % (t, arg))
        out.append("const:%s:1" % k)
        out.append("op:OP-EQ:%s:%s:%s" % (lhs, t, k))
    elif fn == "isvector":
        counter[0] += 1
        t1 = "m2c_p%d" % counter[0]
        counter[0] += 1
        t2 = "m2c_p%d" % counter[0]
        counter[0] += 1
        k = "m2c_k%d" % counter[0]
        counter[0] += 1
        b1 = "m2c_q%d" % counter[0]
        counter[0] += 1
        b2 = "m2c_q%d" % counter[0]
        out.append("op:OP-SIZE:%s:%s:1" % (t1, arg))
        out.append("op:OP-SIZE:%s:%s:2" % (t2, arg))
        out.append("const:%s:1" % k)
        out.append("op:OP-EQ:%s:%s:%s" % (b1, t1, k))
        out.append("op:OP-EQ:%s:%s:%s" % (b2, t2, k))
        out.append("op:OP-OR:%s:%s:%s" % (lhs, b1, b2))
    elif fn == "isfinite":
        counter[0] += 1
        t1 = "m2c_p%d" % counter[0]
        counter[0] += 1
        t2 = "m2c_p%d" % counter[0]
        counter[0] += 1
        t3 = "m2c_p%d" % counter[0]
        counter[0] += 1
        k = "m2c_k%d" % counter[0]
        out.append("op:OP-ISINF:%s:%s" % (t1, arg))
        out.append("op:OP-ISNAN:%s:%s" % (t2, arg))
        out.append("op:OP-ADD:%s:%s:%s" % (t3, t1, t2))
        out.append("const:%s:0" % k)
        out.append("op:OP-EQ:%s:%s:%s" % (lhs, t3, k))
    else:
        return False
    return True


#: 下标列表 `y = x([1 end])` / `x([1 2])`（R1591）：逐项 OP-INDEX + OP-HCAT；
#: 只收整数字面量与 end/end±k（形知折字面量，形未知走 OP-INDEX 的 end 哨兵）。
_INDEX_LIST_RE = re.compile(
    r"^\s*([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*\(\s*\[([^\]]+)\]\s*\)\s*;?\s*$")


def _lower_index_list(out, code, counter, shapes=None):
    m = _INDEX_LIST_RE.match(code)
    if not m:
        return False
    lhs, arr, inside = m.groups()
    parts = [p for p in re.split(r"[\s,]+", inside.strip()) if p]
    if len(parts) < 2:
        return False
    shp = (shapes or {}).get(arr)
    toks = []
    for p in parts:
        me = re.match(r"^end(?:\s*([+-])\s*(\d+))?$", p)
        if me is not None:
            if shp:
                n = 1
                for _d in shp:
                    n *= int(_d)
                k = int(me.group(2) or 0)
                v = n - k if me.group(1) == "-" else n + k
                if v < 1:
                    return False
                tok = str(v)
            else:
                tok = re.sub(r"\s+", "", p)
        elif re.match(r"^-?\d+$", p):
            tok = p
        else:
            return False          # 变量/表达式下标列表暂不收（不猜）
        counter[0] += 1
        t = "m2c_il%d" % counter[0]
        out.append("op:OP-INDEX:%s:%s:%s" % (t, arr, tok))
        toks.append(t)
    # R1594/B6：下标列表的 OP-HCAT 用**平衡树**归并，不用左深链。
    # 左深 500 项 → resolved_shape_d 的 depth<=16 保护推不出形状 → TODO(shape) 桩
    # （S6_long_idx_list_500 实测 f: unimplemented）；平衡后深度 ceil(log2 n)<=9。
    level = toks
    while len(level) > 1:
        nxt = []
        for i in range(0, len(level), 2):
            if i + 1 >= len(level):
                nxt.append(level[i])
                continue
            a, b = level[i], level[i + 1]
            final_pair = (len(level) == 2 and i == 0)
            if final_pair:
                dst = lhs
            else:
                counter[0] += 1
                dst = "m2c_ih%d" % counter[0]
            out.append("op:OP-HCAT:%s:%s:%s" % (dst, a, b))
            nxt.append(dst)
        level = nxt
    return True


#: `A(i,j)`：两维下标（i/j 为字面量或标量名）
_IDX2_RE = re.compile(r"^([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*"
                      r"\(\s*([^,()]+?)\s*,\s*([^,()]+?)\s*\)\s*;?\s*$")


def _lower_index2(out, lhs, arr, ia, ib, rows, cols, counter,
                  unmapped_kinds, code):
    """`A(i,j)`（形状已知）→ `OP-IDX2`（R1594/B1 修复）。

    R1594 前这里折成**列优先线性下标** + OP-INDEX：`OP-INDEX` 只校验
    `1<=lin<=numel`，于是 `A(3,1)`（2×3）算出线性 3 静默返回错值 2 ——
    越界行/列没有按维校验。改用 `OP-IDX2`：C/VM 都按 `shape[0]/shape[1]`
    逐维校验（越界 → MLC_ERR / None）。`end` / `end±k` 按各自维折叠
    （i 用 rows、j 用 cols）；变量下标降成 i64 临时量（setb）再传。
    """
    def _fold(tok, n):
        t = (tok or "").strip()
        me = re.match(r"^end(?:\s*([+-])\s*(\d+))?$", t)
        if me is None:
            return t
        k = int(me.group(2) or 0)
        v = n - k if me.group(1) == "-" else n + k
        return str(v)

    ia2 = _fold(ia, int(rows))
    ib2 = _fold(ib, int(cols))
    toks = []
    for tok in (ia2, ib2):
        if re.match(r"^-?\d+$", tok):
            toks.append(tok)
            continue
        if re.match(r"^[A-Za-z_]\w*(?:\s*[+-]\s*\d+)?$", tok):
            counter[0] += 1
            t = "__j%d" % counter[0]
            out.append("var:%s:i64" % t)
            m2 = re.match(r"^([A-Za-z_]\w*)\s*([+-])\s*(\d+)$", tok)
            if m2 is None:
                out.append("setb:%s:add:%s:0" % (t, tok))
            else:
                out.append("setb:%s:%s:%s:%s"
                           % (t, "add" if m2.group(2) == "+" else "sub",
                              m2.group(1), m2.group(3)))
            toks.append(t)
            continue
        return False
    out.append("op:OP-IDX2:%s:%s:%s:%s" % (lhs, arr, toks[0], toks[1]))
    return True


#: `y = sum(a .* b)` / `mean` / `max` / `min`
_REDUCE_ELEMWISE = re.compile(
    r"^([A-Za-z_]\w*)\s*=\s*(sum|mean|max|min)\s*\(\s*"
    r"([A-Za-z_]\w*|-?\d+(?:\.\d+)?)\s*"
    r"(\.\*|\./|\+|-|\*)\s*"
    r"([A-Za-z_]\w*|-?\d+(?:\.\d+)?)\s*\)\s*;?\s*$")

_BIN_OP_OF = {".*": "OP-MUL", "*": "OP-MUL", "./": "OP-DIV",
              "+": "OP-ADD", "-": "OP-SUB"}

_OP_OF = {"sum": "OP-SUM", "mean": "OP-MEAN", "max": "OP-MAX", "min": "OP-MIN"}


#: 最内层括号：里面不含括号（R1193）
_INNER_PAREN = re.compile(r"\(([^()]*)\)")

#: 括号里是"扁平二元式"（两侧都是变量名或数字）
_BIN_TERM = re.compile(
    r"^\s*([A-Za-z_]\w*|-?\d+(?:\.\d+)?)\s*"
    r"(\.\*|\./|\+|-|\*)\s*"
    r"([A-Za-z_]\w*|-?\d+(?:\.\d+)?)\s*$")


def _peel_inner_parens(out, code, counter, op_ids):
    """把最内层括号的二元式降成临时量并替换回 code。

    返回**改写后的 code**（可能等于原文，表示什么都没剥）；
    无法剥时返回 None，让调用方继续走原有降级链。

    为什么必须"反复剥"：`sum((a+b)*(a-b))` 有三层括号，
    剥一层后仍是两层，只有循环才能降到底。
    """
    # **只对"被归约/一元算子包住"的语句生效**（R1194）。
    #
    # R1193 第一版对所有语句都剥，结果 `y = (a+b)*(a-b);` 这种
    # **本来能直接降级**的行也被拆成三条临时量，而临时量在 C 侧
    # 没有正确持有 -> nest_add_mul / nest_deep / multi_mix 共 54 个反而失败。
    #
    # 判据：外层必须是 reduce（sum/mean/max/min）或一元（abs/sqrt）。
    # 那些能直接降级的形态保持原样，交给下面的专用降级器。
    # 判据从"整行以 <op>( 开头"放宽为"**行内出现** <op>("（R1199）。
    # 因为 `y = abs((a+b)*(a-b)) + a;` 后面还挂着 `+ a`，
    # 用 ^...\( 匹配会漏掉 —— 而那正是 nest_abs 那 18 个的形态。
    if not re.search(r"\b(sum|mean|max|min|abs|sqrt)\s*\(", code):
        return None

    changed = False
    for _round in range(10):          # 最大 10 层，防畸形输入死循环
        m = None
        for cand in _INNER_PAREN.finditer(code):
            # **函数调用的括号不能剥**（R1193）。
            # `abs(...)` / `sum(...)` 的 `(` 前面是标识符：若把它当普通括号剥掉，
            # 会得到 `absm2c_e3` 这种把函数名和临时量粘在一起的畸形名。
            if cand.start() > 0 and (code[cand.start() - 1].isalnum()
                                     or code[cand.start() - 1] == "_"):
                continue
            if _BIN_TERM.match(cand.group(1)):
                m = cand
                break
        if m is None:
            break
        bm = _BIN_TERM.match(m.group(1))
        x, bop, y = bm.group(1), bm.group(2), bm.group(3)
        bop_id = _BIN_OP_OF.get(bop)
        if bop_id is None or bop_id not in op_ids:
            break
        args = []
        for side in (x, y):
            if re.match(r"^-?\d+(\.\d+)?$", side):
                counter[0] += 1
                k = "m2c_k%d" % counter[0]
                out.append("const:%s:%s" % (k, side))
                args.append(k)
            else:
                args.append(side)
        counter[0] += 1
        tmp = "m2c_e%d" % counter[0]
        out.append("op:%s:%s:%s:%s" % (bop_id, tmp, args[0], args[1]))
        code = code[:m.start()] + tmp + code[m.end():]
        changed = True
    return code if changed else None


#: `<unary>(<flat>)` —— 一元算子包一个扁平参数（R1199）
_UNARY_CALL = re.compile(
    r"\b(abs|sqrt)\s*\(\s*([A-Za-z_]\w*)\s*\)")

#: 一元算子 -> OP id
_UNARY_CALL_OP = {"abs": "OP-ABS", "sqrt": "OP-SQRT"}

#: 整行右值：`LHS = <unary>(<flat>);`（R1202）
#: 这种形态不该引临时量——它要的正是把结果写进 LHS。
_WHOLE_RHS = re.compile(
    r"^\s*([A-Za-z_]\w*)\s*=\s*(abs|sqrt)\s*\(\s*"
    r"([A-Za-z_]\w*)\s*\)\s*;?\s*$")


def _peel_unary_calls(out, code, counter, op_ids):
    """把 `<unary>(<flat>)` 降成临时量；返回改写后的 code（无改动返回 None）。

    这是 R1199 为剩余 36 个用例加的：剥完括号后 `abs(m2c_e1 * m2c_e2)`
    仍是"函数调用包二元式"，没有降级器认它；而只要把内层二元式先降成
    临时量，`abs(<tmp>)` 就变成"一元算子包扁平参数"，可以被本函数接住。
    """
    # **整行右值优先**（R1202）：`t2 = abs(t1);` 直接写 t2，
    # 不要临时量——否则 t2 从未被赋值，后续引用会 gcc 'undeclared'。
    wm = _WHOLE_RHS.match(code)
    if wm:
        op = _UNARY_CALL_OP.get(wm.group(2))
        if op is not None and op in op_ids:
            out.append("op:%s:%s:%s" % (op, wm.group(1), wm.group(3)))
            return "<WHOLE>"          # 特殊标记：整行已消费
    changed = False
    for _round in range(8):
        m = None
        for cand in _UNARY_CALL.finditer(code):
            op = _UNARY_CALL_OP.get(cand.group(1))
            if op is None or op not in op_ids:
                continue
            # 只处理"参数是纯名字"的；`abs(a + b)` 这种交给剥括号那条路
            m = cand
            break
        if m is None:
            break
        op = _UNARY_CALL_OP[m.group(1)]
        arg = m.group(2)
        counter[0] += 1
        tmp = "m2c_u%d" % counter[0]
        out.append("op:%s:%s:%s" % (op, tmp, arg))
        code = code[:m.start()] + tmp + code[m.end():]
        changed = True
    return code if changed else None


#: `<unary>(<含运算符、但内层无括号>)` —— 第三条规则（R1200）
_UNARY_EXPR = re.compile(
    r"\b(abs|sqrt)\s*\(\s*"
    r"([A-Za-z_]\w*|-?\d+(?:\.\d+)?)\s*"
    r"(\.\*|\./|\+|-|\*)\s*"
    r"([A-Za-z_]\w*|-?\d+(?:\.\d+)?)\s*\)")


def _lower_unary_expr_arg(out, code, counter, op_ids):
    """`abs(X binop Y)` -> 两条语句并整段替换成临时量；无改动返回 None。

    这是 R1199 剩下的那 36 个用例缺的第三条规则：
    `_peel_inner_parens` 把它当调用实参跳过，
    `_peel_unary_calls` 又只收纯名字参数 —— 两条都不管它。
    """
    changed = False
    for _round in range(8):
        m = _UNARY_EXPR.search(code)
        if m is None:
            break
        op = _UNARY_CALL_OP.get(m.group(1))
        bop_id = _BIN_OP_OF.get(m.group(3))
        if op is None or op not in op_ids or bop_id is None \
                or bop_id not in op_ids:
            break
        args = []
        for side in (m.group(2), m.group(4)):
            if re.match(r"^-?\d+(\.\d+)?$", side):
                counter[0] += 1
                k = "m2c_k%d" % counter[0]
                out.append("const:%s:%s" % (k, side))
                args.append(k)
            else:
                args.append(side)
        counter[0] += 1
        inner_tmp = "m2c_e%d" % counter[0]
        out.append("op:%s:%s:%s:%s" % (bop_id, inner_tmp, args[0], args[1]))
        counter[0] += 1
        outer_tmp = "m2c_u%d" % counter[0]
        out.append("op:%s:%s:%s" % (op, outer_tmp, inner_tmp))
        code = code[:m.start()] + outer_tmp + code[m.end():]
        changed = True
    return code if changed else None


#: `<op>((X binop Y))` —— 一层括号（R1192）。
#:
#: 与 `_REDUCE_ELEMWISE` 的区别：那个要求操作数是**扁平**的变量名/数字；
#: 这个允许整体被一对括号包住，于是 `sum((a+b)*(a-b))` 能被接住。
#: **只覆盖一层**：`sqrt(abs(...))` 这种两层仍不匹配（留给通用拆解）。
_WRAP_BINOP = re.compile(
    r"^([A-Za-z_]\w*)\s*=\s*(sum|mean|max|min|abs|sqrt)\s*\(\s*"
    r"\(\s*([A-Za-z_]\w*|-?\d+(?:\.\d+)?)\s*"
    r"(\.\*|\./|\+|-|\*)\s*"
    r"([A-Za-z_]\w*|-?\d+(?:\.\d+)?)\s*\)\s*"
    r"\)\s*;?\s*$")

#: 单目归约/一元算子的 OP id（`sum` 等是归约，`abs`/`sqrt` 是逐元素单目）
_UNARY_OP = {"abs": "OP-ABS", "sqrt": "OP-SQRT"}


def _lower_op_wrapped_binop(out, code, counter, op_ids):
    """`y = sum((a+b)*(a-b))` -> 两条语句；成功返回 True。"""
    m = _WRAP_BINOP.match(code)
    if not m:
        return False
    lhs, fn = m.group(1), m.group(2)
    x, bop, y = m.group(3), m.group(4), m.group(5)
    op = _OP_OF.get(fn) or _UNARY_OP.get(fn)
    bop_id = _BIN_OP_OF.get(bop)
    if op is None or bop_id is None or op not in op_ids or bop_id not in op_ids:
        return False
    # 立即数先转成数组（算子只认 mlc_array）——与 _REDUCE_ELEMWISE 同一做法
    args = []
    for side in (x, y):
        if re.match(r"^-?\d+(\.\d+)?$", side):
            counter[0] += 1
            k = "m2c_k%d" % counter[0]
            out.append("const:%s:%s" % (k, side))
            args.append(k)
        else:
            args.append(side)
    counter[0] += 1
    tmp = "m2c_e%d" % counter[0]
    out.append("op:%s:%s:%s:%s" % (bop_id, tmp, args[0], args[1]))
    out.append("op:%s:%s:%s" % (op, lhs, tmp))
    return True


def _lower_reduce_elementwise(out, code, counter, unmapped_kinds, op_ids):
    """`sum(a.*b)` -> 两条语句；成功返回 True。"""
    m = _REDUCE_ELEMWISE.match(code)
    if not m:
        return False
    lhs, fn = m.group(1), m.group(2)
    a, bop, b = m.group(3), m.group(4), m.group(5)
    op = _OP_OF.get(fn)
    bop_id = _BIN_OP_OF.get(bop)
    if op is None or bop_id is None or op not in op_ids \
            or bop_id not in op_ids:
        return False
    # 立即数先转成 [1] 的数组：算子只认 mlc_array
    args = []
    for side in (a, b):
        if re.match(r"^-?\d+(\.\d+)?$", side):
            counter[0] += 1
            k = "m2c_k%d" % counter[0]
            out.append("const:%s:%s" % (k, side))
            args.append(k)
        else:
            args.append(side)
    counter[0] += 1
    tmp = "__m%d" % counter[0]
    out.append("op:%s:%s:%s:%s" % (bop_id, tmp, args[0], args[1]))
    out.append("op:%s:%s:%s" % (op, lhs, tmp))
    return True


#: `y = sum(x > k)` —— **比较结果当值用**（R1339，F105 的第一块）
#:
#: `x(x>0)` 走专用算子 OP-MASK；而 `sum(x>0)` 要的是"命中的个数"。
#: 本仓没有布尔数组这一层，但**个数可以从 `find` 的下标数得到**：
#:
#:     sum(x > k)  ==  numel( find(x > k) )
#:
#: 所以这条不需要新算子，复用 OP-FIND3 + OP-NUMEL 即可。
#: ⚠️ 只对 `sum` 成立（mean/max/min 不是计数），它们仍按 unmapped 处理 ——
#: 与其瞎猜，不如留一个诚实的空白（见 docs/KNOWN_LIMITS.md）。
_REDUCE_CMP = re.compile(
    r"^([A-Za-z_]\w*)\s*=\s*sum\s*\(\s*"
    r"([A-Za-z_]\w*)\s*(>=|<=|==|!=|>|<)\s*"
    r"(-?\d+(?:\.\d+)?)\s*\)\s*;?\s*$")

_CMP_CODE = {">": 0, ">=": 1, "<": 2, "<=": 3, "==": 4, "!=": 5}


#: `y = sum(A, 1)` —— 沿第 1 维（行）求和（R1343）
#:
#: `sum(A)` 在 MATLAB 里**本来就沿第一个非单例维**归约；对 2-D 的 rows>1 来说，
#: `sum(A,1)` 与 `sum(A)` 是**同一件事**，所以直接复用 OP-SUM，不需要新算子。
#: `sum(A,2)`（按行求和）不是同一件事，仍按 unmapped 处理。
_SUM_DIM1 = re.compile(r"^([A-Za-z_]\w*)\s*=\s*sum\s*\(\s*"
                       r"([A-Za-z_]\w*)\s*,\s*1\s*\)\s*;?\s*$")


def _lower_sum_dim1(out, code, known_ops):
    m = _SUM_DIM1.match(code)
    if not m or "OP-SUM" not in known_ops:
        return False
    out.append("op:OP-SUM:%s:%s" % (m.group(1), m.group(2)))
    return True


#: `y = sum(A, 2)` —— 按行求和（R1588）：输出 r×1（2-D rows>1）；1-D/1×c 同全和标量。
_SUM_DIM2 = re.compile(r"^([A-Za-z_]\w*)\s*=\s*sum\s*\(\s*"
                       r"([A-Za-z_]\w*)\s*,\s*2\s*\)\s*;?\s*$")


def _lower_sum_dim2(out, code, known_ops):
    m = _SUM_DIM2.match(code)
    if not m or "OP-SUM2" not in known_ops:
        return False
    out.append("op:OP-SUM2:%s:%s" % (m.group(1), m.group(2)))
    return True


#: `y = mean(A, 2)` —— 按行求均值（主线切片 timeSynchronousAverage 需要）。
_MEAN_DIM2 = re.compile(r"^([A-Za-z_]\w*)\s*=\s*mean\s*\(\s*"
                        r"([A-Za-z_]\w*)\s*,\s*2\s*\)\s*;?\s*$")


def _lower_mean_dim2(out, code, known_ops):
    m = _MEAN_DIM2.match(code)
    if not m or "OP-MEAN2" not in known_ops:
        return False
    out.append("op:OP-MEAN2:%s:%s" % (m.group(1), m.group(2)))
    return True


#: `y = reshape(X(lo:hi), rows, cols)`（真实工程 timeSynchronousAverage 形态）
_RESHAPE_SLICE_RE = re.compile(
    r"^([A-Za-z_]\w*)\s*=\s*reshape\s*\(\s*([A-Za-z_]\w*)\s*\(\s*"
    r"([^:()]+?)\s*:\s*([^()]+?)\s*\)\s*,\s*([^,()]+?)\s*,\s*"
    r"([^,()]+?)\s*\)\s*;?\s*$")


def _lower_reshape(out, code, idx_counter, known_ops):
    m = _RESHAPE_SLICE_RE.match(code)
    if not m or "OP-RESHAPE" not in known_ops or "OP-SLICE" not in known_ops:
        return False
    lhs, src, lo, hi, er, ec = [x.strip() for x in m.groups()]
    buf = []

    def _tok(expr):
        if re.match(r"^\d+$", expr):
            return expr
        if re.match(r"^[A-Za-z_]\w*$", expr):
            return expr
        return _compile_arith(expr, buf, idx_counter)

    lo_t, hi_t = _tok(lo), _tok(hi)
    if lo_t is None or hi_t is None:
        return False
    r_t, c_t = _tok(er), _tok(ec)
    if r_t is None or c_t is None:
        return False
    idx_counter[0] += 1
    t = "__rs%d" % idx_counter[0]
    buf.append("op:OP-SLICE:%s:%s:%s:%s" % (t, src, lo_t, hi_t))
    buf.append("op:OP-RESHAPE:%s:%s:%s:%s" % (lhs, t, r_t, c_t))
    out.extend(buf)
    return True


_HILBERT_ENV_RE = re.compile(r"^([A-Za-z_]\w*)\s*=\s*abs\s*\(\s*hilbert\s*\(\s*([A-Za-z_]\w*)\s*\)\s*\)\s*;?\s*$")


def _lower_hilbert_env(out, code, known_ops):
    m = _HILBERT_ENV_RE.match(code)
    if not m or "OP-HILBERTENV" not in known_ops:
        return False
    out.append("op:OP-HILBERTENV:%s:%s" % (m.group(1), m.group(2)))
    return True


def _lower_reduce_compare(out, code, counter, known_ops):
    """`sum(x > k)` -> `find` + `numel`；成功返回 True。"""
    m = _REDUCE_CMP.match(code)
    if not m:
        return False
    if "OP-FIND3" not in known_ops or "OP-NUMEL" not in known_ops:
        return False
    lhs, a, cop, k = m.group(1), m.group(2), m.group(3), m.group(4)
    counter[0] += 1
    tmp = "__hit%d" % counter[0]
    # FIND3 的实参顺序是 (数组, 比较码, 阈值, 个数)，个数 0 = 不限
    out.append("op:OP-FIND3:%s:%s:%d:%s:0" % (tmp, a, _CMP_CODE[cop], k))
    out.append("op:OP-NUMEL:%s:%s" % (lhs, tmp))
    return True


#: `y = A(:, j)` —— 取第 j 列（j 为字面量或标量名）
_COL_SLICE = re.compile(r"^([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*\(\s*"
                        r":\s*,\s*([A-Za-z_]\w*(?:\s*[+-]\s*\d+)?|\d+)\s*\)\s*;?\s*$")


def _lower_col_slice(out, code, shapes, counter, known_ops):
    """`y = A(:,j)` -> `__f = A(:)` + `y = __f(lo:hi)`；成功返回 True。"""
    m = _COL_SLICE.match(code)
    if not m:
        return False
    lhs, arr, j = m.group(1), m.group(2), m.group(3)
    if "OP-FLATTEN" not in known_ops or "OP-SLICE" not in known_ops:
        return False
    shp = (shapes or {}).get(arr)
    if not shp or len(shp) != 2:
        return False          # 没有二维形状就算不出列边界，如实放弃
    rows = int(shp[0])
    cols = int(shp[1])
    if j.isdigit():
        jj = int(j)
    else:
        # R1590：`A(:, end)` / `A(:, end-k)` 形状已知时折成列号；
        # 其它变量列**先校验、后发射**（早前在 return False 前先 append 了
        # var/setb 三条，留下半截语句 —— 与 R896 同一类泄漏）。
        me = re.match(r"^end(?:\s*([+-])\s*(\d+))?$", j)
        if me is None:
            return False
        k = int(me.group(2) or 0)
        jj = cols - k if me.group(1) == "-" else cols + k
    if jj < 1 or jj > cols:
        return False
    lo, hi = (jj - 1) * rows + 1, jj * rows
    lo_s, hi_s = str(lo), str(hi)
    counter[0] += 1
    flat = "__f%d" % counter[0]
    out.append("op:OP-FLATTEN:%s:%s" % (flat, arr))
    out.append("op:OP-SLICE:%s:%s:%s:%s" % (lhs, flat, lo_s, hi_s))
    return True


#: `y(i) = <右值>`（右值可以是数字、名字、或 name(idx)）
_SETIDX_RE = re.compile(r"^([A-Za-z_]\w*)\s*\(\s*([A-Za-z_]\w*|\d+)\s*\)"
                        r"\s*=\s*(.+?)\s*;?\s*$")
_RHS_CALL = re.compile(r"^([A-Za-z_]\w*)\s*\(\s*([A-Za-z_]\w*|\d+)\s*\)$")


_HCAT_RE = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*\[(.*)\]\s*;?\s*$")


_SLICE_VAR_RE = re.compile(
    r"^\s*([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*\(\s*([^:()]+?)\s*:\s*([^:()]+?)\s*\)\s*;?\s*$")

#: 边界允许的三种形态：字面量 / 裸名 / `名±常数`
_BOUND_RE = re.compile(r"^(-?\d+|[A-Za-z_]\w*|[A-Za-z_]\w*\s*[+-]\s*\d+)$")


_IDX2_TOK_RE = re.compile(r"^(-?\d+|[A-Za-z_]\w*|[A-Za-z_]\w*\s*[+-]\s*\d+)$")


def _is_known_var(f, name):
    """`name` 是不是本函数里的**变量/参数/返回值**（而不是内置函数名）。

    `y = zeros(1,4)` 与 `z = A(i,j)` 在语法上完全同形；只有靠"这个名字是不是变量"
    才能区分 —— 否则 `zeros` 会被当成数组去取下标。
    """
    for k in ("args", "rets", "locals"):
        for item in (f.get(k) or []):
            nm = item.get("name") if isinstance(item, dict) else item
            if nm == name:
                return True
    if name in (f.get("shapes") or {}):
        return True
    if name in (f.get("types") or {}):
        return True
    return False


def _lower_index2_runtime(out, lhs, name, ri, ci, idx_counter):
    """`y = A(i,j)`（**形状完全未知**）-> `OP-IDX2`。

    折不成线性下标时，把两个下标都传给运行时，由 C 用 `a->shape[0]` 自己算。
    先校验后发射，避免留下半截 `var:`/`setb:`。
    """
    if not (_IDX2_TOK_RE.match(ri) and _IDX2_TOK_RE.match(ci)):
        return False
    toks = []
    for tok in (ri, ci):
        if re.match(r"^-?\d+$", tok):
            toks.append(tok)
            continue
        if re.match(r"^end(?:\s*[+-]\s*\d+)?$", tok.strip()):
            # R1594：未知形状的 end/end±k 直接当哨兵交给 OP-IDX2（emit/VM 求值）
            toks.append(re.sub(r"\s+", "", tok))
            continue
        idx_counter[0] += 1
        t = "__j%d" % idx_counter[0]
        out.append("var:%s:i64" % t)
        m2 = re.match(r"^([A-Za-z_]\w*)\s*([+-])\s*(\d+)$", tok)
        if m2 is None:
            out.append("setb:%s:add:%s:0" % (t, tok))
        else:
            out.append("setb:%s:%s:%s:%s"
                       % (t, "add" if m2.group(2) == "+" else "sub",
                          m2.group(1), m2.group(3)))
        toks.append(t)
    out.append("op:OP-IDX2:%s:%s:%s:%s" % (lhs, name, toks[0], toks[1]))
    return True


_CTOR_DIMS_RE = re.compile(
    r"^\s*([A-Za-z_]\w*)\s*=\s*(zeros|ones)\s*\((.*)\)\s*;?\s*$")


def _split_args(s):
    """按**顶层逗号**拆参数（括号内的逗号不算）。

    `ones(length(a),1)` 里的 `length(a)` 自带括号，用 `[^,()]+` 那种正则会直接漏掉 ——
    而"维度里带尺寸查询"正是最常见的形态。
    """
    parts, depth, cur = [], 0, []
    for ch in s:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append("".join(cur))
            cur = []
            continue
        cur.append(ch)
    parts.append("".join(cur))
    return [p.strip() for p in parts]


def _lower_ctor_dims(out, code, idx_counter):
    """`y = ones(m,n)`（**维度含变量**）-> `OP-FILLA`。

    全字面量维度走 `fill:`（编译期常量），那条路已存在；这里只接管
    "长度要运行期才知道"的情形 —— YALMIP 里 `ones` 出现 161 次，是最大的一块。
    """
    m = _CTOR_DIMS_RE.match(code)
    if m is None:
        return False
    lhs, fn = m.group(1), m.group(2)
    dims = _split_args(m.group(3))
    if len(dims) != 2:
        return False                     # `zeros(n)` 单参形态另有语义（方阵），暂不接
    if all(re.match(r"^\d+$", d) for d in dims):
        return False
    _tok = re.compile(r"^(-?\d+|[A-Za-z_]\w*|[A-Za-z_]\w*\s*[+-]\s*\d+)$")
    # 维度里出现**尺寸查询**（`ones(length(solvers),1)`）是最常见的形态（161 次):
    # 先把 `length(x)`/`numel(x)`/`size(x,k)` 降成一个临时量，再当维度用。
    # 这些算子本来就有，缺的只是"在维度位置也认它"。
    _q = re.compile(r"^(length|numel)\s*\(\s*([A-Za-z_]\w*)\s*\)$")
    _q2 = re.compile(r"^size\s*\(\s*([A-Za-z_]\w*)\s*,\s*(\d)\s*\)$")
    # R1588：`zeros(1, rows(Z))` / `columns` 与 length/numel/size 同档（形状查询作维度）
    _q3 = re.compile(r"^(rows|columns)\s*\(\s*([A-Za-z_]\w*)\s*\)$")

    toks = []
    for d in dims:
        # 去掉**包裹整段的括号**：回译产物里常见 `ones(2, (k + 0))`。
        # 不去掉的话这里匹配不到，整句落 unmapped —— 往返闭环就断在"自己解析不了自己"。
        d = d.strip()
        while d.startswith("(") and d.endswith(")"):
            d = d[1:-1].strip()
        if re.match(r"^\d+$", d):
            toks.append(d)
            continue
        qm = _q.match(d)
        q2 = _q2.match(d)
        q3 = _q3.match(d)
        if qm or q2 or q3:
            idx_counter[0] += 1
            t = "__s%d" % idx_counter[0]
            if qm:
                out.append("op:OP-%s:%s:%s"
                           % (qm.group(1).upper(), t, qm.group(2)))
            elif q2:
                out.append("op:OP-SIZE:%s:%s:%s"
                           % (t, q2.group(1), q2.group(2)))
            else:
                out.append("op:OP-SIZE:%s:%s:%s"
                           % (t, q3.group(2), "1" if q3.group(1) == "rows" else "2"))
            toks.append(t)
            continue
        if not _tok.match(d):
            return False
        idx_counter[0] += 1
        t = "__n%d" % idx_counter[0]
        out.append("var:%s:i64" % t)
        m2 = re.match(r"^([A-Za-z_]\w*)\s*([+-])\s*(\d+)$", d)
        if m2 is None:
            out.append("setb:%s:add:%s:0" % (t, d))
        else:
            out.append("setb:%s:%s:%s:%s"
                       % (t, "add" if m2.group(2) == "+" else "sub",
                          m2.group(1), m2.group(3)))
        toks.append(t)
    out.append("op:OP-FILLA:%s:%s:%s:%s"
               % (lhs, toks[0], toks[1], "0" if fn == "zeros" else "1"))
    return True


_FULL_CALL_RE = re.compile(r"^(\s*[A-Za-z_]\w*\s*=\s*)full\s*\((.*)\)\s*(;?)\s*$")


def _strip_full_call(code):
    """把语句里**任意位置**的 `full(...)` 剥成它的实参（稠密表示下 `full` 是恒等）。

    `full` 在 MATLAB 里是"转成稠密"，而我们的数组本来就稠密。YALMIP 里它出现 84 次，
    但多数不是 `y = full(x)` 这种整句，而是 `full(a)*2`、`x + full(y)` 这种**嵌在表达式里**的形式——
    只处理整句会漏掉七成。

    剥除按**括号配对**进行，不做正则贪婪匹配（`full(a)*2` 用 `.*` 会吃掉 `a)*2`）。
    """
    s = code or ""
    if "full" not in s:
        return s
    out = []
    i, n = 0, len(s)
    while i < n:
        if s.startswith("full", i):
            j = i + 4
            while j < n and s[j] == " ":
                j += 1
            if j < n and s[j] == "(":
                depth, k = 0, j
                while k < n:
                    if s[k] == "(":
                        depth += 1
                    elif s[k] == ")":
                        depth -= 1
                        if depth == 0:
                            break
                    k += 1
                if depth == 0 and k < n:      # 找到配对
                    out.append(s[j + 1:k])
                    i = k + 1
                    continue
        out.append(s[i])
        i += 1
    return "".join(out)


_SETDIFF_RE = re.compile(
    r"^\s*([A-Za-z_]\w*)\s*=\s*setdiff\s*\(\s*([A-Za-z_]\w*)\s*,\s*([A-Za-z_]\w*)\s*\)\s*;?\s*$")


_SETIDX2_RE = re.compile(
    r"^\s*([A-Za-z_]\w*)\s*\(\s*([^,()]+?)\s*,\s*([^,()]+?)\s*\)\s*=\s*([^=;]+?)\s*;?\s*$")


def _lower_setidx2(out, code, f, idx_counter):
    """`A(i,j) = v` -> `OP-SETIDX2`（`v` 只接受数字或裸名）。

    RHS 是表达式时语义变成"切片赋值"，与单元素赋值不同 —— 不猜。
    """
    m = _SETIDX2_RE.match(code)
    if m is None:
        return False
    name, ri, ci, rhs = (m.group(1), m.group(2).strip(),
                         m.group(3).strip(), m.group(4).strip())
    if not _is_known_var(f, name):
        return False                       # `zeros(1,4) = ...` 不可能，是别的语法
    _tok = re.compile(r"^(-?\d+|[A-Za-z_]\w*|[A-Za-z_]\w*\s*[+-]\s*\d+)$")
    if not (_tok.match(ri) and _tok.match(ci)):
        return False
    toks = []
    for d in (ri, ci):
        if re.match(r"^-?\d+$", d):
            toks.append(d)
            continue
        idx_counter[0] += 1
        t = "__j%d" % idx_counter[0]
        out.append("var:%s:i64" % t)
        m2 = re.match(r"^([A-Za-z_]\w*)\s*([+-])\s*(\d+)$", d)
        if m2 is None:
            out.append("setb:%s:add:%s:0" % (t, d))
        else:
            out.append("setb:%s:%s:%s:%s"
                       % (t, "add" if m2.group(2) == "+" else "sub",
                          m2.group(1), m2.group(3)))
        toks.append(t)
    # 值：数字 -> 常量临时量；裸名 -> 直接用
    if re.match(r"^-?\d+(\.\d+)?$", rhs):
        idx_counter[0] += 1
        vt = "__v%d" % idx_counter[0]
        out.append("const:%s:%s" % (vt, rhs))
    elif re.match(r"^[A-Za-z_]\w*$", rhs):
        vt = rhs
    else:
        return False                       # 表达式 RHS：切片赋值，走别的路径
    out.append("op:OP-SETIDX2:%s:%s:%s:%s" % (name, toks[0], toks[1], vt))
    return True


_SIZEALL_RE = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*size\s*\(\s*([A-Za-z_]\w*)\s*\)\s*;?\s*$")


def _lower_size_all(out, code):
    """`y = size(x)`（无维度参数）-> `OP-SIZE` 单参形态（返回维度向量）。

    `size(x,1)` 早就能用；无维度的那条一直没接，是原子操作体检里唯一的缺口。
    """
    m = _SIZEALL_RE.match(code)
    if m is None:
        return False
    out.append("op:OP-SIZE:%s:%s" % (m.group(1), m.group(2)))
    return True



# ---------------------------------------------------------------------------
# 下标算术降级：`A((i + ((j-1)*n)))`
#
# 为什么需要：**回译产物**里下标常带括号算术（`A((i + 0))`），而前端只认
# `A(i)` / `A(2)` 之类简单下标 —— "自己生成的代码自己解析不了"，往返闭环断掉。
#
# 边界（两次失败的教训）：
#   · 只改**下标位置**的实参，简单下标原样保留（`A(2,:)` 不能被误伤）；
#   · **已知函数名不当数组**（`floor(a * 10)` 的括号是操作数），判据查算子表；
#   · 临时量必须 `var:` 声明，否则生成的 C 里 undeclared。
# ---------------------------------------------------------------------------

_SIMPLE_IDX = re.compile(r"^(?:[A-Za-z_]\w*|-?\d+|:)$")
_SIMPLE_RANGE = re.compile(
    r"^(?:[A-Za-z_]\w*|-?\d+)?\s*:\s*(?:[A-Za-z_]\w*|-?\d+)?$")
_ARITH_TOKEN = re.compile(r"\s*([A-Za-z_]\w*|\d+(?:\.\d+)?|[-+*/()])")


def _known_func_names():
    """算子表里出现过的**函数名**（`matlab` 字段 `foo(x)` 的 foo）。

    这是"这个名字是函数还是数组"的**唯一可靠判据** —— 靠正则猜会连续踩坑：
    `y = floor(a * 10)` 与 `y = A(i + 1)` 在语法上无法区分。
    """
    names = set()
    for op in getattr(operators, "OPERATORS", []):
        m = str(op.get("matlab") or "")
        n = m.split("(")[0].strip()
        # **只认小写开头**：算子表里有 `A(:)` / `A(i,j)` 这种"以变量名写的示例"，
        # 若一并收进集合，`A` 就会被判成函数，所有 `y = A((i+0))` 都降不了。
        # MATLAB 的内置函数一律小写开头，这条约定足够区分。
        # 还要**至少两个字符**：`x` / `y` 这类单字母在真实代码里绝大多数是变量，
        # 而算子表里的示例写法（`x` / `A(:)`）会把它们误收进来。
        if re.match(r"^[a-z][a-z0-9_]+$", n):
            names.add(n)
    return names


_KNOWN_FUNCS = _known_func_names()


def _strip_outer_paren(expr):
    t = expr.strip()
    while t.startswith("(") and t.endswith(")"):
        depth, ok = 0, True
        for i, ch in enumerate(t):
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0 and i != len(t) - 1:
                    ok = False
                    break
        if not ok:
            break
        t = t[1:-1].strip()
    return t


def _compile_arith(expr, out, counter):
    """`i + ((j - 1) * 3)` → 一串 `setb:`，返回结果临时名；不认识则 None。"""
    src = _strip_outer_paren(expr)
    toks, pos = [], 0
    while pos < len(src):
        m = _ARITH_TOKEN.match(src, pos)
        if not m:
            return None
        toks.append(m.group(1))
        pos = m.end()
    if not toks:
        return None
    prec = {"+": 1, "-": 1, "*": 2, "/": 2}
    vals, ops = [], []

    def apply(op):
        if len(vals) < 2:
            return False
        counter[0] += 1
        t = "__a%d" % counter[0]
        rhs, lhs = vals.pop(), vals.pop()
        out.append("var:%s:i64" % t)          # 先声明，否则 C 里 undeclared
        out.append("setb:%s:%s:%s:%s"
                   % (t, {"+": "add", "-": "sub", "*": "mul", "/": "div"}[op], lhs, rhs))
        vals.append(t)
        return True

    for tk in toks:
        if tk in prec:
            while ops and ops[-1] in prec and prec[ops[-1]] >= prec[tk]:
                if not apply(ops.pop()):
                    return None
            ops.append(tk)
        elif tk == "(":
            ops.append(tk)
        elif tk == ")":
            while ops and ops[-1] != "(":
                if not apply(ops.pop()):
                    return None
            if not ops:
                return None
            ops.pop()
        elif re.match(r"^\d+(?:\.\d+)?$", tk):
            counter[0] += 1
            t = "__n%d" % counter[0]
            out.append("const:%s:%s" % (t, tk))
            vals.append(t)
        else:
            vals.append(tk)
    while ops:
        if ops[-1] == "(" or not apply(ops.pop()):
            return None
    return vals[0] if len(vals) == 1 else None


#: 右侧被**整段括号**包裹：`i = (i + 1);`（回译产物常见写法）
_WRAPPED_RHS = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*(\(.*\))\s*;?\s*$")
#: 字面量在左的二元：`y = 10 .* a;`
#: 只收 `.*` / `./`：标量 `*`（矩阵乘）与 `+ -` 走既有路径，
#: 给它们插 `const:` 会改变形状推断 —— 实测让 `scale2x` 的 `k` 不再被当成
#: "assumed shape [4]"（`test_nounshaped` 立刻红）。
_CONST_LEFT_BIN = re.compile(
    r"^\s*([A-Za-z_]\w*)\s*=\s*(-?\d+(?:\.\d+)?)\s*(\.\*|\./|\.\^)\s*"
    r"([A-Za-z_]\w*)\s*;?\s*$")
#: 字面量在右的逐元素：`y = a .* 10;`（回译产出 `m2c_n1 = a .* 10`）。
#: 同样**只收 `.*` / `./`** —— 标量 `*` 要保留既有的形状推断。
_CONST_RIGHT_BIN = re.compile(
    r"^\s*([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*(\.\*|\./|\.\^)\s*"
    r"(-?\d+(?:\.\d+)?)\s*;?\s*$")
#: 条件两侧都是字面量：`while 1 == 1`（回译把恒真条件写成这样）
_LIT_COND = re.compile(
    r"^\s*(if|while)\s+(-?\d+(?:\.\d+)?)\s*(==|~=|<=|>=|<|>)\s*(\S+?)\s*;?\s*$")


def _fully_wrapped(t):
    """`(i + 1)` 是整段包裹；`A((i+0))` 不是（开头是 A）。"""
    t = t.strip()
    if not (t.startswith("(") and t.endswith(")")):
        return None
    depth = 0
    for i, ch in enumerate(t):
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
            if depth == 0 and i != len(t) - 1:
                return None
    return t[1:-1].strip()


def _pre_lower(code, out, counter):
    """只做一件事：去掉右侧整段包裹的括号，交回既有降级链。

    回译会产出 `i = (i + 1);`，而既有的自增降级只认 `i = i + 1;`。
    这里**只剥括号**，不生成任何算子 —— 风险最小。
    """
    # `break;` / `return;` —— 回译产物带分号，而前端只认不带分号的关键字。
    m = re.match(r"^\s*(break|return)\s*;\s*$", code)
    if m:
        return m.group(1)

    # 条件左侧是字面量：`while 1 == 1`。`_WHILE_RE` / `_IF_RE` 要求左侧是标识符，
    # 先把字面量落成 `const:` 临时量。**不加分号** —— 那两条正则以 `$` 结尾。
    m = _LIT_COND.match(code)
    if m:
        counter[0] += 1
        t = "m2c_k%d" % counter[0]
        out.append("const:%s:%s" % (t, m.group(2)))
        return "%s %s %s %s" % (m.group(1), t, m.group(3), m.group(4))

    m = _WRAPPED_RHS.match(code)
    if m:
        inner = _fully_wrapped(m.group(2))
        if inner is not None:
            return "%s = %s;" % (m.group(1), inner)

    # `y = 10 .* a;` —— 字面量在左。MIR 的 `op:` 只写变量名，字面量必须先落成
    # `const:` 临时量。**只处理字面量在左**：在右（`a .* 10`）本来就能走既有路径，
    # 多插一条 const 会改变生成物（实测让 TP5 工程级输出不一致）。
    m = _CONST_LEFT_BIN.match(code)
    if m:
        counter[0] += 1
        t = "m2c_k%d" % counter[0]
        out.append("const:%s:%s" % (t, m.group(2)))
        return "%s = %s %s %s;" % (m.group(1), t, m.group(3), m.group(4))

    m = _CONST_RIGHT_BIN.match(code)
    if m:
        counter[0] += 1
        t = "m2c_k%d" % counter[0]
        out.append("const:%s:%s" % (t, m.group(4)))
        return "%s = %s %s %s;" % (m.group(1), m.group(2), m.group(3), t)
    return None


def _lower_index_arith(code, out, counter, shapes=None):
    """下标位置含算术时降成临时量并返回改写后的语句；否则 None。

    R1586：`end` / `end±k` 若宿主是已标注形状的 1-D 数组 → 直接折成字面量
    （与 `_lower_slice_var` 的 `_resolve_end` 同一规则），否则才走 `_compile_arith`。
    """
    def _fold_end(e, host):
        if not shapes:
            return None
        _shp = shapes.get(host)
        if not _shp or len(_shp) != 1:
            return None
        me = re.match(r"^end(?:\s*([+-])\s*(\d+))?$", (e or "").strip())
        if me is None:
            return None
        k = int(me.group(2) or 0)
        v = int(_shp[0]) - k if me.group(1) == "-" else int(_shp[0]) + k
        return str(v) if v >= 0 else None
    m = re.match(r"^\s*([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*\((.*)\)\s*;?\s*$", code)
    if m:
        lhs, host, inside = m.group(1), m.group(2), m.group(3)
        rhs = None
    else:
        m = re.match(r"^\s*([A-Za-z_]\w*)\s*\((.*)\)\s*=\s*(.+?)\s*;?\s*$", code)
        if not m:
            return None
        host, inside, rhs = m.group(1), m.group(2), m.group(3)
        lhs = None

    if host in _KNOWN_FUNCS:                  # 函数调用，不是下标
        return None

    args = _split_args(inside)
    if not args:
        return None
    newargs, changed = [], False
    for a in args:
        t = a.strip()
        if _SIMPLE_IDX.match(t) or _SIMPLE_RANGE.match(t):
            newargs.append(t)                 # 简单下标：原样保留
            continue
        if ":" in t:
            lo, _, hi = t.partition(":")
            parts = []
            for e in (lo.strip(), hi.strip()):
                if not e or _SIMPLE_IDX.match(e):
                    parts.append(e)
                else:
                    fe = _fold_end(e, host)
                    if fe is not None:
                        parts.append(fe)
                        changed = True
                        continue
                    if re.match(r"^end(?:\s*[+-]\s*\d+)?$", e.strip()):
                        # 形状未知：保持哨兵（去空格）交给 OP-SLICE，别折成 setb(end)
                        parts.append(re.sub(r"\s+", "", e))
                        changed = True
                        continue
                    tmp = _compile_arith(e, out, counter)
                    if tmp is None:
                        return None
                    parts.append(tmp)
                    changed = True
            newargs.append("%s:%s" % (parts[0], parts[1]))
            continue
        # R1590：单个实参位置上的 `end` / `end±k`（如 `A(:, end-1)`）——
        # 形状已知折字面量；未知保持哨兵（交给 OP-COL 的 end 支持），别折 setb(end)
        fe_single = _fold_end(t, host)
        if fe_single is not None:
            newargs.append(fe_single)
            changed = True
            continue
        if re.match(r"^end(?:\s*[+-]\s*\d+)?$", t.strip()):
            newargs.append(re.sub(r"\s+", "", t))
            changed = True
            continue
        tmp = _compile_arith(t, out, counter)
        if tmp is None:
            return None
        newargs.append(tmp)
        changed = True

    if not changed:
        return None
    joined = ",".join(newargs)
    if lhs is not None:
        return "%s = %s(%s);" % (lhs, host, joined)
    return "%s(%s) = %s;" % (host, joined, rhs.strip())


def _lower_setdiff(out, code):
    """`y = setdiff(a,b)` -> `OP-SETDIFF`（YALMIP 145 次，其中整句赋值 97 次）。

    只接**整句赋值 + 两个数组名**这一种形态：它占七成，语义最确定。
    表达式内/多输出/带 `'rows'` 的一律留给后续（那些语义不同，猜会静默错）。
    """
    m = _SETDIFF_RE.match(code)
    if m is None:
        return False
    out.append("op:OP-SETDIFF:%s:%s:%s" % (m.group(1), m.group(2), m.group(3)))
    return True


def _lower_slice_var(out, code, idx_counter, shapes=None):
    """`seg = x(i:j)`（边界含变量）-> i64 临时量 -> `OP-SLICE`。

    **先校验、后发射**：只要有一个边界不认识就整体返回 False，不留半截语句。
    `end` / `end±k`（R1586）：若 `x` 的形状已知且为 1-D，直接折成字面量
    （`x(2:end)` → `OP-SLICE:y:x:2:4`），否则照旧走 i64 临时量（发射器会 TODO）。
    """
    mm = _SLICE_VAR_RE.match(code)
    if mm is None:
        return False
    lhs, src = mm.group(1), mm.group(2)
    bounds = [mm.group(3).strip(), mm.group(4).strip()]
    if not all(_BOUND_RE.match(b) for b in bounds):
        return False
    if all(re.match(r"^-?\d+$", b) for b in bounds):
        return False                     # 全字面量：交给原来的路径

    _shp = (shapes or {}).get(src)
    _n = int(_shp[0]) if (_shp and len(_shp) == 1) else None

    def _resolve_end(b):
        me = re.match(r"^end(?:\s*([+-])\s*(\d+))?$", b)
        if me is None or _n is None:
            return None
        k = int(me.group(2) or 0)
        v = _n - k if me.group(1) == "-" else _n + k
        return str(v) if v >= 0 else None

    toks = []
    for b in bounds:
        if re.match(r"^-?\d+$", b):
            toks.append(b)
            continue
        rb = _resolve_end(b)
        if rb is not None:
            toks.append(rb)
            continue
        if re.match(r"^end(?:\s*[+-]\s*\d+)?$", b):
            # 形状未知（R1587）：把 end/end±k 作为哨兵直接写进 OP-SLICE，
            # 由 emit/VM 按运行期数组长度求值 —— 不再产 setb:...:end 死链。
            toks.append(re.sub(r"\s+", "", b))
            continue
        idx_counter[0] += 1
        t = "__i%d" % idx_counter[0]
        out.append("var:%s:i64" % t)
        m2 = re.match(r"^([A-Za-z_]\w*)\s*([+-])\s*(\d+)$", b)
        if m2 is None:
            out.append("setb:%s:add:%s:0" % (t, b))
        else:
            op = "add" if m2.group(2) == "+" else "sub"
            out.append("setb:%s:%s:%s:%s" % (t, op, m2.group(1), m2.group(3)))
        toks.append(t)
    out.append("op:OP-SLICE:%s:%s:%s:%s" % (lhs, src, toks[0], toks[1]))
    return True


_VCAT_RE = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*\[([^\]]*)\]\s*;?\s*$")




def _emit_balanced_join(out, toks, op, final_dst, prefix, counter):
    """R1594/B6-P1-03：把 n 元拼接（HCAT/VCAT）按平衡树发射，深度 ceil(log2 n)。

    左深链 >16 会撞 resolved_shape_d depth<=16 → TODO(shape) 桩（500 项下标列表已证）。
    op 保持结合顺序（相邻配对），结果顺序与左结合一致；Single final 输出用 final_dst。
    """
    level = list(toks)
    while len(level) > 1:
        nxt = []
        for i in range(0, len(level), 2):
            if i + 1 >= len(level):
                nxt.append(level[i])
                continue
            a, b = level[i], level[i + 1]
            if final_dst is not None and len(level) == 2 and i == 0:
                dst = final_dst
            else:
                counter[0] += 1
                dst = "%s%d" % (prefix, counter[0])
            out.append("op:%s:%s:%s:%s" % (op, dst, a, b))
            nxt.append(dst)
        level = nxt
    return level[0]


def _lower_vcat(out, code, idx_counter):

    """`y = [a; b]` -> `OP-VCAT` 链（竖直拼接）。

    只接**纯名字**用分号分隔的形态（真实工程里最常见的 `ph = [ph; h]` 那种别名形式
    明确拒绝：输出与输入同内存，需要 realloc，猜会静默丢数据）。
    """
    m = _VCAT_RE.match(code)
    if m is None:
        return False
    lhs, body = m.group(1), m.group(2).strip()
    if not body or ";" not in body:
        return False                     # 没有分号 = 水平拼接，交给 _lower_hcat
    parts = [p for p in body.split(";")]
    parts = [p.strip() for p in parts if p.strip()]
    if len(parts) < 2:
        return False
    toks = []
    for p in parts:
        if re.match(r"^[A-Za-z_]\w*$", p):
            toks.append(p)
            continue
        # **数字行**（R1145）：`[1 2; 3 4]` 的每段是 "1 2" 这种数字序列。
        # 原来这里直接 return False，于是整个矩阵字面量降级成 unmapped。
        # 改法：先把这一行的数字降成 const + OP-HCAT 链，拿到一个临时名，
        # 之后照常参与 VCAT。
        nums = p.split()
        if len(nums) < 1 or not all(
                re.match(r"^[-+]?\d+(?:\.\d+)?$", x) for x in nums):
            return False                 # 调用/切片/混合：仍然不猜
        row = []
        for x in nums:
            idx_counter[0] += 1
            # **const 名带 owner 前缀**（R1171）：后端要按名字分组
            # 算出每个入参各自的元素数，匿名名做不到。
            nm = "m2c_%s_k%d" % (lhs, idx_counter[0])
            out.append("const:%s:%s" % (nm, x))
            row.append(nm)
        cur_row = row[0] if len(row) == 1 else _emit_balanced_join(
            out, row, "OP-HCAT", None, "m2c_t", idx_counter)
        toks.append(cur_row)
    if lhs in toks:
        return False                     # `x = [x; v]` 自累积：需 realloc，拒绝
    _emit_balanced_join(out, toks, "OP-VCAT", lhs, "m2c_v", idx_counter)
    # **输出真形状**（R1175）：`parts` 是按 `;` 切的段，
    # 所以行数 = len(parts)、列数 = 每段的数。
    # 这一行是 numel 无法提供的信息——`[16]` 既可能是 16 个数，
    # 也可能是 4x4，只有生成它的人知道。
    # **默认不输出**（R1178）：R1176 实测喂真二维会让 ② 从 200/200 掉到
    # 152/200，因为下游（project.rs / emit.rs / main.c）全按一维假设实现。
    # 语义更正确的输入，反而暴露了下游从未支持二维。
    # 需要时用 M2C_EMIT_SHAPE_LINE=1 显式打开（供后续单独打通 matmul）。
    if len(parts) >= 2 and os.environ.get("M2C_EMIT_SHAPE_LINE") == "1":
        _cols = len(parts[0].split())
        out.append("shape:%s:%d:%d" % (lhs, len(parts), _cols))
        cur = dst
    return True


def _lower_hcat(out, code, idx_counter):
    """`y = [a b]` -> `OP-HCAT` 链。返回 True 表示已处理（调用方 continue）。"""
    m = _HCAT_RE.match(code)
    if m is None:
        return False
    lhs, body = m.group(1), m.group(2).strip()
    if not body or ";" in body:
        return False                     # 空 / 竖直拼接：不猜
    parts = [p for p in re.split(r"[\s,]+", body) if p]
    if len(parts) < 2:
        return False                     # `[x]` 不是拼接
    toks = []
    for p in parts:
        if re.match(r"^-?\d+(\.\d+)?$", p):
            idx_counter[0] += 1
            t = "m2c_%s_k%d" % (lhs, idx_counter[0])
            out.append("const:%s:%s" % (t, p))
            toks.append(t)
        elif re.match(r"^[A-Za-z_]\w*$", p):
            toks.append(p)
        else:
            return False                 # 嵌套拼接/调用：不猜
    if lhs in toks:
        # R1594：自拼接 `x = [pre x post]` 必须先把右值拼到临时量再写回；
        # 直接以 x 为目的地会覆盖旧值。之前这里返回 False 落到通用
        # parse_line，产出的 n 元 OP-HCAT 被 m2c 以 arity=2 拒绝。
        idx_counter[0] += 1
        tmp = "__h%d" % idx_counter[0]
        _emit_balanced_join(out, toks, "OP-HCAT", tmp, "__hh", idx_counter)
        out.append("set:%s:%s" % (lhs, tmp))
        return True
    _emit_balanced_join(out, toks, "OP-HCAT", lhs, "__h", idx_counter)
    return True


#: `y = lo:hi` —— **生成**等差序列（步长 1），两端为字面量或标量名
_RANGE_RE = re.compile(r"^([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*|\d+)\s*:\s*"
                       r"([A-Za-z_]\w*|\d+)\s*;?\s*$")


_PAREN_RANGE_TRANSPOSE_RE = re.compile(
    r"^([A-Za-z_]\w*)\s*=\s*\(\s*([^()]+?)\s*:\s*([^()]+?)\s*\)'\s*"
    r"((?:[*/]\s*(?:[A-Za-z_]\w*|\d+(?:\.\d+)?)\s*)*)\s*;?$")


def _lower_paren_range_transpose(out, code, idx_counter, known_ops):
    """`y = (lo:hi)'` 以及后续链式 `*k` / `/k`（简单端点/因子）。

    OP-RANGE 生成行向量 -> OP-TRANSPOSE -> 依次 OP-DIV/MUL；端点表达式优先
    _lower_binary，失败再尝试 _lower_expr（只吸收无括号嵌套的简单表达式）。
    复杂表达式仍返回 False 走 unmapped。
    """
    if "OP-RANGE" not in known_ops or "OP-TRANSPOSE" not in known_ops:
        return False
    m = _PAREN_RANGE_TRANSPOSE_RE.match(code)
    if not m:
        return False
    f = _CUR_F or {}
    shapes = f.get("shapes") or {}

    def _atom(txt):
        txt = txt.strip()
        if re.match(r"^(?:\d+|[A-Za-z_]\w*)$", txt):
            return txt
        sp = _split_top(txt)
        if sp:
            left, op, right = sp
            l, r = _strip_outer_parens(left).strip(), _strip_outer_parens(right).strip()
            if re.match(r"^(?:\d+|[A-Za-z_]\w*)$", l) and re.match(r"^(?:\d+|[A-Za-z_]\w*)$", r):
                idx_counter[0] += 1
                tmp = "__rb%d" % idx_counter[0]
                if _lower_binary(tmp, l, op, r, set(), out.append, idx_counter, 0, shapes):
                    return tmp
                idx_counter[0] -= 1
                return None
        mark, c0 = len(out), idx_counter[0]
        idx_counter[0] += 1
        tmp = "__rb%d" % idx_counter[0]
        if _lower_expr(tmp, txt, set(), out.append, idx_counter, 0, shapes):
            return tmp
        del out[mark:]
        idx_counter[0] = c0
        return None

    lo = _atom(m.group(2))
    hi = _atom(m.group(3))
    if lo is None or hi is None:
        return False
    idx_counter[0] += 1
    rng = "__rng%d" % idx_counter[0]
    out.append("op:OP-RANGE:%s:%s:%s" % (rng, lo, hi))
    tail = m.group(4) or ""
    ops = re.findall(r"([*/])\s*([A-Za-z_]\w*|\d+(?:\.\d+)?)", tail)
    idx_counter[0] += 1
    tr = "__tr%d" % idx_counter[0]
    out.append("op:OP-TRANSPOSE:%s:%s" % (tr, rng))
    prev = tr
    if not ops:
        out.append("op:OP-ABS:%s:%s" % (m.group(1), prev))
        return True
    for i, (op, rhs) in enumerate(ops):
        oid = "OP-DIV" if op == "/" else "OP-MUL"
        if i == len(ops) - 1:
            dst = m.group(1)
        else:
            idx_counter[0] += 1
            dst = "__rc%d" % idx_counter[0]
        out.append("op:%s:%s:%s:%s" % (oid, dst, prev, rhs.strip()))
        prev = dst
    return True


def _lower_range(out, code, known_ops):
    """`y = lo:hi` -> `op:OP-RANGE:y:lo:hi`；成功返回 True。

    **与 `_lower_col_slice` 语义不同，别混**（R990 的教训）：
    * `A(:,p:q)` 是在**已有数组**上取第 p..q 列 → `OP-COLRANGE`；
    * `lo:hi` 是从零**生成** `[lo, lo+1, …, hi]` → `OP-RANGE`。

    只支持步长 1 且两端是字面量或标量名；步长写法和表达式端点一律放弃
    （返回 False，照旧落 unmapped），不猜。
    """
    if "OP-RANGE" not in known_ops:
        return False
    m = _RANGE_RE.match(code)
    if not m:
        return False
    out.append("op:OP-RANGE:%s:%s:%s" % (m.group(1), m.group(2), m.group(3)))
    return True


def _lower_setidx(out, code, counter, known_ops):
    """`y(i) = v` -> OP-SETIDX；右值是 `x(j)` 时先取出来放临时量。"""
    if "OP-SETIDX" not in known_ops:
        return False
    m = _SETIDX_RE.match(code)
    if not m:
        return False
    lhs, idx, rhs = m.group(1), m.group(2), m.group(3).strip()
    # **MIR 用 `:` 分隔字段，而 MATLAB 的 `:` 是普通语法**（`a(i,:)` / `v(:)`）。
    # 右值或下标里带冒号时，拼出来的 `op:` 行会被切成更多段 —— 校验器看到
    # "3 个输入"，整棵树**中止**（R917 实测：yalmip 1682 个 .m 全部转不出来，
    # 报的正是 `OP-SETIDX:gain:prod(W.^local_monom(i,:)):i`）。
    #
    # 这种表达式本来也降不了（`prod(...)` 未映射），所以**不进 `op:`**，
    # 交给 `unmapped:` —— 那才是"我降不了"的诚实通道，且只影响这一条语句。
    if ":" in rhs or ":" in idx:
        return False
    if "OP-INDEX" in known_ops:
        mc = _RHS_CALL.match(rhs)
        if mc:
            counter[0] += 1
            tmp = "__s%d" % counter[0]
            out.append("op:OP-INDEX:%s:%s:%s" % (tmp, mc.group(1), mc.group(2)))
            rhs = tmp
        elif re.match(r"^-?\d+(\.\d+)?$", rhs):
            counter[0] += 1
            # **不要用 `__k%d`**（R1138）：GCC 在 x86-64 上把 `__k8` 及以后
            # 当作 AVX-512 mask 寄存器名保留，而 `__k1`..`__k7` 恰好可用 ——
            # 于是"前 7 个常量没事、第 8 个编译报 expected identifier before
            # numeric constant"。实测 144/300 个合成用例的 gcc 失败全因这一处。
            # 双下划线开头本就是保留区，换普通前缀。
            tmp = "m2c_k%d" % counter[0]
            out.append("const:%s:%s" % (tmp, rhs))
            rhs = tmp
    # R1320：右值是**表达式**时先降成临时量（`y(i) = s / (i - lo + 1)`）。
    # 早先原样写进 `op:` 行，发射器只能判 `TODO(arg)` —— moving_avg 的 while 体
    # 就卡在这里（while/index 修好之后，它是最后一个 TODO）。
    if not re.match(r"^[A-Za-z_]\w*$|^-?\d+(?:\.\d+)?$", rhs):
        buf = []
        counter[0] += 1
        tmp = "__v%d" % counter[0]
        if _lower_expr(tmp, rhs, (), buf.append, counter, 0):
            out.extend(buf)
            rhs = tmp
        # 降不了就**保留原样**（旧行为）：`-x(i)` 这种一元形态走不通，
        # 但把它降成 unmapped 会让整函数从 full 掉到 partial（实测 769 个），
        # 那不是"更诚实"，是"更早失败"。发射器那边照旧会给 TODO。
    out.append("op:OP-SETIDX:%s:%s:%s" % (lhs, rhs, idx))
    return True


#: `y = sum(A(:,j))`
_REDUCE_COL = re.compile(
    r"^([A-Za-z_]\w*)\s*=\s*(sum|mean|max|min)\s*\(\s*"
    r"([A-Za-z_]\w*)\s*\(\s*:\s*,\s*(\d+)\s*\)\s*\)\s*;?\s*$")


def _lower_reduce_col(out, code, shapes, counter, known_ops):
    """`sum(A(:,j))` -> FLATTEN + SLICE + 归约；成功返回 True。"""
    m = _REDUCE_COL.match(code)
    if not m:
        return False
    lhs, fn, arr, j = m.group(1), m.group(2), m.group(3), int(m.group(4))
    need = ("OP-FLATTEN", "OP-SLICE", _OP_OF.get(fn))
    if any(x is None or x not in known_ops for x in need):
        return False
    shp = (shapes or {}).get(arr)
    if not shp or len(shp) != 2 or j < 1 or j > int(shp[1]):
        return False
    rows = int(shp[0])
    counter[0] += 1
    flat = "__f%d" % counter[0]
    counter[0] += 1
    col = "__c%d" % counter[0]
    out.append("op:OP-FLATTEN:%s:%s" % (flat, arr))
    out.append("op:OP-SLICE:%s:%s:%d:%d"
               % (col, flat, (j - 1) * rows + 1, j * rows))
    out.append("op:%s:%s:%s" % (_OP_OF[fn], lhs, col))
    return True


#: `X.f` —— 结构体字段访问（本工具目前只做这一种形态的**无损展开**）
_DOT_FIELD_RE = re.compile(r"([A-Za-z_]\w*)\s*\.\s*([A-Za-z_]\w*)")


def _collect_struct_hosts(f):
    """找出可以**无损展开**的局部 struct 名。

    条件两条：
      1. 名字不是本函数的参数/返回值（局部）；
      2. 它在整个函数里**只**以 `X.f` 出现过 —— 一旦有 `func(X)` 或 `X = 调用(...)`，
         它就不是"一组标量"，而是真的结构体（那需要配置声明，属阶段 3 的后续）。

    实测：jsonlab 33 / export_fig 5 / YALMIP 118 个函数满足这两条。
    不满足的（整体流转）必须拒绝 —— 展开它等于静默改变语义。
    """
    args = set(f.get("args") or [])
    rets = set(f.get("rets") or [])
    hosts, other_use = {}, {}
    for line in (f.get("lines") or []):
        t = _clean(line).strip()
        if not t:
            continue
        for host, _fld in _DOT_FIELD_RE.findall(t):
            if host not in args and host not in rets:
                hosts[host] = True
        stripped = _DOT_FIELD_RE.sub(" ", t)
        for nm in re.findall(r"[A-Za-z_]\w*", stripped):
            other_use[nm] = other_use.get(nm, 0) + 1
    # ⚠ **不要缓存**（R1314 实测）：这个函数在 `reject_reason` 与 `to_mir` 里各调一次，
    # 而两次之间函数体的行可能被改写（标量冲突修正等）。缓存会让第二次读到旧结果，
    # 实测 50k 语料上**多放行 24 个函数**（48,438 → 48,462）—— 那是静默改变语义。
    return set(h for h in hosts if other_use.get(h, 0) == 0)


def _rewrite_struct_fields(code, hosts):
    """把 `s.a` 改写成标量名 `s_a`（只在 `hosts` 内生效）。"""
    if not hosts:
        return code

    def rep(m):
        if m.group(1) in hosts:
            return "%s_%s" % (m.group(1), m.group(2))
        return m.group(0)

    return _DOT_FIELD_RE.sub(rep, code)



def _infer_local_shape(out, name, cache=None, depth=0):
    """R1594/B5（先关 B4-P0-01）：从已发射 MIR 行推导局部数组形状（只做常见构造）。

    Rust emit 的 `resolved_shape_d` 能从 OP-HCAT/OP-VCAT 链推局部字面量形状；
    但 matmul 升级发生在 mir.py（按 OP-MUL vs OP-MATMUL 区分 `*` 与 `.*`），
    它此前只看注解 shapes，导致 `a=[1 2;3 4]; b=[5 6;7 8]; y=a*b` 静默逐元素。
    这里做同一套最小推导（const/hcat/vcat/一元/逐元素广播/matmul），仅用于 matmul 判定。
    """
    if cache is None:
        cache = {}
    if name in cache:
        return cache[name]
    if depth > 16:
        return None
    res = None
    for ln in reversed(out):
        parts = ln.split(":")
        if len(parts) < 2:
            continue
        head = parts[0]
        if head == "const" and len(parts) >= 3 and parts[1] == name:
            res = [1]
            break
        if head in ("set", "setb", "mov") and parts[1] == name:
            res = [1]
            break
        if head == "fill" and len(parts) >= 4 and parts[1] == name:
            try:
                res = [int(x) for x in parts[2].split(",") if x.strip()]
            except ValueError:
                res = None
            break
        if head == "op" and len(parts) >= 3 and parts[2] == name:
            op = parts[1]
            args = parts[3:]
            if op in ("OP-SQRT", "OP-ABS", "OP-EXP", "OP-LOG", "OP-SIN", "OP-COS",
                      "OP-TAN", "OP-FLOOR", "OP-CEIL", "OP-ROUND", "OP-LOG2",
                      "OP-LOG10", "OP-ISINF", "OP-ISNAN") and len(args) == 1:
                res = _infer_local_shape(out, args[0], cache, depth + 1)
            elif op == "OP-HCAT" and len(args) == 2:
                a = _infer_local_shape(out, args[0], cache, depth + 1)
                b = _infer_local_shape(out, args[1], cache, depth + 1)
                if a and b:
                    if len(a) == 1 and len(b) == 1:
                        res = [a[0] + b[0]]
                    elif len(a) == 2 and len(b) == 2 and a[0] == b[0]:
                        res = [a[0], a[1] + b[1]]
            elif op == "OP-VCAT" and len(args) == 2:
                a = _infer_local_shape(out, args[0], cache, depth + 1)
                b = _infer_local_shape(out, args[1], cache, depth + 1)
                fa = ((1, a[0]) if len(a) == 1 else (a[0], a[1])) if a and len(a) <= 2 else None
                fb = ((1, b[0]) if len(b) == 1 else (b[0], b[1])) if b and len(b) <= 2 else None
                if fa and fb and fa[1] == fb[1]:
                    res = [fa[0] + fb[0], fa[1]]
            elif op in ("OP-ADD", "OP-SUB", "OP-MUL", "OP-DIV", "OP-POW",
                        "OP-GT", "OP-GE", "OP-LT", "OP-LE", "OP-EQ", "OP-NE",
                        "OP-AND", "OP-OR") and len(args) == 2:
                a = _infer_local_shape(out, args[0], cache, depth + 1)
                b = _infer_local_shape(out, args[1], cache, depth + 1)
                if a and b:
                    n = max(len(a), len(b))
                    sh = []
                    for i in range(n):
                        da = a[i - (n - len(a))] if i - (n - len(a)) >= 0 else 1
                        db = b[i - (n - len(b))] if i - (n - len(b)) >= 0 else 1
                        if da == db or da == 1 or db == 1:
                            sh.append(max(da, db))
                        else:
                            sh = None
                            break
                    if sh is not None:
                        res = sh
            elif op == "OP-MATMUL" and len(args) == 2:
                a = _infer_local_shape(out, args[0], cache, depth + 1)
                b = _infer_local_shape(out, args[1], cache, depth + 1)
                if a and b and len(a) == 2 and len(b) == 2 and a[1] == b[0]:
                    res = [a[0], b[1]]
            break
    cache[name] = res
    return res




def _bcast_ok(a, b):
    """形状 a/b 是否可广播（与 emit/VM 同 trailing 对齐规则）。None=未知不判。

    形状可能来自 AST 注解（字符串列表）或 _infer_local_shape（int 列表）——统一 int。
    """
    if not a or not b:
        return True
    a = [int(x) for x in a]
    b = [int(x) for x in b]
    n = max(len(a), len(b))
    for i in range(n):
        da = a[i - (n - len(a))] if i >= n - len(a) else 1
        db = b[i - (n - len(b))] if i >= n - len(b) else 1
        if da != db and da != 1 and db != 1:
            return False
    return True


def _dims_txt(sh):
    if not sh:
        return "?"
    return "x".join(str(x) for x in sh)


def to_mir(source, extra_names=None, header=True, skip_names=None,
           srcfile=None, external_calls=False):
    """返回 (mir_text, stats)。

    stats: {functions, ops, unmapped, per_op} —— 门与报告都用它，
    避免"读一行 OK 就当覆盖率"。

    `extra_names`：**整个工程**的函数名。目录转换时传入 ——
    否则跨文件调用会被当成"未知名字"而拒绝，而单文件视角看不出这是错的。

    `external_calls`：把**工程外**的调用（`y = f(x)` 且 f 既非本工程函数、
    也非已登记算子）保留成 `call:` 而不是 `unmapped:`。

    **默认关**：这些函数终究不会被生成，转成 `call:` 意味着发射器要发
    `MLC_UNIMPLEMENTED`（运行期才失败）。默认行为仍是"如实标为未映射"——
    那是可行动的诊断；只有用户**显式**要"先装工程再补实现"时才开（P3 契约桩）。
    """
    src_norm = (source or "").replace("\r\n", "\n").replace("\r", "\n")
    src_hash = hashlib.sha256(src_norm.encode("utf-8")).hexdigest()
    funcs = split_functions(source)
    if skip_names:
        funcs = [f for f in funcs if f["name"] not in skip_names]
    fnames = set(f["name"] for f in funcs)
    if extra_names:
        fnames |= set(extra_names)
    n_calls = [0]
    n_tmp = [0]
    n_ops_delta = [0]
    out = ["version 3"] if header else []
    n_ops = 0
    n_unmapped = 0
    per_op = {}
    unmapped_kinds = {}
    idx_counter = [0]          # **唯一**的临时名序号（不要另开计数器）
    n_tmp = idx_counter        # 旧名字的别名：两套计数器会撞名
    known_ops = set(o["id"] for o in operators.OPERATORS)
    for f in funcs:
        # 归因用：让 `_unmapped_kind` 能判断"括号前的名字是不是本函数的变量"
        # （只影响 `why:` 分类，不影响任何语义）
        global _CUR_F
        _CUR_F = f
        # **参数 struct 展开**：声明的 `s.a`/`s.b` 变成独立形参 `s_a`/`s_b`。
        # 没有声明就绝不动 —— 解析器分不清"结构体字段"和"对象属性"。
        _sf = f.get("struct_fields") or {}
        # **返回值 struct**：`Z.a = ...`（函数构建一个结构体返回）。
        # 与参数 struct 对称 —— 展开成多个返回值 `Z_a`。实测 YALMIP 里
        # "只差一条"的函数中，19 个卡在这类"返回值 struct 写入"。
        _rf = {n: v for n, v in _sf.items() if n in (f.get("rets") or [])}
        if _rf:
            _new_rets = []
            for _r in f["rets"]:
                if _r in _rf:
                    for _fld in _rf[_r]:
                        _new_rets.append("%s_%s" % (_r, _fld))
                else:
                    _new_rets.append(_r)
            f["rets"] = _new_rets
            f["args"] = [a for a in f["args"] if a not in _rf]
            f["_struct_out"] = sorted(_rf)
        if _sf:
            _expanded = []
            for _a in f["args"]:
                if _a in _sf:
                    for _fld in _sf[_a]:
                        _expanded.append("%s_%s" % (_a, _fld))
                else:
                    _expanded.append(_a)
            f["args"] = _expanded
        out.append("# source_sha256:%s" % src_hash)
        if srcfile:
            # 供 m2c 按源文件拆分输出；路径用相对工程根的写法
            out.append("# srcfile:%s" % srcfile)
        out.append("func:%s" % f["name"])
        # 可变参数（cell）无法用固定签名表达：显式拒绝，绝不伪装成一个 f64
        _rej = reject_reason(f, srcfile)
        if _rej:
            out.append("reject:%s" % _rej)
        _types = f.get("types") or {}
        # **一个**标量集合：i64 标注过 + 局部标量 + 后续标量赋值/循环变量。
        # 早先有两份（scalar_names 与 scalars），加一处漏一处 ——
        # 结果 `i = i + 1` 里的 i 被当成数组。
        local_arrays = set()      # R1594/B2：本地数组名（copy 链不再误判成 i64 标量）
        scalar_names = set(n for n in f["args"]
                           if (_types.get(n) or "") == "i64")
        for a in f["args"]:
            out.append(_var_line("arg", a, f))
        for r in f["rets"]:
            out.append(_var_line("ret", r, f))
        for l in f.get("locals") or []:
            out.append("var:%s:i64" % l)
        # 局部 struct 的无损展开：`s.a` -> `s_a`（只在本函数内、且该名字没有整体流转）
        # 已声明的参数 struct 也参与改写（它们已不在 `args` 里，故需显式并入）
        struct_hosts = (_collect_struct_hosts(f)
                        | set(f.get("struct_fields") or {})
                        | set(f.get("_struct_out") or []))
        # 标量名 = i64 标注过 + 局部标量；其余都是数组（mlc_array）
        for _l in (f.get("locals") or []):
            scalar_names.add(_l)
        for _n, _t in list(f["types"].items()):
            if _t == "i64":
                scalar_names.add(_n)
        scalars = scalar_names        # 同一个集合的别名，不再维护两份
        f["_scalars"] = scalars       # 条件降级（R1574）要能知道谁是 i64 标量
        blocks = []                    # 块栈："for" / "if"
        n_noop = [0]                   # 被安全丢弃的空操作条数（R969）
        # elseif 去糖后多压的 if 层数：{块深度: 层数}，由 `end` 处补弹（R877）
        extras = {}
        # switch 上下文（R878）：`switch` 不开块，第一个 `case` 才开 if
        switch_stack = []
        for line_i, line in enumerate(f["lines"]):
            src_line = (f.get("line_nos") or [0] * len(f["lines"]))[line_i]
            code = _clean(line).strip()
            if not code:
                continue
            # **可安全丢弃的空操作**（R969）。
            #
            # `narginchk/nargoutchk` 是**参数个数断言**：C 的函数签名已经把元数
            # 固定在编译期，运行期再断言一次没有意义 —— 它们在真实工程里出现频率
            # 很高（Octave statistics 抽样里几乎每个函数都有），却既不产生计算
            # 也不影响结果。留成 unmapped 只会把"降级能力"的读数压低。
            #
            # `pkg load` / `more off` / `format …` 同理：Octave/MATLAB 的环境指令。
            if _NOOP_RE.match(code):
                n_noop[0] += 1
                continue
            if re.match(r"^(figure|hold\s+(?:on|off)|grid\s+(?:on|off))\s*;?$", code):
                n_noop[0] += 1
                continue
            # 记住**原文**：任何归一化都只用于解析，展示时回到这句话（R978）
            _CUR_LINE["raw"] = code
            # **Octave 方言归一**（R970）：`endif` / `endfor` / `endwhile` /
            # `endfunction` / `endswitch` / `endtry` 等价于 `end`；`until` 等价
            # 于 `end`（do-until 的收尾）。
            # 不归一它们，每个 if/for 块都会多出一条未映射 —— 实测 Octave
            # statistics 里这类占了 `other` 类的一大块，等于把"块结束"当成
            # "不认识的语句"。这和 R968 的 `##` 注释是同一类问题：**方言没认全**。
            _m_oct = re.match(r"^(end(if|for|while|function|switch|try)|until)\b",
                              code)
            if _m_oct:
                code = "end"
            # **剥掉条件外的整体括号**（R970）：Octave/老式写法 `if (n == 0)`，
            # 而 `_IF_RE` 认的是 `if n == 0`。只在"这一对括号**正好包住整段**"
            # 时剥，避免把 `if (a) && (b)` 误剥成 `if a) && (b`。
            # **剥掉条件外的整体括号**（R978 恢复：解析用归一化、诊断用原文）。
            # `if (n == 0)` 是 Octave/老式写法，而 `_IF_RE` 认的是 `if n == 0`。
            # 实测这一条占真实工程未映射的 **45%**（1327/2940）—— 它是最大的单一缺口，
            # 而 R972 为了诊断文本保真整体回退过它，代价正是这 45%。
            # 现在 `_emit_unmapped` 会展示原文，所以保真不再冲突。
            _kw_m = re.match(r"^(if|elseif|while)\s+(.*)$", code)
            if _kw_m:
                _rest = _strip_outer_parens(_kw_m.group(2).strip())
                code = "%s %s" % (_kw_m.group(1), _rest)
            # **逻辑非的方言归一**（R971）：Octave 用 `!x`，MATLAB 用 `~x`。
            # 只在**不是 `!=`**（C 风格不等，MATLAB 里不存在但别误伤）时替换。
            # 实测真实工程里 `if (! isvector (x))` / `x = x(! isnan (x))` 大量出现，
            # 而解析器只认 `~` —— 这类语句整条落 unmapped。
            if "!" in code:
                code = re.sub(r"!(?!=)", "~", code)
            # 归一化到此结束 —— 记录"解析用的文本"，供 `_emit_unmapped` 判断
            # 是否要把展示切回原文（R978）
            _CUR_LINE["norm"] = code
            # `full(x)` 在稠密表示下是恒等（YALMIP 84 次）：剥掉，别挡住真正的语义
            code = _strip_full_call(code)
            # 下标算术：必须在**所有**降级分支之前 —— 否则 `y = A((i+0))` 会先被
            # 归成 `nested`（"括号里套括号"）直接落 unmapped，再也到不了这里。
            _pl = _pre_lower(code, out, idx_counter)
            if _pl is not None:
                code = _pl
            # `break` —— MIR 有该语句（发射器 `Stmt::Break`），但前端此前没接。
            # 回译产物里 `while 1 == 1` 循环必然带它，所以往返闭环需要这一步。
            _kwstmt = code.strip().rstrip(";").strip()
            if _kwstmt == "break":
                out.append("break")
                continue
            if _kwstmt == "continue":
                out.append("continue")
                continue
            _ia = _lower_index_arith(code, out, idx_counter,
                                     f.get("shapes") or {})
            if _ia is not None:
                code = _ia
            if struct_hosts:
                code = _rewrite_struct_fields(code, struct_hosts)
            if src_line:
                out.append("# src:%d" % src_line)
            # `otherwise` 是 `switch` 的"兜底分支"，与 `else` **同构**：
            # `switch` 已被降成占位块（恒假 if），`case` 不产生结构，所以
            # `otherwise` 只要按 `else` 处理，块就闭合了。
            # 少这一行时，YALMIP 有 318 条 `otherwise` 成了孤儿（记成 blockmarker）。
            # `switch` / `case`（R878）：此前整体被降成**恒假块**（`if:0:eq:1`），
            # `case` 全落 unmapped，函数返回 `MLC_UNIMPLEMENTED` —— 等于不支持。
            #
            # 降级成等价的 if 链（与 `elseif` 同一套补弹机制）：
            #     switch n / case 1 / A / case 2 / B / otherwise / C / end
            #   → if n==1 / A / else / if n==2 / B / else / C / end / end
            # `switch` 本身**不开块**（否则 `end` 会多弹一次），由第一个 `case` 开。
            _sw = re.match(r"^switch\s+(.+)$", code.strip())
            if _sw:
                _swx = _sw.group(1).strip()
                _mlw = re.match(r"^lower\s*\(\s*([A-Za-z_]\w*)\s*\)$", _swx)
                if _mlw:
                    _sv = _lower_lower_var(_mlw.group(1), out.append,
                                           idx_counter)
                else:
                    _sv = _cond_side(_swx, f.get("shapes") or {},
                                     idx_counter, out)
                # 记下"开关时的块深度"，`end` 时据此判断这条 switch 是否已闭合
                switch_stack.append({"var": _sv, "n": 0,
                                     "depth": len(blocks)})
                continue

            _ca = re.match(r"^case\s+(.+)$", code.strip())
            if _ca and switch_stack:
                _top = switch_stack[-1]
                # 字符串 case（2027-01-02）：`case 'rect'` → OP-ISEQUAL(switch变量, ASCII const 向量)
                _cat = _ca.group(1).strip()
                _mq = re.match(r"^'((?:[^']|'')*)'$", _cat)
                if _mq is None:
                    _mq = re.match(r'^"((?:[^"]|"")*)"$', _cat)
                if _top.get("var") and _mq is not None and _mq.group(1) != "":
                    if _top["n"] > 0:
                        out.append("else")
                    _txt = _mq.group(1)
                    _txt = (_txt.replace("''", "'") if _cat[0] == "'"
                            else _txt.replace('""', '"'))
                    _cv_s = _char_const_vec(_txt, out.append, idx_counter)
                    idx_counter[0] += 1
                    _ceq = "__ceq%d" % idx_counter[0]
                    out.append("op:OP-ISEQUAL:%s:%s:%s"
                               % (_ceq, _top["var"], _cv_s))
                    out.append("if:%s:ne:0" % _ceq)
                    blocks.append("if")
                    if _top["n"] > 0:
                        _d = len(blocks) - 1
                        extras[_d] = extras.get(_d, 0) + 1
                    _top["n"] += 1
                    continue
                _cv = _cond_side(_ca.group(1).strip(), f.get("shapes") or {},
                                 idx_counter, out)
                if _top.get("var") and _cv is not None:
                    if _top["n"] > 0:
                        out.append("else")
                    out.append("if:%s:eq:%s" % (_top["var"], _cv))
                    blocks.append("if")
                    if _top["n"] > 0:
                        # 第二次起的 case 多压了一层，交给 `end` 补弹
                        _d = len(blocks) - 1
                        extras[_d] = extras.get(_d, 0) + 1
                    _top["n"] += 1
                    continue
                # 条件降不了：如实记 unmapped，并保住块平衡
                out.append("if:0:eq:1")
                blocks.append("if")
                _emit_unmapped(out, unmapped_kinds, code)
                continue

            # `elseif`（R877）：MATLAB 最常见形态之一，此前**完全没有处理** ——
            # 它的体被并进上一个 if 分支，函数末尾落 `TODO(unmapped)` 并返回
            # `MLC_UNIMPLEMENTED`（诚实，但等于不支持）。
            # 降级成 `else` + 嵌套 `if`（标准去糖），语义等价：
            #     if c1 / elseif c2 / end   →   if c1 / else / if c2 / end / end
            # 多压的那层 if 在 `end` 处由 `extras` 记的计数补弹（见下）。
            _se = code.strip()
            if _se.startswith("elseif ") and blocks and blocks[-1] == "if":
                _cond = _se[len("elseif "):].strip()
                out.append("else")
                _ok = False
                # 2027-01-02：elseif 也走复合条件 `&&/||` 的通用降级；否则它会被
                # 降成恒假占位且**不记 unmapped**（yaml_find_colon 的引号分支全部死掉）。
                if "&&" in _cond or "||" in _cond:
                    _ok = _lower_if_logical("if " + _cond, f, idx_counter, out)
                else:
                    _condp = _strip_wrapping_parens(_cond)
                    _im2 = _IF_RE.match("if " + _condp)
                    if _im2:
                        _ok = _emit_cond("if", _im2, f.get("shapes") or {},
                                         idx_counter, out)
                    if not _ok:
                        _ib2 = _IF_BARE.match("if " + _condp)
                        if _ib2:
                            _ok = _emit_bare_cond("if", _ib2,
                                                  f.get("shapes") or {},
                                                  idx_counter, out)
                if not _ok:
                    # 条件推不出：占位恒假块，保住块平衡；**必须记 unmapped**（不许静默变死分支）
                    out.append("if:0:eq:1")
                    _emit_unmapped(out, unmapped_kinds, code)
                blocks.append("if")
                _d = len(blocks) - 1
                extras[_d] = extras.get(_d, 0) + 1
                continue
            if code.rstrip(";").strip() in ("else", "otherwise"):
                if blocks and blocks[-1] == "if":
                    out.append("else")
                else:
                    _emit_unmapped(out, unmapped_kinds, code)
                continue
            if code.rstrip(";").strip() == "end" or code.startswith("end "):
                # elseif 降级时多压了一层 if，这里按记录补弹（R877）
                _d0 = len(blocks)
                # `switch` 本身不开块：若它一个 `case` 都没有，这个 `end` 属于它，
                # 不能再弹外层块（否则整份 MIR 的块平衡被破坏，解析直接失败）。
                if (switch_stack and switch_stack[-1]["n"] == 0
                        and switch_stack[-1]["depth"] >= len(blocks)):
                    switch_stack.pop()
                    continue
                if blocks:
                    blocks[:] = blocks[:-1]
                    out.append("end")
                while extras.get(len(blocks), 0) > 0:
                    extras[len(blocks)] -= 1
                    if blocks:
                        blocks[:] = blocks[:-1]
                    out.append("end")
                # 这条 `end` 闭合的若是一个 switch 的 if 链，撤掉它的上下文
                while switch_stack and switch_stack[-1]["depth"] >= len(blocks):
                    switch_stack.pop()
                continue
            if code.startswith("error(") or code.startswith("error ("):
                # 守卫条款：以错误码退出（端口里没有异常/消息通道）
                out.append("fail")
                continue
            if code in ("return", "return;"):
                # 提前退出：发射器只在真出现时加 `m2c_cleanup:` 标签
                out.append("return")
                continue
            fm = _FOR_RE.match(code)
            if fm:
                # **循环变量是 i64 标量**（R947）：登记在 `loopvars` 里，
                # 供 `_lower_binary` 判定"纯标量算术"用。
                # 刻意**不**塞进 `locals` —— 那会让 MIR 多发一条 `var:i:i64`，
                # 而发射器又会写 `for (int64_t i = …)`，两处声明直接冲突。
                f.setdefault("loopvars", set()).add(fm.group("var"))
                out.append("for:%s:%s:%s" % (fm.group("var"), fm.group("a"),
                                             fm.group("b")))
                blocks.append("for")
                continue
            if fm is None:
                # `for i = 1:length(F)` —— 上界是调用：先降成临时量再发射
                fb = re.match(r"^for\s+([A-Za-z_]\w*)\s*=\s*(\d+|[A-Za-z_]\w*)\s*"
                              r":\s*([A-Za-z_]\w*)\s*\(([^()]*)\)\s*$", code)
                if fb is not None:
                    idx_counter[0] += 1
                    _ftmp = "__f%d" % idx_counter[0]
                    _fuse = operators.parse_line("%s = %s(%s);"
                                                 % (_ftmp, fb.group(3), fb.group(4)))
                    if _fuse is not None and _fuse["operator"] != "OP-INDEX":
                        out.append("op:%s:%s:%s"
                                   % (_fuse["operator"], _ftmp,
                                      ":".join(_fuse["args"])))
                        out.append("for:%s:%s:%s" % (fb.group(1), fb.group(2), _ftmp))
                        blocks.append("for")
                        continue
                    idx_counter[0] -= 1
                # `for i = 1:N-1` / `for i = 0:totalPoints - 1` —— 上下界含算术：先落临时量
                fe = re.match(r"^for\s+([A-Za-z_]\w*)\s*=\s*(.+?)\s*:\s*(.+?)\s*$", code)
                if fe is not None:
                    def _bound_expr(txt):
                        txt = txt.strip()
                        if re.match(r"^(?:\d+|[A-Za-z_]\w*)$", txt):
                            return txt
                        sp = _split_top(txt)
                        if not sp:
                            return None
                        left, op, right = sp
                        idx_counter[0] += 1
                        t = "__fb%d" % idx_counter[0]
                        if _lower_binary(t, _strip_outer_parens(left), op,
                                         _strip_outer_parens(right), fnames,
                                         out.append, idx_counter, 0,
                                         f.get("shapes") or {}):
                            return t
                        idx_counter[0] -= 1
                        return None
                    _lo = _bound_expr(fe.group(2))
                    _hi = _bound_expr(fe.group(3))
                    if _lo is not None and _hi is not None:
                        f.setdefault("loopvars", set()).add(fe.group(1))
                        out.append("for:%s:%s:%s" % (fe.group(1), _lo, _hi))
                        blocks.append("for")
                        continue
            if _lower_char_literal_assign(code, out, idx_counter):
                continue
            # **复合条件 `if (… && …)` / `if (… || …)`**（R1573）：_IF_RE 只认单个比较，
            # 这类先在这里降成 OP-AND/OP-OR 链再发 `if:<tmp>:ne:0`（否则落到末尾
            # 通用兜底只留 `if:0:eq:1` + unmapped）。
            if code.startswith("if ") and ("&&" in code or "||" in code):
                if _lower_if_logical(code, f, idx_counter, out):
                    blocks.append("if")
                    continue
            if code.startswith("while ") and ("&&" in code or "||" in code):
                out.append("while:1:eq:1")
                if _lower_while_logical(code, f, idx_counter, out):
                    blocks.append("while")
                    continue
                out.pop()          # 条件降不了：撤掉 while 行，交给兜底占位 + unmapped
            ib = _IF_BARE.match(code)
            if ib and not _IF_RE.match(code):
                if _emit_bare_cond("if", ib, f.get("shapes") or {},
                                   idx_counter, out):
                    blocks.append("if")
                    continue
            im = _IF_RE.match(code)
            if im:
                if not _emit_cond("if", im, f.get("shapes") or {},
                                  idx_counter, out):
                    # **复合条件 `&&`/`||`**（R1573）：先试把原子降成 0/1 再合并
                    if _lower_if_logical(code, f, idx_counter, out):
                        blocks.append("if")
                        continue
                    # 恒假占位：保住块平衡（否则 else/end 变孤儿，整份 MIR 不可解析）
                    out.append("if:0:eq:1")
                    blocks.append("if")
                    _emit_unmapped(out, unmapped_kinds, code)
                    continue
                blocks.append("if")
                continue
            wb = _WHILE_BARE.match(code)
            if wb and not _WHILE_RE.match(code):
                if _emit_bare_cond("while", wb, f.get("shapes") or {},
                                   idx_counter, out):
                    blocks.append("while")
                    continue
            wm = _WHILE_RE.match(code)
            if wm:
                _need = ("(" in (wm.group("var") or "")
                         or "(" in (wm.group("rhs") or ""))
                if _need:
                    # 条件要降级 -> 只能放进循环体，用 while(1)+break
                    out.append("while:1:eq:1")
                    blocks.append("while")
                    if not _while_with_expr(wm, f.get("shapes") or {},
                                            idx_counter, out):
                        _emit_unmapped(out, unmapped_kinds, code)
                    continue
                if not _emit_cond("while", wm, f.get("shapes") or {},
                                  idx_counter, out):
                    out.append("while:0:eq:1")
                    blocks.append("while")
                    _emit_unmapped(out, unmapped_kinds, code)
                    continue
                blocks.append("while")
                continue
            # **先判调用**：`f(x)` 与 `v(i)` 在词法上无法区分，
            # 只有"f 是不是本文件里的函数"能决定它是调用还是下标。
            # R1594/P1-6：`[r,c] = size(A)` 多输出（内建）—— 复用既有 OP-SIZE 两维
            # 调用（size(A,1)/size(A,2) 已在 C/VM 双端支持），不引入 call2 假函数。
            _msz = re.match(
                r"^\[\s*([A-Za-z_]\w*)\s*,\s*([A-Za-z_]\w*)\s*\]\s*=\s*"
                r"size\s*\(\s*([A-Za-z_]\w*)\s*\)\s*;?$", code)
            if _msz:
                out.append("op:OP-SIZE:%s:%s:1" % (_msz.group(1), _msz.group(3)))
                out.append("op:OP-SIZE:%s:%s:2" % (_msz.group(2), _msz.group(3)))
                continue
            # 多返回：`[a,b] = f(x)` -> call2
            mm0 = re.match(
                r"^\[\s*([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)+)\s*\]\s*=\s*"
                r"([A-Za-z_]\w*)\s*\(([^()]*)\)\s*;?$", code)
            if mm0 and mm0.group(2) in fnames:
                _names = [x.strip() for x in mm0.group(1).split(",") if x.strip()]
                _args = [x.strip() for x in mm0.group(3).split(",") if x.strip()]
                out.append("call2:%s:%s:%s"
                           % (",".join(_names), mm0.group(2), ":".join(_args)))
                n_calls[0] += 1
                continue
            am0 = _ASSIGN_SPLIT.match(code)
            if am0:
                cm0 = _CALL.match(am0.group(2).strip().rstrip(";").strip())
                if cm0 and cm0.group(1) in fnames:
                    args = [x.strip() for x in cm0.group(2).split(",")
                            if x.strip()]
                    # 算子优先：`sum(A,2)`、`numel(v)` 这类内置不该被同名 .m 抢走
                    _mu = operators.parse_line(am0.group(1) + " = "
                                               + cm0.group(1) + "("
                                               + ", ".join(args) + ");")
                    if _mu is not None and _mu["operator"] != "OP-INDEX":
                        out.append("op:%s:%s:%s"
                                   % (_mu["operator"], am0.group(1),
                                      ":".join(_mu["args"])))
                        n_ops_delta[0] += 1
                        continue
                    out.append("call:%s:%s:%s"
                               % (am0.group(1), cm0.group(1), ":".join(args)))
                    n_calls[0] += 1
                    continue
            # 纯输出/计时调用：不产生数据 -> 直接丢弃（保留语义的只有"屏幕没字"）
            #
            # 判据只看**调用名**，不看参数结构：原来的正则有要求"参数里没有括号"，
            # 而真实代码常把函数名写进字符串里 ——
            #   disp('run an addpath(genpath(''root''))')
            # 于是这条最该被丢弃的语句反而卡在 unmapped（实测 YALMIP 上百条）。
            _sm = re.match(r"^([A-Za-z_]\w*)\s*\(", code)
            if _sm and _sm.group(1) in _SIDE_EFFECT_OK and not _ASSIGN_SPLIT.match(code):
                _snip = " ".join(code.strip().split())[:60].replace("*/", "*_/")
                out.append("# dropped: %s" % _snip)
                continue
            # 无括号副作用语句：`tic;` / `drawnow` / `clc` 等（2027-01-02）
            _bare = re.match(r"^([A-Za-z_]\w*(?:\s+(?:all|on|off))?)\s*;?\s*$",
                             code.strip())
            if _bare and _bare.group(1) in _SIDE_EFFECT_OK:
                _snip = " ".join(code.strip().split())[:60].replace("*/", "*_/")
                out.append("# dropped: %s" % _snip)
                continue
            # 带裸参数的绘图命令：`shading interp;` / `colormap hot;` / `axis tight;`
            _bcmd = re.match(r"^([A-Za-z_]\w*)\s+[^=|&()]+\s*;?\s*$",
                             code.strip())
            if _bcmd and _bcmd.group(1) in _PLOT_CMD_OK:
                _snip = " ".join(code.strip().split())[:60].replace("*/", "*_/")
                out.append("# dropped: %s" % _snip)
                continue
            # 丢弃返回值的调用：`foo(a,b);`（本工程函数）—— 造临时量走 call 通道
            _vm = re.match(r"^([A-Za-z_]\w*)\s*\(([^()]*)\)\s*;?$", code)
            if _vm and _vm.group(1) in fnames:
                _args = [x.strip() for x in _vm.group(2).split(",") if x.strip()]
                idx_counter[0] += 1
                _d = "__d%d" % idx_counter[0]
                out.append("call:%s:%s:%s"
                           % (_d, _vm.group(1), ":".join(_args)))
                n_calls[0] += 1
                continue
            # **一层括号的复合参数**（R1192）：`sum((a+b)*(a-b))`。
            # 必须排在 `_lower_reduce_elementwise` 之前——
            # 后者只接受扁平的 `sum(a .* b)`，对带括号的情况直接 return False，
            # 于是整行会落到 unmapped。R1189 统计：这类共 54 个
            # （nest_sum/nest_abs/nest_sqrt 各 18）。
            # **通用拆解**（R1193）：把最内层括号的二元式降成临时量。
            # 必须排在这里——`sum((a+b)*(a-b))` 有三层括号，
            # 任何"一层括号"的正则都接不住；剥到只剩 `sum(X * Y)` 之后，
            # 下面的 `_lower_reduce_elementwise` 才能匹配。
            _peeled = _peel_inner_parens(out, code, idx_counter, known_ops)
            if _peeled is not None and _peeled != code:
                code = _peeled
            # **再剥一元算子**（R1199）：`abs(m2c_e1 * m2c_e2)` 剥完括号后
            # 仍是"函数调用包二元式"，没有降级器认它；先把 `abs(<tmp>)`
            # 降成 `op:OP-ABS:m2c_uN:<tmp>`，余下的 `tmp + a` 交给原有链。
            _peeled2 = _peel_unary_calls(out, code, idx_counter, known_ops)
            # `<WHOLE>` = 整行右值已被消费（`t2 = abs(t1);` -> `op:OP-ABS:t2:t1`）
            if _peeled2 == "<WHOLE>":
                n_ops_delta[0] += 1
                continue
            if _peeled2 is not None and _peeled2 != code:
                code = _peeled2
            # **第三条规则**（R1200）：`abs(<含运算符>)`。
            # 前两条都不管它：剥括号那条把它当调用实参跳过，
            # `_peel_unary_calls` 又只收纯名字参数。
            _peeled3 = _lower_unary_expr_arg(out, code, idx_counter, known_ops)
            if _peeled3 is not None and _peeled3 != code:
                code = _peeled3
            if _lower_op_wrapped_binop(out, code, idx_counter, known_ops):
                continue
            if _lower_reduce_elementwise(out, code, idx_counter,
                                         unmapped_kinds, known_ops):
                continue
            if _lower_reduce_compare(out, code, idx_counter, known_ops):
                continue
            if _lower_sum_dim1(out, code, known_ops):
                continue
            if _lower_sum_dim2(out, code, known_ops):
                continue
            if _lower_mean_dim2(out, code, known_ops):
                continue
            if _lower_reshape(out, code, idx_counter, known_ops):
                continue
            if _lower_hilbert_env(out, code, known_ops):
                continue
            if _lower_col_slice(out, code, f.get("shapes") or {}, idx_counter,
                                known_ops):
                continue
            # 生成序列（`y = 1:n`）—— 放在切片之后，避免抢 `A(:,p:q)` 的分支
            if _lower_paren_range_transpose(out, code, idx_counter, known_ops):
                continue
            if _lower_range(out, code, known_ops):
                continue
            if _lower_reduce_col(out, code, f.get("shapes") or {},
                                 idx_counter, known_ops):
                continue
            me = _EMPTY_RE.match(code)
            if me:
                # `A = []` -> fill:A:0:0（0 个元素的 1 维数组）
                out.append("fill:%s:0:0" % me.group(1))
                continue
            if _lower_size_all(out, code):
                continue
            if _lower_setidx2(out, code, f, idx_counter):
                continue
            if _lower_setdiff(out, code):
                continue
            if _lower_ctor_dims(out, code, idx_counter):
                continue
            if _lower_slice_var(out, code, idx_counter, f.get("shapes") or {}):
                continue
            if _lower_vcat(out, code, idx_counter):
                continue
            if _lower_hcat(out, code, idx_counter):
                continue
            if _lower_setidx(out, code, idx_counter, known_ops):
                continue
            _m2 = _IDX2_RE.match(code)
            if _m2:
                _shp = (f.get("shapes") or {}).get(_m2.group(2))
                if _shp and len(_shp) == 2:
                    if _lower_index2(out, _m2.group(1), _m2.group(2),
                                     _m2.group(3).strip(),
                                     _m2.group(4).strip(), _shp[0], _shp[1],
                                     idx_counter, unmapped_kinds, code):
                        continue
                elif (_shp is None and _is_known_var(f, _m2.group(2))
                      and _lower_index2_runtime(
                          out, _m2.group(1), _m2.group(2),
                          _m2.group(3).strip(), _m2.group(4).strip(), idx_counter)):
                    # 只有「**已知变量**且形状完全未知」才交给运行时。
                    # 必须有 `_is_known_var`：`y = zeros(1,4)` 的形态和 `A(i,j)` 一模一样，
                    # 少了这一层会把 `zeros` 当数组去取下标（实测把 cumsum_loop 变成桩）。
                    continue
            if _lower_logical_assign(out, code, f, idx_counter):
                continue
            if _lower_index_list(out, code, idx_counter,
                                 f.get("shapes") or {}):
                continue
            if _lower_cmp_assign(out, code, idx_counter):
                continue
            if _lower_pred_alias(out, code, idx_counter):
                continue
            use = operators.parse_line(code)
            if use is not None and use["operator"] == "OP-INDEX":
                idx = use["args"][1] if len(use["args"]) > 1 else ""
                callee = use["args"][0] if use["args"] else ""
                if not idx.isdigit() and idx not in scalar_names:
                    # `sqrt(x)` / `foo(x)` 这类：x 不是已知标量。
                    # 但**若被索引的是已知数组**（`y = x(k)`），那就是取下标 ——
                    # 把 f64 索引降成 i64 临时量，走与 `A(i,j)` 同一条通道。
                    known_arr = (callee in (f.get("shapes") or {})
                                 or callee in (f.get("args") or [])
                                 or callee in (f.get("rets") or []))
                    me_end = re.match(r"^end(?:\s*([+-])\s*(\d+))?$", idx)
                    if known_arr and me_end is not None:
                        # R1590：`x(end)` / `x(end-k)` —— 形知折字面量；形未知发 end 哨兵
                        shp = (f.get("shapes") or {}).get(callee)
                        if shp:
                            n = 1
                            for _d in shp:
                                n *= int(_d)
                            k = int(me_end.group(2) or 0)
                            v = n - k if me_end.group(1) == "-" else n + k
                            if v >= 1:
                                use = dict(use)
                                use["args"] = [callee, str(v)]
                                idx = str(v)
                            else:
                                use = None
                        else:
                            use = dict(use)
                            use["args"] = [callee, re.sub(r"\s+", "", idx)]
                    elif known_arr and re.match(r"^[A-Za-z_]\w*$", idx):
                        idx_counter[0] += 1
                        ti = "__i%d" % idx_counter[0]
                        out.append("var:%s:i64" % ti)
                        out.append("setb:%s:add:%s:0" % (ti, idx))
                        use = dict(use)
                        use["args"] = [callee, ti]
                    else:
                        use = None
            if use is None:
                # 嵌套实参：`y = f(abs(x) + 1)` —— 内层不是裸名。
                # 先用 `_lower_binary` 把内层降成临时量，再按单参算子发射。
                _nm = re.match(r"^\s*([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*"
                               r"\((.*)\)\s*;?\s*$", code)
                if _nm is not None:
                    _lhs, _fn, _inner = (_nm.group(1), _nm.group(2),
                                         _nm.group(3).strip())
                    _sp = _split_top(_inner)
                    if _sp is None:
                        # 内层是**一次调用**：`f(g(x))` —— 先降内层，再走外层
                        _ic = re.match(r"^([A-Za-z_]\w*)\s*\(\s*"
                                       r"([A-Za-z_]\w*)\s*\)\s*$", _inner)
                        if _ic is not None:
                            _iuse = operators.parse_line(
                                "__n0 = %s(%s);" % (_ic.group(1), _ic.group(2)))
                            if _iuse is not None and _iuse["operator"] != "OP-INDEX":
                                idx_counter[0] += 1
                                _itmp = "__n%d" % idx_counter[0]
                                out.append("op:%s:%s:%s"
                                           % (_iuse["operator"], _itmp,
                                              ":".join(_iuse["args"])))
                                _u3 = operators.parse_line(
                                    "%s = %s(%s);" % (_lhs, _fn, _itmp))
                                if _u3 is not None and _u3["operator"] != "OP-INDEX":
                                    out.append("op:%s:%s:%s"
                                               % (_u3["operator"], _lhs,
                                                  ":".join(_u3["args"])))
                                    continue
                    if _sp is not None:
                        idx_counter[0] += 1
                        _tmp = "__n%d" % idx_counter[0]
                        if _lower_binary(_tmp, _sp[0], _sp[1], _sp[2],
                                         fnames, out.append, idx_counter):
                            _u2 = operators.parse_line(
                                "%s = %s(%s);" % (_lhs, _fn, _tmp))
                            if _u2 is not None and _u2["operator"] != "OP-INDEX":
                                out.append("op:%s:%s:%s"
                                           % (_u2["operator"], _lhs,
                                              ":".join(_u2["args"])))
                                continue
                # 不是算子：可能是**标量赋值**或**同文件函数调用**（都不是猜）
                am = _ASSIGN_SPLIT.match(code)
                if am:
                    lhs = am.group(1)
                    rhs = am.group(2).strip().rstrip(";").strip()
                    # 一元逻辑非赋值：`flag = ~flag;`（2027-01-02）
                    # → OP-EQ(lhs, rhs, 0)：非零→0、零→1，逐元素成立且复用已有算子。
                    _un = re.match(r"^~\s*([A-Za-z_]\w*|\d+(?:\.\d+)?)$", rhs)
                    if _un is not None:
                        idx_counter[0] += 1
                        _k0 = "m2c_k%d" % idx_counter[0]
                        out.append("const:%s:0" % _k0)
                        out.append("op:OP-EQ:%s:%s:%s"
                                   % (lhs, _un.group(1), _k0))
                        continue
                    if _ATOM.match(rhs):
                        if (f.get("shapes") or {}).get(lhs) and \
                                re.match(r"^-?\d+(\.\d+)?$", rhs):
                            # 左值是**数组**（有 shape 注解）且右值是数字：
                            # "把 1x1 数组整体写成这个值" -> const（首次出现）
                            # **已经在算子产者里出现过的名字** ⇒ 这次是块内赋值。
                            # `const` 会被发射器当"声明"提到函数头，把 if 体吃掉
                            # （F084）。此时改用 `mov:`（原地发射）。
                            _produced = any(
                                ln.startswith("op:") and
                                len(ln.split(":")) > 2 and ln.split(":")[2] == lhs
                                for ln in out)
                            if _produced:
                                out.append("mov:%s:%s" % (lhs, rhs))
                            else:
                                out.append("const:%s:%s" % (lhs, rhs))
                        elif (lhs in (f.get("args") or [])
                              or lhs in (f.get("rets") or [])) and \
                                re.match(r"^-?\d+(\.\d+)?$", rhs):
                            # 入参/返回值是**数组形参**：数字按 const 写值，不声明 i64
                            # **已经在算子产者里出现过的名字** ⇒ 这次是块内赋值。
                            # `const` 会被发射器当"声明"提到函数头，把 if 体吃掉
                            # （F084）。此时改用 `mov:`（原地发射）。
                            _produced = any(
                                ln.startswith("op:") and
                                len(ln.split(":")) > 2 and ln.split(":")[2] == lhs
                                for ln in out)
                            if _produced:
                                out.append("mov:%s:%s" % (lhs, rhs))
                            else:
                                out.append("const:%s:%s" % (lhs, rhs))
                        else:
                            # R1593：数组左值（返回值/形参/已标注形状） = i64 标量名
                            # → OP-SCALAR 包成 1×1 f64 数组（早先误走 var:y:i64 + set，
                            # emit 会生成 mlc_op_copy(&i, y) 与 C 类型不符）。
                            _arr_lhs = (lhs in (f.get("rets") or [])
                                        or lhs in (f.get("args") or [])
                                        or (f.get("shapes") or {}).get(lhs))
                            _rhs_scalar = (rhs in scalar_names
                                           or rhs in (f.get("_scalars") or ())
                                           or (f.get("types") or {}).get(rhs) == "i64")
                            _rhs_array = (rhs != lhs and (
                                rhs in (f.get("args") or ())
                                or rhs in (f.get("rets") or ())
                                or rhs in (f.get("shapes") or {})
                                or rhs in local_arrays))
                            if _rhs_array:
                                # R1594/B2：数组拷贝 `b = A; c = b; y = c` ——
                                # 早先把 `b = A` 也记进 scalar_names（随后 conflict
                                # 后处理删了 var:i64 但集合没删），于是 `y = b` 被
                                # 误降成 OP-SCALAR，2×3 拷贝只剩 1 个元素。
                                local_arrays.add(lhs)
                                scalar_names.discard(lhs)
                                out.append("set:%s:%s" % (lhs, rhs))
                                continue
                            if _arr_lhs and rhs != lhs and _rhs_scalar:
                                out.append("op:OP-SCALAR:%s:%s" % (lhs, rhs))
                                continue
                            if lhs not in scalar_names:
                                # 首次出现的标量：声明必须先于赋值，
                                # 否则发射器不知道它是 int64_t 还是 mlc_array
                                out.append("var:%s:i64" % lhs)
                            scalar_names.add(lhs)
                            out.append("set:%s:%s" % (lhs, rhs))
                        continue
                    # R1594/B2：负数整数字面量赋值 `y = -1`（数组/返回值左值）
                    if re.match(r"^-\d+$", rhs) and lhs not in scalar_names and (
                            lhs in (f.get("rets") or ())
                            or lhs in (f.get("args") or ())
                            or (f.get("shapes") or {}).get(lhs)):
                        _produced = any(
                            (ln.startswith("op:") and len(ln.split(":")) > 2
                             and ln.split(":")[2] == lhs)
                            or ln.startswith(("const:%s:" % lhs, "mov:%s:" % lhs,
                                              "fill:%s:" % lhs, "set:%s:" % lhs))
                            for ln in out)
                        if _produced:
                            out.append("mov:%s:%s" % (lhs, rhs))
                        else:
                            out.append("const:%s:%s" % (lhs, rhs))
                        continue
                    # R1582：浮点字面量赋值 `b = 0.02` / `x = 1e-3` → const/mov（1x1 数组）。
                    # 不能进 i64 标量路径；若左值已经是 i64 标量则如实放弃。
                    if _FLOAT_LIT.match(rhs) and lhs not in scalar_names:
                        _produced = any(
                            (ln.startswith("op:") and len(ln.split(":")) > 2
                             and ln.split(":")[2] == lhs)
                            or ln.startswith(("const:%s:" % lhs, "mov:%s:" % lhs,
                                              "fill:%s:" % lhs, "set:%s:" % lhs))
                            for ln in out)
                        if _produced:
                            out.append("mov:%s:%s" % (lhs, rhs))
                        else:
                            out.append("const:%s:%s" % (lhs, rhs))
                        continue
                    fm0 = _FILL_RE.match(rhs)
                    if fm0:
                        dims = [d.strip() for d in fm0.group(2).split(",")
                                if d.strip()]
                        if len(dims) > 2:
                            # R1594/B1：本仓只承诺 ≤2-D；`zeros(2,2,2)` 等 ND 构造
                            # 必须 fail-fast（早先直接发 fill:…:2,2,2 生成 8 元素）。
                            _emit_unmapped(out, unmapped_kinds, code)
                            n_unmapped += 1
                            continue
                        out.append("fill:%s:%s:%s"
                                   % (lhs, ",".join(dims),
                                      _FILL_VAL[fm0.group(1)]))
                        n_ops_delta[0] += 1
                        continue
                    bm = _BIN.match(rhs)
                    # `setb` 生成的是 `int64_t x = ...`，只能用**标量**左值。
                    # `r = v * 2` 里的 r 是数组 —— 早先它被误判成标量赋值，
                    # 生成的 C 里出现 `r = v * 2;`（mlc_array 不能这么算）。
                    # **`lo = i - w` 这类：左值是**新名字**，但两侧都是 i64 标量**
                    # （R953）。原来只认 `lhs in scalars`，于是新名字落到
                    # `_lower_expr` → `op:OP-SUB`，`lo` 成了算子产物、被当数组，
                    # 后面 `if lo < 1` / `k = lo` / `while k <= i` 全被判成
                    # "数组 vs 整数比较"，整个函数残缺（kern 唯一那 1 个，
                    # 也连带让三段链路的 ③ 反推失败 —— 因为 C 体里没有算子可反推）。
                    def _i64(n):
                        n = (n or "").strip()
                        return (n in scalars
                                or (f.get("types") or {}).get(n) == "i64"
                                or n in (f.get("loopvars") or ())
                                or n in (f.get("locals") or [])
                                or bool(re.match(r"^-?\d+$", n)))

                    # ⚠ `f["args"]` 是**字符串列表**（形参名），不是 dict ——
                    # R953 第一版写成 a.get("name")，整个转换崩在 AttributeError。
                    _is_arr = (lhs in (f.get("shapes") or {})
                               or (lhs in (f.get("args") or [])
                                   and (f.get("types") or {}).get(lhs) != "i64"))
                    if bm and _i64(bm.group(1)) and _i64(bm.group(3)) \
                            and lhs not in scalars and not _is_arr:
                        # 新名字：先声明成 i64，再记进 scalars（后续语句才认得它）
                        out.append("var:%s:i64" % lhs)
                        scalars.add(lhs)
                    if bm and lhs in scalars and (bm.group(1).isdigit() or bm.group(1) in scalars) \
                            and (bm.group(3).isdigit() or bm.group(3) in scalars):
                        out.append("setb:%s:%s:%s:%s"
                                   % (lhs, _BIN_OP[bm.group(2)],
                                      bm.group(1), bm.group(3)))
                        continue
                    # 布尔/比较表达式赋值：先于算术表达式降级
                    _brhs = _strip_outer_parens(rhs)
                    if _top_bool_op(_brhs) is not None:
                        _m0 = len(out)
                        _c0 = n_tmp[0]
                        if _lower_bool_to(_brhs, lhs, fnames, out.append, n_tmp,
                                          src_line, f.get("shapes") or {}):
                            n_ops_delta[0] += 1
                            continue
                        del out[_m0:]
                        n_tmp[0] = _c0
                    # 两侧带调用/下标的二元式：降级成多条语句
                    if _lower_expr(lhs, rhs, fnames, out.append, n_tmp,
                                   src_line, f.get("shapes") or {}):
                        n_ops_delta[0] += 1
                        continue
                    cm = _CALL.match(rhs)
                    if cm and (cm.group(1) in fnames or external_calls):
                        args = [x.strip() for x in cm.group(2).split(",")
                                if x.strip()]
                        out.append("call:%s:%s:%s"
                                   % (lhs, cm.group(1), ":".join(args)))
                        n_calls[0] += 1
                        continue
                # **块语句降级失败时，仍要保住块平衡**。
                # 否则后面的 `else`/`end` 成了孤儿 —— 它们会被记成 `blockmarker`，
                # 整份 MIR 也不可解析（实测 `if a >= 0 && b <= 1` 就是这样：
                # 只发了一条 unmapped，连 `if:` 都没开，于是 `else` 无处归属）。
                # 占位块用**恒假**条件，语义上等于"这一块没执行"——走到这里的函数本来已是桩，
                # 而块平衡能让**后面的代码继续翻译**。
                _kw = re.match(r"^(if|while|for|switch|try)\b", code)
                if _kw:
                    out.append("if:0:eq:1")
                    blocks.append("if")
                _emit_unmapped(out, unmapped_kinds, code)
                n_unmapped += 1
                continue
            args = [x.strip() for x in use["args"]]
            if oid0_is_slice(use["operator"]) and "end" in args:
                # `end` 必须由**已声明**的形状解析；没有形状就如实放弃
                shp = (f.get("shapes") or {}).get(args[0])
                if not shp:
                    _emit_unmapped(out, unmapped_kinds, code)
                    n_unmapped += 1
                    continue
                args = [str(shp[0]) if a == "end" else a for a in args]
            oid = use["operator"]
            # MATLAB 的 `*` 是**矩阵乘**，`.*` 才是元素级。文本层两者都映射到
            # OP-MUL（因为不认识形状），这里在**知道形状之后**才升级：
            # 两个操作数都是 2-D 且内维匹配 -> OP-MATMUL；写了 `.*` -> 保持元素级。
            _lm_cache = {}
            if oid == "OP-MUL" and len(args) == 2 and ".*" not in code:
                sa = (f.get("shapes") or {}).get(args[0]) or \
                    _infer_local_shape(out, args[0], _lm_cache)
                sb = (f.get("shapes") or {}).get(args[1]) or \
                    _infer_local_shape(out, args[1], _lm_cache)
                if sa and sb and len(sa) == 2 and len(sb) == 2:
                    if int(sa[1]) == int(sb[0]):
                        oid = "OP-MATMUL"
                    else:
                        # R1594/C2+：形状已知且内维不匹配的 `*` 是**非法形状**：
                        # 前端/形状门禁 fail-fast（MIR reject，带维数留痕），不再发
                        # const+fail 流入运行时 MLC_ERR（那会让 VM skip 掩盖数值对拍）。
                        out.append("reject:matmul-shape-mismatch(%s*%s)"
                                   % (_dims_txt(sa), _dims_txt(sb)))
                        continue
            # `*` 文本层即 MATMUL（`operators.parse_line` 的初值）；
            # 但在**知道形状之后**必须纠正（R1198）：
            #   * 有一侧是标量 -> 元素级（MATLAB 语义）；
            #   * **两个操作数都不足 2 维** -> 也是元素级。
            # 第二条是 R1197 查明的 90 个用例的根因：
            # `t1 = a + b` 的 t1 是算子产物、不在 scalar_names 里，
            # 于是 `t1 * t2` 一直保持 MATMUL，emit 直接返回 MLC_UNIMPLEMENTED。
            # 现在只有"拿到两个操作数都是 2-D 的证据"时才保留 MATMUL。
            if oid == "OP-MATMUL" and len(args) == 2:
                _sa = (f.get("shapes") or {}).get(args[0]) or \
                    _infer_local_shape(out, args[0], _lm_cache)
                _sb = (f.get("shapes") or {}).get(args[1]) or \
                    _infer_local_shape(out, args[1], _lm_cache)
                _both_2d = bool(_sa and _sb and len(_sa) == 2 and len(_sb) == 2)
                if any(a in scalar_names for a in args) or not _both_2d:
                    oid = "OP-MUL"
                elif int(_sa[1]) != int(_sb[0]):
                    out.append("reject:matmul-shape-mismatch(%s*%s)"
                               % (_dims_txt(_sa), _dims_txt(_sb)))
                    continue
            # R1594/P1-1：已知形状的逐元素二元运算若**不可广播**（如 vec3 + vec2），
            # 是非法形状：前端/形状门禁 fail-fast reject 留痕，不再流入运行时 MLC_ERR
            # （MLC_ERR 无对照值会被 VM skip 掩盖；B5 探针 nonbroadcast_add 抓出）。
            _EW_BIN = ("OP-ADD", "OP-SUB", "OP-MUL", "OP-DIV", "OP-POW",
                       "OP-GT", "OP-GE", "OP-LT", "OP-LE", "OP-EQ", "OP-NE",
                       "OP-AND", "OP-OR")
            if oid in _EW_BIN and len(args) == 2:
                _sa = (f.get("shapes") or {}).get(args[0]) or \
                    _infer_local_shape(out, args[0], _lm_cache)
                _sb = (f.get("shapes") or {}).get(args[1]) or \
                    _infer_local_shape(out, args[1], _lm_cache)
                if _sa and _sb and not _bcast_ok(_sa, _sb):
                    out.append("reject:shape-mismatch(%s*%s)"
                               % (_dims_txt(_sa), _dims_txt(_sb)))
                    continue
            out.append("op:%s:%s:%s" % (oid, use["lhs"], ":".join(args)))
            n_ops += 1
            per_op[use["operator"]] = per_op.get(use["operator"], 0) + 1
        while blocks:
            out.append("end")              # 容错：没写 end 的块也收束
            blocks.pop()
        out.append("end")
    # 同一条 MATLAB 语句可能被降级成多条语句；连续重复的 `# src` 只保留一条，
    # 否则 MIR 会看起来像“同一行写了两遍”。
    dedup = []
    for x in out:
        if x.startswith("# src:") and dedup and dedup[-1] == x:
            continue
        dedup.append(x)
    out = dedup
    out = _drop_shadowed_indices(out)
    out = _fix_scalar_conflicts_per_func(out)
    # **统计以 MIR 文本为准**：降级/展开会追加语句，用计数器容易漏计
    # （实测 `zerosum` 生成了 3 条算子语句，计数器仍显示 10）。
    ops_lines = [x for x in out if x.startswith("op:")]
    unmapped_lines = [x for x in out if x.startswith("unmapped:")]
    per_op_final = {}
    for x in ops_lines:
        oid = x.split(":")[1]
        per_op_final[oid] = per_op_final.get(oid, 0) + 1
    stats = {"functions": len(funcs), "ops": len(ops_lines),
             "unmapped": len(unmapped_lines), "per_op": per_op_final,
             "unmapped_kinds": unmapped_kinds,
             "calls": sum(1 for x in out if x.startswith("call:"))}
    return "\n".join(out) + "\n", stats


SELFTEST = True


def _selftest(argv=None):
    """自证：`name(x)` 到底是**下标**还是**不支持的函数调用**。

    两者词法上不可区分，只能靠"x 是不是已知标量"来判。判错的后果不是报错，
    而是**静默变义**：`sqrt(x)` 会被当成索引，MIR、统计、对拍全跟着错。
    """
    good = 0
    bad = 0

    def chk(cond, name):
        nonlocal good, bad
        if cond:
            good += 1
        else:
            bad += 1
            print("  [FAIL] %s" % name)

    t1, _ = to_mir("function y = f(v)\n% @m2c shape v 3\n% @m2c shape y 1\n"
                   "y = v(2);\nend\n")
    chk("op:OP-INDEX:y:v:2" in t1, "立即数下标应识别为 OP-INDEX")

    t2, _ = to_mir("function y = f(v, i)\n% @m2c shape v 3\n"
                   "% @m2c i64 i\n% @m2c shape y 1\ny = v(i);\nend\n")
    chk("op:OP-INDEX:y:v:i" in t2, "标量变量下标应识别为 OP-INDEX")

    t3, _ = to_mir("function y = f(x)\n% @m2c shape x 3\n% @m2c shape y 3\n"
                   "y = sqrt(x);\nend\n")
    chk("OP-INDEX" not in t3, "sqrt(x) 不得被识别成 OP-INDEX")
    chk("op:OP-SQRT:y:x" in t3,
        "sqrt(x) 应识别成 OP-SQRT（这条自证原先守的是「不许静默当索引」）")

    # `...` 续行（R1564）：行尾三个点把下一行接成**同一条语句**；
    # 不接的话两半各成一条未映射行，整句静默掉。
    t4, _ = to_mir("function y = f(a)\ny = a + ...\n  a;\nend\n")
    chk("op:OP-ADD:y:a:a" in t4 and "unmapped:" not in t4,
        "... 续行应接成同一条语句（不再是两行未映射）")

    # `.^` 幂（R1568）：应降成 OP-POW（变量/字面量在右都要能认）
    t5, _ = to_mir("function y = f(a, b)\ny = a .^ b;\nend\n")
    chk("op:OP-POW:y:a:b" in t5, "a .^ b 应降成 OP-POW")
    t6, _ = to_mir("function y = f(a)\ny = a .^ 2;\nend\n")
    chk("op:OP-POW:y:a:" in t6, "a .^ 2（字面量指数）应降成 OP-POW")

    # 比较赋值（R1570）：`y = a > b` / `y = a > 2` 应降成 OP-GT（对照 `if` 里的比较）
    t7, _ = to_mir("function y = f(a, b)\ny = a > b;\nend\n")
    chk("op:OP-GT:y:a:b" in t7, "y = a > b 应降成 OP-GT")
    t8, _ = to_mir("function y = f(a)\ny = a >= 2;\nend\n")
    chk("op:OP-GE:y:a:" in t8, "y = a >= 2 应降成 OP-GE（字面量落 const）")

    # 复合条件 `&&` / `||`（R1573）：原子比较 → OP-AND/OP-OR 链 → if:<tmp>:ne:0
    t9, _ = to_mir("function y = f(a)\nif (a > 2 && a < 5)\n  y = 1;\nend\nend\n")
    chk("op:OP-AND" in t9 and "op:OP-GT" in t9 and "op:OP-LT" in t9
        and "if:m2c_c" in t9 and "unmapped:" not in t9,
        "if (a > 2 && a < 5) 应降成 OP-AND 链且无 unmapped")
    t10, _ = to_mir("function y = f(a, b)\nif (a > 2 || b < 5)\n  y = 1;\nend\nend\n")
    chk("op:OP-OR" in t10 and "unmapped:" not in t10,
        "if (a > 2 || b < 5) 应降成 OP-OR")
    # R1574：调用原子（`sum(a) > 0` / `isempty(a)`）走 _cond_side
    t11, _ = to_mir("function y = f(a)\nif (sum(a) > 0 && a > 0)\n  y = 1;\nend\nend\n")
    chk("op:OP-SUM" in t11 and "op:OP-AND" in t11 and "unmapped:" not in t11,
        "if (sum(a) > 0 && a > 0) 调用原子应降成 OP-SUM → OP-GT → OP-AND")
    t12, _ = to_mir("function y = f(a)\nif (isempty(a) || a > 0)\n  y = 1;\nend\nend\n")
    chk("op:OP-ISEMPTY" in t12 and "op:OP-OR" in t12 and "unmapped:" not in t12,
        "if (isempty(a) || a > 0) 谓词原子应降成 OP-ISEMPTY → OP-NE → OP-OR")
    # R1576：优先级 `&&` 高于 `||`（OR 的右操作数应是 AND 的结果）；括号可改分组
    t13, _ = to_mir("function y = f(a, b, c)\n"
                    "if (a > 1 || b > 2 && c > 3)\n  y = 1;\nend\nend\n")
    chk(t13.count("op:OP-AND") == 1 and t13.count("op:OP-OR") == 1
        and t13.index("op:OP-AND") < t13.index("op:OP-OR")
        and "unmapped:" not in t13,
        "a > 1 || b > 2 && c > 3 应先 AND(b,c) 再 OR(a,·)")
    t14, _ = to_mir("function y = f(a, b, c)\n"
                    "if ((a > 1 || b > 2) && c > 3)\n  y = 1;\nend\nend\n")
    chk(t14.count("op:OP-AND") == 1 and t14.count("op:OP-OR") == 1
        and t14.index("op:OP-OR") < t14.index("op:OP-AND")
        and "unmapped:" not in t14,
        "(a > 1 || b > 2) && c > 3 应先 OR(a,b) 再 AND(·,c)")
    # R1579：嵌套括号原子 + `~` 取反原子
    t15, _ = to_mir("function y = f(a, b)\n"
                    "if ((a > 2) && (~(b > 5)))\n  y = 1;\nend\nend\n")
    chk("op:OP-AND" in t15 and "op:OP-EQ" in t15 and "unmapped:" not in t15,
        "if ((a > 2) && (~(b > 5))) 应降成 OP-AND（取反走 OP-EQ:0）")
    # R1579：谓词别名 → 既有算子组合
    t16, _ = to_mir("function y = f(a)\ny = rows(a);\nend\n")
    chk("op:OP-SIZE:y:a:1" in t16, "rows(a) 应降成 OP-SIZE:a:1")
    t17, _ = to_mir("function y = f(a)\ny = isscalar(a);\nend\n")
    chk("op:OP-NUMEL" in t17 and "op:OP-EQ" in t17, "isscalar(a) 应走 NUMEL→EQ")
    t18, _ = to_mir("function y = f(a)\ny = isvector(a);\nend\n")
    chk(t18.count("op:OP-SIZE") == 2 and "op:OP-OR" in t18 and "unmapped:" not in t18,
        "isvector(a) 应走 两次 SIZE→EQ→OR")
    t19, _ = to_mir("function y = f(a)\ny = isfinite(a);\nend\n")
    chk("op:OP-ISINF" in t19 and "op:OP-ISNAN" in t19 and "op:OP-EQ" in t19,
        "isfinite(a) 应走 ISINF+ISNAN→ADD→EQ:0")
    # R1580：恒值谓词（f64-only 语义确定）与条件里的别名调用
    t20, _ = to_mir("function y = f(a)\ny = ismatrix(a);\nend\n")
    chk("const:y:1" in t20, "ismatrix(a) → const 1")
    t21, _ = to_mir("function y = f(a)\ny = ndims(a);\nend\n")
    chk("const:y:2" in t21, "ndims(a) → const 2（≤2-D 引擎）")
    t22, _ = to_mir("function y = f(a)\ny = ischar(a);\nend\n")
    chk("const:y:0" in t22, "ischar(a) → const 0（f64-only）")
    t23, _ = to_mir("function y = f(a, b)\n"
                    "if (isvector(a) && isfloat(b))\n  y = 1;\nend\nend\n")
    chk("op:OP-AND" in t23 and "unmapped:" not in t23,
        "条件里的谓词调用（isvector/isfloat）应可直接作原子")
    t24, _ = to_mir("function y = f(a)\n"
                    "if (rows(a) == 1 || isscalar(a))\n  y = 1;\nend\nend\n")
    chk("op:OP-OR" in t24 and "op:OP-SIZE" in t24 and "unmapped:" not in t24,
        "if (rows(a) == 1 || isscalar(a)) 应降成 SIZE/NUMEL + OR")
    # R1581：单条件里的谓词别名（`if (! isvector(x))` 曾整句 unmapped）
    t25, _ = to_mir("function y = f(a)\nif (! isvector(a))\n  y = 1;\nend\nend\n")
    chk("unmapped:" not in t25 and "op:OP-SIZE" in t25 and "if:" in t25,
        "if (! isvector(a)) 应降成 SIZE/EQ/OR 后作 if 条件")
    # R1582：浮点字面量赋值（0.02 / 1e-3 / .5）此前整类 unmapped
    t26, _ = to_mir("function y = f(a)\nb = 0.02;\ny = a;\nend\n")
    chk("const:b:0.02" in t26 and "unmapped:" not in t26,
        "b = 0.02 应降成 const:b:0.02")
    t27, _ = to_mir("function y = f(a)\nb = 1e-3;\ny = a;\nend\n")
    chk("const:b:1e-3" in t27 and "unmapped:" not in t27,
        "b = 1e-3 应降成 const:b:1e-3")
    # R1583：赋值右侧的逻辑组合（结果直接写左值）
    t28, _ = to_mir("function y = f(a, b)\nflag = a > 2 && b < 5;\ny = flag;\nend\n")
    chk("op:OP-AND:flag:" in t28 and "unmapped:" not in t28,
        "flag = a > 2 && b < 5 应直接 AND 到 flag")
    t28d, _ = to_mir("function y = f(x)\ny = diff(x);\nend\n")
    chk("op:OP-DIFF:y:x" in t28d and "unmapped:" not in t28d,
        "y = diff(x) 应降成 OP-DIFF（R1585 真算子，不走 end 切片）")
    t28e, _ = to_mir("function y = f(x)\n% @m2c shape x 4\ny = x(2:end);\nend\n")
    chk("op:OP-SLICE:y:x:2:4" in t28e and "unmapped:" not in t28e,
        "x(2:end)（形状 4）应折成 OP-SLICE:y:x:2:4")
    t28f, _ = to_mir("function y = f(x)\n% @m2c shape x 4\ny = x(1:end-1);\nend\n")
    chk("op:OP-SLICE:y:x:1:3" in t28f and "unmapped:" not in t28f,
        "x(1:end-1)（形状 4）应折成 OP-SLICE:y:x:1:3")
    # R1587：形状未知 → end 哨兵直写 OP-SLICE（由 emit/VM 按运行期长度求值）
    t28g, _ = to_mir("function y = f(x)\ny = x(2:end);\nend\n")
    chk("op:OP-SLICE:y:x:2:end" in t28g and "unmapped:" not in t28g,
        "未知形状 x(2:end) 应发 OP-SLICE:y:x:2:end 哨兵")
    t28h, _ = to_mir("function y = f(x)\ny = x(1:end-1);\nend\n")
    chk("op:OP-SLICE:y:x:1:end-1" in t28h and "unmapped:" not in t28h,
        "未知形状 x(1:end-1) 应发 OP-SLICE:y:x:1:end-1 哨兵")
    # R1588：sum(A,2) 真算子 + zeros(1, rows(Z)) 动态维度
    t28i, _ = to_mir("function y = f(A)\ny = sum(A, 2);\nend\n")
    chk("op:OP-SUM2:y:A" in t28i and "unmapped:" not in t28i,
        "y = sum(A, 2) 应降成 OP-SUM2")
    t28j, _ = to_mir("function y = f(Z)\n% @m2c shape Z 2,3\n"
                     "y = zeros(1, rows(Z));\nend\n")
    chk("op:OP-SIZE:" in t28j and "op:OP-FILLA:y" in t28j
        and "unmapped:" not in t28j,
        "zeros(1, rows(Z)) 应走 OP-SIZE→OP-FILLA")
    # R1590：x(end) / A(:, end) / A(:, end-1)
    t28k, _ = to_mir("function y = f(x)\n% @m2c shape x 4\ny = x(end);\nend\n")
    chk("op:OP-INDEX:y:x:4" in t28k and "unmapped:" not in t28k,
        "x(end)（形状 4）应折成 OP-INDEX:y:x:4")
    t28l, _ = to_mir("function y = f(x)\ny = x(end);\nend\n")
    chk("op:OP-INDEX:y:x:end" in t28l and "unmapped:" not in t28l,
        "未知形状 x(end) 应发 OP-INDEX:y:x:end 哨兵")
    t28m, _ = to_mir("function y = f(A)\n% @m2c shape A 2,3\n"
                     "y = A(:, end-1);\nend\n")
    chk("op:OP-SLICE:y:" in t28m and ":3:4" in t28m and "unmapped:" not in t28m,
        "A(:, end-1)（2×3）应走 FLATTEN+SLICE:3:4")
    # R1591：下标列表 `x([1 end])` → INDEX×2 + HCAT
    t28n, _ = to_mir("function y = f(x)\n% @m2c shape x 4\n"
                     "y = x([1 end]);\nend\n")
    chk(t28n.count("op:OP-INDEX") == 2 and "op:OP-HCAT:y:" in t28n
        and ":4" in t28n and "unmapped:" not in t28n,
        "x([1 end])（形状 4）应降成 OP-INDEX:1 + OP-INDEX:4 + OP-HCAT")
    t28o, _ = to_mir("function y = f(x)\ny = x([1 end]);\nend\n")
    chk(t28o.count("op:OP-INDEX") == 2 and "op:OP-HCAT:y:" in t28o
        and ":end" in t28o and "unmapped:" not in t28o,
        "未知形状 x([1 end]) 应发 INDEX end 哨兵 + HCAT")
    t28o2, _ = to_mir("function y = f(pre, txt, post)\n"
                      "% @m2c shape pre 1,2\n% @m2c shape txt 1,3\n"
                      "% @m2c shape post 1,2\n"
                      "txt = [pre txt post];\ny = txt;\nend\n")
    _hlines = [l for l in t28o2.splitlines() if l.startswith("op:OP-HCAT:")]
    chk("set:txt:__h" in t28o2 and len(_hlines) == 2
        and all(len(l.split(":")) == 5 for l in _hlines)
        and "unmapped:" not in t28o2,
        "自拼接 txt=[pre txt post] 应先拼到临时量再 set 回，OP-HCAT 必须二元")
    t28o3, _ = to_mir("function y = f(x)\na = 1/2;\ny = a;\nend\n")
    chk(t28o3.count("var:a:i64") == 1 and "setb:a:div:1:2" in t28o3,
        "标量字面量在左 a=1/2 只声明一次 var:a:i64 并降 setb（不重复声明）")
    # R1593：复合条件里的 i64 标量（OP-SCALAR 包装）
    t28p, _ = to_mir("function y = f(a)\ni = 0;\n"
                     "while (i < 5 && a < 10)\n  i = i + 1;\nend\n"
                     "y = i;\nend\n")
    chk(t28p.count("op:OP-SCALAR") >= 1 and "op:OP-LT" in t28p
        and "op:OP-AND" in t28p and "unmapped:" not in t28p,
        "while (i < 5 && a < 10) 应把 i 包 OP-SCALAR 后走 LT/AND")
    t29, _ = to_mir("function y = f(T)\n"
                    "istab = isnumeric (T) && ~ isvector (T);\ny = istab;\nend\n")
    chk("op:OP-AND:istab:" in t29 and "unmapped:" not in t29,
        "istab = isnumeric(T) && ~isvector(T) 应降成 AND 到 istab")

    _swn, _sws = _wrap_script("x=1;\n", "demo.m")
    _swm, _swst = to_mir(_sws)
    chk(("func:" + _swn) in _swm and _swst.get("functions") == 1
        and ("set:" in _swm or "op:" in _swm),
        "脚本（无 function 声明）应包装为 __script_ 函数并产出语句")
    _cs, _ = to_mir("function y=f(s)\ns='none';\ny=1;\nend\n")
    chk("const:m2c_ch" in _cs and "OP-HCAT" in _cs and "why:strlit" not in _cs,
        "入参字符串默认值降为 ASCII 码 const+OP-HCAT 链")
    _bs, _ = to_mir("function y=f()\ns='abc';\ny=1;\nend\n")
    chk("unmapped:" in _bs and "why:strlit" in _bs,
        "局部变量字符串赋值仍保持显式边界")
    _rt, _ = to_mir("function y=f(N)\ny=(0:N-1)' / 2;\nend\n")
    chk("OP-RANGE" in _rt and "OP-TRANSPOSE" in _rt and "OP-DIV" in _rt and "unmapped:" not in _rt,
        "range+转置+标量除表达式降级为 OP-RANGE/OP-TRANSPOSE/OP-DIV")
    _rchain, _ = to_mir("function y=f(N,fs)\ny=(0:N-1)' * fs / N;\nend\n")
    chk(_rchain.count("OP-MUL") >= 1 and _rchain.count("OP-DIV") >= 1 and "unmapped:" not in _rchain,
        "range+转置后链式 */ 标量因子降级")
    _win, _ = to_mir("function y=f(N)\n"
                     "y=0.5 * (1 - cos(2 * pi * (0:N-1)' / (N - 1)));\nend\n")
    chk("OP-COS" in _win and "OP-RANGE" in _win and "OP-TRANSPOSE" in _win
        and "unmapped:" not in _win,
        "嵌套范围转置在 cos() 实参里应降级（hann 窗表达式），不再落 call2")
    _win2, _ = to_mir("function y=f(N)\n"
                      "y=0.54 - 0.46 * cos(2 * pi * (0:N-1)' / (N - 1));\nend\n")
    chk("OP-COS" in _win2 and "unmapped:" not in _win2,
        "hamming 窗表达式应降级，不再落 call2")
    _powexpr, _ = to_mir("function y=f(x)\ny = sum(x .^ 2);\nend\n")
    chk("OP-POW" in _powexpr and "OP-SUM" in _powexpr and "unmapped:" not in _powexpr,
        "sum(x .^ 2) 应降成 OP-POW + OP-SUM")
    _rngop, _ = to_mir("function y=f(k)\ny = (0:k-1) * 2;\nend\n")
    chk("OP-RANGE" in _rngop and "OP-MUL" in _rngop and "unmapped:" not in _rngop,
        "(0:k-1) * 2 的括号范围操作数应降成 OP-RANGE/OP-MUL")
    _rng3, _ = to_mir("function y=f()\ny = 1:2:9;\nend\n")
    chk("unmapped:" in _rng3, "三段 range 1:2:9 必须保持显式 unmapped（不猜步长）")
    _boolexpr, _ = to_mir("function y=f(x)\n"
                          "y = (x >= 1 & x <= 3) | (x >= 5 & x <= 6);\nend\n")
    chk("OP-OR" in _boolexpr and "OP-AND" in _boolexpr
        and "OP-GE" in _boolexpr and "unmapped:" not in _boolexpr,
        "布尔/比较表达式赋值应降成 OP-OR/OP-AND/OP-GE 链")
    _negscalar, _ = to_mir("function y=f(x)\np = -1;\ny = p;\nend\n")
    chk("set:p:-1" in _negscalar and "var:p:i64" in _negscalar
        and "unmapped:" not in _negscalar,
        "负整数标量赋值 p = -1 应降成 var:p:i64 + set:p:-1")
    _callop, _ = to_mir("function y=f(x)\ny = size(x, 2) - 1;\nend\n")
    chk("OP-SIZE" in _callop and "OP-SUB" in _callop
        and "unmapped:" not in _callop,
        "多参调用作为操作数 size(x,2)-1 应降成 OP-SIZE + OP-SUB")
    _swa, _ = to_mir("function y=f(x,k)\nswitch k\ncase 1\n  y=x;\nend\n"
                     "y = y + 1;\nend\n")
    chk("OP-ADD" in _swa and "unmapped:" not in _swa,
        "switch...end 之后的语句不得被截断（块深度必须计入 switch）")
    _tra, _ = to_mir("function y=f(x)\ntry\n  y=x;\ncatch\n  y=0;\nend\n"
                     "y = y + 1;\nend\n")
    chk(("OP-ADD" in _tra or "setb" in _tra),
        "try/catch...end 之后的语句不得被截断")
    _sws, _ = to_mir("function y=f(w)\nswitch lower(w)\ncase 'hann'\n  y=1;\n"
                     "case 'rect'\n  y=2;\notherwise\n  y=3;\nend\nend\n")
    chk("OP-ISEQUAL" in _sws and "OP-GE" in _sws and "OP-LE" in _sws
        and "unmapped:" not in _sws and "why:strlit" not in _sws,
        "switch lower(w) + 字符串 case 应降成 ASCII lower(GE/LE/AND/MUL/ADD) + ISEQUAL")
    _fm, _ = to_mir("function y=f(N)\ny=0;\nfor i=1:N-1\ny=y+i;\nend\nend\n")
    chk("for:i:" in _fm and "__fb" in _fm,
        "for 上界 N-1 算术表达式降为临时量后再发 for:")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 1 if bad else 0


def hir_gate(text):
    """**HIR 校验门**：把生成的每个函数抬升成 HIR 再降回来，算子多重集必须相等。

    ## 为什么放进 mir.py 而不是留在测试脚本里

    在此之前，`hir.py` 只被 `tests/` 与 `tools/hir_links_report.py` 调用 ——
    **HIR 从未出现在生产路径上**（`mir.py` 里连一次 `hir` 都没提）。
    做成"每生成一次就自检一次"之后，HIR 才真正成为 MIR 的**契约**：
    谁改坏了可降级性，谁在本地立刻红。

    ## R1312：它现在只是 `hir_pass()` 的**薄包装**

    合并之前，gate 与 emit 各做一遍"抬升+回降"；两份实现迟早会漂移。
    现在判定与产物来自同一次往返，`hir_gate` 只把结果映射回原来的三元组。
    返回 (ok, stats, bad)；stats = {"total", "mapped", "same"}。

    ⚠ "抬升即降级"的口径没变：`ok=False` 当且仅当有函数的算子多重集对不上。
    """
    _out, stats, bad, _passed = hir_pass(text)
    return (not bad), stats, bad


def hir_pass(text):
    """**一次**抬升 + **一次**回降：同时给出「HIR 契约」与「由 HIR 产出的 MIR」。

    返回 `(new_text, stats, bad, passed)`：
      * `new_text` —— 算子区已由 HIR 降级产出的 MIR；
      * `stats`    —— `{"total", "mapped", "same"}`（与 `hir_gate` 同口径）；
      * `bad`      —— `[(name, why)]`，算子多重集**不相等**的那些；
      * `passed`   —— `[(name, why)]`，整函数透传的那些（弱但不错）。

    ## 为什么要合并（R1309 实测）

    `hir_gate()` 与 `hir_emit()` 各自都要 `mir_to_hir` + `hir_to_mir` 一遍；
    压测里两者都调，等于同一份函数体抬两次、降两次 —— 每次转换多付约 35 µs，
    折成吞吐是 **-13%**。合并后只做一遍，语义完全一致：
    判定用回降后的算子多重集，产物用同一份回降结果。
    """
    import collections

    from translate import hir as H

    lines = text.split("\n")
    res, passed = [], []
    total = mapped = same = 0
    bad = []
    i = 0
    while i < len(lines):
        if not lines[i].startswith("func:"):
            res.append(lines[i])
            i += 1
            continue
        j = i + 1
        while j < len(lines) and not lines[j].startswith("func:"):
            j += 1
        block = lines[i:j]
        name = block[0][5:].strip()
        head = [l for l in block if l.startswith(("func:", "arg:", "ret:"))]
        body = [l for l in block
                if l and not l.startswith(("func:", "arg:", "ret:"))]
        # 只弹**最后一个** `end`（函数级那个）；块内 `if:`/`while:` 的 end 不能动。
        for _k in range(len(body) - 1, -1, -1):
            if body[_k].strip() == "end":
                body.pop(_k)
                break
        ops = [l.split(":")[1] for l in body if l.startswith("op:")]
        why, low, ok_map = None, None, False
        try:
            hb, ok_map = H.mir_to_hir("\n".join(body))
            if not ok_map:
                miss = [l.split(":")[1] for l in body if l.startswith("op:")
                        and l.split(":")[1] not in H._MIR2HIR_NAME]
                why = "缺 HIR 名：%s" % (", ".join(sorted(set(miss))[:3]) or "?")
            else:
                low = H.hir_to_mir(H.hir_wrap(name, [], [], hb))
        except Exception as exc:                # noqa: BLE001
            why, low = "%s: %s" % (type(exc).__name__, exc), None
        if ops:
            total += 1
            if ok_map:
                mapped += 1
        if low is None:
            # 透传：判定口径与 `hir_gate` 一致（有算子却降不回来 ⇒ 计入 bad，
            # 但**原因写清楚**，不是裸透传）。
            if ops and ok_map is False and why and not why.startswith("缺 HIR 名"):
                bad.append((name, why))
            res.extend(block)
            passed.append((name, why))
            i = j
            continue
        # 契约判定：回降后的算子多重集必须与原地一致
        back_ops = [l.split(":")[1] for l in low.split("\n")
                    if l.startswith("op:")]
        if ops and collections.Counter(ops) == collections.Counter(back_ops):
            same += 1
        elif ops:
            bad.append((name, "%r ≠ %r" % (ops, back_ops)))
        res.extend(head)
        res.append("# @m2c hir-emitted（算子区由 HIR 降级产出，逐行 src 注释已折入表达式树）")
        res.extend([l for l in low.split("\n") if l.strip()])
        res.append("end")
        i = j
    return "\n".join(res), {"total": total, "mapped": mapped, "same": same}, bad, passed


def hir_emit(text):
    """**用 HIR 降级结果替换每个函数的算子区** —— MIR 真正由 HIR 产出。

    与 `hir_gate()` 的区别：那个只比对（校验），这个**替换产物**。
    这是"MATLAB → HIR → MIR → C"里 HIR 在链上的最后一步。

    ## 代价（必须说清）

    折树会把 `# src:N` 逐行注释丢掉（表达式树不对应某一行）。
    所以它是**可选开关**：默认路径保持逐行注释，需要"由 HIR 产出"时才开。

    有算子缺 HIR 名时，该函数**整体透传**（不降级），并在返回值里记一笔。
    """
    out, _st, _bad, passed = hir_pass(text)
    return out, passed


def _has_script_code(src):
    if not src or "\x00" in src or "\ufffd" in src:
        return False                  # 二进制/非文本：不包装，如实拒绝
    for ln in (src or "").splitlines():
        t = _clean(ln).strip()
        if t and not t.startswith("function ") and t != "end":
            return True
    return False


def _wrap_script(src, path):
    stem = os.path.splitext(os.path.basename(path))[0]
    name = "__script_" + re.sub(r"[^A-Za-z0-9_]", "_", stem)
    return name, "function %s()\n%s\nend\n" % (name, src)


def main(argv=None):
    ap = argparse.ArgumentParser(description="MATLAB → MIR")
    ap.add_argument("source", nargs="?")
    ap.add_argument("-o", "--out", default=None)
    ap.add_argument("--selftest", action="store_true",
                    help="自证：下标 vs 未知函数调用")
    ap.add_argument("--max-seconds", type=int, default=None,
                    help="墙钟上限（默认 120s）：到点强制退出，避免机器被拖死")
    ap.add_argument("--via-hir", action="store_true",
                    help="生成后强制走一遍 HIR 抬升→降级，算子多重集不等即失败")
    # **仍是 opt-in**（R750 试过切默认，打红了两个门，已回退）。
    # 切换前必须补齐的：`--no-hir-emit` 之外，还要让 `test_translate_port` /
    # `check_generated_compiles` 在 hir-emit 下也全绿 —— 现在它们默认仍按直出验。
    # **默认由 HIR 产出**（R756）：三道闸门已就位 ——
    #   ① `check_hir_two_paths`（TP9a–TP9d）两路逐函数等价；
    #   ② `test_check_diag_two_paths` 诊断逐字一致；
    #   ③ `test_hir_meta_lines` `# src:` 与 `# why:` 双保。
    # `--no-hir-emit` 是一键回退（切换改变的是所有人拿到的 MIR 文本）。
    ap.add_argument("--hir-emit", dest="hir_emit", action="store_true",
                    help="（默认已开启）用 HIR 降级结果作为 MIR 输出")
    ap.add_argument("--no-hir-emit", dest="hir_emit", action="store_false",
                    help="关闭 HIR 产出，退回直接生成（回退开关）")
    ap.set_defaults(hir_emit=True)
    # P3 契约桩：把**工程外**的调用保留成 `call:`（默认关 —— 默认行为是如实标为未映射，
    # 那是更可行动的诊断；只有在"先装工程、再补实现"时才开）。
    ap.add_argument("--external-calls", action="store_true",
                    help="工程外的函数调用保留为 call:（配合契约桩 m2c_ext_*）")
    ap.add_argument("--recursive", action="store_true",
                    help="目录模式下递归子目录（真实工程必需）")
    args = ap.parse_args(argv)
    guard.start(getattr(args, "max_seconds", None))   # 到点强制退出

    if args.selftest:
        return _selftest()

    import os

    if os.path.isdir(args.source):
        # **目录级转换**：真实 MATLAB 工程是一堆 .m 互相调用；
        # 单文件视角会把跨文件调用当成未知名字。
        files = []
        if args.recursive:
            for dp, dn, fn in os.walk(args.source):
                dn[:] = sorted(d for d in dn if not d.startswith("."))
                for f in sorted(fn):
                    if f.lower().endswith(".m"):
                        files.append(os.path.join(dp, f))
        else:
            for fn in sorted(os.listdir(args.source)):
                p = os.path.join(args.source, fn)
                if fn.lower().endswith(".m") and os.path.isfile(p):
                    files.append(p)

        names, kept, skipped = set(), [], []
        wrapped_src = {}
        for p in files:
            if guard.file_too_big(p):
                skipped.append((p, "file_too_big"))
                print("[skip] 文件超过 %d MiB：%s" % (
                    guard.MAX_FILE_BYTES // (1024 * 1024), p))
                continue
            try:
                src0 = io.open(p, encoding="utf-8", errors="replace").read()
            except (IOError, OSError) as exc:
                print("读不了 %s：%s" % (p, exc))
                return 2
            fs = split_functions(src0)
            if not fs and _has_script_code(src0):
                _sname, src0 = _wrap_script(src0, p)
                written = True
                fs = split_functions(src0)
                wrapped_src[p] = src0
            dup = [f["name"] for f in fs if f["name"] in names]
            if dup and len(dup) == len(fs):
                # 整个文件的函数都重名：跳过，别用后一份覆盖前一份
                skipped.append((p, dup[0]))
                continue
            kept.append(p)
            for f in fs:
                names.add(f["name"])
        if skipped:
            # **按函数计数**，不只报文件数（R930）：`@sdpvar/` 这类包里
            # `cos.m`、`sort.m` 与别的类同名，整份文件被跳过 —— 那是**有意的**
            # （C 里不能重载），但它必须**可对账**：否则"源 2781 → MIR 1535"
            # 看起来像 bug，实际是"丢弃"，两种东西混在一个数字里没法排查。
            _lost = 0
            for p, _nm in skipped:
                try:
                    _lost += len(split_functions(
                        io.open(p, encoding="utf-8", errors="replace").read()))
                except (IOError, OSError):
                    pass
            print("[warn] 跳过 %d 个重名文件（合计 %d 个函数；MATLAB 允许多目录"
                  "同名，C 里不行）：" % (len(skipped), _lost))
            for p, nm in skipped[:3]:
                print("        %s -> %s" % (p, nm))
            _kept_n = sum(len(split_functions(
                io.open(p, encoding="utf-8", errors="replace").read()))
                for p in kept)
            print("[mir] 对账：源函数 %d = 已收录 %d + 重名丢弃 %d"
                  % (_kept_n + _lost, _kept_n, _lost))
            # **落盘一份账本**（R933）：报告工具（bench_all）读不到本进程的
            # stdout —— 上一轮我加了列却全是 0，正是因为两个进程之间没接通。
            # 写 sidecar 文件，谁都能读，也不再依赖输出被谁捕获。
            try:
                import json as _json
                io.open(args.out + ".ledger.json", "w", encoding="utf-8",
                        newline="\n").write(_json.dumps(
                            {"src": _kept_n + _lost, "kept": _kept_n,
                             "dup": _lost}, ensure_ascii=False) + "\n")
            except (IOError, OSError):
                pass
        files = kept
        if not files:
            print("目录里没有 .m 文件：%s" % args.source)
            return 1
        total = {"functions": 0, "ops": 0, "unmapped": 0, "per_op": {},
                 "calls": 0}
        body = None
        emitted = set()
        dropped = 0
        for p in files:
            src = wrapped_src.get(p)
            if src is None:
                src = io.open(p, encoding="utf-8", errors="replace").read()
            fs = split_functions(src)
            skip = {f["name"] for f in fs if f["name"] in emitted}
            if skip:
                dropped += len(skip)
            # 相对工程根的路径：m2c 用它把函数分到各自的 .c
            rel = os.path.relpath(p, args.source).replace(os.sep, "/")
            t, st = to_mir(src, extra_names=names, header=(body is None),
                           skip_names=skip, srcfile=rel,
                           external_calls=getattr(args, "external_calls", False))
            body = t if body is None else body + t
            emitted |= {f["name"] for f in fs if f["name"] not in skip} \
                if skip else emitted | {f["name"] for f in fs}
            for k in ("functions", "ops", "unmapped", "calls"):
                total[k] += st[k]
            for k, v in st["per_op"].items():
                total["per_op"][k] = total["per_op"].get(k, 0) + v
        text, stats = body, total
        stats["files"] = len(files)
        if dropped:
            print("[warn] 同名函数已丢弃 %d 个（只保留第一次出现）" % dropped)
        if args.via_hir:
            ok, hs, bad = hir_gate(text)
            print("[hir] 接管 %d/%d（恒等 %d）%s"
                  % (hs["mapped"], hs["total"], hs["same"],
                     "" if ok else "  ✗ %d 个失配" % len(bad)))
            if not ok:
                for nm, why in bad[:3]:
                    print("      ✗ %s：%s" % (nm, why[:100]))
                return 1
        if args.hir_emit:
            text, passed = hir_emit(text)
            print("[hir-emit] 由 HIR 产出 %d 个函数，透传 %d 个"
                  % (stats["functions"] - len(passed), len(passed)))
            for nm, why in passed[:5]:
                print("      透传 %-14s %s" % (nm, (why or "")[:90]))
        if args.out:
            io.open(args.out, "w", encoding="utf-8", newline="").write(text)
            print("[ok] %s（%d 个 .m / 函数 %d / 算子 %d / 未映射 %d）"
                  % (args.out, len(files), stats["functions"], stats["ops"],
                     stats["unmapped"]))
            return 0
        sys.stdout.write(text)
        return 0

    try:
        src = io.open(args.source, encoding="utf-8-sig",
                      errors="replace").read()
    except (IOError, OSError) as exc:
        print("读不了 %s：%s" % (args.source, exc))
        return 2
    if not split_functions(src) and _has_script_code(src):
        _sname, src = _wrap_script(src, args.source)
    text, stats = to_mir(src, external_calls=getattr(args, "external_calls", False))
    if args.hir_emit:
        text, passed = hir_emit(text)
        print("[hir-emit] 由 HIR 产出 %d 个函数，透传 %d 个"
              % (stats["functions"] - len(passed), len(passed)))
    if args.via_hir:
        ok, hs, bad = hir_gate(text)
        print("[hir] 接管 %d/%d（恒等 %d）%s"
              % (hs["mapped"], hs["total"], hs["same"],
                 "" if ok else "  ✗ %d 个失配" % len(bad)))
        if not ok:
            for nm, why in bad[:3]:
                print("      ✗ %s：%s" % (nm, why[:100]))
            return 1
    if not stats["functions"]:
        print("没有识别到 function（本版只处理顶层 function）")
        return 1
    # **同名函数必须明确拒绝**（R1433 对抗测试发现）：同一份 `.m` 里出现两个
    # `function y = f(...)` 时，原来会**静默产出两个 `func:f` 段** —— 下游按名索引
    # 的消费者要么重复符号、要么只取一个，而用户看到的却是 "ok"。MATLAB 同样报错。
    import re as _re
    _names = _re.findall(r"^func:(\S+)", text, _re.M)
    _dup = sorted(set(n for n in _names if _names.count(n) > 1))
    if _dup:
        print("同名函数重复定义：%s（同一文件里每个函数名必须唯一）" % ", ".join(_dup))
        return 1
    if args.out:
        io.open(args.out, "w", encoding="utf-8", newline="").write(text)
        print("[ok] %s（函数 %d / 算子 %d / 未映射 %d）"
              % (args.out, stats["functions"], stats["ops"],
                 stats["unmapped"]))
    else:
        sys.stdout.write(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
