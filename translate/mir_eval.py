# -*- coding: utf-8 -*-
"""
值类型的约定见 `docs/VM_VALUE_CONTRACT.md`（env 里只许 Arr / 裸数；进算子前必须装箱）。
MIR 参考解释器（Python）—— 用于"两边一致"的对拍。

本机没有 MATLAB/Octave，所以"两边的另一边"只能自己造。这里用的是：
**同一份 MIR，两种执行方式**

    MIR ──解释执行（本文件）──▶ 参考结果
     └──发射成 C──▶ gcc 编译运行 ──▶ 实际结果

两者从同一 MIR 出发，但语义实现完全不同（Python 循环 vs C 代码）。
比对能抓出：索引基准（0/1）、存储顺序（行/列优先）、广播规则、形状推断、
别名与所有权 —— **这些都是语法合法的错**，编译器和 golden 都看不见。

诚实边界：只覆盖 MIR 里已有的算子；遇到 `unmapped:` 就**整函数返回 None**
（= 无法对拍），不猜。
"""
import math
import re


# --- 数组：扁平 + 形状（行主序，与 mlc_array 一致） ----------------------


class Arr(object):
    __slots__ = ("data", "shape")

    def __init__(self, data, shape):
        self.data = [float(x) for x in data]
        self.shape = [int(x) for x in shape]

    def __repr__(self):
        return "Arr(%r, %r)" % (self.data[:6], self.shape)


def numel(shape):
    n = 1
    for d in shape:
        n *= d
    return n


def bcast(a_shape, b_shape):
    """按尾维对齐广播；不可广播返回 None（与 C / Rust 同规则）。"""
    n = max(len(a_shape), len(b_shape))
    out = []
    for i in range(n):
        da = a_shape[i + len(a_shape) - n] if i + len(a_shape) >= n else 1
        db = b_shape[i + len(b_shape) - n] if i + len(b_shape) >= n else 1
        if da == 0 or db == 0:
            # 空维与 0/1 广播 -> 0（[] + 标量 = []）；空维与 >1 不兼容
            if (da in (0, 1)) and (db in (0, 1)):
                out.append(0)
                continue
            return None
        if da != db and da != 1 and db != 1:
            return None
        out.append(max(da, db))
    return out


def _strides(shape):
    st = [1] * len(shape)
    for i in range(len(shape) - 2, -1, -1):
        st[i] = st[i + 1] * shape[i + 1]
    return st


def _broadcast_map(shape, out_shape):
    """输出每个线性位置该取输入的哪个位置（广播展开）。"""
    nd = len(out_shape)
    ost = _strides(out_shape)
    ist = _strides(shape)
    idx = []
    for k in range(numel(out_shape)):
        off = 0
        for d in range(nd):
            coord = (k // ost[d]) % out_shape[d]
            sd = d + len(shape) - nd
            if sd >= 0:
                off += (coord if shape[sd] != 1 else 0) * ist[sd]
        idx.append(off)
    return idx


def _binop(a, b, fn):
    sh = bcast(a.shape, b.shape)
    if sh is None:
        return None
    am = _broadcast_map(a.shape, sh)
    bm = _broadcast_map(b.shape, sh)
    return Arr([fn(a.data[am[i]], b.data[bm[i]]) for i in range(len(am))], sh)


_CMP = {0: lambda v, k: v > k, 1: lambda v, k: v >= k, 2: lambda v, k: v < k,
        3: lambda v, k: v <= k, 4: lambda v, k: v == k, 5: lambda v, k: v != k}


def _linear_offset(shape, idx0):
    """MATLAB 列主序线性下标 -> 行主序扁平 offset。"""
    if idx0 < 0 or idx0 >= numel(shape):
        return None
    st = _strides(shape)
    off = 0
    for d, dim in enumerate(shape):
        off += (idx0 % dim) * st[d]
        idx0 //= dim
    return off


import math as _m


def _ieee_div(x, y):
    """`x / y`，除数为 0 时按 IEEE 给 ±inf / nan（与 C 的裸除法同口径）。"""
    if y == 0.0:
        if x == 0.0 or x != x:
            return float("nan")
        neg = (x < 0) != (_m.copysign(1.0, y) < 0)
        return float("-inf") if neg else float("inf")
    return x / y


def _off(shape, i, j):
    """(i, j) 1-based → **行主序** flat 偏移。二维偏移只许从这里来（R1344）。

    为什么会变成一条函数：`COL` / `IDX2` / `SETIDX2` / `COLRANGE` 曾各写一遍，
    三处都按列主序写（存储却是行主序），直到新增 2×3 形状才被对拍抓到。
    """
    cols = shape[1]
    return (i - 1) * cols + (j - 1)


def _i(x):
    """取整数（标量数组或数字都接受）。"""
    return int(x.data[0]) if isinstance(x, Arr) else int(x)


def _f(x):
    """取浮点。"""
    return float(x.data[0]) if isinstance(x, Arr) else float(x)


def _reduce(a, oid):
    """归约（`MIR_SEMANTICS` 3.3）：**沿第一个非单例维**。

    * 1-D -> 1x1
    * 2-D 且 rows > 1 -> 1xcols（列归约，MATLAB 的 `sum(A)`）
    * 其余（rows == 1）-> 1x1
    四个算子共用这份规则 —— 上一版 `mean/max/min` 走的是"全元素"，
    与 `sum` 不一致，被差分测试抓出来（R596）。
    """
    d = a.data
    if not d:
        # 空数组归约（MATLAB 语义）：sum([])=0、prod([])=1、mean([])=NaN；max/min 空保持边界。
        if oid == "OP-SUM":
            return Arr([0.0], [1])
        if oid == "OP-PROD":
            return Arr([1.0], [1])
        if oid == "OP-MEAN":
            return Arr([float("nan")], [1])
        return None
    if oid == "OP-SUM":
        f = lambda xs: sum(xs)              # noqa: E731
    elif oid == "OP-MEAN":
        f = lambda xs: sum(xs) / len(xs)    # noqa: E731
    elif oid == "OP-MAX":
        f = max
    elif oid == "OP-PROD":
        def f(xs):
            acc = 1.0
            for v in xs:
                acc *= v
            return acc
    else:
        f = min
    if len(a.shape) == 1:
        return Arr([f(d)], [1])
    if len(a.shape) == 2:
        rows, cols = a.shape
        if rows > 1:
            return Arr([f([d[i * cols + j] for i in range(rows)])
                        for j in range(cols)], [1, cols])
        return Arr([f(d)], [1])
    return None

def _op_vcat(a, b):
    """竖直拼接（R1332）：与 C 的 `mlc_op_vcat_alloc` 同规则 —— 行数相加、列数不变。

    1 维向量先看成 **1 行**（`[n]` -> `[1,n]`），所以 `[x; x]` 得到 `[2,n]`。
    """
    # 1-D 视为 **1 行** `[n] -> [1,n]`，2-D 按行列；行数相加、列数必须相同。
    # 三种组合（1-D+1-D / 2-D+2-D / 2-D+1-D）同一公式 —— 与 C `mlc_op_vcat_alloc`
    # 一致（R1575：混合 `[2,4] ; [4]` 以前 VM 返回 None，C 却得出 [3,4]）。
    if len(a.shape) == 1:
        ra, ca = 1, a.shape[0]
    elif len(a.shape) == 2:
        ra, ca = a.shape
    else:
        return None
    if len(b.shape) == 1:
        rb, cb = 1, b.shape[0]
    elif len(b.shape) == 2:
        rb, cb = b.shape
    else:
        return None
    if ca != cb:
        return None
    return Arr(list(a.data) + list(b.data), [ra + rb, ca])


def _op_setdiff(a, b):
    """集合差（R1332）：排序去重后在 a 中、不在 b 中 —— 与 `mlc_op_setdiff_alloc` 同规则。"""
    bs = set(b.data)
    keep = sorted(set(v for v in a.data if v not in bs))
    return Arr(keep, [len(keep)])


def _op_colrange(a, lo, hi):
    """`A(:, lo:hi)` 列切片（R1332）：**只对 2-D**，与 C 同规则（1 维直接拒绝）。"""
    if len(a.shape) != 2:
        return None
    rows, cols = a.shape
    if lo < 1 or hi < lo or hi > cols:
        return None
    # **行主序**（R1342 实测）：运行时的 strides 是 [cols, 1]（`mlc_array_init`
    # 按行主序算），所以 `A(:,p:q)` 要按 `a[i*cols + j]` 取 —— 早先按列主序取，
    # 结果整体错位（`A=[[1,2,3],[4,5,6]]` 的 `A(:,2:3)` 算成 [[3,4],[5,6]]）。
    out = []
    for i in range(1, rows + 1):
        for j in range(lo, hi + 1):
            out.append(a.data[_off(a.shape, i, j)])
    return Arr(out, [rows, hi - lo + 1])


def _op_hcat(a, b):
    """水平拼接（与 C 的 `mlc_op_hcat` 同规则）。

    1-D：结果长度 = 两者之和；**2-D（R1561）**：行数必须相同、列数相加 —— 行主序，
    每一行先放 a 的 ca 个、再放 b 的 cb 个（`[A B]` 的列接在后面）。
    """
    if len(a.shape) == 1 and len(b.shape) == 1:
        return Arr(list(a.data) + list(b.data), [len(a.data) + len(b.data)])
    if len(a.shape) == 2 and len(b.shape) == 2:
        ra, ca = a.shape
        rb, cb = b.shape
        if ra != rb:
            return None
        out = []
        for i in range(ra):
            out.extend(a.data[i * ca:(i + 1) * ca])
            out.extend(b.data[i * cb:(i + 1) * cb])
        return Arr(out, [ra, ca + cb])
    return None                          # 维度混合：不猜


def apply_op(oid, args):
    """执行一个算子；无法执行返回 None（放弃，不猜）。"""
    if oid == "OP-HCAT":
        return _op_hcat(args[0], args[1]) if len(args) == 2 else None
    try:
        return _apply_op(oid, args)
    except Exception:        # noqa: BLE001 - 参考执行器不该因为类型意外而崩
        return None


def _pow_c(x, y):
    """C `pow((double)x,(double)y)` 的语义：负底非整数指数 → NaN；溢出 → ±inf。"""
    try:
        return math.pow(x, y)
    except ValueError:
        return float("nan")
    except OverflowError:
        return float("inf") if x > 0 else float("-inf")


def _cmp_op(oid, a, b):
    """`OP-GT/GE/LT/LE/EQ/NE`（R1570）：逐元素比较，返回 0.0/1.0 数组（广播同四则）。"""
    fn = {
        "OP-GT": lambda x, y: x > y,
        "OP-GE": lambda x, y: x >= y,
        "OP-LT": lambda x, y: x < y,
        "OP-LE": lambda x, y: x <= y,
        "OP-EQ": lambda x, y: x == y,
        "OP-NE": lambda x, y: x != y,
    }[oid]
    return _binop(a, b, lambda x, y: 1.0 if fn(x, y) else 0.0)


def _apply_op(oid, args):
    # env 允许裸数（i64 默认实参/循环变量），进算子前按契约统一装箱为标量 Arr。
    args = [Arr([float(x)], [1]) if isinstance(x, (int, float)) else x for x in args]
    if oid in ("OP-ADD", "OP-SUB", "OP-MUL", "OP-DIV", "OP-POW", "OP-MOD"):
        # `OP-MOD` 补上（R1330）：MATLAB 的 `mod(a,b) = a - floor(a/b)*b`
        # —— 与 C 的 **`fmod` 不是一回事**（负数时结果不同），必须按 floor 写。
        # **除零/模零要跟 C 一样"失败"，而不是给 inf**（R1335：变异输入一跑，
        # C 侧 `return MLC_ERR` 提前结束，VM 却算出 inf，于是对拍出现假差异）。
        # **除零只有 `mod` 会报错**（R1345 实测）：C 的 `mlc_op_div` 是裸 `va / vb`，
        # 0 除数得到 IEEE 的 ±inf / NaN；而 `mlc_op_mod` 遇到 0 会 `return MLC_ERR`。
        # 早先两者都拦成 None，于是 `x ./ k` 在 k 含 0 的档位（1e-12/2x-3）整片只能记跳过。
        if oid == "OP-MOD" and any(v == 0 for v in args[1].data):
            return None
        fn = {"OP-ADD": lambda x, y: x + y,
              "OP-SUB": lambda x, y: x - y,
              "OP-MUL": lambda x, y: x * y,
              # **IEEE 除法**（R1345）：0/0 = NaN、正数/0 = +Inf、负数/0 = -Inf。
              # 早先 `if y else inf` 把 0/0 也当成 +inf，与 C 的 `va/vb` 不一致。
              "OP-DIV": _ieee_div,
              "OP-MOD": lambda x, y: x - math.floor(x / y) * y if y else x,
              # `.^`（R1568）：与 C 的 `pow()` 同口径 —— `pow(负, 非整数)` 是 NaN，
              # Python 的 `x ** y` 会变复数（对拍时直接不等），所以用 math.pow 并接住 ValueError。
              "OP-POW": _pow_c}[oid]
        return _binop(args[0], args[1], fn)
    if oid in ("OP-GT", "OP-GE", "OP-LT", "OP-LE", "OP-EQ", "OP-NE"):
        return _cmp_op(oid, args[0], args[1])
    if oid in ("OP-AND", "OP-OR"):
        # 逐元素逻辑（0/1 结果；非零即真；NaN 视为真，与 MATLAB 的 logical 一致）
        fn = (lambda x, y: (x != 0) and (y != 0)) if oid == "OP-AND" \
            else (lambda x, y: (x != 0) or (y != 0))
        return _binop(args[0], args[1], lambda x, y: 1.0 if fn(x, y) else 0.0)
    if oid in ("OP-SUM", "OP-MEAN", "OP-MAX", "OP-MIN", "OP-PROD"):
        return _reduce(args[0], oid)
    if oid == "OP-IDX2":
        a = args[0]
        i, j = _i(args[1]), _i(args[2])
        if len(a.shape) != 2:
            return None
        rows, cols = a.shape
        if i < 1 or i > rows or j < 1 or j > cols:
            return None
        return Arr([a.data[_off(a.shape, i, j)]], [1])
    if oid == "OP-FILLA":
        # `y = zeros(rows, cols)`：args = (rows, cols, 值) —— 分配 + 填值（R1333）
        def _iv(x):
            return int(x.data[0]) if isinstance(x, Arr) else int(x)
        rows, cols, val = _iv(args[0]), _iv(args[1]), args[2]
        v = val.data[0] if isinstance(val, Arr) else float(val)
        if rows < 0 or cols < 0:
            return None
        return Arr([float(v)] * (rows * cols), [rows, cols] if cols > 1 else [rows * cols])
    if oid == "OP-VCAT":
        return _op_vcat(args[0], args[1])
    if oid == "OP-SETDIFF":
        return _op_setdiff(args[0], args[1])
    if oid == "OP-INDEX":
        a, i = args[0], _i(args[1])
        if i < 1 or i > len(a.data):
            return None
        off = _linear_offset(a.shape, i - 1)
        if off is None:
            return None
        return Arr([a.data[off]], [1])
    if oid in ("OP-SQRT", "OP-ABS", "OP-EXP", "OP-LOG",
               "OP-SIN", "OP-COS", "OP-TAN", "OP-FLOOR", "OP-CEIL",
               "OP-ROUND", "OP-LOG2", "OP-LOG10"):
        import math as _m
        f = {"OP-SQRT": _m.sqrt, "OP-ABS": abs,
             "OP-EXP": _m.exp, "OP-LOG": _m.log,
             "OP-SIN": _m.sin, "OP-COS": _m.cos, "OP-TAN": _m.tan,
             "OP-FLOOR": _m.floor, "OP-CEIL": _m.ceil,
             # **`floor(v+0.5)` 对负数错**（R1338 实测）：`round(-0.5)` 在 MATLAB/C
             # 是 -1（远离零），floor(0.0) 给 0。负半整数只有这一个分歧点。
             "OP-ROUND": lambda v: float(_m.floor(v + 0.5)) if v >= 0
             else float(_m.ceil(v - 0.5)),
             "OP-LOG2": _m.log2, "OP-LOG10": _m.log10}[oid]
        _LOGS = ("OP-LOG", "OP-LOG2", "OP-LOG10")

        def _safe(v):
            # **逐元素**兜底（R1344）：定义域外只把那**一个**元素变成非数 ——
            # C 侧 `sqrt(-9)` 是 NaN、`log(0)` 是 **-inf**（不是 NaN），
            # `exp(1e9)` 是 **+inf**。三种边界要分别对上，不能一律 NaN。
            if oid in _LOGS and v == 0:
                return float("-inf")
            try:
                return f(v)
            except ValueError:
                return float("nan")
            except OverflowError:
                return float("inf")

        return Arr([_safe(v) for v in args[0].data], list(args[0].shape))
    if oid == "OP-COLRANGE":
        a = args[0]
        lo = _i(args[1]); hi = _i(args[2])
        sh = a.shape or [len(a.data)]
        if len(sh) < 2:
            raise ValueError("colrange 需要 2-D")
        rows, cols = sh[0], sh[1]
        if hi < 0:
            hi = cols
        if lo < 1 or hi > cols or hi < lo:
            raise ValueError("colrange 越界")
        k = hi - lo + 1
        d = [a.data[i * cols + (lo - 1 + j)]
             for i in range(rows) for j in range(k)]
        return Arr(d, [rows, k])
    if oid == "OP-COL":
        a = args[0]
        j = int(args[1]) if isinstance(args[1], int) else int(args[1].data[0])
        sh = a.shape or [len(a.data)]
        if len(sh) == 1:
            # 1-D 视作 1×n 行向量（与 C 同规则，R1590）
            if j < 1 or j > sh[0]:
                raise ValueError("col 越界")
            return Arr([a.data[j - 1]], [1])
        if len(sh) < 2 or j < 1 or j > sh[1]:
            raise ValueError("col 越界")
        rows = sh[0]
        return Arr([a.data[_off(a.shape, i + 1, j)] for i in range(rows)], [rows])
    if oid == "OP-ISEQUAL":
        a, b = args[0], args[1]
        same = (len(a.data) == len(b.data)
                and all(x == y for x, y in zip(a.data, b.data)))
        return Arr([1.0 if same else 0.0], [1])
    if oid == "OP-ISEQUALK":
        a = args[0]
        # 实参在本解释器里一律是 Arr（装箱约定），这里取它的第 0 个元素。
        _b = args[1]
        k = float(_b.data[0]) if isinstance(_b, Arr) else float(_b)
        ok = (len(a.data) == 1 and a.data[0] == k)
        return Arr([1.0 if ok else 0.0], [1])
    if oid == "OP-FIND3":
        a = args[0]
        # ⚠ 实参可能是装箱后的 Arr（R1334：`float(Arr)` 会抛，被兜底吞成 None）
        def _iv(x):
            return int(x.data[0]) if isinstance(x, Arr) else int(x)

        def _fv(x):
            return float(x.data[0]) if isinstance(x, Arr) else float(x)

        cmp = _iv(args[1]); k = _fv(args[2]); n = _iv(args[3])
        f = {0: lambda x: x > k, 1: lambda x: x >= k,
             2: lambda x: x < k, 3: lambda x: x <= k,
             4: lambda x: x == k, 5: lambda x: x != k}[cmp]
        idx = [float(i + 1) for i in range(len(a.data)) if f(a.data[i])]
        if n > 0:
            idx = idx[:n]
        return Arr(idx, [len(idx)])
    if oid == "OP-FIND2":
        a, b = args[0], args[1]
        cmp = int(args[2].data[0]) if isinstance(args[2], Arr) else int(args[2])
        if len(a.data) != len(b.data):
            raise ValueError("find2 要求等长")
        f = {0: lambda x, y: x > y, 1: lambda x, y: x >= y,
             2: lambda x, y: x < y, 3: lambda x, y: x <= y,
             4: lambda x, y: x == y, 5: lambda x, y: x != y}[cmp]
        idx = [float(i + 1) for i in range(len(a.data)) if f(a.data[i], b.data[i])]
        return Arr(idx, [len(idx)])
    if oid in ("OP-ISINF", "OP-ISNAN"):
        # 逐元素谓词（R1331）：结果形状与入参相同，元素是 0/1
        d = args[0].data
        if oid == "OP-ISINF":
            out = [1.0 if (v == float("inf") or v == float("-inf")) else 0.0
                   for v in d]
        else:
            out = [1.0 if v != v else 0.0 for v in d]
        return Arr(out, list(args[0].shape))
    if oid == "OP-SCALAR":
        # R1593：1 元素数组包装（exec_block 已把 env 标量包成 Arr，这里取 [0]）
        a = args[0]
        if isinstance(a, Arr):
            if not a.data:
                return None
            return Arr([float(a.data[0])], [1])
        return Arr([float(a)], [1])
    if oid in ("OP-SUM2", "OP-MEAN2"):
        # R1588：按行求和/均值（2-D rows>1 → [rows,1]；1-D 或 1×c → [1]）
        a = args[0]
        d = a.data
        if not d:
            return None
        sh = list(a.shape) or [len(d)]
        if len(sh) == 1:
            return Arr([(sum(d) / len(d)) if oid == "OP-MEAN2" else sum(d)], [1])
        if len(sh) == 2:
            r, c = sh
            if r > 1:
                vals = [sum(d[i * c:(i + 1) * c]) for i in range(r)]
                if oid == "OP-MEAN2":
                    vals = [v / c for v in vals]
                return Arr(vals, [r, 1])
            if r == 1:
                return Arr([(sum(d) / len(d)) if oid == "OP-MEAN2" else sum(d)], [1])
        return None
    if oid == "OP-RESHAPE":
        a = args[0]
        r = _i(args[1])
        c = _i(args[2])
        if r <= 0 or c <= 0 or r * c != len(a.data):
            return None
        return Arr(list(a.data), [r, c])
    if oid == "OP-HILBERTENV":
        a = args[0]
        x = list(a.data)
        n = len(x)
        if n <= 0:
            return None
        pi = math.pi
        # 实信号解析包络：FFT 域正频率乘 2、DC/Nyquist 保留，再 IFFT 取模
        Xr, Xi = [0.0] * n, [0.0] * n
        for k in range(n):
            re = 0.0
            im = 0.0
            for m in range(n):
                ang = 2.0 * pi * k * m / n
                re += x[m] * math.cos(ang)
                im -= x[m] * math.sin(ang)
            Xr[k], Xi[k] = re, im
        out = []
        for m in range(n):
            zr = 0.0
            zi = 0.0
            for k in range(n):
                if k == 0:
                    h = 1.0
                elif 2 * k < n:
                    h = 2.0
                elif 2 * k == n:
                    h = 1.0
                else:
                    h = 0.0
                if h == 0.0:
                    continue
                ang = 2.0 * pi * k * m / n
                c = math.cos(ang)
                s = math.sin(ang)
                zr += h * (Xr[k] * c - Xi[k] * s)
                zi += h * (Xr[k] * s + Xi[k] * c)
            zr /= n
            zi /= n
            out.append(math.sqrt(zr * zr + zi * zi))
        return Arr(out, list(a.shape) or [n])
    if oid == "OP-DIFF":
        # R1585：一阶差分（沿首个非单维）；与 C mlc_op_diff 同规则
        a = args[0]
        sh = list(a.shape) or [len(a.data)]
        d = a.data
        if len(sh) == 1:
            n = sh[0]
            if n < 1:
                return None
            return Arr([d[i + 1] - d[i] for i in range(n - 1)], [n - 1])
        if len(sh) == 2:
            r, c = sh
            if r > 1:
                out = []
                for i in range(r - 1):
                    for j in range(c):
                        out.append(d[(i + 1) * c + j] - d[i * c + j])
                return Arr(out, [r - 1, c])
            if c > 1:
                return Arr([d[j + 1] - d[j] for j in range(c - 1)], [1, c - 1])
        return None
    if oid in ("OP-ANY", "OP-ALL", "OP-NNZ", "OP-ISREAL", "OP-ISNUMERIC"):
        d = list(args[0].data)
        if oid == "OP-ISREAL" or oid == "OP-ISNUMERIC":
            return Arr([1.0], [1])
        if oid == "OP-ANY":
            return Arr([1.0 if any(v != 0 for v in d) else 0.0], [1])
        if oid == "OP-ALL":
            return Arr([1.0 if all(v != 0 for v in d) else 0.0], [1])
        return Arr([float(sum(1 for v in d if v != 0))], [1])
    if oid == "OP-SIZE":
        # 维度实参是**装箱后的 Arr**（R1332：写 `int(Arr)` 会抛，被上层吞成 None，
        # 于是 `size(x,1)` 这一类全部算不出来 → 覆盖率 0%）。
        sh = list(args[0].shape) or [len(args[0].data)]
        # 1 维视为行向量 1×n（MATLAB：size([4]) == [1,4]）
        if len(sh) == 1:
            sh = [1, sh[0]]
        if len(args) == 1:
            return Arr([float(x) for x in sh], [len(sh)])
        _d = args[1]
        dim = int(_d.data[0]) if isinstance(_d, Arr) else int(_d)
        val = sh[dim - 1] if 1 <= dim <= len(sh) else (1 if args[0].data else 0)
        return Arr([float(val)], [1])
    if oid == "OP-RANGE":
        # 参考实现：`lo:hi` 生成 [lo, lo+1, …, hi]（步长 1），列向量。
        # 与 C 侧 `mlc_op_range` 同语义 —— 两边都实现，规模比对才有一致的
        # 参照物；只在一侧实现会让"真不同"变成噪音（R993 实测 3 个 mismatch）。
        lo = int(round(args[0].data[0]))
        hi = int(round(args[1].data[0]))
        if hi < lo:
            return Arr([], [0, 0])
        n = hi - lo + 1
        return Arr([float(lo + k) for k in range(n)], [n, 1])
    if oid == "OP-NUMEL":
        return Arr([float(len(args[0].data))], [1])
    if oid == "OP-LENGTH":
        sh = args[0].shape or [len(args[0].data)]
        return Arr([float(max(sh))], [1])
    if oid == "OP-ISEMPTY":
        return Arr([1.0 if len(args[0].data) == 0 else 0.0], [1])
    if oid == "OP-ROW":
        # A(i,:)：二维，返回第 i 行；越界放弃（不猜）
        a, row = args[0], _i(args[1])
        if len(a.shape) != 2:
            return None
        rows, cols = a.shape
        if row < 1 or row > rows:
            return None
        base = (row - 1) * cols
        return Arr(list(a.data[base:base + cols]), [cols])
    if oid == "OP-SLICE":
        a, lo, hi = args[0], _i(args[1]), _i(args[2])
        n = numel(a.shape) if a.shape else len(a.data)
        if lo < 1 or hi < lo or hi > n:
            return None
        if len(a.shape) == 1:
            return Arr(a.data[lo - 1:hi], [hi - lo + 1])
        return Arr([a.data[_linear_offset(a.shape, k)] for k in range(lo - 1, hi)],
                   [hi - lo + 1])
    if oid == "OP-FLATTEN":
        a = args[0]
        if len(a.shape) == 1:
            return Arr(a.data, [a.shape[0]])
        if len(a.shape) < 2:
            return None
        n = numel(a.shape)
        return Arr([a.data[_linear_offset(a.shape, k)] for k in range(n)],
                   [n])
    if oid in ("OP-MASK", "OP-FIND"):
        a, cmp_v, k = args[0], _i(args[1]), _f(args[2])
        if len(a.shape) != 1:
            return None
        test = _CMP[cmp_v]
        if oid == "OP-MASK":
            out = [v for v in a.data if test(v, k)]
        else:
            out = [float(i + 1) for i, v in enumerate(a.data) if test(v, k)]
        return Arr(out, [len(out)])
    if oid == "OP-TRANSPOSE":
        a = args[0]
        if len(a.shape) == 1:
            return Arr(a.data, [1, a.shape[0]])
        if len(a.shape) != 2:
            return None
        m, n = a.shape
        return Arr([a.data[i * n + j] for j in range(n) for i in range(m)],
                   [n, m])
    if oid == "OP-MATMUL":
        a, b = args[0], args[1]
        if len(a.shape) != 2 or len(b.shape) != 2 or a.shape[1] != b.shape[0]:
            return None
        m, k = a.shape
        _, n = b.shape
        out = [sum(a.data[i * k + t] * b.data[t * n + j] for t in range(k))
               for i in range(m) for j in range(n)]
        return Arr(out, [m, n])
    return None


# --- MIR 解析 -------------------------------------------------------------


class Func(object):
    def __init__(self, name):
        self.name = name
        self.args = []       # [(name, shape|None)]
        self.arg_dtypes = {}  # name -> "f64" / "i64"（默认口径要用它，见 run_all）
        self.rets = []       # [(name, shape|None)]
        self.locals = []
        self.body = []
        self.unmapped = 0
        self.reject = None   # 整函数被拒的原因（cell/struct/...）


def _var(spec):
    p = spec.split(":")
    shape = None
    if len(p) >= 3 and p[2]:
        shape = [int(x) for x in p[2].split(",")]
    return (p[0], shape)


def parse(text):
    funcs, cur = [], None
    stack = []           # dict: kind / body / data

    def emit(stmt):
        if stack:
            fr = stack[-1]
            if fr["kind"] == "if":
                # then / else 必须分开收集，否则 `if` 永远走同一个分支
                (fr["else"] if fr["in_else"] else fr["then"]).append(stmt)
            else:
                fr["body"].append(stmt)
        elif cur is not None:
            cur.body.append(stmt)

    for raw in text.splitlines():
        ln = raw.strip()
        if not ln or ln.startswith("#") or ln.startswith("version"):
            continue
        if ln.startswith("func:"):
            cur = Func(ln[5:])
            funcs.append(cur)
            stack = []
            continue
        if cur is None:
            continue
        if ln.startswith("arg:"):
            _a = _var(ln[4:])
            _p = ln[4:].split(":")
            cur.args.append(_a)
            cur.arg_dtypes[_a[0]] = (_p[1] if len(_p) > 1 else "f64")
        elif ln.startswith("ret:"):
            cur.rets.append(_var(ln[4:]))
        elif ln.startswith("var:"):
            cur.locals.append(ln[4:].split(":")[0])
        elif ln == "else":
            if stack and stack[-1]["kind"] == "if":
                stack[-1]["in_else"] = True
        elif ln == "end":
            if not stack:
                continue
            fr = stack.pop()
            if fr["kind"] == "for":
                emit(("for", fr["data"], fr["body"]))
            elif fr["kind"] == "while":
                emit(("while", fr["data"], fr["body"]))
            else:
                emit(("if", fr["data"], (fr["then"], fr["else"])))
        elif ln.startswith("op:"):
            p = ln[3:].split(":")
            emit(("op", (p[0], p[1], [x for x in p[2:] if x]), None))
        elif ln.startswith("const:"):
            p = ln[6:].split(":")
            emit(("const", (p[0], float(p[1])), None))
        elif ln.startswith("fill:"):
            p = ln[5:].split(":")
            emit(("fill", (p[0], [int(x) for x in p[1].split(",")],
                           float(p[2])), None))
        elif ln.startswith("mov:"):
            p = ln[4:].split(":")
            emit(("mov", (p[0], p[1]), None))
        elif ln.startswith("set:"):
            p = ln[4:].split(":")
            emit(("set", (p[0], p[1]), None))
        elif ln.startswith("setb:"):
            p = ln[5:].split(":")     # "setb:" 是 5 个字符，少一位会整体错位
            emit(("setb", (p[0], p[1], p[2], p[3]), None))
        elif ln.startswith("call2:"):
            p = ln[6:].split(":")
            names = [x.strip() for x in p[0].split(",") if x.strip()]
            emit(("call2", (names, p[1], [x for x in p[2:] if x]), None))
        elif ln.startswith("call:"):
            p = ln[5:].split(":")
            emit(("call", (p[0], p[1], [x for x in p[2:] if x]), None))
        elif ln.startswith("for:"):
            p = ln[4:].split(":")
            stack.append({"kind": "for", "data": {"var": p[0], "from": p[1],
                                                 "to": p[2]}, "body": []})
        elif ln.startswith("while:"):
            p = ln[6:].split(":")
            stack.append({"kind": "while", "data": {"cond": (p[0], p[1], p[2])},
                          "body": []})
        elif ln.startswith("if:"):
            p = ln[3:].split(":")
            stack.append({"kind": "if", "data": (p[0], p[1], p[2]),
                          "then": [], "else": [], "in_else": False,
                          "body": []})
        elif ln == "break":
            emit(("break", None, None))
        elif ln == "continue":
            emit(("continue", None, None))
        elif ln == "return":
            emit(("return", None, None))
        elif ln == "fail":
            emit(("fail", None, None))
        elif ln.startswith("reject:"):
            cur.reject = ln[7:].strip()
        elif ln.startswith("unmapped:"):
            cur.unmapped += 1
    return funcs


# --- 执行 -----------------------------------------------------------------

def _num(s, env):
    if s in env:
        v = env[s]
        return v.data[0] if isinstance(v, Arr) else float(v)
    if s == "true":
        return 1.0
    if s == "false":
        return 0.0
    try:
        return float(s)
    except ValueError:
        return None


def _cond(env, cond):
    # R1594/B2：数组条件按 MATLAB「所有元素满足才为真」；空数组为假。
    lv = env.get(cond[0]) if cond[0] in env else None
    rv = env.get(cond[2]) if cond[2] in env else None
    if isinstance(lv, Arr) or isinstance(rv, Arr):
        def _to_arr(tok, v):
            if isinstance(v, Arr):
                return v
            if v is not None and isinstance(v, (int, float)):
                return Arr([float(v)], [1])
            n = _num(tok, env)
            if n is None:
                return None
            return Arr([float(n)], [1])

        la, ra = _to_arr(cond[0], lv), _to_arr(cond[2], rv)
        if la is None or ra is None:
            return None
        fn = {"eq": lambda x, y: x == y, "ne": lambda x, y: x != y,
              "lt": lambda x, y: x < y, "le": lambda x, y: x <= y,
              "gt": lambda x, y: x > y, "ge": lambda x, y: x >= y}[cond[1]]
        try:
            res = _binop(la, ra, lambda x, y: 1.0 if fn(x, y) else 0.0)
        except Exception:
            return None
        if res is None or not res.data:
            return False
        return all(v != 0 for v in res.data)
    left = _num(cond[0], env)
    right = _num(cond[2], env)
    if left is None or right is None:
        return None
    return {"eq": left == right, "ne": left != right, "lt": left < right,
            "le": left <= right, "gt": left > right,
            "ge": left >= right}[cond[1]]


class _ReturnSignal(Exception):
    """R1594/B3：MIR `return` 提前返回（VM 早前把它当未知语句忽略 → y=1;return;y=2 得 2）。"""


def exec_block(stmts, env, by_name, depth=0):
    if depth > 64:
        return False
    for kind, data, body in stmts:
        if kind == "op":
            oid, lhs, args = data
            if oid == "OP-SETIDX":
                # args = (右值, 下标)。就地写：只有这里同时有 lhs 与 env
                v = env.get(args[0]) if args[0] in env else None
                if v is None:
                    return False
                idx = _num(args[1], env)
                dst = env.get(lhs)
                if idx is None or dst is None:
                    return False
                i0 = int(idx) - 1
                if i0 < 0 or i0 >= len(dst.data):
                    return False
                dst.data[i0] = _f(v)
                continue
            if oid == "OP-SETIDX2":
                # `A(i,j) = v` 就地写（R1335：这个分支原先**根本不存在**，
                # vm_gap 里却把它标成"由 exec_block 处理"—— 标注不能代替实现）。
                dst = env.get(lhs)
                # Two call conventions exist: MIR emitter names temporary indices __j* and value __v*
                # (order i,j,value); legacy exec_block tests use value,i,j. Detect by temp naming.
                if args[0].startswith("__j") and args[2].startswith("__v"):
                    i = _num(args[0], env); j = _num(args[1], env)
                    v = env.get(args[2]) if args[2] in env else None
                else:
                    v = env.get(args[0]) if args[0] in env else None
                    i = _num(args[1], env); j = _num(args[2], env)
                if v is None or dst is None or i is None or j is None:
                    return False
                if len(dst.shape) != 2:
                    return False
                rows, cols = dst.shape
                r0, c0 = int(i) - 1, int(j) - 1
                if r0 < 0 or r0 >= rows or c0 < 0 or c0 >= cols:
                    return False
                dst.data[_off(dst.shape, int(i), int(j))] = _f(v)
                continue
            if oid == "OP-IDX2" and len(args) == 3 \
                    and any(re.match(r"^end(?:\s*([+-])\s*(\d+))?$", a)
                            for a in args[1:]):
                base = env.get(args[0])
                if base is None:
                    return False

                def _ivb(tok, dim):
                    mb = re.match(r"^end(?:\s*([+-])\s*(\d+))?$", tok)
                    if mb is not None:
                        k = int(mb.group(2) or 0)
                        if len(base.shape) <= dim:
                            return None
                        n = base.shape[dim]
                        return n - k if mb.group(1) == "-" else n + k
                    return _num(tok, env)

                _ri = _ivb(args[1], 0)
                _ci = _ivb(args[2], 1)
                if _ri is None or _ci is None:
                    return False
                _out = apply_op("OP-IDX2", [base, Arr([float(_ri)], [1]),
                                           Arr([float(_ci)], [1])])
                if _out is None:
                    return False
                env[lhs] = _out
                continue
            if oid in ("OP-INDEX", "OP-COL") and len(args) == 2 \
                    and re.match(r"^end(?:\s*([+-])\s*(\d+))?$", args[1]):
                base = env.get(args[0])
                if base is None:
                    return False
                _mb = re.match(r"^end(?:\s*([+-])\s*(\d+))?$", args[1])
                _k = int(_mb.group(2) or 0)
                if oid == "OP-INDEX":
                    _n = len(base.data)
                else:
                    if len(base.shape) >= 2:
                        _n = base.shape[1]
                    elif base.shape:
                        _n = base.shape[0]     # 1-D 视作 1×n 行向量（R1590）
                    else:
                        _n = len(base.data)
                _j = _n - _k if _mb.group(1) == "-" else _n + _k
                _out = apply_op(oid, [base, Arr([float(_j)], [1])])
                if _out is None:
                    return False
                env[lhs] = _out
                continue
            if oid == "OP-SLICE" and len(args) == 3:
                # R1587：边界可为 `end` / `end±k` 哨兵（未知形状的 `x(2:end)`）
                base = env.get(args[0])
                if base is None:
                    return False
                _n = base.shape[0] if base.shape else len(base.data)

                def _bnd(tok):
                    mb = re.match(r"^end(?:\s*([+-])\s*(\d+))?$", tok)
                    if mb is not None:
                        k = int(mb.group(2) or 0)
                        return float(_n - k if mb.group(1) == "-" else _n + k)
                    return _num(tok, env)

                _lo = _bnd(args[1])
                _hi = _bnd(args[2])
                if _lo is None or _hi is None:
                    return False
                _out = apply_op("OP-SLICE", [base, Arr([_lo], [1]),
                                             Arr([_hi], [1])])
                if _out is None:
                    return False
                env[lhs] = _out
                continue
            vals = []
            for a in args:
                if a in env:
                    v = env[a]
                    # **标量也要包成 Arr**（R1327）：`w`（i64 参数）与循环变量 `i`
                    # 在 env 里是裸数，`apply_op` 只认 Arr —— 两参函数因此全部"不可驱动"。
                    vals.append(v if isinstance(v, Arr) else Arr([float(v)], [1]))
                else:
                    try:
                        vals.append(Arr([float(a)], [1]))
                    except (TypeError, ValueError):
                        return False
            out = apply_op(oid, vals)
            if out is None:
                return False
            env[lhs] = out
        elif kind == "const":
            env[data[0]] = Arr([data[1]], [1])
        elif kind == "fill":
            env[data[0]] = Arr([data[2]] * numel(data[1]), data[1])
        elif kind == "mov":
            # 与 `set` 同语义；分成两行是为了让**发射器**能区分
            # "首次声明"（const，可提到函数头）与"块内赋值"（mov，原地）。
            src = env.get(data[1])
            if isinstance(src, Arr):
                env[data[0]] = Arr(list(src.data), list(src.shape))
            else:
                v = _num(data[1], env)
                if v is None:
                    return False
                env[data[0]] = v
        elif kind == "set":
            # **`set:dst:src` 是拷贝，可能是数组**（R1318 实测缺陷）：
            # 原来一律走 `_num()`，于是 `set:y:x`（y = x）把 6 元数组压成标量 1.0，
            # 参考解释器与 C 的对拍从此**鸡同鸭讲**（relu 的 VM 结果恒为 [1.0]）。
            src = env.get(data[1])
            if isinstance(src, Arr):
                # 深拷贝：MATLAB 是写时复制，`y = x` 之后改 y 不许改到 x。
                env[data[0]] = Arr(list(src.data), list(src.shape))
            else:
                v = _num(data[1], env)
                if v is None:
                    return False
                env[data[0]] = v
        elif kind == "setb":
            name, op, a, b = data
            av, bv = _num(a, env), _num(b, env)
            if av is None or bv is None:
                return False
            env[name] = {"add": av + bv, "sub": av - bv, "mul": av * bv,
                         "div": (av / bv if bv else float("inf"))}[op]
        elif kind == "call2":
            names, fname, args = data
            callee = by_name.get(fname)
            if callee is None or len(callee.rets) != len(names):
                return False
            # R1594/P1-7：调用实参可以是字面量（如 f(5)）或临时量；字面量未在
            # env 时按数值常量 1×1 Arr 传入（早前 env.get("5") None → 递归/调用 skip）。
            avals = []
            for a in args:
                v = env.get(a)
                if v is None:
                    n = _num(a, env)
                    if n is None:
                        return False
                    v = Arr([float(n)], [1])
                avals.append(v)
            res = call(callee, avals, by_name, depth + 1)
            if res is None or len(res) != len(names):
                return False
            for n, v in zip(names, res):
                env[n] = v
        elif kind == "call":
            lhs, fname, args = data
            callee = by_name.get(fname)
            if callee is None or len(callee.rets) != 1:
                return False
            avals = []
            for a in args:
                v = env.get(a)
                if v is None:
                    n = _num(a, env)
                    if n is None:
                        return False
                    v = Arr([float(n)], [1])
                avals.append(v)
            res = call(callee, avals, by_name, depth + 1)
            if res is None:
                return False
            env[lhs] = res[0]
        elif kind == "for":
            lo, hi = _num(data["from"], env), _num(data["to"], env)
            if lo is None or hi is None:
                return False
            for k in range(int(lo), int(hi) + 1):
                env[data["var"]] = k
                if not exec_block(body, env, by_name, depth + 1):
                    return False
                # R1594/B3：for 循环体里的 break 要停循环（早先 __break__ 不消费，
                # 循环继续跑完导致 VM 结果不等，break 用例全被 skip）。
                if env.pop("__break__", None):
                    break
                # R1594/P1-5：continue 清标志后进入下一轮，不能把标志漏到循环外。
                if env.pop("__continue__", None):
                    continue
        elif kind == "if":
            c = _cond(env, data)
            if c is None:
                return False
            then_b, else_b = body
            if not exec_block(then_b if c else else_b, env, by_name, depth + 1):
                return False
        elif kind == "break":
            env["__break__"] = True
        elif kind == "continue":
            env["__continue__"] = True
        elif kind == "return":
            raise _ReturnSignal()
        elif kind == "fail":
            return False
        elif kind == "while":
            for _ in range(100000):
                c = _cond(env, data["cond"])
                if c is None:
                    return False
                if not c:
                    break
                env.pop("__break__", None)
                env.pop("__continue__", None)
                if not exec_block(body, env, by_name, depth + 1):
                    return False
                if env.pop("__break__", None):
                    break
                if env.pop("__continue__", None):
                    continue
            else:
                return False
        # break 要立刻停止本轮剩余语句，否则后面的赋值还会执行（差一轮）
        if env.get("__break__") or env.get("__continue__"):
            return True
    return True


def call(func, arg_vals, by_name, depth=0):
    """执行一个函数；返回 [Arr] 或 None（无法对拍）。"""
    if func.unmapped:
        return None
    if len(func.args) != len(arg_vals):
        return None
    env = {'nargin': Arr([float(len(arg_vals))], [1]),
           'nargout': Arr([float(len(func.rets))], [1]),
           'pi': Arr([math.pi], [1])}
    for (name, _shape), val in zip(func.args, arg_vals):
        env[name] = val
    try:
        ok = exec_block(func.body, env, by_name, depth)
    except _ReturnSignal:
        ok = True
    except Exception:        # noqa: BLE001
        return None
    if not ok:
        return None
    out = []
    for rname, _shape in func.rets:
        if rname not in env:
            return None
        v = env[rname]
        out.append(v if isinstance(v, Arr) else Arr([v], [1]))
    return out


DYNAMIC_OPS = ("OP-MASK", "OP-FIND")


def ret_is_dynamic(func, name):
    """返回值是否由"长度数据相关"的算子产生（C 侧允许它没有声明形状）。"""
    def walk(stmts):
        for kind, data, body in stmts:
            if kind == "op" and data[1] == name and data[0] in DYNAMIC_OPS:
                return True
            if kind == "if" and body:
                if walk(body[0]) or walk(body[1]):
                    return True
            if body and kind in ("for", "while"):
                if walk(body):
                    return True
        return False
    return walk(func.body)


def drivable(func):
    """能否被外部驱动 —— **必须与 C 侧 main 的 drivable 逐条一致**。

    否则会对同一个函数一边判"可跑"、一边判"跳过"，产生**假不一致**
    （YALMIP 的 `isnan` 就是这么被误报的）。
    """
    # R1594/B1：无入参函数也可驱动（与 C 侧 project.rs drivable 对齐）——
    # `a=[1 2 3 4]; y=a(2:end)` 这类动态返回在 C 侧已能自分配，VM 不再一律拒。
    if func.unmapped or func.reject or not func.rets:
        return False
    for _name, shape in func.args:
        if shape is not None and not shape:
            return False
    for name, shape in func.rets:
        if shape:
            continue
        # **C 侧的 main.c 是允许"返回形状未声明"的**（它按运行期数组走），
        # 这里若继续拒绝，就会出现"一边判可跑、一边跳过"的假不一致（C38 当场抓到）。
        # 所以两侧统一为：未声明形状**不**是拒绝理由；真正该拒绝的是 unmapped。
        continue
    return True


def run_all(funcs, shapeless=None, scale=None, offset=None):
    """对每个可驱动函数，用默认输入（a[i]=i+1、标量 2）算出输出。

    返回 {函数名: [Arr] 或 None}。
    """
    by_name = dict((f.name, f) for f in funcs)
    out = {}
    for f in funcs:
        if not drivable(f):
            out[f.name] = None
            continue
        args = []
        for _n, sh in f.args:
            # **i64 形参一律给 2** —— 与 C 的 main.c 同口径（`int64_t k = ... : 2`）。
            # 早先这里对所有无形状实参都用数组默认，于是 `k` 在两侧取到不同值，
            # 变异输入一跑就出现 4 个"不一致"（R1338 实测）。
            if f.arg_dtypes.get(_n) == "i64" and not sh:
                args.append(2)
                continue
            # 默认输入 `a[i] = i*scale + offset` —— 与 C 侧 `m2c_rt_default()`
            # **同一个公式**：压测换 scale/offset，两边一起换（R1335）。
            _sc = 1.0 if scale is None else scale
            _of = 1.0 if offset is None else offset
            if sh:
                args.append(Arr([i * _sc + _of for i in range(numel(sh))], sh))
            else:
                # 无形状注解的入参：**由调用方指定口径**（R1327）。
                # 压测要与 C 的 main.c 对齐（4 元向量）；而对拍（PA/Octave）用的是
                # 固定标量 —— 两边混用会让 pickbig/pick2v 这类函数出现假不一致。
                if shapeless is not None:
                    args.append(shapeless)
                elif scale is None:
                    # **默认口径保持标量 2**（PA/Octave 对拍就靠它；R1327 的教训）
                    args.append(2)
                else:
                    args.append(Arr([i * _sc + _of for i in range(4)], [4]))
        try:
            out[f.name] = call(f, args, by_name)
        except Exception:    # noqa: BLE001
            out[f.name] = None
    return out
