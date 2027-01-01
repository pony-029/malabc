/*
 * mlc_ops.h —— MATLAB 算子目录的 C 落点（R432 / P0；R12 扩充）。
 *
 * 每个函数对应 `translate/operators.py` 里的一个算子 ID：
 *   OP-ADD / OP-SUB / OP-MUL / OP-DIV   -> 元素级四则（支持标量广播）
 *   OP-SUM / OP-MEAN / OP-MAX / OP-MIN  -> 全归约
 *   OP-INDEX                            -> MATLAB 1-based -> C 0-based
 *   OP-TRANSPOSE / OP-MATMUL            -> 暂未实现，返回 MLC_UNIMPLEMENTED
 *
 * 约定：`out` 由调用方用 `mlc_array_init` 初始化好 dtype/形状；
 * 算子只填数据，不接管所有权，也不重新分配。
 * 空输入：四则/归约返回 MLC_ERR（**不返回一个看起来对的 0/NaN**）。
 */
#ifndef MLC_OPS_H
#define MLC_OPS_H

#include "mlc.h"

/* **可选：目标符号重映射**（R1054）。
 *
 * 定义 `M2C_USE_SYMBOL_MAP` 后，本头会包含由 tools/gen_symbol_map.py 生成的
 * `m2c_symbols.h`（内容形如 `#define mlc_op_sum hw_dsp_sum`）。于是生成器
 * 一行不改，仅靠编译开关就能把调用点指向公司库或私有指令集实现。
 *
 * 为什么用显式开关、而不是 `__has_include`：
 * 后者会让「碰巧存在一个同名头文件」**静默改变语义** —— 那正是最难查的一类
 * 问题（换个编译目录，行为就变了）。这个开关必须被人明确打开。
 */
#ifdef M2C_USE_SYMBOL_MAP
#include "m2c_symbols.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

mlc_status mlc_op_add(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_sub(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_mul(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_div(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_pow(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_gt(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_ge(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_lt(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_le(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_eq(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_ne(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_diff(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_and(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_or(const mlc_array *a, const mlc_array *b, mlc_array *out);

mlc_status mlc_op_sum2(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_mean2(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_reshape(const mlc_array *a, int64_t rows, int64_t cols, mlc_array *out);
mlc_status mlc_op_hilbertenv(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_scalar(int64_t v, mlc_array *out);
int mlc_cond_cmp(const mlc_array *a, int cmp, double k);
int mlc_cond_cmp_arr(const mlc_array *a, const mlc_array *b, int cmp);
mlc_status mlc_op_sum(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_mean(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_max(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_min(const mlc_array *a, mlc_array *out);

/* 切片 `x(from:to)`：1-based **闭区间**，仅 1-D。
   二维的 `x(1:2)` 在 MATLAB 里是**线性索引**（列优先），语义不同，
   所以这里明确拒绝 2-D —— 不猜。 */
/* 水平拼接 `[a b]`（1-D：结果长度 = 两者之和）。
 * 只支持 1-D：`[a;b]` 是**竖直**拼接，语义完全不同，不做隐式猜测。 */
mlc_status mlc_op_hcat(const mlc_array *a, const mlc_array *b, mlc_array *out);

mlc_status mlc_op_slice(const mlc_array *a, int64_t from, int64_t to,
                        mlc_array *out);

/* `A(:)`：按**列优先**展平成 1-D（MATLAB 的线性索引顺序）。
   与"按内存顺序 memcpy"不同 —— 行主序存储时必须换序。 */
mlc_status mlc_op_flatten(const mlc_array *a, mlc_array *out);

/* `x(x >k)`：取出满足条件的元素并**压实**。
   结果长度是**数据相关**的，所以 out 必须由调用方按声明的长度初始化；
   实际命中数与 out 长度不符时返回 MLC_ERR（不截断、不补零）。 */
mlc_status mlc_op_mask(const mlc_array *a, int cmp, double k,
                       mlc_array *out);

/* `x(x >k)` 的**动态形状**版本：长度由数据决定，算子自己分配 `out`。
   这是 ABI "算子只填数据、不重新分配" 的**唯一例外**，理由：
   长度是数据相关的，调用方无法预先给出正确形状。
   所有权：成功时 `out` 由调用方 `mlc_array_free`。 */
mlc_status mlc_op_mask_alloc(const mlc_array *a, int cmp, double k,
                             mlc_array *out);

/* `find(x >k)`：返回满足条件的**1-based 下标**（长度数据相关 -> 由本函数分配）。
   与 mlc_op_mask 一样是 ABI 的分配例外；所有权转交调用方。 */
mlc_status mlc_op_find_alloc(const mlc_array *a, int cmp, double k,
                             mlc_array *out);

/* y(i) = v：把 a 的第 i 个元素（1-based）写成 v[0]。
 * 就地修改 a —— 它是**目标数组**，不是新分配的产物。 */
mlc_status mlc_op_setidx(mlc_array *a, const mlc_array *v, int64_t i);

/* y = A(i,:)：取第 i 行（1-based）。按 strides 拷，不假设存储顺序。 */
mlc_status mlc_op_row(const mlc_array *a, int64_t row, mlc_array *out);

/* colrange(a, lo, hi)：列区间；hi < 0 表示 `end`。 */
mlc_status mlc_op_colrange(const mlc_array *a, int64_t lo,
                           int64_t hi, mlc_array *out);

/* `find(x cmp k, n)`：命中下标的前 n 个（n <= 0 视为不限）。 */
mlc_status mlc_op_find_n(const mlc_array *a, int cmp, double k,
                         int64_t n, mlc_array *out);

/* `find(a cmp b)`：逐元素比较两个等长数组，返回 1-based 命中下标。 */
mlc_status mlc_op_find_masked(const mlc_array *a, const mlc_array *b,
                              int cmp, mlc_array *out);

/* `isequal(a,b)`：同形且逐元素相等 -> 1，否则 0（恒 1x1）。 */
mlc_status mlc_op_isequal(const mlc_array *a, const mlc_array *b,
                          mlc_array *out);

/* `isequal(a,k)`：a 必须是 1x1 且等于 k。 */
mlc_status mlc_op_isequal_k(const mlc_array *a, double k,
                            mlc_array *out);

/* ---- Q15 定点（饱和 + 就近舍入） ----------------------------------
 * 整数域 [-32768, 32767]，frac_bits = 15。溢出**饱和**，不环绕。
 * 这两个算子让 `dtypes.fixed_point` 从"声明"变成"可执行的语义"。 */
#define MLC_Q15_BITS   16
#define MLC_Q15_FRAC   15
#define MLC_Q15_MAX    32767
#define MLC_Q15_MIN    (-32768)

mlc_status mlc_op_q15_add(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_q15_sub(const mlc_array *a, const mlc_array *b, mlc_array *out);

/* 边界转换：外部 f64 -> Q15 定标整数，以及反向。
 * Q15 只能表示 [-1, 1)：超界**饱和**（这是定义，不是缺陷）。 */
mlc_status mlc_op_q15_from_f64(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_q15_to_f64(const mlc_array *a, mlc_array *out);

/* 定点归约：形状规则与 f64 版一致（沿第一个非单例维），写回前饱和。 */
mlc_status mlc_op_q15_sum(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_q15_mean(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_q15_max(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_q15_min(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_q15_mul(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_q15_div(const mlc_array *a, const mlc_array *b, mlc_array *out);
int64_t mlc_q15_sat(int64_t v);

/* 1x1 谓词：any/all/nnz/isreal/isnumeric（结果恒 1x1）。 */
mlc_status mlc_op_any(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_all(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_nnz(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_isreal(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_isnumeric(const mlc_array *a, mlc_array *out);

/* 逐元素标量函数：sqrt/abs/exp/log（输出形状与输入相同）。 */
mlc_status mlc_op_sqrt(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_abs(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_exp(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_log(const mlc_array *a, mlc_array *out);

mlc_status mlc_op_sin(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_cos(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_tan(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_floor(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_ceil(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_round(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_log2(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_log10(const mlc_array *a, mlc_array *out);

/* col(a, j)：取第 j 列（1 起），输出一维、长度 = 行数。 */
mlc_status mlc_op_col(const mlc_array *a, int64_t j,
                      mlc_array *out);

/* size(x, dim)：第 dim 维的长度，写进 1x1 输出（dim 从 1 起）。 */
mlc_status mlc_op_size_dim(const mlc_array *a, int64_t dim,
                           mlc_array *out);

/* numel(x) / length(x)：标量结果写进 1x1 输出。 */
mlc_status mlc_op_numel(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_length(const mlc_array *a, mlc_array *out);

/* isempty(x)：空数组返回 1，否则 0（输出必须是 1x1）。 */
mlc_status mlc_op_isempty(const mlc_array *a, mlc_array *out);

mlc_status mlc_op_setidx2(mlc_array *a, int64_t row, int64_t col,
                            const mlc_array *v);
mlc_status mlc_op_idx2(const mlc_array *a, int64_t row, int64_t col,
                       mlc_array *out);
mlc_status mlc_op_fill_alloc(int64_t rows, int64_t cols, double value,
                            mlc_array *out);
mlc_status mlc_op_range(const mlc_array *alo, const mlc_array *ahi,
                        mlc_array *out);
mlc_status mlc_op_setdiff_alloc(const mlc_array *a, const mlc_array *b,
                                  mlc_array *out);
mlc_status mlc_op_copy(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_size_all(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_vcat_alloc(const mlc_array *a, const mlc_array *b,
                             mlc_array *out);
mlc_status mlc_op_isinf(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_isnan(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_prod(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_mod(const mlc_array *a, const mlc_array *b, mlc_array *out);
mlc_status mlc_op_index(const mlc_array *a, int64_t matlab_index,
                        mlc_array *out);
mlc_status mlc_op_transpose(const mlc_array *a, mlc_array *out);
mlc_status mlc_op_matmul(const mlc_array *a, const mlc_array *b,
                         mlc_array *out);

#ifdef __cplusplus
}
#endif

#endif /* MLC_OPS_H */
