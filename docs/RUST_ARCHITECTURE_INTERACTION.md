# Rust 主线 Archify 交互式架构图与流程图 · 交互说明

## 1. 当前有效交互图（语言运行时 v1.0，本地 docs 可追溯）
| 图 | 文件 | 回答的问题 |
|---|---|---|
| 语言运行时总架构 v3（Architecture，推荐） | `docs/diagrams/rust-language-runtime-v3/rust-language-runtime-architecture-v3.html` | matlabc-rt 如何作为“解析并执行 .m 的运行时”分层：Loader/Lexer-Parser/Resolver-HIR/Bytecode+Verifier/VM/Value-Heap-GC/Stdlib/Classes，以及 C 遗留、Python VM Oracle、rustgen AOT 桥、门禁的深度融合 |
| 端到端执行流程 v2（Workflow） | `docs/diagrams/rust-language-runtime-v2/rust-language-runtime-execution-workflow-v2.html` |
| 方案落地与回滚流程 v3（Workflow，推荐） | `docs/diagrams/rust-language-runtime-v3/rust-language-runtime-roadmap-v3.html` | eval_str/eval_file/REPL → 加载 → 解析 → 编译 → 字节码/验证 → VM/对象/标准库 → Result/OutputList；未支持语法走显式 Unsupported，不静默跳过 |
> v2 图保留在 `docs/diagrams/rust-language-runtime-v2/`；v1 图保留在 `docs/diagrams/rust-language-runtime/`；旧的 `.archify/architecture-rust-mainline-*` 与 `.archify/workflow-rust-delivery-*` 只描述更早数值 kernel-MVP/交付链路，均仅作历史追溯。深度融合设计见 `docs/RUST_RUNTIME_DEEP_INTEGRATION.md`；v3 契约/接口/字节码/REPL 精化见 `docs/RUST_RUNTIME_V3_REFINEMENT.md`。

## 2. 通用交互（两份图都可用）
| 交互 | 操作 | 用途 |
|---|---|---|
| 打开阅读指南 | 点击右上角 Guide 按钮或按 `?` | 查看当前视图支持的全部动作和快捷键 |
| Live / Still 动画 | 点击 Live / Still 切换 | 动态光点展示关系流向；Still 适合静态评审/截图 |
| 阅读深度 Reading Depth | 缩放：默认 100% 为 READ，≥175% 进入 FULL，<100% 回退 MAP | 放大看节点细节，缩小看整体拓扑 |
| 缩放/平移 | 鼠标滚轮/触控板缩放，拖拽空白处平移，视图重置按钮还原 | 检查局部布线、边框与标签 |
| 点击节点（Focus） | 点击节点或键盘聚焦 | 打开 Semantic Passport：节点类型、父子边界、上下游关系、可复制深链 |
| 点击连线（Relationship） | 点击/聚焦编译后的关系线 | 查看关系标签、方向、变体（实线/虚线=异步/降级/参考）与起止 |
| Semantic Lens | 顶部透镜按节点/关系类型汇总 | 快速看「Rust 主线包含哪些节点」「虚线关系有哪些」 |
| Node Finder | 搜索稳定 ID 或标签 | 在大图中定位 `matlab`、`contract`、`gen`、`rt`、`gate` 等 |
| Route Probe | 指定两个端点解析有向路线 | 验证「matlab → … → gate」路径是否存在、经过哪些边，不做几何猜测 |
| 导出 Export | PNG/JPEG/WebP、双主题 SVG、WebM 录制 | 放进评审材料；导出保留当前 Focus/Reach 选择 |
| 深链分享 | Semantic Passport 中复制链接 | 把某个节点/路径定位发给评审者 |

## 3. 架构图推荐阅读路径（交互式）
1. 先看主路径：`matlab`（MATLAB 源码）→ `mir`（MIR/HIR/UC）→ `contract`（Runtime-Contract v0.1）→ `gen`（Rust 工程生成器）→ `cargo`（Generated Cargo 工程）→ `rt`（matlabc-rt 0.1.0）。
2. 点击 `contract` 看 Semantic Passport：它同时连到 `vm`（Python VM Oracle）、`clegacy`（C 后端冻结参考：3180/3180 单独计）、`gen`（生成器）；强调「语义上收，运行时下移」。
3. 点击 `gen` 看 `manifest/报告` 连线到 `report`（门禁/单源报告），确认 `corpus_fp`、truth tests、runtime 红队绑定在报告层。
4. 点击虚线 `冻结参考`：C 后端只作遗留/嵌入式参考，不把 C2 3180 与 Rust MVP 15 混算。
5. 缩到 MAP 看三大边界：左侧语义输入/MIR、中间契约、右侧「Rust 主线（新增功能）」包含生成器、Cargo 工程、matlabc-rt、报告。

## 4. 流程图推荐阅读路径（交互式）
1. 沿 mainPath 依次点击：`matlab` → `contract` → `gen` → `cargo` → `rt` → `gate`。
2. 注意 `verify` 泳道：`vm`（Python VM Oracle）通过 `真值 oracle` 虚线进入生成器；`clegacy` 只以 `3180 baseline` 虚线汇入门禁，不覆盖 Rust 主线。
3. 点击 `gate`：`cargo 15/15 truth` 与 `rt 14/14 redteam` 是硬证据，`未支持显式跳过` 分支通往 `skip`（写原因+复评日，不计 pass）。
4. 用 Route Probe 选 `matlab` 到 `gate` 验证主路径可解析；用 Node Finder 搜 `skip` 检查红线。

## 5. 验证与边界
- 两份新图均使用本地 `D:/project/archify`（v3.3.4）通过 `archify finalize --quality showcase`（validate / deliver / 严格 check / browser-check）自动门；状态 `pass`。
- 架构图在 `review-2` 中应用布局修复后无 resolved crossover（仅剩可选 bend/stretch 提示）；**未执行人工知觉评审**（`visualReview: not-requested`），因此只声明自动化验证通过，不声称人工目检。
- 图是设计与沟通资产，不替代验收账本：真实验收看 `flow/fullscale_r1594/rust_mvp_ledger.json`、`rust_mvp_project/tests/truth.rs`、`cargo test` 与全量 `check_all`；known/skip/rejected 不计 pass。
