# matlabc-rt：MATLAB Runtime 一致 + 超集语言运行时总设计

## 0. 单一来源与目标口径
- 本文件是 Rust 语言运行时方案唯一总设计；契约唯一来源 `docs/RUNTIME_CONTRACT.md`；交互说明唯一 `docs/RUST_ARCHITECTURE_INTERACTION.md`；图唯一归档 `docs/diagrams/rust-language-runtime/`；计划唯一 `flow/fullscale_r1594/rust_language_runtime_plan.json`（及同名 `.html`）。同主题原地更新，不新建版本后缀副本。
- **最终目标**：与 MATLAB Runtime 语义一致的完整 Language Runtime，并作为其**超集**：MATLAB 语义（动态值族/数组/索引/end/切片/广播/类型提升/函数/多返回/cs-list/异常/警告/cell/struct/char/string/classdef/packages/路径/工作区/REPL）+ 本项目超集（确定性 Rust 内存与 Result 契约、Capability 安全策略、解释+AOT 共享同一 Runtime Core、JSONL 事件回放、行为失败样本/红蓝注入、多会话隔离、后续探针/性能/Veriloom 联动）。
- **clean-room 许可证隔离**：Octave 源码仅保存在仓库外 `E:/matlabc/external/octave-src`（GPL-3.0-or-later，只读语义研究），**不复制/不直译 GPL 源码入仓、不链接、不作为运行时依赖/外部差分神谕**；运行时主权在 Rust；行为规范沉淀到契约与失败样本。真值链：Python VM 语义原点 + 黄金语料/corpus_fp + 契约 + 红蓝注入。
- **旧资产分层**：旧 C 后端/C2 3180 基线保留为 legacy 层，不混入新 Runtime 100%；旧 Python VM 只作语义原点/对照；`translate/operators.py` 为算子单源；旧 `translate/mir.py` 只作 `load_mir` 兼容桥；C 后端冻结（只修安全/回归）。

## 1. 当前真实基线（不虚构已完成项）
- 代码：`rust/matlabc-runtime` 为**AST 解释执行**切片；`rust/matlabc-rt` 为数值 Value Kernel；`.mcbc` 当前是 **source-backed 校验容器**（header/ABI/checksum/磁盘缓存），**不是 opcode 字节码 VM**；仓库**不存在“双 VM lowering”**。
- 已实现能力（详见 ledger）：脚本/单多输出函数/递归/多赋值/`[r,c]=size`/`nargin/nargout`/受限数值 `varargin/varargout`/`try-catch` + 受限 `catch err` 字段（identifier/message/file/line/col）/`error`/`warning`/`rethrow`/early-return/char 行 ASCII/后缀转置/`A(lo:hi)` 切片范围/矩阵空格负号消歧/Octave 参照 math mappers/REPL `repl_submit` + JSONL 事件 + 持久历史/CLI（--eval/--emit-events/--version/--manifest/help/history）/interrupt/workspace_snapshot/M2 source-backed mcbc 缓存。
- 测试账本：`rust/matlabc-runtime 27/27`、kernel `14/14`；fast 门禁 `54/54`（非完整门禁，最终读数以 ledger 为准）。
- 明确未实现（显式登记 `unsupported.registry.json`/`failure_samples.json`，不计 pass）：动态 `Value` 完整枚举（Num/Char/Str/Cell/Struct/ErrorObject/Handle）、完整 cell/cs-list、完整双引号 string/char 区分、MException/ErrorObject stack（当前仅受限字段）、**AST→opcode 字节码 lowering/verifier/栈式 VM**、classdef/packages/私有目录、完整 REPL/能力策略等。

## 2. 目标架构（唯一权威 lowering + 深度融合）
```
MATLAB 源码 .m / 旧 MIR 文本(兼容桥) / .mcbc
  → matlabc-rt-loader（source hash/依赖缓存/编码/路径）
  → matlabc-rt-syntax（Lexer → Parser → AST + span；转置/字符串/命令语法）
  → matlabc-rt-compile（Resolver：workspace→local/nested→class/parent→cwd→path/pkg/private→builtin；HIR；**唯一权威 lowering AST/HIR→opcode**）
  → matlabc-rt-bytecode（.mcbc opcode payload：常量池/函数/类/字符串/依赖/来源 + verifier）
  → matlabc-rt-vm（栈式 VM：Frame/CallStack/Dispatch/EndCtx/nargout/cs-list/异常表/资源限额；source-backed 仅 debug/fallback）
  → matlabc-rt-core（动态 Value 族/Heap/GC/COW/Result 错误/1-based 索引）
  → matlabc-rt-stdlib / matlabc-rt-classes（内建/异常/classdef/pkg/重载）
  → matlabc-rt（Runtime/Session/Policy/Capabilities/REPL/事件 API）
  → AOT 桥 rustgen（生成 Rust 工程链接同一 Runtime Core；解释/AOT 互调）
```
- **语义三明治**：MATLAB 语义原点 → 统一 MIR/HIR/契约 → 可切换后端（解释 VM / AOT / C legacy 参考）；现有 `translate/operators.py` 单源导出 `operators.contract.json`；旧 `mir.py` 只作输入桥；Python VM 只作真值原点；`tools/check_all.py` 门禁保留并规划 runtime 三新门禁。
- **超集能力**：确定性 Rust 内存/错误契约、Capability 显式授权+审计、JSONL 事件/回放、可回放失败样本、AOT+解释同语义、多 Session 隔离、探针/性能/UIR-Veriloom 后续联动（语义稳定前不做 JIT/并行）。

## 3. 执行与错误/流程设计
1. `Runtime::new(config)` 初始化 Session/路径/内建/类/策略/限额；`eval_str/eval_file/load_module/call/repl_submit`。
2. Loader 读源码/字节码 → Syntax 解析 AST（span）→ Resolver/HIR → **唯一 lowering 生成 opcode** → verifier → VM 执行（栈/帧/EndCtx/nargout/异常表/中断/限额）。
3. 值/索引：动态 Value（规划）；1-based/end、逻辑/线性/切片/删除/扩容、广播/类型提升、COW/Heap/GC 规则写入契约与行为样本。
4. 异常/警告：clean-room ErrorObject（identifier/message/file/line/stack/kind）；try/catch/catch err/rethrow/error/warning/清理；内部禁止静默 except/pass；错误不跨 FFI panic。
5. REPL/CLI：人类 REPL + JSONL 事件（value_out/incomplete/error/workspace）+ 持久历史；后续补 capability/snapshot/中断事件。
6. 自研真值链：Python VM 语义原点 + 黄金语料/corpus_fp + 契约 + 红蓝注入；不依赖 Octave 运行。

## 4. 字节码/错误/缓存契约（目标）
- `.mcbc`：magic `MCBC` + format_version + contract_abi + runtime_abi + compiler_version + checksum；段 Constants/Functions/Classes/Strings/Dependencies/Provenance。
- opcode 组：栈/局部/全局/聚合（cell/struct/字段）/索引+EndCtx/运算/比较/逻辑/调用+多返回/控制流/异常表/包类加载；verifier 校验栈深、槽位、跳转/异常目标、EndCtx 闭合、类引用、opcode 白名单。
- 错误 taxonomy：`RtError{identifier,message,file,line,col,stack,kind}`；kind∈Syntax/Resolve/Type/Shape/Index/Unsupported/Capability/Limit/User/Internal；identifier 表在 `errors.contract.json`；所有未支持/未实现显式错误或注册，不计 pass。
- 缓存 key：`sha256(source_bytes)|normalized_path|contract_abi|runtime_abi|compiler_version`；依赖 hash/path 变更失效；版本不符拒绝加载并重编译。

## 5. 行为规范/失败样本/clean-room 资产
- `flow/fullscale_r1594/runtime_contracts/`: `operators.contract.json`、`unsupported.registry.json`、`ast.nodes.json`、`mcbc.opcodes.json`、`errors.contract.json`、`failure_samples.json`（索引/end/切片/广播/类型/警告/异常/cell/string/varargs 等 implemented/planned 标注）、`octave_reference.json`（本地只读路径/commit/GPL 只读说明/未入库声明）。
- 每个功能先补失败样本（红）→ clean-room 实现（绿）→更新 ledger/契约；Octave 源码永不入库、不复制/直译 GPL 代码。

## 6. 分阶段路线与下一步（设计未收口前不跑项目测试）
| 阶段 | 目标 | 状态/下一步 |
|---|---|---|
| M0 契约/分层/clean-room | 单源工件、失败样本、许可证隔离、legacy 分层 | **完成基础**；持续扩充行为样本 |
| M1 语法前端 | 字符串 vs 转置/命令语法/矩阵/函数/classdef/AST 节点表 | **部分**（char 行/转置/空格负号/切片）；双引号 string/空白转置/命令语法/classdef 待做 |
| M2 编译/字节码 VM | **唯一权威 AST→opcode lowering**、verifier、opcode `.mcbc` payload、栈式 VM、双 VM 对拍（若保留参考） | **待做（最大缺口）**；当前仅 source-backed 容器/缓存，无双 VM |
| M3 VM 垂直切片 | eval_str/eval_file/多返回/异常/切片/END/中断/REPL 事件 | **部分**（AST 解释切片）；切到 opcode VM 待 M2 |
| M4 动态语义/错误 | 动态 Value（Num/Char/Str/Cell/Struct/ErrorObject）；完整 cell/cs-list；ErrorObject stack/value-class；classdef前置 | **部分**（受限 ErrorObject 字段/char 文本）；完整 Value/cell/string/stack 待做 |
| M5 类/包 | classdef/@class/+pkg/private/重载/继承/handle | planned |
| M6 标准库/IO/能力 | stdlib/IO/格式化/随机/能力/序列化/MAT子集 | planned（已实现部分 Octave 参照 mappers） |
| M7 AOT 桥 | rustgen 链接同一 Runtime Core、解释/AOT 互调 | planned |
| M8 硬化 | 模糊/属性/异常清理/panic边界/SAN/跨平台/性能探针 | planned |

**下一步 P0**：
1. 先重构动态 `Value{Num,Char,Str,Cell,Struct,ErrorObject,...}` 与环境/调用/返回签名，消除 char/数值歧义与受限 varargs 临时模型；补 cell/cs-list/完整 ErrorObject。
2. 实现唯一权威 **AST/HIR→opcode lowering + verifier + 栈式 VM**，`.mcbc` 升级 opcode payload（source-backed 仅 debug）；不造第二个独立语义 VM；与 AST 解释/参考对照建立 mismatch=0 账本。
3. 补齐字符串/命令语法/classdef/包/路径/能力策略/REPL 事件；每项以 `failure_samples.json` 红样本先行。
4. 继续 clean-room：Octave 仅本地只读参考、不运行神谕、不复制/直译、不入库；沿用 Python VM + 黄金语料/corpus_fp + 契约 + 红蓝注入。
5. 纪律：单源文档/图/计划原地更新、不再更新 Archify（本图最终封存）、known/skip/rejected/planned 不计 pass；方案完成前不跑项目测试，恢复测试须明确授权。

## 7. 当前唯一图/计划追溯
- 架构图：`docs/diagrams/rust-language-runtime/rust-language-runtime-architecture.html`
- 执行/交付流程图：`docs/diagrams/rust-language-runtime/rust-language-runtime-workflow.html`
- 交互说明：`docs/RUST_ARCHITECTURE_INTERACTION.md`；计划：`flow/fullscale_r1594/rust_language_runtime_plan.json/html`；账本：`flow/fullscale_r1594/rust_language_runtime_ledger.json`。

## 8. 方案完成判定（设计层收口）
- 目标口径：MATLAB Runtime 一致 + 超集（动态值/索引/end/切片/广播/类型/函数/异常/cell/struct/string/classdef/REPL + 确定性Rust/Result、Capability、AOT+解释同Core、JSONL事件、行为样本、多Session）——已冻结。
- 当前基线：明确标注实际为 AST 解释切片 + source-backed `.mcbc` 容器/磁盘缓存，无 opcode VM/无双 VM lowering；未实现项全部进入 `unsupported.registry.json`/`failure_samples.json` planned，不虚构、不计 pass。
- 架构/流程：唯一权威 lowering 目标（AST/HIR→opcode→verifier→栈式VM）、Loader/Syntax/Compile/VM/Value-Heap-GC/Stdlib/Classes/AOT 桥、错误/异常/REPL/能力流程、M0–M8 路线与 P0 已定义。
- 深度融合：operators.py 单源、旧 mir.py 仅兼容桥、Python VM 真值链+corpus_fp、C legacy 分层、rustgen 同 Core、55 门继承与 runtime 三新门禁规划已写明。
- 许可证/clean-room：Octave 仅本地仓库外只读参考，不复制/不直译/不链接/不作为运行时依赖或神谕；行为规范沉淀契约+失败样本，真值链自研。
- 唯一来源与追溯：唯一总设计/契约/交互说明/计划/两图均在本文件第0/7节列出；Archify 最终重绘已完成并封存，后续不更新；同主题禁止再加版本后缀副本。
- 结论：**设计/流程方案完成（可进入实现）**；**运行时实现未完成**（M2 opcode VM、M4 完整 Value/cell/ErrorObject stack、M5–M8 仍 planned）。方案阶段按要求不跑项目测试；恢复测试须显式授权。

- 追加实现（M4 ErrorObject stack 受限）：`RtError` 携带 `stack`（当前为单帧 `file:line:col`，嵌套调用多帧待做）；`catch err` 支持 `err.stack`（char 行文本）及 JSONL error 事件 `"stack":[...]`；`err.cause` 等未支持字段仍显式 `matlabc:UnsupportedSyntax`；测试 runtime **27/27**、kernel **14/14**。

- 追加实现（M2 核心脚本子集唯一 lowering/栈式 VM）：`Runtime::compile_core(src,file)->CoreModule` 把 AST（脚本子集）唯一 lowering 为 `CoreOp`（Push/Load/Store/Pop/Unary/Binary/Range/MakeRow/MakeMatrix/Jump/JumpFalse/IndexGet/CallBuiltin/Return），`verify_core_ops` 校验栈深/跳转目标（非法报 `matlabc:BytecodeInvalid`），输出 `CORE1` payload/`bytecode_fp`/`MCBC` header；`Runtime::eval_core_vm(src)` 栈式 VM 执行 if/for/while/break/continue/return/矩阵/算术/内建；与 AST 解释器在控制流测试上结果一致（B=[5,11],s=9,w=4，mismatch=0）。**范围限制**：仅脚本子集，函数/多输出/索引范围/EndCtx/调用/类/完整 `.mcbc` opcode payload 仍未接入；当前 `.mcbc` 主文件仍 source-backed 容器；无第二套独立 VM。测试 runtime **28/28**、kernel **14/14**。

- 追加实现（M2 Core `.mcbc` opcode payload）：`CoreOp::to_line/from_line` 文本编码（Push 用 f64 bits 保留精确值）；`CoreModule::to_mcbc_bytes` 写 `MCBC|1|0.2|0.1|core-vm-0.1|1|checksum
CORE1
...`；`Runtime::dump_core_mcbc/load_core_mcbc` 校验 header/版本/ABI/checksum/opcode 行（`BadOp`→`matlabc:BytecodeInvalid`、版本→`matlabc:BytecodeVersionMismatch`），`run_core_module` 解码+verifier+执行；`bytecode_fp` 往返一致，AST oracle 仍 mismatch=0。范围仍仅 Core 脚本子集；完整 runtime opcode payload/函数/索引范围/EndCtx/类/source-backed 主容器 fallback 整合待做。测试 runtime **28/28**、kernel **14/14**。

- 追加实现（M4 多帧 ErrorObject stack）：函数调用边界在错误向上传播时压入调用帧 `at function (file:line:col)`；`catch err.stack` 可获得多帧文本（测试 `a()->b()` 错误链 `length(err.stack)>=2`、`last_error.identifier=my:E`）；`cause/value-class/cell` 字段仍显式 planned；测试 runtime **29/29**、kernel **14/14**。

- 追加实现（M2 CoreVM 函数/调用/递归/多返回）：`CoreModule` 内 `CoreFunc` 表；`CoreOp::CallUser(name,argc,nout)` 编解码/verifier 栈效应；代码编译顶层函数体（参数/返回），VM 调用时保存调用者 env、绑定参数局部 env、递归深度 64、返回变量收集/缺失 UndefinedVariable/TooManyOutputs、输出透传；`MultiAssign` 调用户函数多输出；AST oracle vs CoreVM：`sq(4)=16`、`[a,b]=sp(2,3)` → 5/6、`fact(5)=120` mismatch=0。函数 `.mcbc` payload 序列化尚不支持（`dump_core_mcbc` 含函数显式 `matlabc:UnsupportedSyntax`），索引范围/EndCtx/类/动态 Value 仍 planned。测试 runtime **30/30**、kernel **14/14**。

- 追加实现（M2 CoreVM 函数 `.mcbc` payload）：`to_mcbc_bytes` 输出 `CORE1` 主 ops + `FUNCS|n` + 每函数 `FUNC|name|params|rets|nops` + ops 行；compile payload/checksum/bytecode_fp 覆盖完整 body；`load_core_mcbc` 解析 FUNCS/FUNC、逐函数 ops 解码并 verifier，空主 ops 行跳过；`dump/load/run_core_module` 三函数（sq/sp/fact）roundtrip 后 `f=120,b=6`，AST↔CoreVM mismatch=0。仍待：CoreVM 索引范围/EndCtx/类、主 source-backed 容器整合、Python VM/corpus_fp、动态 Value/cell/string。测试 runtime **30/30**、kernel **14/14**。

- 追加实现（Python VM ↔ CoreVM 对拍闭环，numeric 子集）：新增 CLI `--core-eval-json` 与 `flow/fullscale_r1594/run_corevm_parity.py`；扫描 87 个 numeric 示例，以 `translate/mir_eval.py` 为语义原点（默认实参 `i+1`，非 Octave），CoreVM CORE1 `.mcbc` 栈 VM 执行并用 `bytecode_fp` 绑定结果；**compared 17 / passed 17 / failed 0 / mismatch 0 / unsupported 70**（显式分桶：`MATLAB:UndefinedFunction` 45 未实现内建、`MATLAB:dimagree` 6 形状算子未支持、`matlabc:UnsupportedSyntax` 10、`matlabc:UnsupportedOperator` 1、multi/no-output/parse 等），17 个不同 `bytecode_fp`；`sample_set_fp=04684bfafb7eb936`、`corpus_fp=8a1289387318441d`；账本 `flow/fullscale_r1594/corevm_parity_ledger.json`。仅支持子集对拍，不等同全量 3180 Python VM 对拍；未实现项全部显式 unsupported/planned。

- 追加实现（CoreVM 内建扩展与对拍纠错）：CoreVM 新增内建 `sum(含 dim=2 走 sum_dim2)/mean/max/min/any/all/diff/zeros/ones`；对拍脚本捕获两处红：① `sum_by_row`（忽略 dim 参数）→ 修为 dim2 输出 [6,15]；② `sizeall`：Python VM 单参 `OP-SIZE` 返回标量 dim1（`[1]`）而 MATLAB/AST 应返回维度向量 `[1,4]`，记录为**已知 oracle 语义分歧**，CoreVM 暂不暴露单参 `size`（显式 UndefinedFunction unsupported，不以错误语义换 mismatch=0）。最新对拍：**compared 31 / passed 31 / failed 0 / mismatch 0 / unsupported 56**（UndefinedFunction 31、dimagree 6、UnsupportedSyntax 10、UnsupportedOperator 1、多输出/解析等），31 个不同 bytecode_fp；账本/脚本同步。

- 追加实现（CoreVM 索引/end/切片/colon/2D）：新增 CoreOp 成员 SetEndLinear / SetEndRows / SetEndCols / End / SliceRange / IndexGet2 / ColumnGet / RowGet / Flatten 的编解码、verifier 与栈 VM；编译期用函数集合区分用户函数 vs 变量索引；支持 A(i)、A(end)、A(2:end-1)、A(:)、A(:,end)、A(2,:)、B(2,3)；AST↔CoreVM 新测试 7 变量一致（runtime **31/31**、kernel **14/14**）；Python VM 对拍 **compared 43 / passed 43 / failed 0 / mismatch 0 / unsupported 44**（dimagree 12、UndefinedVariable 22、multi/no-output 3、syntax/parse/operator/arg 等；dimagree 上升因索引放行后露出更多形状规则缺口，显式分桶不伪装通过）。

- 追加实现（条件真值语义）：AST `truth` 与 CoreVM `JumpFalse` 统一 MATLAB 规则「条件数组非空且全部元素非零才为真」（修复向量条件被误报 `dimagree` 的问题）；`cmp_if` 等进入对拍并转绿；对拍升为 **compared 45 / passed 45 / failed 0 / mismatch 0 / unsupported 42**（`dimagree` 10、`UndefinedVariable` 22、multi/no-output 3、operator/syntax/parse/mcbc/arg 等）；45 个不同 `bytecode_fp`。runtime **31/31**、kernel **14/14**。

- 追加实现（逻辑 mask 索引 + 多行矩阵字面量）：AST/CoreVM `IndexGet` 支持同形 mask 选非零元素；CoreVM `MakeMatrix` 不再逐行 vcat（修复 3 行以上矩阵与 2D/1D 混合导致 dimagree），按列主序直接构造；对拍 **compared 54 / passed 54 / failed 0 / mismatch 0 / unsupported 33**（`dimagree` 10→1、`UndefinedVariable` 22、multi/no-output 3 等显式分桶），54 个不同 bytecode_fp；runtime **31/31**、kernel **14/14**。

## 9. 映射/Wiki/Workspace 内存契约设计（待确认后实现）
- 分层契约（TOML 人读 → Cap'n Proto 强类型唯一 Schema → SQLite 本地权威索引 + Wiki 只读证据视图 → Cap'n Proto `.mcbc`/manifest 二进制 + SHA-256）与三元稳定 ID 映射、TargetProfile/AlgorithmWorkspace/FunctionContract、生成 `workspace_config.h/linker.ld/config.rs` 试点方案见 `docs/MAPPING_WORKSPACE_CONTRACT_DESIGN.md`；当前仅方案，待用户确认后实现。
- 追加实现（CoreVM 内建扩展第二轮）：新增 isempty/isscalar/isvector/logical/nnz/find(含 k)/size(dim)；对拍先红（findfirst find(x,2) 忽略 k 输出 4 项）后绿（限前 k 项）；对拍 **65/65 passed、mismatch=0、unsupported 22**（UndefinedVariable9/multi3/operator3/mcbc2/syntax1/parse1/dimagree1/arg2）；size 单参 oracle 分歧继续显式 withheld。runtime 31/31、kernel 14/14。
- 追加实现（CoreVM 内建第三轮）：新增 `ischar/isfloat/ismatrix/isfinite/columns/rows/isequal/setdiff`；对拍 **73/73 passed、mismatch=0、unsupported 14**（operator3、multi3、mcbc2、syntax1、parse1、dimagree1 等）；73 个不同 bytecode_fp。runtime 31/31、kernel 14/14。
- 追加实现（CoreVM 第四轮纠偏）：修复 verifier `Unary` 栈净效应（应 0，误算 -1 导致 `~isempty`/转置 `transit` BytecodeInvalid）；新增向量下标 gather（`x([1 end])`）；支持空矩阵 `[]`（parser/AST/CoreVM）。对拍 **77/77 passed、mismatch=0、unsupported 10**（operator3、multi/no-output3、UndefinedVariable1、arg_shape2、UnsupportedSyntax1 indexed assign）；runtime 31/31、kernel 14/14。
- 追加实现（CoreVM 第五轮）：新增 `IndexSet/IndexSet2` opcode（1D/2D 索引赋值）与 `ColumnGet` 向量列切片；对拍 **78/78 passed、mismatch=0、unsupported 9**（UnsupportedOperator3、multi/no-output3、UndefinedVariable1、arg_shape2）；runtime 31/31、kernel 14/14。
- 追加实现（CoreVM 第六轮）：新增 `log10/log2` 内建；对拍 runner 支持多输出 `[r0,r1]=f(...)` 与 1×n 行实参；对拍 **81/81 passed、mismatch=0、unsupported 6**（UnsupportedOperator3、multi/no-output2、dimagree1）；runtime 31/31、kernel 14/14。
- 追加实现（CoreVM 第七轮）：新增 ShortOrJump/ShortAndJump 短路 `||/&&`（非空全非零真值）；MakeMatrix 改为通用竖直块拼接（支持 2D+1D 行块，列数校验）；对拍 **84/84 passed、mismatch=0、unsupported 3**（multi/no-output2 为 Python VM OP-SETIDX2/OP-COLRANGE 不可驱动、operator1 为 size 单参 OP-SIZE oracle 分歧）；runtime 31/31、kernel 14/14。
- 追加实现（CoreVM 第八轮 / numeric 87/87 全对拍）：修 Python VM oracle 3 处（OP-COLRANGE 去重复分支并修参数解析/行主序布局；OP-SETIDX2 按 MIR 顺序 i,j,value；OP-SIZE 单参返回维度向量 [rows,cols]）；CoreVM 启用单参 `size`。**全部 87 个 numeric 示例 compared 87 / passed 87 / failed 0 / mismatch 0 / unsupported 0**，87 不同 bytecode_fp；runtime 31/31、kernel 14/14。注意：oracle 修改需后续完整门禁回归核验（本轮未跑完整项目测试）。
- 健壮性复核：`tools/fix_roundtrip.py` 暴露 `OP-SETIDX2` 两套调用约定（MIR emitter 临时名 `__j*/__v*` 为 i,j,value；legacy exec_block 测试为 value,i,j）；已按临时名约定做显式兼容并保持 R1335/R1343 恢复；`context_digest` 刷新恢复 C7；仍见 `C31 F084`（demo_chain moving_avg 的 `lo=1` 提升到函数头）与本次 oracle 修改无关，登记为待修门禁债（未假称全量 gate 绿）；复跑 CoreVM parity 仍 **87/87 passed、mismatch=0、unsupported=0**。
- 追加实现（CoreVM 第九轮 / 多目录扩展 + switch/case）：① 对拍范围从 `numeric` 扩展到 `numeric,edge,kern,multi,multi_fn,nouns,proj` 共 110 个候选样例；runner 默认实参对齐 `mir_eval.run_all`（`i64` 无形状与无形状参数给标量 `2`），并允许同一文件多函数时选首个入口函数、函数表由 CoreVM 编译执行。② 实现 `switch/case/otherwise`：`StmtKind::Switch`、parser、AST 执行、CoreVM lowering（switch 值存临时变量，逐 case 用 `==` + `JumpFalse` 链，otherwise 兜底），新增测试 `switch_case_in_ast_and_core_vm`（AST↔CoreVM↔`.mcbc` roundtrip 三次运行）。③ 修 Python 语义原点标量装箱：`_apply_op` 入口把裸 int/float 统一装箱标量 `Arr`，`OP-SETIDX/OP-SETIDX2` 用 `_f(v)` 取值（修复 `clip.m` 的 `i64` 标量写入失败）。④ 实测：runtime **32/32**、kernel 14/14；对拍 **compared 108 / passed 108 / failed 0 / mismatch 0 / unsupported 6**，108 个不同 `bytecode_fp`，`sample_set_fp=e2c82438e34ebf88`；剩余 6 项显式分桶：`multi_or_no_output` 5（Python VM 不可驱动/未映射：pipeline/saturate/userange/combine/edge_ops）、`matlabc:UnsupportedOperator` 1（`energy.m` 的 `x * x` 行向量乘法不在切片语义）。未实现项继续显式登记，不计 pass。
- 健壮性收口：`GATE-F084` 已关闭——`tools/fix_roundtrip.py` 的 C31 断言从固定旧 C 文本升级为语义断言（`mlc_cond_cmp(&lo, 2, 1)` 条件块存在、`lo=1` 必须在块内且块前无提前提升），直接运行 `F084 PASS`；契约线同时新增一致性门/严格字段校验/真实 `ld` 链接校验，见 `docs/MAPPING_WORKSPACE_CONTRACT_DESIGN.md` 第 16 节。
- 追加实现（CoreVM 第十轮 / 目录 MIR bundle + 1D 语义对齐 + 统一验证入口）：① parity runner 对每个目录调用 `mir.py <dir>` 生成目录 MIR bundle，用完整 `by_name` 驱动跨文件函数调用（`pipeline`/`saturate`/`combine`/`userange` 从不可驱动变为真实对拍）；② 对齐项目一维向量语义：`mir.py` 对非 2D 操作数按 `OP-MUL` 逐元素降级，AST/CoreVM 的 `*` 对 1D×1D 也按元素乘执行（新增 `one_dim_vector_mul_elementwise_ast_corevm` 测试）；③ 修 Python 语义原点：1D `OP-TRANSPOSE` 返回 `1×n`、`OP-SLICE` 对 2D 按列主序线性偏移切片，使 `edge_ops` 真实可驱动；④ AST 解释器补齐 `sum/mean/max/min/any/all/diff` 内建与 CoreVM 对齐。⑤ 实测：runtime **33/33**、kernel 14/14；对拍 **compared 114 / passed 114 / failed 0 / mismatch 0 / unsupported 0**，114 个不同 `bytecode_fp`，`sample_set_fp=e2c82438e34ebf88`；契约线新增单入口 `contracts/verify_all.py [--with-runtime]` 一次跑完 validate→mapping→workspace→wiki→consistency（+可选 runtime/parity），当前 `all_green=True`。
- 追加实现（动态值最小切片 / 受限 Cell + L2 类型化 + 门禁负向自检）：① 受限 Cell 最小切片（AST 侧，保持数值 MdArray 路径不变）：词法/语法支持 `{...}` Cell 字面量与 `c{i}` 索引，新增 `StmtKind::CellAssign`、`Expr::CellIndex` 与 `Runtime::cells`；支持 `c={1,'ab',[1 2;3 4]}; n=length(c); a=c{1};`，越界报 `MATLAB:badsubscript`，Cell 当数值使用报 `matlabc:UnsupportedSyntax`，CoreVM 对 Cell 显式报 `matlabc:UnsupportedSyntax`（未实现为完整 `Value` 枚举，显式登记）。新增测试 `cell_literal_minimal_slice_and_errors`，runtime **34/34**、kernel 14/14。② 契约线新增 `contracts/typed_schema.py`（stdlib `dataclass` 严格类型模型：TargetProfile/Section/Workspace/Budget/Allocation/ScratchPool/FunctionMapping），target/function/workspace 解析统一走严格字段+类型校验；新增类型非法红样本 `bad_type.workspace.toml`，非法契约捕获 **7/7**。③ `verify_all.py --selftest-red` 在临时副本注入坏 manifest、坏生成物哈希、坏 linker：`clean_rc=0 / bad_manifest_rc=1 / bad_hash_rc=1 / bad_linker_rc=1`，证明一致性门会响；`verify_all --with-runtime` 当前全绿（parity 114/114、runtime 34/34）。
- 追加实现（Cell 切片扩展 + schema v2 manifest 绑定 + 账本交叉对账）：① Cell 扩展：支持 `c{end+1}=v`、`c{k}=v` 增长/覆写（缺口用空数组填充）、`c{end}` 读取、`disp(c)`（`fmt_disp_cell` 输出 `cell(n)` 与缩进元素）、`iscell(c)`、`[c{:}]` 在矩阵字面量内解包逗号列表；`c{:}` 独立使用仍显式 `matlabc:UnsupportedSyntax`；CoreVM 继续对 Cell 显式不支持；测试 `cell_literal_minimal_slice_and_errors` 覆盖这些行为。② `typed_schema.py` 增加 `SCHEMA_VERSION=2` 与 `SCHEMA_HASH=14df3265dd5df6be…`（规范字段签名 SHA-256）；`contract_manifest.py` 升 **format v2**，头部写入 schema_version/schema_hash，roundtrip/tamper 自检与三份 manifest 重新生成；`workspace_audit.json` 同步记录 schema 绑定，一致性门逐 workspace 校验。③ `verify_all.py` 新增 parity/runtime/plan 三账本计数交叉对账（`parity_ledger=114, runtime_ledger=114, plan=114, parity_match=True, plan_match=True`）；`--selftest-red` 与 `--with-runtime` 最终全绿。runtime **34/34**、parity **114/114**。
- 追加实现（`DType::Char` 真实区分 + Rust typed schema v2）：① `matlabc-rt` 新增 `DType::Char`（独立 dtype/name，运算提升到数值 dtype），runtime 字符字面量在 AST 与 CoreVM 均保留 Char；CoreVM 新增 `MakeCharRow` opcode；`ischar` 在 AST 与 CoreVM 按真实 dtype 返回（数值数组/运算结果为 0，字符字面量为 1）；新增测试 `char_dtype_distinct_and_ischar_ast_corevm`，runtime **35/35**、kernel 14/14。② 新增独立 crate `rust/matlabc-contracts`（`serde`+`toml`+`serde_json`，本地离线缓存可构建）：`TargetProfile/Section/Workspace/Budget/Allocation/ScratchPool/FunctionMapping/FunctionsFile` 全部 `deny_unknown_fields` 严格模型；内建 SHA-256 计算规范签名哈希，与 Python `SCHEMA_HASH=14df3265dd5df6be…` 逐字节一致；实现 MCBC manifest v2 二进制解码、checksum/version/schema 绑定校验与篡改拒绝。离线测试 **3/3**（schema hash 对拍、有效/非法 TOML 校验、manifest 验证与篡改拒绝）。③ `verify_all.py --with-runtime` 接入 Rust contracts 校验：schema hash 匹配、三套 manifest 验证通过、非法 workspace 红样本被拒绝、自检通过；输出 `VERIFY-ALL-RUST-CONTRACTS ... ok=True`。
- 追加实现（`DType::String`/双引号字符串 + Rust manifest 编码闭环 + 样本登记 + 零告警）：① `matlabc-rt` 新增 `DType::String`；runtime 词法/语法支持 `"..."`（`""` 转义），新增 `Expr::StringLit` 与 CoreVM `MakeStringRow` opcode；`isstring` 在 AST/CoreVM 按 dtype 判定；String 参与数值运算显式报 `matlabc:TypeError`；`disp(string)` 输出文本；新增测试 `string_dtype_and_isstring_ast_corevm`（String/Char/数值三者区分、AST↔CoreVM 一致、`s+1` 报错、`disp` 文本）。② `rust/matlabc-contracts` 新增 `encode_manifest`/`canonical_payload_bytes`/`roundtrip_manifest_file` 与 CLI `roundtrip-manifest`/`encode-manifest`：从现有 Python 生成的三份 manifest 解码后由 Rust 重新编码，与原始字节**逐字节一致**（`MANIFEST-ROUNDTRIP-OK`），并接入 `verify_all --with-runtime`（`roundtrip_manifests` 三项全 True）。③ `failure_samples.json` 新增 Cell/String 行为与错误样本（共 42 例），`unsupported.registry.json` 更新 Cell/String 条目并新增 `U-CORE-CELL`/`U-STR-OP`（共 9 条）。④ 清理 runtime crate Rust 告警（unnecessary parentheses 与 dead_code），`cargo test` 零 warning；runtime **36/36**、parity **114/114**、passed **164**。
- 追加实现（Rust 独立生成 manifest + String 连接/比较/class + 样本机检）：① `matlabc-contracts` 新增 `generate_manifest(workspace.toml, generated_dir, rule_set_hash, evidence_root, c_rc, rust_rc)`：用 typed `Workspace` 校验 + 原始 TOML 结构 + 生成物 SHA-256 计算 payload（`used_bytes`/`budgets`/`allocations`/`scratch_pools`/`generated_sha256_16`/`compile_checks`），再调用 `encode_manifest` 产出完整 MCBC v2；CLI 新增 `generate-manifest`。三套工作区下，Rust 独立生成字节与 Python 生成 manifest **逐字节一致**（lib 测试新增 `manifest_generation_from_toml_matches_python_bytes_for_all_workspaces`），并接入 `verify_all --with-runtime`（`generated_manifests_match` 三项全 True）。② String 运维扩展：`+` 字符串连接、`==/~=/< <=/>/>=` 字典序比较、`class` 内建（返回 `char` 类名，支持 `double/single/int64/int32/uint32/logical/char/string`）；String 与 char/数值混合运算显式 `matlabc:TypeError`；`disp` 文本输出保持。新增测试 `string_concat_compare_class_ast_corevm`，runtime **37/37**。③ 机检：新增 `rust/matlabc-contracts/tests/spec_machine_check.rs`（dev-dependency `matlabc-runtime`），校验 `failure_samples.json`（44 例）结构、ID 唯一、`implemented` 布尔、错误样本可执行期望（`IDX-03/BCAST-02/CELL-04/05/STR-02/05` 等），并验证 `unsupported.registry.json`（9 条）字段完整、`U-CORE-CELL`/`U-STR-OP` 实际触发；同时修复上轮新增错误样本把错误码误写入 `implemented` 的字段形状问题。Rust contracts 测试 **6/6**（4 lib + 2 integration）。④ 最终验收入口 `verify_all --with-runtime --selftest-red` 全绿：runtime 37/37、parity 114/114、Rust 生成/roundtrip/校验三套全 True、红蓝自检与三账本交叉对账通过，passed **165**。
- 追加实现（Rust 权威 manifest 写入 + String 函数/逻辑扩展 + 结构化样本机检）：① `pilot_workspace.py` 改为调用 `matlabc-contracts generate-manifest` 作为**权威写入**（先与 Python 编码逐字节校验，一致才写入；二进制缺失/构建失败时显式回退并记录 `python-fallback`，可 `MATLABC_CONTRACT_WRITER=python` 强制回退）；三套 `workspace_audit.json`/`workspace_pilot_ledger.json` 记录 `manifest_writer=rust`，`verify_all --with-runtime` 强制 `rust_writer_ok=True`。② String 扩展：`char("ab")`↔`string('ab')` 转换、`strcat`（任意 char/string 行拼接，任一 String 则输出 String 否则 Char）、`strcmp`（char/string 文本比较）、`isrow`/`iscolumn`；字符串索引保持 String dtype（`"abcd"(2)` 仍为 String）；AST 与 CoreVM 双实现并新增测试 `string_conversion_strcat_strcmp_logic_ast_corevm`，runtime **38/38**、零 warning。③ 失败样本新增结构化可执行字段 `expect_vars`/`expect_text_vars`/`expect_output`/`expect_output_contains`/`executable`；`failure_samples.json` 共 **45 例**，Rust 集成测试统一驱动 11 个结构化/可执行样本并验证 `unsupported.registry.json` 9 条（`U-CORE-CELL`/`U-STR-OP` 等实际触发）；Rust contracts 测试 **6/6**。④ `verify_all --with-runtime` 修正为先 `cargo build` 重建 `matlabc-runtime.exe` 再做 CoreVM 对拍，避免旧二进制；最终 `verify_all --with-runtime --selftest-red` 全绿（runtime 38/38、parity 114/114 mismatch0 unsupported0、Rust writer=rust、生成/roundtrip/verify 三套全 True、selftest-red 与三账本对账通过，passed **166**）。
- 追加实现（Python 编码降级 + String 边界/赋值 + 全样本分类机检 + CI 固定门禁）：① `pilot_workspace.py` 默认路径不再先跑 Python `contract_manifest.encode`，只由 Rust 权威生成后 `CM.decode` 校验字段；Python 编码器仅作构建失败回退与 `verify_all` 的 `VERIFY-ALL-PY-ENCODER-PARITY` 字节回归（三套全 True）。② String 继续补齐：`strcmpi`、混合 char/string 的 `strcat`、1 字符字符串索引赋值 `s(2)="X"`（AST/CoreVM 一致，>1 字符显式 `matlabc:TypeError`，越界增长 `MATLAB:badsubscript`）、多行 string 数组 `string(['ab';'cd'])` 显式 `matlabc:UnsupportedSyntax`；新增测试 `string_strcmpi_assign_boundary_ast_corevm`，runtime **39/39**、零 warning。③ 失败样本全部完成结构化/分类机检：`failure_samples.json` 共 **47 例**（20 structured、7 executable、16 tool_suite、2 runtime_unit、1 registry_behavior、1 unimplemented），Rust 集成测试要求每个 `implemented=true` 案例必须有 `check_kind`，无结构化字段者必须有 `verified_by`；实际执行 20 个结构化样本 + 7 个错误样本，当前全部通过；新增 STR-07/STR-08。④ `verify_all --with-runtime` 接入 `PY-ENCODER-PARITY`；`.github/workflows/ci.yml` 新增 Rust toolchain 步骤与固定验收 `python contracts/verify_all.py --with-runtime --selftest-red`；契约脚本优先使用 Python 3.11 标准库 `tomllib`，Rust 构建/测试支持离线失败后联网重试。⑤ 最终全绿：runtime 39/39、parity 114/114 mismatch0 unsupported0、Rust contracts 6/6、manifest writers 全 rust、Python 编码对拍三套 True、selftest-red 三坏样本全捕获、三账本交叉对账 114，passed **167**。
