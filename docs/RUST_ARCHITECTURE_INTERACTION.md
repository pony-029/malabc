# Rust 主线 Archify 交互式架构图与流程图 · 交互说明

## 1. 唯一方案图与流程图（本地 docs 可追溯）
| 图 | 文件 | 回答的问题 |
|---|---|---|
| 语言运行时总架构（Architecture） | `docs/diagrams/rust-language-runtime/rust-language-runtime-architecture.html` | matlabc-rt 如何作为解析并执行 .m 的语言运行时分层；与现有 translate/、rust/m2c、kernel、rustgen、fullflow/gates 的深度融合 |
| 端到端执行与交付流程（Workflow） | `docs/diagrams/rust-language-runtime/rust-language-runtime-workflow.html` | eval_str/eval_file/REPL → Loader → Lexer/Parser → Resolver/HIR → Bytecode/Verifier → VM → Result/OutputList；显式 Unsupported；C/Oracle/AOT 分层 |
> 同一主题只保留这一份文档和两张图；旧副本已合并/删除，不再生成带版本后缀的重复文档。

## 2. 通用交互（两张图都可用）
| 交互 | 操作 | 用途 |
|---|---|---|
| Guide | 点击右上角 Guide 按钮或按 `?` | 查看当前视图支持的全部动作/快捷键 |
| Live / Still | 顶部切换 | 动态展示关系流向 / 静态评审与截图 |
| Reading Depth | 缩放：100% 为 READ，≥175% 进入 FULL，<100% 回退 MAP | 放大看节点细节，缩小看整体拓扑 |
| 缩放/平移 | 滚轮/触控板缩放，拖拽空白平移，视图重置按钮还原 | 检查局部布线/边界/标签 |
| Focus / Semantic Passport | 点击节点或连线 | 查看类型、父子边界、上下游关系、复制深链 |
| Semantic Lens | 顶部透镜按节点/关系类型汇总 | 快速看 Rust 主线节点、虚线参考/降级关系 |
| Node Finder | 搜索稳定 ID 或标签 | 定位 `loader`、`parser`、`compiler`、`vm`、`heap`、`legacy`、`gates` 等 |
| Route Probe | 选择两个端点 | 按有向关系验证路径是否存在（不做几何猜测） |
| Export | PNG/JPEG/WebP、双主题 SVG、WebM | 评审材料；导出保留当前 Focus/Reach 选择 |
| 深链分享 | Semantic Passport 中复制链接 | 把定位发给评审者 |

## 3. 架构图推荐阅读路径
1. 主链路：`src`（MATLAB 源码/字节码）→ `loader`（Loader/ModuleCache）→ `syntax`（Lexer→Parser/AST）→ `compile`（Resolver/HIR）→ `bytecode`（Bytecode+Verifier）→ `vm`（VM 执行引擎）→ `heap`/`stdlib`/`classes`。
2. 点击 `contract`/`compile` 查看作用域、path/pkg/private/@class、end/nargout 的解析责任。
3. 点击 `legacy`（C 后端冻结）、`oracle`（Python VM Oracle）、`aot`（rustgen 桥）：确认三层与主 Runtime 分层、共享同一语义契约。
4. 点击 `gates`：corpus_fp、单源报告、分层计数；known/skip/rejected 不计 pass。

## 4. 流程图推荐阅读路径
1. 沿 mainPath 依次点击：`entry` → `loader` → `parser` → `compiler` → `bytecode` → `vm`；查看 `objects`/`stdlib` 分支与 `result`。
2. `vm` → `unsupported`（显式 Unsupported：identifier/file:line/span，不静默 skip）；`unsupported` → `gates`（不计 pass）。
3. `oracle`、`cback` 仅作历史/真值参照，不覆盖主链路；`aot` 卡片说明链接同一 Runtime Core。

## 5. 验证与边界
- 两张图均使用本地 `D:/project/archify`（v3.3.4）通过 `archify finalize --quality showcase`（validate / deliver / 严格 check / browser-check）；状态 `pass`。
- 架构图无 resolved crossover（仅有可选 bend/stretch 提示）；`visualReview: not-requested`，**未做人工知觉评审**。
- 图是设计/沟通资产，不替代验收账本；当前按需求未运行项目测试；方案未完成前不恢复测试。
- 本地 Archify 产物已完成最终重绘并封存；后续不再更新 Archify 图，方案修订只在本地文档原地更新并由 Git 追溯。
