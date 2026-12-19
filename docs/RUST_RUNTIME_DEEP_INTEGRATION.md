# matlabc-rt 语言运行时与 Matlabc 现有项目深度融合设计 v2

## 1. 设计目标与边界
`matlabc-rt` 是**运行时直接解析并执行 MATLAB `.m`/字节码的语言运行时**（Loader/Lexer/Parser/Compiler/VM/Heap/Stdlib/Classes/REPL），不是只服务生成代码的数值辅助库。现有资产全部保留并分层：
- 新 Runtime（`language-runtime-v1`）：唯一主线；未知/未支持节点显式 `Unsupported`（identifier/file:line/span），不计 pass。
- 旧 `rust/matlabc-rt 0.1.0`：降级为 **Value Kernel 原型**（`matlabc-rt-core` 起点）。
- C 后端（`rust/m2c` + `c_runtime`）：冻结为遗留/嵌入式参考，只修致命安全/回归；C2 3180/3180 单独层。
- Python VM（`translate/mir_eval.py`）：保留为真值 Oracle/差分参照；不进入新 Runtime 依赖链。
- 旧文本 MIR（`translate/mir.py`）：作为兼容输入 dialects `load_mir` 与迁移期对照，不再充当唯一“语言”。

## 2. 现有项目资产 → 新 Runtime 的深度融合映射
| 现有资产（真实路径） | 新定位/接口 | 融合规则（不丢资产、不双源） |
|---|---|---|
| `translate/operators.py` | 单源算子/谓词/原型元数据 | 导出 `operators.contract.json`（op id/arity/dtype/shape/error），`matlabc-rt-semantics` 生成 Rust 表；新门禁校验 Python/Rust/C 三侧一致；不手抄第二份算子表 |
| `translate/mir.py` + `translate/operators.py` | 旧前端/旧 MIR(v3) 文本 | 只作为 `load_mir()` 兼容输入（用于老语料/差分）；新 `.m` 解析走 `matlabc-rt-syntax`；两条路共用 resolvers/VM 语义；禁用新特性只加在旧 mir.py |
| `translate/mir_eval.py` | Python VM Oracle | 仅测试/差分参照；输出带 corpus_fp/用例来源；新 Runtime 永不调用 Python |
| `tools/fullflow_classify.py` / `flow/fullflow-classify.json` | C2 语料口径/指纹 | 保留为 C legacy 3180 分层；新 Runtime 建立独立 ledger（run_id/contract semver/runtime version）不混算 |
| `rust/m2c`（`mir.rs/emit.rs/vm.rs`） | C 遗留工具链 | 冻结新增特征；`rust/m2c/src/vm.rs` 不再扩展；后续仅安全/回归/兼容修复 |
| `rust/matlabc-rt`（kernel MVP） | 迁移为 `matlabc-rt-core` / `matlabc-runtime-core` | 保留 MdArray/COW/Result 内核；新增 facade `matlabc-rt` 不破坏旧 AOT 快照；旧测试继续有效但只证 kernel，不冒充运行时不变量 |
| `tools/m2c_rust.py` / `rust_mvp_project` | AOT 桥 `rustgen` | 生成工程链接同一 `matlabc-rt` facade（解释/编译混合可调）；manifest 增加 contract_abi/runtime_abi/bytecode_version；不能绕过 runtime 语义 |
| `tools/check_all.py` / `flow/gates41.json` / `gate-count.json` | 门禁体系 | 新增门禁规划：`check_runtime_contract`（ABI/版本/未支持登记）、`check_runtime_sociology`（source_hash/corpus_fp/ledger 同源）、`check_runtime_no_skip`（禁止 known/skip 计 pass）；先规划不破坏现有 55 门 |
| `translate/examples/numeric/*.m`、`numeric.expected`、`modelscope` 语料 | 黄金语义样本/真值 | 作为 L1–L3 差分输入；动态语法样本逐步增补；所有不一致必须带文件行号/契约版本 |
| `docs/KNOWN_LIMITS.md` / `flow/fullscale_r1594/*` | 债务/账本/审计 | 统一 schema 分层：`supported / unsupported(identifier) / known / skipped / rejected`；每项有 owner+复评日，不永久豁免 |
| `docs/RUST_LANGUAGE_RUNTIME_DESIGN.md` + `docs/RUNTIME_CONTRACT_V0_2.md` | 运行时总设计与契约 | 本文件补充与现有项目的接口/迁移/门禁深度融合；变更必须同步更新 |

## 3. 新 Crate 边界与接口契约
```
matlabc-rt-core        Value 动态值族 / MdArray / Heap/GC / COW / 错误码基础 / DType
matlabc-rt-syntax      Lexer/Parser/AST（span、MATLAB 词法/语法规则、Unsupported 节点）
matlabc-rt-compile     Resolver（path/pkg/private/@class/workspace）/ HIR / Bytecode / verifier / source map / ModuleCache
matlabc-rt-vm          Frame/CallStack/OperandStack/Dispatch/EndContext/nargout/ExceptionTable/limits
matlabc-rt-stdlib      内建函数/数学/字符串/元胞/结构/类型转换；与 operators 合约同源
matlabc-rt-classes     classdef/@class/package/private/属性/方法/重载/继承/handle类
matlabc-rt-loader      .m/.mcbc/.mat子集读取、hash/mtime依赖、缓存、旧MIR文本兼容桥
matlabc-rt             门面：Runtime/Session/Policy/Error/Capabilities/REPL API
matlabc-rt-cli         CLI/REPL/批处理入口
matlabc-rustgen        AOT 桥（复用 m2c_rust 思路，链接同一 facade，不另造语义）
```
关键 API（设计契约）：`Runtime::new(RuntimeConfig) -> Result<Runtime>`；`eval_str(src, EvalContext) -> RtResult<OutputList>`；`eval_file(path)`；`load_module(bytes)`；`call(name,args,nargout)`；`repl() -> ReplSession`；`LoadModule/Resolver/Evaluator/Host/Builtins` 以 trait 隔离，所有错误 `RtError { identifier, message, file, line, col, stack, kind }`。
字节码 `.mcbc`：magic+version+contract_abi+runtime_abi+section table（constants/functions/classes/strings/source map/checksum）；verifier 校验栈/跳转/槽位/异常表/类引用；缓存 key=`sha256(source_bytes)|resolved_path|semver(contract)|compiler_version`，path/file 变更即失效。
调用/索引：nargout 随 Call 指令传播；`EndContext` 由 IndexGet/IndexSet 压入；多返回 OutputList（cs-list 展开）；`try/catch` 用异常表；资源限额（步数/调用深度/内存）可中断；错误永不跨 FFI panic。

## 4. 现有语料/门禁的迁移与验收流程（M0–M8）
- **M0 契约冻结（先做）**：operators.contract.json 生成链路、Contract v0.2/Runtime ABI 版本号、旧 kernel 降级命名、分层报告 schema（C2 legacy / new runtime / known-skip-rejected）。
- **M1 语法前端**：`matlabc-rt-syntax` 全覆盖词法/语法（转置 vs 字符串、命令语法、块注释、矩阵/单元/结构字面量、函数/匿名/嵌套/classdef；不支持节点显式 span）。
- **M2 编译/字节码**：Resolver 顺序（workspace→local→nested→当前目录→path→builtin；pkg/private/@class）；HIR/Bytecode/verifier/cache；旧 MIR 文本 `load_mir` 兼容桥。
- **M3 VM 垂直切片**：eval_str/eval_file 直接解析执行矩阵/索引/end/控制流/多返回/try-catch；以 numeric 子集对照 Oracle；不依赖 C 生成或 m2c。
- **M4 动态对象**：Value 类型族/Heap/GC/COW、cell/struct/char/string/complex/int、varargin/nargout、函数句柄/闭包/eval/feval、REPL/workspace/path loader。
- **M5 类与包**：classdef/@class/+pkg/private、属性/方法/重载/继承/handle；未实现显式 Unsupported。
- **M6 标准库/IO/能力**：内建函数、格式化/文件/时钟/随机、Capability（fs/env/process/net）审计、MAT v5 子集/自有序列化。
- **M7 AOT 桥**：rustgen 生成的 Rust 工程复用同一 Runtime Core；解释/AOT 互调；生成 manifest 绑定 contract_abi/corpus_fp/run_id；旧 `m2c_rust.py` 平滑迁移。
- **M8 硬化**：模糊/属性测试、panic 防火墙、资源/超时、sanitizer/FFI 边界、跨平台 CI；仅此阶段恢复测试门禁，不提前用测试替代设计。
每个阶段产出：设计差异表 + 接口/错误码 + 未支持登记 + 迁移/回退路径 + 单源报告；**不把 M0–M2 的“能编译/能解析”宣称为已完成运行时**。

## 5. 深度兼容与风险控制
- **术语/口径**：所有文档/报告统一 `kernel-mvp`、`language-runtime-v1`、`C legacy`、`Python VM oracle`；任何百分比分列，不合成 100%。
- **语义歧义**：`'` 转置/字符串、命令语法、`end` 嵌套、cs-list 多返回、nargout 传播、逻辑/线性索引/删除/扩容、隐式扩展、类型提升/舍入/整数规则必须建立表驱动测试（后续 M1–M4 验证），设计阶段先冻结规则表。
- **缓存与可追溯**：source hash + path + contract/runtime/compiler version 写入模块与报告；缓存失效不得静默用旧字节码。
- **性能**：先正确性/语义；字节码缓存、Frame/常量池、视图/COW、热点算子；JIT/并行仅在 M8 后评估。
- **落地顺序**：先 M0 契约和 M1 语法，不先扩 AOT/C；C 与旧 kernel 冻结，禁止新功能继续加到旧 mir.py/rust m2c emitter。

## 6. 方案图/流程图（本地可追溯）
- 架构 v2：`docs/diagrams/rust-language-runtime-v2/rust-language-runtime-architecture-v2.html`（本地 `D:/project/archify` v3.3.4；showcase pass；无 resolved crossover，仅有可选 bend/stretch 提示；未做人工知觉评审）。
- 执行流程 v2：`docs/diagrams/rust-language-runtime-v2/rust-language-runtime-execution-workflow-v2.html`（showcase pass）。
- v1 图保存在 `docs/diagrams/rust-language-runtime/`；更早 `.archify/*` 为历史 kernel-MVP 交付图，均保留不覆盖。
- 交互说明：`docs/RUST_ARCHITECTURE_INTERACTION.md`；计划 JSON：`flow/fullscale_r1594/rust_language_runtime_plan.json`。
