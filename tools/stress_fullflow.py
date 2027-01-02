# -*- coding: utf-8 -*-
"""stress_fullflow.py —— 全流程大规模压测：MATLAB → MIR → HIR → MIR → C 工程。

## 它到底测什么

一次「转换」在这条链上有 9 个阶段，全部由**本仓真实模块**执行：

    ① 源码归一（mir.to_mir 入口）
    ② 函数切分（split_functions）
    ③ 语句/算子降级 → MIR
    ④ MIR 统计（算子直方图 / 未映射种类）
    ⑤ MIR → HIR 抬升（hir.mir_to_hir）
    ⑥ HIR → MIR 回降（hir.hir_to_mir）
    ⑦ 算子多重集比对（hir_gate 的契约）
    ⑧ 由 HIR 产出 MIR（hir_emit）
    ⑨ 判级（full / partial / unmapped）

C 工程阶段走**真发射器**：`rust/m2c` 把 MIR 编成 C 工程，`gcc` 真编译，
    再运行二进制与 Python 参考值逐项比对。

## 两条诚实边界（写在最前面）

1. **百万次**是前 9 个阶段 × 1,000,000 次转换；C 发射 + gcc 只跑抽样
   （默认 20,000 次，按批 400）—— 因为 `gcc` 每个工程要 5~10 秒，
   一百万个工程是 60 天，不是一次压测。
2. 语料是**参数化生成**的（常量/变量名/形状随种子变化），不是一百万个真实仓库文件；
   真实仓库文件单独走「工程转换」一节（`translate/examples/**`），逐字节展示。

用法：
    python tools/stress_fullflow.py --n 1000000 --c-max 20000
    python tools/stress_fullflow.py --selftest
"""
import argparse
import hashlib
import io
import json
import os
import random
import subprocess
import sys
import threading
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
sys.path.insert(0, os.path.join(ROOT, "tools"))

import translate.mir as M          # noqa: E402
import project_status as PS        # noqa: E402

M2C = os.path.join(ROOT, "rust", "m2c", "target", "release", "m2c.exe")

#: 输入分布（`--input-seed > 0` 时轮换）。数据放文件里，代码只读。
DEFAULT_PROFILES = [
    [1.0, 1.0],        # a[i] = i+1      常规
    [2.0, -3.0],       # 2i-3            含负数、含 0
    [1e-12, 0.0],      # 极小
    [1e12, 0.0],       # 极大
    [-1.0, -0.5],      # 全负、半整数（round 的边界就在这）
]


def _input_profiles():
    """读 `flow/input-profiles.json`；坏文件/缺文件回落默认档并**说出来**。"""
    p = os.path.join(ROOT, "flow", "input-profiles.json")
    if not os.path.isfile(p):
        return [tuple(x) for x in DEFAULT_PROFILES]
    try:
        data = json.load(io.open(p, encoding="utf-8"))
        rows = [(float(x[0]), float(x[1])) for x in data]
        return rows or [tuple(x) for x in DEFAULT_PROFILES]
    except (OSError, ValueError, TypeError, IndexError) as exc:
        print("input-profiles.json 读不了（%s）→ 用默认五档" % type(exc).__name__)
        return [tuple(x) for x in DEFAULT_PROFILES]


#: 输入分布种子（`--input-seed`）：0 = 只跑默认 `a[i]=i+1`（1 种），
#: >0 = 每批换一组 (scale, offset)，"输入模式"读数因此 >1。
INPUT_SEED = [0]

#: C 阶段的并行进程数（`--c-jobs`）。>1 时先并行把每批跑完，再串行消费结果。
C_JOBS = [1]

#: 这次跑的"版本标记"（`--tag`）：语义变更（如修了 round）时写一句，
#: 报告的趋势里会标出来 —— 否则"掉了一点"分不清是退步还是改了口径（R1340）。
TAG = [""]
SELFTEST = True

#: 9 个阶段的名字（报告里的「阶段账本」逐项计数）。
STAGES = ("normalize", "split", "lower", "stats", "hir_up", "hir_down",
          "hir_contract", "hir_emit", "grade")


# ── 语料：参数化的真实写法 ──────────────────────────────────────
#: 这些形状的返回值与输入同形（4 元）—— 只有它们能加 `@m2c shape`，
#: 才能被 Python 参考解释器驱动，从而做 VM ⇄ C 的数值对拍。
ELEMENTWISE = frozenset((
    "scalar_add", "scalar_chain", "scalar_mul", "vec_scale", "vec_add",
    "vec_div", "math_abs", "math_sqrt", "math_sin", "math_cos", "math_exp",
    "math_log", "math_log2", "math_log10", "math_ceil", "math_floor",
    "math_round", "math_tan",
    # 逐元素取模（R1330）：`mod(a,b)` 对两个 4 元向量逐元素算 ⇒ 形状同入参
    "math_mod", "math_mod_var",
    # 条件链（R1338）：`y = x` 起手、按 k 加减 1 ⇒ 形状同 x
    "if_chain",
    # 2027-01-02：比较/逻辑/幂/形状/包络等已实现算子各加一条独立形状（补 op_kinds 覆盖）
    "cmp_eq", "cmp_ne", "cmp_gt", "cmp_ge", "cmp_lt", "cmp_le",
    "logic_and", "logic_or", "pow_v", "reshape_v", "hilbert_env",
    "win_hann",
))


#: **归约形状**：入参 4 元向量、输出 1 元标量。写上形状注解才可被驱动
#: （`drivable` 要求返回形状已声明，否则两边都跳过 —— R1327 实测占 1649 条）。
SCALAR_RET = frozenset(("reduce_sum", "reduce_mean", "reduce_max",
                        "reduce_min", "reduce_prod",
                        # 累加型控制流：`y = 0` 起步、逐次加一个标量 ⇒ 输出 1 元
                        "loop_acc", "while_acc",
                        # 形状查询类：`size`/`numel`/`length`/`isempty` 都返回**标量**
                        "shape_size", "shape_numel", "shape_length",
                        "shape_isempty",
                        # R1338 新增的三个形状：输出都是 1 元标量
                        "sq_sum", "mask_sum",
                        # R1341 嵌套 while 的累加器
                        "while_nested",
                        # i64 标量桥接（OP-SCALAR）
                        "scalar_i64"))


#: **输出长度确定的形状** → 直接写进 `% @m2c shape y N`（x 4 元、k 4 元）。
#: 只放"看一眼源码就能断定"的：切片/展平/转置/拼接。带 `zeros(1,k)` 或动态算子的
#: 一律不放 —— 猜错会变成**数值不一致**，比跳过更糟（本轮实测：加错就当场出 mismatch）。
RET_N = {
    "index_elem": 1, "slice_range": 2, "flatten": 4, "transpose_v": 4,
    "hcat": 8, "vcat": 8, "diff_v": 3,
}


def _f(name, body, elem=False, scalar_ret=False, ret_n=0):
    """造一个函数；`elem=True` 时写上形状注解（VM 与 C 都据此知道 4 元向量）。"""
    head = "function y = %s(x, k)\n" % name
    if elem:
        head += ("% @m2c shape x 4\n% @m2c shape k 4\n% @m2c shape y 4\n")
    elif scalar_ret:
        head += ("% @m2c shape x 4\n% @m2c shape k 4\n% @m2c shape y 1\n")
    elif ret_n:
        head += ("%% @m2c shape x 4\n%% @m2c shape k 4\n%% @m2c shape y %d\n" % ret_n)
    return head + body + "\nend\n"


#: 每个 shape 返回 (函数体, 期望是否可完全降级)。名字用于报告分组。
SHAPES = (
    ("scalar_add", lambda r: "y = x + %d;" % r.choice([0, 1, 2, 7])),
    ("scalar_chain", lambda r: "y = (x + %d) * %d - %d;"
     % (r.randint(0, 9), r.randint(1, 5), r.randint(0, 9))),
    ("scalar_mul", lambda r: "y = x * %d;" % r.choice([2, 3, 0.5, 1.25])),
    ("vec_scale", lambda r: "y = x * %d;" % r.randint(1, 9)),
    ("vec_add", lambda r: "y = x + x;"),
    ("reduce_sum", lambda r: "y = sum(x);"),
    ("reduce_mean", lambda r: "y = mean(x);"),
    ("reduce_max", lambda r: "y = max(x);"),
    ("reduce_min", lambda r: "y = min(x);"),
    ("reduce_prod", lambda r: "y = prod(x);"),
    ("math_abs", lambda r: "y = abs(x);"),
    ("math_sqrt", lambda r: "y = sqrt(x);"),
    ("math_sin", lambda r: "y = sin(x);"),
    ("math_cos", lambda r: "y = cos(x);"),
    ("math_exp", lambda r: "y = exp(x);"),
    ("math_log", lambda r: "y = log(x);"),
    ("math_floor", lambda r: "y = floor(x);"),
    ("math_round", lambda r: "y = round(x);"),
    ("math_mod", lambda r: "y = mod(k, x);"),
    ("shape_numel", lambda r: "y = numel(x);"),
    ("shape_length", lambda r: "y = length(x);"),
    ("shape_size", lambda r: "y = size(x, 1);"),
    ("shape_isempty", lambda r: "y = isempty(x);"),
    ("logic_all", lambda r: "y = all(x);"),
    ("logic_any", lambda r: "y = any(x);"),
    ("index_elem", lambda r: "y = x(%d);" % 1),
    ("slice_range", lambda r: "y = x(1:%d);" % 2),
    ("slice_col", lambda r: "y = x(:, 1);"),
    ("transpose_v", lambda r: "y = x';"),
    ("flatten", lambda r: "y = x(:);"),
    ("mask", lambda r: "y = x(x > 0);"),
    ("find", lambda r: "y = find(x > 0);"),
    ("fill", lambda r: "y = zeros(1, k);"),
    ("hcat", lambda r: "y = [x, x];"),
    ("vcat", lambda r: "y = [x; x];"),
    ("setdiff", lambda r: "y = setdiff(x, x);"),
    ("loop_acc", lambda r: ("y = 0;\nfor i = 1:k\n  y = y + x(i);\nend")),
    ("loop_if", lambda r: ("y = zeros(1, k);\nfor i = 1:k\n"
                           "  if x(i) > 0\n    y(i) = x(i);\n  else\n"
                           "    y(i) = -x(i);\n  end\nend")),
    ("while_acc", lambda r: ("y = 0;\ni = 1;\nwhile i <= k\n  y = y + i;\n"
                             "  i = i + 1;\nend")),
    ("matmul", lambda r: "y = x * x;"),
    ("math_all", lambda r: "y = all(x);"),
    ("math_any", lambda r: "y = any(x);"),
    ("math_ceil", lambda r: "y = ceil(x);"),
    ("math_tan", lambda r: "y = tan(x);"),
    ("math_log2", lambda r: "y = log2(x);"),
    ("math_log10", lambda r: "y = log10(x);"),
    ("math_mod_var", lambda r: "y = mod(k, x);"),
    ("vec_div", lambda r: "y = x ./ k;"),
    # **R1338 新增**：三档真实形状（点积归约 / 条件链 / 掩码求和）
    ("sq_sum", lambda r: "y = sum(x .* x);"),
    ("if_chain", lambda r: ("y = x;\nif k > %d\n  y = x + 1;\nelse\n"
                            "  y = x - 1;\nend" % r.randint(0, 2))),
    ("mask_sum", lambda r: "y = sum(x > %d);" % r.randint(0, 2)),
    ("range_vec", lambda r: "y = 1:k;"),
    ("find_count", lambda r: "y = find(x > 0, 1);"),
    ("index2d", lambda r: "y = x(1, 2);"),
    ("row_slice", lambda r: "y = x(1, :);"),
    ("col_range", lambda r: "y = x(:, 1:2);"),
    ("setidx2d", lambda r: "y(i, j) = x;"),
    ("isequal", lambda r: "y = isequal(x, x);"),
    ("isequalk", lambda r: "y = isequal(x, 1);"),
    ("isinf", lambda r: "y = isinf(x);"),
    ("isnan", lambda r: "y = isnan(x);"),
    ("isnumeric", lambda r: "y = isnumeric(x);"),
    ("isreal", lambda r: "y = isreal(x);"),
    ("nnz", lambda r: "y = nnz(x);"),
    ("matmul2d", lambda r: "A = zeros(2, 2);\nB = zeros(2, 2);\ny = A * B;"),
    # 两侧 2-D **已知** 才会走 OP-MATMUL；`zeros(2,2)` 只降到 OP-MUL（实测）。
    # 这条形状用 `% @m2c shape` 把形状喂给前端，专门覆盖 MATMUL。
    ("matmul_annot", lambda r: ("% @m2c shape A 2,2\n% @m2c shape B 2,2\n"
                                "% @m2c shape y 2,2\ny = A * B;")),
    # **非方阵**（R1340）：2x3 * 3x2 → 2x2。方阵乘法可以靠"行列都相等"蒙对，
    # 非方阵才真正考 strides 与列主序下标。
    ("matmul_rect", lambda r: ("% @m2c shape A 2,3\n% @m2c shape B 3,2\n"
                               "% @m2c shape y 2,2\ny = A * B;")),
    # **二维的四种真形态**（R1342，先探针后加）：转置 / 列区间 / 行切片 / 逐元素
    ("col_range", lambda r: ("% @m2c shape A 2,3\n% @m2c shape y 2,2\n"
                             "y = A(:, 2:3);")),
    ("row_slice", lambda r: ("% @m2c shape A 2,3\n% @m2c shape y 3\n"
                             "y = A(1, :);")),
    ("elemwise2d", lambda r: ("% @m2c shape A 2,3\n% @m2c shape y 2,3\n"
                              "y = A + 1;")),
    # **switch**（R1342）：与 if/elseif 是两条不同的降级路径
    ("switch_case", lambda r: ("y = x;\nswitch k\n  case 0\n    y = x + 1;\n"
                               "  otherwise\n    y = x - 1;\nend")),
    # **按维度归约**（R1343）：2x3 沿第 1 维求和 -> 3 元
    ("sum_dim1", lambda r: ("% @m2c shape A 2,3\n% @m2c shape y 3\n"
                            "y = sum(A, 1);")),
    # **二维转置**（R1341）：2x3 -> 3x2，考的是列主序重排（1 维转置是"无定义"）
    ("transpose2d", lambda r: ("% @m2c shape A 2,3\n% @m2c shape y 3,2\n"
                               "y = A';")),
    # **嵌套 while**（R1341）：外层走 k 次、内层累加 —— 循环变量的作用域必须隔离
    ("while_nested", lambda r: ("y = 0;\ni = 1;\nwhile i <= 3\n  j = 1;\n"
                                "  while j <= 2\n    y = y + i * j;\n"
                                "    j = j + 1;\n  end\n  i = i + 1;\nend")),
    # 2027-01-02：补齐 op_kinds 覆盖的 15 个形状（全部对应已实现算子，探针实测 full）
    ("cmp_eq", lambda r: "y = x == k;"),
    ("cmp_ne", lambda r: "y = x ~= k;"),
    ("cmp_gt", lambda r: "y = x > k;"),
    ("cmp_ge", lambda r: "y = x >= k;"),
    ("cmp_lt", lambda r: "y = x < k;"),
    ("cmp_le", lambda r: "y = x <= k;"),
    ("logic_and", lambda r: "y = x & k;"),
    ("logic_or", lambda r: "y = x | k;"),
    ("diff_v", lambda r: "y = diff(x);"),
    ("pow_v", lambda r: "y = x .^ 2;"),
    ("scalar_i64", lambda r: "i = %d;\ny = i;" % r.randint(1, 9)),
    ("reshape_v", lambda r: "y = reshape(x, 2, 2);"),
    ("hilbert_env", lambda r: "y = abs(hilbert(x));"),
    ("find_eq", lambda r: "y = find(x == k);"),
    ("sum_dim2", lambda r: ("% @m2c shape A 2,3\n% @m2c shape y 2,1\n"
                            "y = sum(A, 2);")),
    ("mean_dim2", lambda r: ("% @m2c shape A 2,3\n% @m2c shape y 2,1\n"
                             "y = mean(A, 2);")),
    # 真实函数里的窗表达式（computeFFT 的 hann 窗）：范围+转置嵌在 cos() 实参里
    ("win_hann", lambda r: ("N = length(x);\n"
                            "y = 0.5 * (1 - cos(2 * pi * (0:N-1)' / (N - 1)));")),
    # 以下两类**按设计**无法完全降级：用来验证「拒绝要如实说」
    ("cell_lit", lambda r: "y = {x, x};"),
    ("struct_lit", lambda r: "y = struct('a', x);"),
)
SHAPE_BY_NAME = dict(SHAPES)

#: 这些形状的函数头不是 `(x, k)`：值 = 形参列表（形状注解都写在函数体里）。
ARG_HEADS = {
    "matmul_annot": "A, B",
    "matmul_rect": "A, B",
    "transpose2d": "A",
    "col_range": "A",
    "row_slice": "A",
    "elemwise2d": "A",
    "sum_dim1": "A",
    "sum_dim2": "A",
    "mean_dim2": "A",
}


def make_source(idx, rng):
    """按 idx 确定性地造一个函数（常量/名字随 idx 变）→ 一百万个**不同**输入。"""
    name, fn = SHAPES[idx % len(SHAPES)]
    body = fn(random.Random(rng.randint(0, 1 << 30)))
    if name in ARG_HEADS:
        # 这些形状用的是 A（或 A,B）而不是 x,k，形状注解写在函数体里
        return name, "function y = f%d(%s)\n%s\nend\n" % (
            idx, ARG_HEADS[name], body)
    # ⚠ 传的是**生成的名字**（f%d），所以形状类别要**显式传进去** ——
    # 早先在这里用 `name in SCALAR_RET` 判断，永远为假（名字早就不是形状名了）。
    return name, _f("f%d" % idx, body, name in ELEMENTWISE,
                    scalar_ret=(name in SCALAR_RET),
                    ret_n=RET_N.get(name, 0))


# ── 单次转换：9 个阶段 ──────────────────────────────────────────
def convert(src):
    """跑完 9 个阶段，返回 `(grade, ops, unmapped_kinds, hir_state, dt, mir)`。

    grade：`full`（无未映射）/ `partial`（有未映射但有算子）/ `unmapped`（一个算
    子都没出来）。hir_state：`same` / `passthrough` / `mismatch` / `error`。
    """
    t0 = time.perf_counter()
    mir, st = M.to_mir(src)                       # ①②③④
    ops = st.get("per_op") or {}
    unm = st.get("unmapped_kinds") or {}
    t1 = time.perf_counter()
    # ⑤⑥⑦⑧ **一次抬升 + 一次回降**（R1309）：gate 与 emit 合并，
    # 判定与产物来自同一份回降结果 —— 每次转换省掉一遍 HIR 往返。
    try:
        mir2, hs, bad, passthru = M.hir_pass(mir)
        ok = not bad
    except Exception:                             # noqa: BLE001
        mir2, hs, bad, passthru = mir, {"total": 0}, [], ["<exception>"]
        ok = False
    t2 = time.perf_counter()
    t3 = t2

    if st.get("ops", 0) == 0:
        grade = "unmapped"
    elif unm:
        grade = "partial"
    else:
        grade = "full"
    if not hs or hs.get("total", 0) == 0:
        hstate = "n/a"
    elif bad:
        hstate = "mismatch"
    elif passthru:
        hstate = "passthrough"
    elif hs.get("same", 0) == hs.get("total", 0):
        hstate = "same"
    else:
        hstate = "mismatch"
    return (grade, ops, unm, hstate, (t1 - t0, t2 - t1, t3 - t2, t3 - t0), mir2, bad)


# ── 边界与压力样本 ─────────────────────────────────────────────
def boundary_cases():
    deep = "y = " + "(" * 400 + "x" + ")" * 400 + ";"
    longline = "y = x + " + " + ".join(["1"] * 4000) + ";"
    many_stmts = "\n".join("y = y + %d;" % i for i in range(2000))
    many_args = "y = x + " + " + ".join("k" for _ in range(200))
    nest_if = "\n".join("if x > %d" % i for i in range(60)) + "\ny = x;\n" + \
        "end\n" * 60
    return [
        ("empty", "", "ok"),
        ("blank", "\n\n  \n", "ok"),
        ("comment_only", "% just a comment\n", "ok"),
        ("script_no_fn", "a = 1;\nb = a + 1;\n", "ok"),
        ("bom", u"\ufefffunction y = f(x)\ny = x + 1;\nend\n", "ok"),
        ("crlf", "function y = f(x)\r\ny = x + 1;\r\nend\r\n", "ok"),
        ("cr_only", "function y = f(x)\ry = x + 1;\rend\r", "ok"),
        ("unicode_ident", u"function y = \u51fd\u6570(x)\ny = x + 1;\nend\n",
         "ok"),
        ("deep_parens_400", "function y = f(x)\n%s\nend\n" % deep, "ok"),
        ("long_line_4000", "function y = f(x)\n%s\nend\n" % longline, "ok"),
        ("many_stmts_2000", "function y = f(x)\ny = 0;\n%s\nend\n" % many_stmts,
         "ok"),
        ("many_args_200", "function y = f(x)\n%s\nend\n" % many_args, "ok"),
        ("nest_if_60", "function y = f(x)\n%s\nend\n" % nest_if, "ok"),
        ("unbalanced_quote", "function y = f(x)\ny = 'abc;\nend\n", "ok"),
        ("block_marker", "function y = f(x)\n%{\ny = x;\n%}\nend\n", "ok"),
        ("dup_names", "function y = f(x)\ny = x;\nend\n"
                      "function y = f(x)\ny = x + 1;\nend\n", "ok"),
        ("recursive", "function y = f(x)\ny = f(x - 1);\nend\n", "ok"),
        ("huge_literal", "function y = f(x)\ny = x + 1e308;\nend\n", "ok"),
        ("nan_inf", "function y = f(x)\ny = x + Inf + NaN;\nend\n", "ok"),
        ("cell_lit", "function y = f(x)\ny = {x};\nend\n", "unmapped"),
        ("struct_lit", "function y = f(x)\ny = struct('a', x);\nend\n",
         "unmapped"),
        ("varargin", "function y = f(varargin)\ny = 1;\nend\n", "unmapped"),
        ("global", "function y = f(x)\nglobal g\ny = x;\nend\n", "ok"),
        ("try_catch", "function y = f(x)\ntry\ny = x;\ncatch\ny = 0;\nend\nend\n",
         "ok"),
        ("switch", "function y = f(x)\nswitch k\ncase 1\ny = x;\nend\nend\n", "ok"),
        ("nested_fn", "function y = f(x)\ny = g(x);\nfunction z = g(w)\n"
                      "z = w;\nend\nend\n", "ok"),
        ("nul_byte", "function y = f(x)\ny = x + 1;\x00\nend\n", "ok"),
        ("tabs", "function y = f(x)\n\ty\t=\tx\t+\t1;\nend\n", "ok"),
        ("line_cont", "function y = f(x)\ny = x + ...\n 1;\nend\n", "ok"),
        ("transpose_str", "function y = f(x)\ny = 'abc';\nend\n", "unmapped"),
        ("range_step3", "function y = f(n)\ny = (0:1/n:1)';\nend\n", "unmapped"),
        ("empty_name", "function y = (x)\ny = x;\nend\n", "ok"),
        ("huge_ident", "function y = f(x)\n%s = x;\nend\n" % ("a" * 5000),
         "ok"),
        ("deep_index", "function y = f(x)\ny = x(x(x(1)));\nend\n", "ok"),
    ]


def run_boundary():
    out = []
    for name, src, expect in boundary_cases():
        t0 = time.perf_counter()
        err = ""
        grade = "?"
        try:
            grade, ops, unm, hstate, dts, _m, _bad = convert(src)
        except Exception as exc:                 # noqa: BLE001
            err = "%s: %s" % (type(exc).__name__, exc)
        dt = (time.perf_counter() - t0) * 1000
        ok = (not err) and (expect == "ok" or grade in ("partial", "unmapped"))
        out.append({"case": name, "expect": expect, "grade": grade,
                    "error": err, "ms": round(dt, 2), "ok": bool(ok)})
    return out


# ── C 工程阶段（真发射器 + 真编译 + 真运行）─────────────────────
def _c_batch(name, mirs, workdir, env=None):
    """一批 MIR → 一个 C 工程 → gcc 编译 → 运行。返回 (built, compiled, ran, nums)。"""
    d = os.path.join(workdir, name)
    if os.path.isdir(d):
        import shutil
        shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d, exist_ok=True)
    mirp = os.path.join(d, "batch.mir")
    io.open(mirp, "w", encoding="utf-8", newline="\n").write("\n".join(mirs))
    t0 = time.perf_counter()
    r = subprocess.run([M2C, "build", "--mir", mirp, "--out",
                        os.path.join(d, "proj"), "--name", name],
                       cwd=ROOT, stdin=subprocess.DEVNULL, timeout=600,
                       stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
    t_m2c = time.perf_counter() - t0
    built = r.returncode == 0 and os.path.isfile(
        os.path.join(d, "proj", "src", "gen.c"))
    if not built:
        return {"built": False, "compiled": False, "ran": False,
                "m2c_s": round(t_m2c, 2), "gcc_s": 0.0, "lines": [],
                "vals": {}, "n": 0}
    exe = os.path.join(d, "app.exe")
    cc = ["gcc", "-std=c99", "-O1",
          "-I", os.path.join(ROOT, "c_runtime", "include"),
          "-I", os.path.join(d, "proj", "include"),
          os.path.join(d, "proj", "src", "gen.c"),
          os.path.join(d, "proj", "src", "main.c"),
          os.path.join(ROOT, "c_runtime", "src", "mlc_ops.c"),
          os.path.join(ROOT, "c_runtime", "src", "mlc_runtime.c"),
          "-lm", "-o", exe]
    t1 = time.perf_counter()
    r2 = subprocess.run(cc, cwd=ROOT, stdin=subprocess.DEVNULL,
                        timeout=900, stdout=subprocess.PIPE,
                        stderr=subprocess.PIPE)
    t_gcc = time.perf_counter() - t1
    compiled = r2.returncode == 0 and os.path.isfile(exe)
    lines = []
    ran = False
    if compiled:
        try:
            r3 = subprocess.run([exe], cwd=ROOT, stdin=subprocess.DEVNULL,
                                stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                timeout=120, env=env)
            lines = r3.stdout.decode("utf-8", "replace").splitlines()
            ran = r3.returncode == 0
        except (OSError, subprocess.SubprocessError):
            ran = False
    return {"built": True, "compiled": compiled, "ran": ran,
            "m2c_s": round(t_m2c, 2), "gcc_s": round(t_gcc, 2),
            "lines": lines, "vals": _parse_app(lines) if ran else {},
            "n": len(mirs)}


def _fnum(tok):
    """把一个 token 转成 float；转不了返回 None（**不吞异常、也不猜**）。

    ⚠ MinGW/UCRT 的 printf 把 NaN 打成 `-nan(ind)`、把 inf 打成 `inf`，
    `float()` 不认识前者 —— 整行会被当成"没有数值"，于是这条函数只能记跳过
    （R1344 实测：34 条本该对上的 NaN 全被丢掉）。
    """
    t = tok.strip().lower()
    if "nan" in t:                     # -nan(ind) / nan / 1.#qnan
        return float("nan")
    if t in ("inf", "+inf", "infinity"):
        return float("inf")
    if t in ("-inf", "-infinity"):
        return float("-inf")
    try:
        return float(tok)
    except ValueError:
        return None


def _parse_app(lines):
    """把 app 输出解析成 {函数名: [数]} —— 只取 `fN: a b c` 这种行。"""
    out = {}
    for ln in lines:
        ln = ln.strip()
        if ":" not in ln:
            continue
        name, rest = ln.split(":", 1)
        name = name.strip()
        vals = []
        for tok in rest.split():
            v = _fnum(tok)
            if v is not None:
                vals.append(v)
        if name.startswith("f") and vals:
            out[name] = vals
    return out


# ── 并发：同一批输入在 4 条线程里跑，结果必须逐条相同 ─────────────
def run_concurrency(n_per=400):
    srcs = [make_source(i, random.Random(1000 + i))[1] for i in range(n_per)]

    def _digest(sub):
        h = hashlib.sha256()
        for s in sub:
            g, ops, unm, hs, _dt, mir, _b = convert(s)
            h.update(("%s|%s|%s\n" % (g, sorted(ops.items()), hs)).encode("utf-8"))
        return h.hexdigest()

    serial = _digest(srcs)
    results = [None] * 4
    errs = []

    def work(k):
        try:
            results[k] = _digest(srcs[k::4])
        except Exception as exc:                 # noqa: BLE001
            errs.append("%s: %s" % (type(exc).__name__, exc))

    ths = [threading.Thread(target=work, args=(k,)) for k in range(4)]
    t0 = time.perf_counter()
    for t in ths:
        t.start()
    for t in ths:
        t.join()
    dt = time.perf_counter() - t0
    # 串行侧同样按 k :: 4 切，才能逐条比
    ser_parts = [_digest(srcs[k::4]) for k in range(4)]
    same = all(results[k] == ser_parts[k] for k in range(4) if results[k])
    return {"threads": 4, "per_thread": len(srcs) // 4, "serial": serial,
            "same": bool(same and not errs), "errors": errs[:3],
            "seconds": round(dt, 2)}


# ── 真实工程转换：仓库里的样例文件 ─────────────────────────────
REAL_FILES = (
    "translate/examples/numeric/col2sum.m",
    "translate/examples/kern/relu.m",
    "translate/examples/numeric/while_acc.m",
)


def run_real(workdir):
    """把一个真实样例文件走完整链：源码 → MIR → HIR → C 工程 → gcc → 运行。"""
    out = []
    for i, rel in enumerate(REAL_FILES):
        p = os.path.join(ROOT, rel)
        if not os.path.isfile(p):
            continue
        src = io.open(p, encoding="utf-8", errors="replace").read()
        t0 = time.perf_counter()
        mir, st = M.to_mir(src)
        ok, hs, bad = M.hir_gate(mir)
        mir2, passthru = M.hir_emit(mir)
        # HIR 正文：从 MIR 里取函数体（跳过 func:/arg:/ret: 与版本头）
        body = [l for l in mir.split("\n")
                if l.startswith(("op:", "const:", "setb:", "fill:", "if:",
                                 "else", "end", "while", "for:", "call:",
                                 "return", "break", "var:", "# src:"))]
        try:
            from translate import hir as _H
            hir_text, hir_mapped = _H.mir_to_hir("\n".join(body))
        except Exception as exc:                 # noqa: BLE001
            hir_text, hir_mapped = "<HIR 不可用：%s>" % exc, False
        t1 = time.perf_counter()
        rec = _c_batch("real%d" % i, [mir2], workdir)
        rec.update({"file": rel, "mir": mir, "hir_ok": bool(ok),
                    "hir_stats": hs, "hir_bad": [str(b)[:80] for b in bad[:2]],
                    "ops": st.get("ops"), "unmapped": st.get("unmapped"),
                    "passthru": len(passthru), "front_s": round(t1 - t0, 3),
                    "hir": hir_text, "hir_mapped": bool(hir_mapped),
                    "src": src})
        gen = os.path.join(workdir, "real%d" % i, "proj", "src", "gen.c")
        rec["c"] = (io.open(gen, encoding="utf-8", errors="replace").read()
                    if os.path.isfile(gen) else "")
        out.append(rec)
    return out


# ── 主流程 ────────────────────────────────────────────────────
def _profile_of(b, c_batch):
    """第 b 个起始批的 (scale, offset)——`--input-seed 0` 时恒为 (1,1)。"""
    if INPUT_SEED[0] <= 0:
        return 1.0, 1.0
    profs = _input_profiles()
    k = (INPUT_SEED[0] + b // c_batch) % len(profs)
    return profs[k]


def run(n, c_max, c_batch, workdir, progress=True):
    rng = random.Random(20261127)
    t_start = time.time()
    counts = {"full": 0, "partial": 0, "unmapped": 0}
    hir = {"same": 0, "passthrough": 0, "mismatch": 0, "n/a": 0, "error": 0}
    shape_stat = {}
    ops_total = {}
    unm_total = {}
    stage_time = [0.0, 0.0, 0.0, 0.0]
    samples = []
    mem = []
    try:
        import psutil
        proc = psutil.Process()
    except ImportError:
        proc = None
    t_prev = time.time()
    c_sources = []
    hbad_samples = []
    for i in range(n):
        name, src = make_source(i, rng)
        try:
            g, ops, unm, hs, dts, mir2, hbad = convert(src)
        except Exception as exc:                 # noqa: BLE001
            g, ops, unm, hs, dts, mir2, hbad = "error", {}, {}, "error", (0, 0, 0, 0), "", []
            if len(samples) < 20:
                samples.append({"idx": i, "shape": name,
                                "err": "%s: %s" % (type(exc).__name__, exc)})
        counts[g] = counts.get(g, 0) + 1
        hir[hs] = hir.get(hs, 0) + 1
        s = shape_stat.setdefault(name, {"n": 0, "full": 0, "partial": 0,
                                         "unmapped": 0, "hir_same": 0})
        s["n"] += 1
        s[g if g in ("full", "partial", "unmapped") else "unmapped"] += 1
        s["hir_same"] += 1 if hs == "same" else 0
        s["hir_mismatch"] = s.get("hir_mismatch", 0) + (1 if hs == "mismatch" else 0)
        for k, v in ops.items():
            ops_total[k] = ops_total.get(k, 0) + v
        for k, v in unm.items():
            unm_total[k] = unm_total.get(k, 0) + v
        for j in range(4):
            stage_time[j] += dts[j]
        if hs == "mismatch" and len(hbad_samples) < 5:
            hbad_samples.append({"shape": name,
                                 "why": str(hbad[0])[:160] if hbad else "",
                                 "src": src[:400]})
        if len(c_sources) < c_max and g == "full":
            c_sources.append(mir2)
        if proc is not None and (i + 1) % max(1, n // 40) == 0:
            mem.append({"i": i + 1, "rss_mb": round(proc.memory_info().rss / 1048576.0, 1),
                        "t": round(time.time() - t_start, 1)})
        if progress and (i + 1) % 100000 == 0:
            el = time.time() - t_start
            sys.stderr.write("  %d/%d  %.1fs  %.0f/s\n"
                             % (i + 1, n, el, (i + 1) / el))
    front_s = time.time() - t_start

    # C 阶段
    c_stat = {"batches": 0, "built": 0, "compiled": 0, "ran": 0,
              "functions": 0, "numeric_checked": 0, "numeric_ok": 0,
              "numeric_skipped": 0, "skip_reasons": {}, "per_shape": {},
              # 覆盖率封顶后要看的两件事（R1334）：
              #   shape_breadth：跑过多少种形状（题库宽不宽）
              #   input_patterns：输入有几种取值模式（题有多狠）
              "shape_breadth": 0, "input_patterns": 0,
              # 并行口径：jobs = 并行度，wall_s = 墙钟（串行时就是累计）
              "jobs": 1, "wall_s": 0.0, "profile_count": {},
              "input_patterns_seen": set(),
              "mismatch_samples": [],
              "gcc_s": 0.0, "m2c_s": 0.0}
    run_samples = []
    # **并行预跑**（R1340）：gcc 是瓶颈，一批 4~5 秒、50 批就是 4 分钟。
    # 先按 `--c-jobs` 并行把每批的 (build/compile/run) 跑完，再按原顺序消费结果 ——
    # 统计与对拍仍是串行累加，只有子进程并行（`_c_batch` 不共享状态，workdir 每批独立）。
    _pre = {}
    if C_JOBS[0] > 1 and c_sources:
        from concurrent.futures import ThreadPoolExecutor

        def _job(b):
            _ch = c_sources[b:b + c_batch]
            _sc, _of = _profile_of(b, c_batch)
            _e = dict(os.environ)
            _e["M2C_INPUT_SCALE"] = repr(_sc)
            _e["M2C_INPUT_OFFSET"] = repr(_of)
            return ("b%05d" % (b // c_batch),
                    _c_batch("b%05d" % (b // c_batch), _ch, workdir, env=_e))

        _t0 = time.perf_counter()
        with ThreadPoolExecutor(max_workers=C_JOBS[0]) as _ex:
            for _nm, _rec in _ex.map(_job, range(0, len(c_sources), c_batch)):
                _pre[_nm] = _rec
        c_stat["wall_s"] = round(time.perf_counter() - _t0, 1)
        print("C 并行：%d 批 × %d 进程 → %.1f s"
              % (len(_pre), C_JOBS[0], c_stat["wall_s"]))

    for b in range(0, len(c_sources), c_batch):
        chunk = c_sources[b:b + c_batch]
        # **输入分布**（R1335）：seed>0 时每个批换一组 (scale, offset)，
        # C 侧经环境变量、VM 侧经 run_all 参数 —— 两边同一个公式，才能对拍。
        if INPUT_SEED[0] > 0:
            # **五档分布**（R1338）：常规 / 负偏移 / 极小 / 极大 / 负数密集。
            # 只有"常规"档是舒服的，其余四档专门去撞除零、下溢、上溢、符号。
            # 档位从 `flow/input-profiles.json` 读（R1339）：加档只需改数据，不改代码。
            _profiles = _input_profiles()
            _k = (INPUT_SEED[0] + b // c_batch) % len(_profiles)
            _scale, _off = _profiles[_k]
        else:
            _scale, _off = 1.0, 1.0
        c_stat["input_patterns_seen"].add((_scale, _off))
        _pk = "%gx%+g" % (_scale, _off)
        c_stat.setdefault("profile_count", {})[_pk] = \
            c_stat.setdefault("profile_count", {}).get(_pk, 0) + len(chunk)
        _env = dict(os.environ)
        _env["M2C_INPUT_SCALE"] = repr(_scale)
        _env["M2C_INPUT_OFFSET"] = repr(_off)
        _bname = "b%05d" % (b // c_batch)
        rec = _pre.get(_bname) or _c_batch(_bname, chunk, workdir, env=_env)
        c_stat["batches"] += 1
        c_stat["functions"] += len(chunk)
        c_stat["built"] += 1 if rec["built"] else 0
        c_stat["compiled"] += 1 if rec["compiled"] else 0
        c_stat["ran"] += 1 if rec["ran"] else 0
        c_stat["gcc_s"] += rec["gcc_s"]
        c_stat["m2c_s"] += rec["m2c_s"]
        if rec["ran"] and len(run_samples) < 2:
            run_samples.append({"batch": b // c_batch,
                                "lines": rec["lines"][:8]})
        # **同一份 MIR 两种执行方式对拍**：Python 参考解释器 vs 编译后的 C。
        # 不驱动 / 解释器不支持的函数返回 None —— 如实计入 skipped，不算通过。
        if rec["ran"] and rec.get("vals"):
            try:
                import translate.mir_eval as E
                # 与 C 侧 main.c 同口径：无形状入参给 4 元向量（[1,2,3,4]）。
                # 无形状入参**交给 run_all 用同一公式生成**（`i*scale+offset`）：
                # 这里再传一个写死的 [1,2,3,4]，就会与 C 的 scale/offset 脱节
                # （R1335 实测：传了写死值，变异输入立刻出现 90 个假不一致）。
                exp = E.run_all(E.parse("\n".join(chunk)),
                                scale=_scale, offset=_off)
            except Exception:                 # noqa: BLE001
                exp = {}
            # **跳过要分桶**（R1325）：只报一个 skipped 总数，没法判断"值不值得修"。
            # 三桶：解释器不支持（该函数有 unmapped）/ 不可驱动（无形状或无返回）/
            # 参考值形态不对（拿到了但不是数组）。
            _unmapped, _two, _noshape, _noret = set(), set(), set(), set()
            for _ln in chunk:
                _cur = None
                _nargs = 0
                _shapeless = False
                for _l in _ln.split("\n"):
                    if _l.startswith("func:"):
                        _cur = _l[5:].strip()
                        _nargs, _shapeless = 0, False
                    elif _l.startswith("arg:") and _cur:
                        _nargs += 1
                        _p = _l.split(":")
                        if len(_p) < 4 or not _p[3]:
                            _shapeless = True
                    elif _l.startswith("unmapped:") and _cur:
                        _unmapped.add(_cur)
                    elif _l.startswith("ret:") and _cur:
                        _p = _l.split(":")
                        if len(_p) < 4 or not _p[3]:
                            _noret.add(_cur)
                    elif _l == "end" and _cur:
                        if _nargs >= 2:
                            _two.add(_cur)
                        if _shapeless:
                            _noshape.add(_cur)
                        _cur = None

            def _shape_of(fn):
                """`f123` → 形状名（`SHAPES[idx % len]`）—— 覆盖率要能按形状分档。"""
                try:
                    idx = int(fn.lstrip("f"))
                except ValueError:
                    return "?"
                return SHAPES[idx % len(SHAPES)][0]

            def _bump(fn, key):
                ps = c_stat["per_shape"]
                d0 = ps.setdefault(_shape_of(fn), {"checked": 0, "skipped": 0})
                d0[key] += 1

            def _skip(fn, why):
                c_stat["numeric_skipped"] += 1
                c_stat["skip_reasons"][why] = \
                    c_stat["skip_reasons"].get(why, 0) + 1
                _bump(fn, "skipped")

            for fn, got in rec["vals"].items():
                want = exp.get(fn)
                if not want:
                    # **子因**（R1326）：双参 / 无形状注解 / 其它 —— 三种行动项不同。
                    if fn in _unmapped:
                        _skip(fn, "vm_unsupported")
                    elif fn in _noret:
                        # **返回形状未声明**才是主因（drivable 因此判否）——
                        # 行动项是"给语料补 `% @m2c shape y`"，不是"支持双参"。
                        _skip(fn, "vm_no_ret_shape")
                    elif fn in _two:
                        _skip(fn, "vm_two_arg")
                    elif fn in _noshape:
                        _skip(fn, "vm_no_shape")
                    else:
                        _skip(fn, "vm_undrivable")
                    continue          # ⚠ 少了这句会**重复计数**（R1326 实测 1776→3552）
                arr = want[0] if isinstance(want, list) else want
                data = getattr(arr, "data", None)
                if data is None:
                    _skip(fn, "vm_no_array")
                    continue
                c_stat["numeric_checked"] += 1
                _bump(fn, "checked")
                def _same(a, b):
                    # **非数也要按"两边是不是同一个非数"比**（R1344）：
                    #   NaN == NaN（定义域外两边都算不出数）
                    #   -inf == -inf（log(0)）/ inf == inf（exp 溢出）
                    # 早先只做 `abs(a-b) <= tol`：inf-inf = nan ⇒ 永远判不一致。
                    if a != a or b != b:
                        return (a != a) and (b != b)
                    if a in (float("inf"), float("-inf")) or \
                            b in (float("inf"), float("-inf")):
                        return a == b
                    return abs(a - b) <= 1e-9 * max(1.0, abs(a))

                ok = (len(data) == len(got)
                      and all(_same(a, b) for a, b in zip(data, got)))
                if ok:
                    c_stat["numeric_ok"] += 1
                elif len(c_stat["mismatch_samples"]) < 3:
                    c_stat["mismatch_samples"].append(
                        {"fn": fn, "vm": [round(x, 6) for x in data[:6]],
                         "c": [round(x, 6) for x in got[:6]]})
    # 广度/难度（R1334）：覆盖率 100% 之后，"多少种形状 × 几种输入"才是信息量。
    c_stat["jobs"] = C_JOBS[0]
    if not c_stat.get("wall_s"):
        c_stat["wall_s"] = round(c_stat.get("gcc_s", 0.0), 1)
    c_stat["shape_breadth"] = len(c_stat.get("per_shape") or {})
    # 输入模式：main.c 的默认是 `a[i]=i+1`（1..4），harness 不喂夹具 ⇒ 只有 1 种。
    # 这不是"忘了"，是**当前的口径**；写出来才知道下一轮该往哪使劲。
    c_stat["input_patterns"] = len(c_stat.pop("input_patterns_seen", set()) or {1})
    c_stat["gcc_s"] = round(c_stat["gcc_s"], 1)
    c_stat["m2c_s"] = round(c_stat["m2c_s"], 1)

    # 在册算子 vs 本次触达：**现算**（不靠事后脚本）。
    # 缺的两个 op 有两种可能：前端没有产者，或本次语料没覆盖到 —— 报告里分开说。
    try:
        import re as _re
        _src = io.open(os.path.join(ROOT, "translate", "operators.py"),
                       encoding="utf-8").read()
        _reg = sorted(set(_re.findall(r"OP-[A-Z0-9_]+", _src)))
    except (IOError, OSError):
        _reg = []
    _miss = [o for o in _reg if o not in ops_total]
    try:
        from translate.operators import NO_FRONTEND_PRODUCER as _NFP
    except ImportError:
        _NFP = ()

    return {
        "n": n, "front_s": round(front_s, 1),
        "rate": round(n / front_s, 0) if front_s else 0,
        "counts": counts, "hir": hir,
        "shapes": shape_stat,
        "ops": dict(sorted(ops_total.items(), key=lambda x: -x[1])),
        "op_kinds": len(ops_total),
        "ops_registered": len(_reg),
        "ops_missing": _miss,
        # 两档必须分开：**没有产者**（前端永远产不出）与**本次语料没覆盖到**
        # 是两件事，混在一起会让"补语料"看起来像"补实现"。
        "ops_no_producer": [o for o in _miss if o in _NFP],
        "ops_uncovered": [o for o in _miss if o not in _NFP],
        "unmapped_kinds": dict(sorted(unm_total.items(), key=lambda x: -x[1])),
        "stage_s": {"lower_s": round(stage_time[0], 1),
                    "hir_s": round(stage_time[1], 1),
                    "emit_s": round(stage_time[2], 1),
                    "total_s": round(stage_time[3], 1)},
        "stage_runs": {s: n for s in STAGES},
        "samples": samples, "hir_bad_samples": hbad_samples,
        "memory": mem,
        "c": c_stat, "c_samples": run_samples,
    }


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--n", type=int, default=1000000)
    ap.add_argument("--c-max", type=int, default=20000)
    ap.add_argument("--c-batch", type=int, default=400)
    ap.add_argument("--deep", action="store_true",
                    help="深度预设：n=100 万 / C 抽样 10 万 / 并行自动 / 五档输入")
    ap.add_argument("--tag", default="",
                    help="这次跑的版本标记（写进趋势历史）")
    ap.add_argument("--c-jobs", type=int, default=1,
                    help="C 阶段并行进程数（gcc 是瓶颈，4 通常最快）")
    ap.add_argument("--input-seed", type=int, default=0,
                    help=">0 时每批换一组输入分布（scale/offset），C 与 VM 同参数")
    ap.add_argument("--only", default="")
    ap.add_argument("--json", default=os.path.join(ROOT, "flow",
                                                   "stress-fullflow.json"))
    ap.add_argument("--html", default=os.path.join(ROOT, "flow",
                                                   "fullflow-stress.html"))
    ap.add_argument("--record", action="store_true",
                    help="跑完把这一刻的状态写进 flow/status-history.jsonl")
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    # ⚠ 不能用 `or 1`：用户传 0 表示"自动"，而 `0 or 1` 会把 0 变成 1
    # （R1342 实测：`--c-jobs 0` 静默变成串行，整跑 884 s 而不是 174 s）。
    # **深度预设**（R1343）：一个参数把"广度 + 难度 + 并行"都拉满，
    # 免得每次手敲四个参数（也免得漏掉 --input-seed，那是难度的来源）。
    if ns.deep:
        # n 不动：默认已经是 100 万，显式给小 n 的人（想快点看一眼）要尊重他。
        ns.c_max = max(int(ns.c_max), 100000)
        ns.c_jobs = 0
        ns.input_seed = max(int(ns.input_seed), 1)
        print("深度预设：c-max=%d jobs=auto seed=%d（n 由 --n 决定）"
              % (ns.c_max, ns.input_seed))
    # ⚠ 必须在 `--deep` 之后读：预设会把 seed 从 0 改成 1，早读一步就白改
    # （R1343 实测：深度跑本该五档输入，实际只跑了 1 档）。
    INPUT_SEED[0] = int(getattr(ns, "input_seed", 0) or 0)
    _jobs = int(getattr(ns, "c_jobs", 1))
    if _jobs <= 0:                       # 0 = 自动：核数的 1/2，最多 8
        _jobs = min(8, max(1, (os.cpu_count() or 4) // 2))
    C_JOBS[0] = _jobs
    # **tag 默认带提交号**（R1342）：手写容易忘，忘了趋势里就没有标记。
    _t = (getattr(ns, "tag", "") or "").strip()
    try:
        _head = subprocess.run(["git", "rev-parse", "--short", "HEAD"], cwd=ROOT,
                               stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                               stderr=subprocess.DEVNULL, timeout=20
                               ).stdout.decode().strip()
    except (OSError, subprocess.SubprocessError):
        _head = ""
    TAG[0] = ("%s %s" % (_head, _t)).strip() if _head else _t
    if ns.selftest:
        return _selftest()
    # **工作目录放临时区，跑完自清**（R1306）：放在仓内 `_stress/` 时，
    # 50 个工程 + 二进制会留在树里 —— 上一轮就因此把 50 MB 带进了 git。
    import tempfile
    work = tempfile.mkdtemp(prefix="malabc_stress_")
    data = {"ts": time.strftime("%Y-%m-%d %H:%M:%S"),
            "env": {"python": sys.version.split()[0],
                    "gcc": _gcc_version(), "m2c": os.path.isfile(M2C)}}
    data["boundary"] = run_boundary()
    data["concurrency"] = run_concurrency()
    data["real"] = run_real(work)
    data["big"] = run(ns.n, ns.c_max, ns.c_batch, work)
    io.open(ns.json, "w", encoding="utf-8", newline="\n").write(
        json.dumps(data, ensure_ascii=False, indent=1))
    print("json -> %s" % ns.json)
    from stress_report import write_html
    write_html(data, ns.html)
    print("html -> %s" % ns.html)
    # 收尾：临时工程目录一律删掉（保留会随提交进仓库）
    import shutil
    shutil.rmtree(work, ignore_errors=True)
    # **压测自己的历史**（R1337）：报告要能回答"比上次好了还是差了"。
    # 只在 `--record`（正式跑）时追加：小跑（门禁里的 50k/20k）如果也写进来，
    # 趋势就是拿 50k 比 1M —— 那种"下降"是假的（R1337 实测踩到）。
    try:
        _b = data.get("big") or {}
        _c = _b.get("c") or {}
        _h = _b.get("hir") or {}
        _n = int(_b.get("n") or 0)
        _ck = int(_c.get("numeric_checked") or 0)
        _rec = {
            "ts": data.get("ts", ""),
            "n": _n,
            "rate": _b.get("rate", 0),
            "full": (_b.get("counts") or {}).get("full", 0),
            "hir_same": _h.get("same", 0),
            "hir_mismatch": _h.get("mismatch", 0),
            "c_compiled": _c.get("compiled", 0),
            "c_batches": _c.get("batches", 0),
            "vm_ok": _c.get("numeric_ok", 0),
            "vm_checked": _ck,
            "cov": round(100.0 * _ck / max(1, _ck + int(_c.get("numeric_skipped") or 0)), 2),
            "shapes": _c.get("shape_breadth", 0),
            "patterns": _c.get("input_patterns", 0),
            "jobs": C_JOBS[0],
            "tag": TAG[0],
        }
        if ns.record:
            _hp = os.path.join(ROOT, "flow", "stress-history.jsonl")
            io.open(_hp, "a", encoding="utf-8", newline="\n").write(
                json.dumps(_rec, ensure_ascii=False) + "\n")
    except (OSError, ValueError) as _exc:
        print("stress-history 没写成（%s）" % type(_exc).__name__)

    if ns.record:
        # 压测读数进历史：曲线要有人写，否则永远只有"这一次"。
        try:
            import project_status as _PS
            _st = _PS.build()
            _added, _lines = _PS.record(_st)
            print("status-history: %s（%d 行）"
                  % ("已追加" if _added else "无变化未追加", _lines))
        except Exception as _exc:              # noqa: BLE001
            print("status-history 跳过（%s: %s）"
                  % (type(_exc).__name__, _exc))
        # **顺手刷新上下文/控制台**（R1338）：记录完不刷新，看板就停在上一轮。
        # 只刷这两样（毫秒级）；不跑门禁 —— 那是 check_all 的事。
        for _tool in ("context_digest.py", "dashboard.py"):
            _p = os.path.join(ROOT, "tools", _tool)
            if not os.path.isfile(_p):
                continue
            try:
                subprocess.run([sys.executable, _p], cwd=ROOT,
                               stdin=subprocess.DEVNULL,
                               stdout=subprocess.DEVNULL,
                               stderr=subprocess.DEVNULL, timeout=180)
            except (OSError, subprocess.SubprocessError) as _exc:
                # **不许静默**（ANE 第七条）：刷新失败要说出来，否则看板停在旧数据没人知道。
                print("  %s 没刷成（%s）" % (_tool, type(_exc).__name__))
        print("context/dashboard: 已刷新")
    return 0


def _gcc_version():
    try:
        r = subprocess.run(["gcc", "--version"], stdin=subprocess.DEVNULL,
                           stdout=subprocess.PIPE,
                           stderr=subprocess.DEVNULL, timeout=20)
        return r.stdout.decode("utf-8", "replace").splitlines()[0]
    except (OSError, subprocess.SubprocessError):
        return "n/a"


def _selftest():
    """两向：好样本必须 full/same，坏样本必须 partial/unmapped。"""
    bad = good = 0
    g, ops, unm, hs, _dt, _m, _b = convert(_f("s1", "y = x + 1;"))
    if g == "full" and hs == "same":
        good += 1
    else:
        bad += 1
        print("  [selftest] 标量加法应 full/same，实得 %s/%s" % (g, hs))
    g2, _o, _u, _h, _d, _m, _b2 = convert(_f("s2", "y = {x};"))
    if g2 != "full":
        good += 1
    else:
        bad += 1
        print("  [selftest] cell 字面量却被判 full")
    # 边界：空输入必须不崩
    try:
        convert("")
        good += 1
    except Exception as exc:                     # noqa: BLE001
        bad += 1
        print("  [selftest] 空输入抛异常：%s" % exc)
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
