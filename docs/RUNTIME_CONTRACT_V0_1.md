
> **范围更正（R1594 设计）：v0.1 只是数值 Value Kernel 原型契约，不是解析/执行 MATLAB 代码的完整语言运行时；完整目标见 `docs/RUNTIME_CONTRACT_V0_2.md` 与 `docs/RUST_LANGUAGE_RUNTIME_DESIGN.md`。**
# Runtime-Contract v0.1（matlabc-rt）

## 1. 值模型
- `MdArray { dtype, shape, strides, data: Arc<Vec<f64>> }`：列主序（column-major），`strides[0]=1`；1-D/2-D 为主契约（VLA 暂不进主契约）。
- `DType = F64 | F32 | I64 | I32 | U32 | Bool`；MVP 实际数值存储 f64+显式 dtype 元数据，运算按 promotion 规则（F64 > F32 > I64 > I32 > U32 > Bool）并做 cast；f32 在 cast 时按 IEEE 舍入，整数截断。
- NaN/Inf/-0.0 保持 IEEE 语义；比较返回 Bool 0/1 数组；空数组（numel=0）合法。

## 2. 索引/形状/广播
- 对外 1-based：`get1(&[i,j])`、`get_linear1(k)`、`get_linear_i64(k)`；越界返回 `MatlabError::IndexOutOfBounds`，绝不 UB/静默截断。
- `end`/`A(:,end)` 由前端/生成器折算为 1-based 长度；`slice_linear(start,end)` 闭区间校验；`flatten()` 列主序。
- 广播：右对齐 trailing dimensions，维度为 1 可广播；不可广播返回 `ShapeMismatch`；标量即 1×1。

## 3. 错误/副作用/COW
- 统一 `enum MatlabError { ShapeMismatch, IndexOutOfBounds, Undefined, TypeError, Unsupported, Infra }`；所有 fallible API 返回 `MResult<T>`；生成代码用 `?` 传播，禁止静默 except/skip。
- 运行时策略默认 strict；release 可配置但不得默认关闭边界检查。
- COW：`md.clone()` 共享 `Arc`；写 (`set_linear1`) 用 `Arc::make_mut` 隔离别名；测试验证 alias 不变。
- 副作用（IO/环境/快照/receipt）必须显式 API；不允许隐藏缓存/宏绕过。

## 4. ABI / FFI / 内存与后续
- `#[repr(C)]` 只用于 C FFI 薄边界；Rust 内部类型不暴露裸布局；varargin/cell/struct 在 MVP 显式拒绝/跳过，不硬糊。
- 确定性 allocator/arena、探针/轨迹、Miri/ASan/UBSan 属 S4 前评审项；本仓库目前只保证 safe Rust + 零第三方依赖。
- 版本：`matlabc-rt 0.1.0`；回归判据：cargo test（14 红队用例）+ 生成工程 truth tests（绑定 corpus_fp）。
