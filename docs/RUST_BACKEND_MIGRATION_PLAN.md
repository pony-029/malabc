> **定位更正（最高优先级）**：当前 `rust/matlabc-rt 0.1.0` 为数值 Kernel 原型，不是解析并执行 MATLAB 代码的完整语言运行时；完整运行时方案见 `docs/RUST_LANGUAGE_RUNTIME_DESIGN.md`、`docs/RUNTIME_CONTRACT_V0_2.md`、`flow/fullscale_r1594/rust_language_runtime_plan.html`（L0–L8）。

# Rust 后端迁移方案与实施计划（S0–S4）

## 战略
Matlabc = MATLAB 语义原点 + 统一 MIR/HIR + 可切换后端（Python VM / C 遗留 / Rust 主线）+ `matlabc-rt` + Rust 工程生成器。
- **语义上收、运行时下移**：动态维度、广播、1-based/end、切片、类型提升、错误语义由 `matlabc-rt` 承载；生成 Rust 只表达显式数据流/控制流。
- **三端同源**：Python VM=Oracle；C 冻结为遗留/嵌入式参考，只修致命安全与回归；Rust 为新增功能主线。三端共用同一 MIR 与语料真值，mismatch=0 才绿。
- **不丢资产**：现有 C2 3180/3180、全量 check_all 55/55、corpus_fp、KNOWN_LIMITS、红队与轮次账本全部保留。

## 目标架构（语义三明治）
```text
MATLAB 源码
  -> AST / 前端解析
  -> MIR / HIR / UC（形状/类型/符号/ABI/副作用）
  -> Runtime-Contract（matlabc-rt：MdArray/列主序/1-based/end/广播/Result/COW）
       ├─ Python VM（truth oracle / 快速语义对拍）
       ├─ C 后端（遗留/嵌入式参考；已冻结扩展）
       └─ Rust 主线（matlabc-rt + Rust 工程生成器 -> Cargo 工程）
  -> 门禁 / 红蓝对抗 / corpus_fp / 单源报告 / ANE 审计
```

## 阶段与验收
| 阶段 | 状态 | 本轮交付 | 验收/复评 |
|---|---|---|---|
| S0 冻结与分层 | done_mvp | C 后端冻结声明；`docs/RUNTIME_CONTRACT_V0_1.md`；口径分层（C2 3180 vs Rust 子集 15 vs known/skip 分开） | 文档/门禁持续 |
| S1 matlabc-rt 核心 | done_mvp | `rust/matlabc-rt/src/lib.rs`：MdArray 列主序+stride、1-based/end、slice、广播、Result 错误、COW、dtype promote、基本算子/归约/矩阵乘/diff | `cargo test` 14/14（越界/形状/NaN/别名等红队） |
| S2 Rust 工程生成器 MVP | done_mvp | `tools/m2c_rust.py`：MIR→Cargo 工程（src/matlab/模块、manifest、tests/truth.rs）；`run_rust_mvp.py` | 15/15 生成函数 `cargo test` 全绿；VM↔Rust **mismatch=0**；绑定 `corpus_fp=8a1289387318441d` |
| S3 三端对拍+红蓝闭环 | partial | VM↔Rust 15/15 mismatch=0；C legacy↔Rust 子集 15/15 c_rust_mismatch=0；C legacy 全量 3180/3180 分层并列；three_end_subset_mismatch=0（仅子集，不声称全量 3180 Rust） | 2026-12-26：扩语料+错误路径+注入 |
| S4 探针/性能/UIR-Veriloom | planned | 运行时 policy/探针接口预留 | 2026-12-26 起：先语义稳定再优化 |

## 风险与边界
- 未实现语法（cell/struct/varargin/多输出 tuple/高级脚本）由生成器逐函数 `skipped` 并写原因，**不静默生成错码、不计 pass**。
- 当前 Rust MVP 只覆盖 15 个精选 `translate/examples/numeric` 函数，不是 3180 全量替代；C 遗留仍保留全量基线。
- 生成项目依赖路径 `matlabc-rt`，临时生成目录由 runner 管理；保留快照 `flow/fullscale_r1594/rust_mvp_project` 不提交 target/Cargo.lock。
- 下一步红线：不改断言、不删样本、不把 known/skip 算 pass、不静默 except、保持工作区干净并推送。


## 交互式架构/流程图（Archify）
- 架构图：`.archify/architecture-rust-mainline-20261219/rust-mainline.html`（semantic sandwich + Rust 主线；review-2 无 crossover 提示）。
- 流程图：`.archify/workflow-rust-delivery-20261219/rust-delivery-workflow.html`（主路径/泳道/显式跳过）。
- 完整交互与阅读路径说明：`docs/RUST_ARCHITECTURE_INTERACTION.md`。
