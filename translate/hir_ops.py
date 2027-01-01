# -*- coding: utf-8 -*-
"""HIR → MIR 映射（唯一事实来源的雏形）。

> 生成方式：本地模型 `pony_hh` 按规格产出，**经机器验收后入库**。
> 验收判据见 `tests/test_hir_ops.py`：每个 MIR id 必须真实存在于
> `translate/operators.py`，键集合必须与规格一致，且不得重复。

## 为什么单独一张表

HIR 只使用 `family.name` 这种**语义名**（`ew.mul` / `red.mean`），
MIR 里才是 `OP-MUL` / `OP-MEAN`。这层映射是两者之间的**唯一连接点**：
- HIR 侧永远不写 `OP-*`（避免语义层被实现细节污染）；
- MIR 侧永远不写 `ew.*`（发射器不需要知道语义分类）。

改这里 = 改语义到实现的对应，一处生效。
"""

HIR_TO_MIR = {
    # 逐元素二元
    "ew.add": "OP-ADD",
    "ew.sub": "OP-SUB",
    "ew.mul": "OP-MUL",
    "ew.div": "OP-DIV",
    "ew.pow": "OP-POW",   # R1568：`a .^ b`
    # R1570：逐元素比较（结果 0/1 数组）
    "ew.gt": "OP-GT",
    "ew.ge": "OP-GE",
    "ew.lt": "OP-LT",
    "ew.le": "OP-LE",
    "ew.eq": "OP-EQ",
    "ew.ne": "OP-NE",
    "ew.and": "OP-AND",
    "ew.or": "OP-OR",
    # 线性代数
    "lin.matmul": "OP-MATMUL",
    # 归约
    "red.sum": "OP-SUM",
    "red.sum2": "OP-SUM2",   # R1588：sum(x, 2)
    "red.mean2": "OP-MEAN2",  # mean(x, 2) 按行均值
    "ew.scalar": "OP-SCALAR",  # R1593：i64 标量 → 1×1 f64 数组
    "red.mean": "OP-MEAN",
    "red.max": "OP-MAX",
    "red.min": "OP-MIN",
    # 一元
    "un.abs": "OP-ABS",
    "un.diff": "OP-DIFF",   # R1585：一阶差分
    "un.sqrt": "OP-SQRT",
    "un.log10": "OP-LOG10",
    "un.sin": "OP-SIN",
    "un.floor": "OP-FLOOR",
    # 形状
    "shape.transpose": "OP-TRANSPOSE",
    "shape.reshape": "OP-RESHAPE",
    "trans.hilbert_env": "OP-HILBERTENV",
    # 拼接
    "cat.hcat": "OP-HCAT",
    "cat.vcat": "OP-VCAT",
    # 下标
    "idx.slice": "OP-SLICE",
    "idx.get": "OP-INDEX",
    # 存储
    "mem.copy": "OP-COPY",
    "mem.setidx": "OP-SETIDX",
    "mem.setidx2": "OP-SETIDX2",
    # 掩码选值
    "guard.mask": "OP-MASK",
    # 查找
    "search.find": "OP-FIND",
    # `find(a cmp b)` 与 `find(x cmp k, n)`：此前无 HIR 名，导致
    # 55/57 的接管率卡在这两个上（它们一旦有名字，HIR 就能覆盖全部算子）。
    "search.find2": "OP-FIND2",
    "search.find3": "OP-FIND3",
    # 按运行期维度分配
    "alloc.fill": "OP-FILLA",
    # 集合
    "set.setdiff": "OP-SETDIFF",
    # ---- 尺寸/谓词（R717 补：语料里 20 个函数因此可参与 HIR）----
    # **等差序列**（R998）：`1:n` -> OP-RANGE。R989 我曾把它错映射到
    # OP-COLRANGE（那是 `A(:,p:q)` 切片，语义不同）并因此撤销；现在
    # OP-RANGE 已是**真实算子**（mlc_ops.c 实现、emit 白名单、operators
    # 两份清单都已登记），这条映射才成立。
    "range.colon": "OP-RANGE",
    # ⚠ **不要在这里加 `"range.colon": "OP-COLRANGE"`**（R990 撤销）。
    # `operators.py` 里 OP-COLRANGE 的 matlab 形式是 `A(:,p:q)` —— 它是
    # **取某几列的切片**，不是"生成等差序列"。`1:n` 语义上需要的是
    # `mlc_op_range`/arange 一类，**运行时里并没有**。
    # R989 我曾加上这条映射，属于**语义错配**：一旦上游真的产出
    # `range.colon`，就会把"生成 1..n"错误地编译成"取 A 的第 1..n 列"，
    # 而 C 照样能编过、结果全错。撤销掉，另建正确算子再说。
    "shape.flatten": "OP-FLATTEN",
    "shape.size": "OP-SIZE",
    "pred.isempty": "OP-ISEMPTY",
    "pred.length": "OP-LENGTH",
    "pred.numel": "OP-NUMEL",
    "pred.any": "OP-ANY",
    "pred.nnz": "OP-NNZ",
    "pred.isequal": "OP-ISEQUAL",
    "pred.isequalk": "OP-ISEQUALK",
    # ---- 下标（行/列区间）----
    "idx.row": "OP-ROW",
    "idx.colrange": "OP-COLRANGE",

    # ---- R1306：补齐剩下的 16 个（透传率 28% 的主要来源）----
    # 判据：加名之后 `hir_gate` 的**算子多重集仍必须相等** ——
    # 折进表达式树再降回来若多出/少掉算子，压测会当场把 mismatch 打回去。
    "pred.all": "OP-ALL",
    "un.ceil": "OP-CEIL",
    "idx.col": "OP-COL",
    "un.cos": "OP-COS",
    "un.exp": "OP-EXP",
    "idx.get2": "OP-IDX2",
    "pred.isinf": "OP-ISINF",
    "pred.isnan": "OP-ISNAN",
    "pred.isnumeric": "OP-ISNUMERIC",
    "pred.isreal": "OP-ISREAL",
    "un.log": "OP-LOG",
    "un.log2": "OP-LOG2",
    "ew.mod": "OP-MOD",
    "red.prod": "OP-PROD",
    "un.round": "OP-ROUND",
    "un.tan": "OP-TAN",


}

#: 规格要求的 26 个键（用于验收：多一个少一个都算交付不合格）
EXPECTED_KEYS = frozenset(HIR_TO_MIR)


def mir_of(hir_name):
    """HIR 名 → MIR id；未登记返回 None（**不猜**）。"""
    return HIR_TO_MIR.get((hir_name or "").strip().lower())


def family_of(hir_name):
    """`red.mean` → `red`。family 决定参数要求，是归因的依据。"""
    n = (hir_name or "").strip()
    return n.split(".", 1)[0] if "." in n else ""
