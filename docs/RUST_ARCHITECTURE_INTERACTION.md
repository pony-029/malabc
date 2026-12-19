# Rust 主线 Archify 交互式架构图与流程图 · 交互说明

## 1. 唯一方案图与流程图（本地 docs 可追溯）
| 图 | 文件 | 回答的问题 |
|---|---|---|
| 语言运行时总架构（Architecture） | `docs/diagrams/rust-language-runtime/rust-language-runtime-architecture.html` | MATLAB Runtime 一致 + 超集目标、现有资产深度融合、当前切片 vs planned、单一权威 lowering/VM/动态 Value 目标 |
| 执行/交付流程图（Workflow） | `docs/diagrams/rust-language-runtime/rust-language-runtime-workflow.html` | 源码→Loader→Lexer/Parser→Resolver/HIR→Bytecode/Verifier→VM→Value/Stdlib/Classes→Result/OutputList；错误/未支持显式处理；与旧资产边界 |
> 同一主题仅保留此两份图和一份总设计/契约/计划；本图按用户要求为最终本地封存版，后续不再更新 Archify。

## 2. 通用交互
| 交互 | 操作 | 用途 |
|---|---|---|
| Guide | 右上角 Guide / `?` | 查看当前视图动作与快捷键 |
| Live / Still | 顶部切换 | 关系流向动画 / 静态评审截图 |
| Reading Depth | 100% READ、≥175% FULL、<100% MAP | 细节↔整体拓扑 |
| 缩放/平移 | 滚轮/触控板、拖拽空白 | 检查布线/标签 |
| Focus / Semantic Passport | 点击节点或连线 | 查看类型/边界/上下游/复制深链 |
| Semantic Lens | 顶部透镜 | 按节点/关系类型汇总 |
| Node Finder | 搜索 ID/标签 | 定位 loader/parser/compiler/vm/heap/legacy/gates |
| Route Probe | 选端点 | 按有向关系验证路径 |
| Export | PNG/JPEG/WebP/SVG/WebM | 评审材料；保留 Focus/Reach |
| 深链分享 | Passport 复制链接 | 定位分享 |

## 3. 阅读路径
- 架构图：`matlab → mir → contract → gen → cargo → rt` 主链与 `vm/clegacy/corpus/report` 分支；点击 `contract`/`legacy`/`oracle`/`gates` 查看分层与深度融合；卡片区标明 MATLAB Runtime 一致+超集目标、当前真实基线（AST 解释+source-backed mcbc、无 opcode VM/无字符串 cell 完整模型）、clean-room 许可证隔离。
- 流程图：mainPath `entry→loader→parser→compiler→bytecode→vm→result` 与 `objects/stdlib/unsupported/gates` 分支；`cback/oracle` 为历史/语义原点参照，不混算；未支持显式 Unsupported 不计 pass。

## 4. 验证边界
- 两张图使用本地 `D:/project/archify` v3.3.4 通过 `archify finalize --quality showcase` 自动门（validate/deliver/check/browser-check）；`visualReview: not-requested`，未做人工知觉评审。
- 图是设计与沟通资产，不替代实测账本；方案未完成前按用户要求不跑项目测试；本图之后不再更新 Archify。
