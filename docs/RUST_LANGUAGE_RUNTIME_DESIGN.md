# matlabc-rt：MATLAB 兼容语言运行时（解析并执行 .m）总设计

## 0. 定位与单一来源
- `matlabc-rt` 是**运行时直接解析并执行 MATLAB `.m`/字节码的语言运行时**（Loader → Lexer/Parser → Compact/HIR → Bytecode → VM → Value/Heap/GC/Stdlib/Classes → REPL），不是只服务生成代码的数值辅助库。
- 当前 `rust/matlabc-rt 0.1.0` 仅是数值 Value Kernel 原型（MdArray/COW/Result/基础算子），作为 `matlabc-rt-core` 的演化起点；不得冒充完整 Language Runtime。
- 同一主题只保留一份文档/图/计划：本文件是唯一总设计；契约见 `docs/RUNTIME_CONTRACT.md`；图与交互见 `docs/diagrams/rust-language-runtime/` 与 `docs/RUST_ARCHITECTURE_INTERACTION.md`；机器计划见 `flow/fullscale_r1594/rust_language_runtime_plan.json`。所有修改原地更新，禁止再建版本后缀副本。
- 四层口径永不混算：`C legacy`（C2 3180/3180）、`kernel-mvp`、`language-runtime`（本设计）、`Python VM Oracle`（`translate/mir_eval.py`）。

## 1. 目标与非目标
**目标**：`Runtime::eval_str/eval_file/load_module/call/repl` 可嵌入；运行时解析 `.m` 并执行；动态语义与错误栈完整；支持解释与 AOT 互调；未支持项显式 `Unsupported`（identifier/file:line:span），绝不静默跳过/不计 pass。
**非目标（显式拒绝并登记）**：完整 Simulink/App Designer/图形 UI、Java/Python 接口、完整 MEX/工具箱生态、VLA 主契约、实时 JIT（后续评估）、分布式/并行 pool、完整 MAT v7.3/HDF5（先支持自有字节码/序列化与 MAT v5 只读子集）。

## 2. 架构与 Crate 边界
```
宿主/CLI/REPL
  → matlabc-rt（facade: Runtime/Session/Policy/Capabilities/Error/REPL）
     ├ matlabc-rt-loader    .m/.mcbc/.mat子集读取、hash/mtime/path依赖、缓存、旧MIR文本兼容桥
     ├ matlabc-rt-syntax    Lexer → Parser → AST（source span；转置/字符串歧义、命令语法、块注释）
     ├ matlabc-rt-compile   Resolver（workspace/path/pkg/private/@class/nested/闭包）→ HIR → Bytecode+verifier+source map/ModuleCache
     ├ matlabc-rt-vm        Frame/CallStack/OperandStack/Dispatch/EndContext/nargout/cs-list/异常表/限额/中断
     ├ matlabc-rt-core      Value 动态类型族/MdArray 列主序/strides/View/COW/Heap/GC/Error
     ├ matlabc-rt-stdlib    内建函数/算子/数学/字符串/元胞/结构/转换/IO(capability)
     ├ matlabc-rt-classes   classdef/@class/+pkg/private/属性/方法/运算符重载/继承/值类与handle类
     └ matlabc-rt-cli       CLI/REPL/批处理
matlabc-rustgen（AOT 桥）→ 链接同一 matlabc-rt facade，不另造语义
```
语义三明治：`MATLAB 源码 → Loader/Syntax → Resolver/HIR → Bytecode/Verifier → VM → Value/Heap/Stdlib/Classes`；Python VM 仅 Oracle；C 后端冻结遗留/嵌入式参考。

## 3. 运行时执行流程（端到端）
1. `Runtime::new(config)` 初始化 builtins/classes/path/workspace/错误注册表/Capability/限额。
2. 输入 `eval_str/eval_file/load_module/repl` → Loader 编码/路径规范化/hash；`load_mir_text` 仅旧 MIR 兼容输入。
3. Lexer → Parser → AST（节点带 file:line:col）；无法解析/不支持的语法立即 `RtError(kind=Syntax/Unsupported, identifier=...)`。
4. Resolver/HIR：解析名字/路径/类/嵌套/闭包；标注 `end` 上下文、nargout/cs-list 需求；HIR 降级/类型提示可选。
5. Compile：生成 `.mcbc` Bytecode Module（常量池/函数表/类表/字符串/依赖/来源段/行表）；verifier 校验栈深/槽位/跳转/异常表/EndCtx 闭合；写入依赖感知 ModuleCache。
6. VM 执行：Frame{locals, operand_stack, nargout, end_ctx, callsite, try_stack}；Dispatch 到绑定函数/闭包/类方法/内建/AOT；纯值操作走 core；异常经异常表展开并附 stack trace；限额/中断协作检查。
7. 返回 `Result<OutputList, RtError>`；REPL/脚本更新 workspace/输出；GC/缓存/能力审计收尾。
**错误失败路径**：任何层只返回 `RtError`（可被 `try/catch` 捕获）；宿主 FFI 边界才允许 `catch_unwind` 作最后防线；禁止空 catch 或静默降级。

## 4. Value / 内存 / GC / 索引 / 调用契约
- **Value 族**：`Double/Single/Int8..64/UInt8..64/Bool/Char/String/Complex/Cell/Struct/FunctionHandle/Object/MException/Empty`；统一 `dims: Vec<usize>`（1-D/2-D 为主，0-D 即 `[1,1]`，VLA 不进主契约）；列主序 storage+strides，切片/转置/视图共享 `Storage`（`View`）；数值大数组 COW。
- **dtype/数值**：f64/f32/int/uint 显式规则表（提升/舍入/整数饱和或转换/复数/NaN/Inf/-0）；bool 比较输出 Bool；char/string 双模型。
- **Heap/GC 设计决定**：`Heap` 为 slab + generational handle（代际检查防悬垂），对象 handle 不暴露裸引用；GC 采用**非移动标记-清扫 + 写屏障记录灰对象**，safepoint 在语句/调用/分配阈值；REPL 空闲可增量；数值数组由 Arc COW 管理不进入 GC 图。
- **索引/赋值**：1-based；`A(i)` 线性、`A(i,j)` 二维、`A(:)` 列主序展平、逻辑 mask、切片、`A(idx)=[]` 删除、越界写零填充扩容；`end` 由 `EndContext` 绑定当前维长度；右侧先求值再写，COW/别名隔离。
- **广播/空/拼接**：右对齐 trailing dims 隐式扩展；空数组/拼接规则显式表；非法形状 `ShapeMismatch`。
- **调用/多返回**：`nargout` 沿调用传播；`OutputList` 支持 cs-list 展开与多返回值绑定；`varargin/varargout/nargin`；函数句柄/匿名函数显式捕获环境（值拷贝 vs 句柄引用）；递归/调用深度/步数/内存限额。
- **类/方法**：值类拷贝语义、handle 类引用语义；`classdef/@class/+pkg/private` 解析；属性访问/方法/运算符重载/继承/抽象/静态；未实现特性 `Unsupported` 带类/方法/行号。

## 5. 接口、字节码、解析/缓存、REPL 精化
**Facade API（契约）**：`Runtime::new(RuntimeConfig) -> RtResult<Runtime>`；`eval_str(src, EvalContext) -> RtResult<OutputList>`；`eval_file(path)`；`load_module(bytes)`；`call(name,args,nargout)`；`repl() -> ReplSession`。Trait：`SourceProvider / Host / NativeFn`。
`RtError { identifier, message, file, line, col, stack, kind }`，`kind ∈ Syntax|Resolve|Type|Shape|Index|Unsupported|Capability|Limit|Internal`；错误 identifier 示例：`MATLAB:UndefinedFunction`、`MATLAB:UndefinedVariable`、`MATLAB:badsubscript`、`MATLAB:dimagree`、`MATLAB:nonLogicalConditional`、`matlabc:UnsupportedSyntax`、`matlabc:CapabilityDenied`、`matlabc:RuntimeLimit`。
**`.mcbc`**：magic `"MCBC"` + format_version + contract_abi + runtime_abi + compiler_version + flags + checksum；段：Constants/Functions/Classes/Strings/Dependencies/Provenance（source_hash/corpus_fp）；指令族：栈/局部槽、IndexGet/IndexSet/DeleteIndex/EndCtx、Binary/Unary/Compare/Logical（semantics 表）、Call/Apply/Return/Nargout、Jump/ForInit/ForNext/Break/Continue、Try/Catch/Throw、ImportPkg/LoadClass、Disp/Assert；verifier 校验栈深/槽位/跳转/异常表/EndCtx/类引用/未登记 opcode（拒绝加载）。
**Cache key**：`sha256(source_bytes)|normalized_path|contract_abi|runtime_abi|compiler_version`；依赖图含路径项/文件 hash/包/private/父类；失效重编译（不静默用旧字节码）。
**Resolve 顺序**：脚本 caller workspace → 当前函数局部/nested → 当前类/父类 → 当前目录 → path 列表目录（`+pkg/private` 规则）→ builtin；动态 eval/feval/字段运行时解析并缓存依赖。
**REPL 协议**：`EvalRequest/Incomplete/ValueOut/ErrorOut/Interrupt/WorkspaceSnapshot/SetPath/Shutdown`；多行未闭合返回 Incomplete；Ctrl+C 协作式中断（每 N 条指令检查）；workspace 持久化，函数作用域隔离。
**Capability**：`FsRead/FsWrite/Net/Process/Env/Time` 默认受限；显式授权+审计；每 Session 独立执行上下文；注册表启动后不可变，无全局可变状态。

## 6. 与现有项目的深度融合（唯一资产接口）
| 现有资产（真实路径） | 新定位/接口 | 融合规则 |
|---|---|---|
| `translate/operators.py` | 单源算子/谓词元数据 | 导出 `operators.contract.json`（id/arity/dtype/shape/errors/impl_status），Rust semantics 表生成；门禁校验 Python/Rust/C 一致；不手抄第二份 |
| `translate/mir.py` + MIR 文本 | 旧前端/MIR 兼容输入 | 冻结新增特性；`loader.load_mir_text` 只读兼容桥；新 `.m` 解析由 `matlabc-rt-syntax` 负责 |
| `translate/mir_eval.py` | Python VM Oracle | 仅差分/真值参照（记录 corpus_fp/输入形状/来源）；Runtime 永不依赖 Python |
| `rust/m2c` + `c_runtime` | C 后端冻结遗留 | 只修安全/回归；C2 3180 单独层；旧 `vm.rs` 不扩展；禁止新功能继续写入旧 emitter |
| `rust/matlabc-rt 0.1.0` | Value Kernel 原型 | 迁移为 `matlabc-rt-core`；旧 AOT 快照兼容；旧测试只证 kernel |
| `tools/m2c_rust.py`/`rust_mvp_project` | AOT 桥 `rustgen` | 生成 Cargo 工程链接同一 `matlabc-rt` facade；manifest 绑定 contract_abi/runtime_abi/bytecode_version/semantic_hash；解释/AOT 互调不绕过 Runtime |
| `tools/check_all.py`/`flow/gates*` | 55 门禁体系 | 保留现有 55 门；规划 `check_runtime_contract`、`check_runtime_sociology`（source_hash/corpus_fp/ledger 同源）、`check_runtime_no_skip`（known/skip/rejected 不计 pass） |
| `translate/examples/numeric`、`numeric.expected`、`gen_cases.py` | 黄金语义/真值输入 | 先跑 numeric 子集，再扩动态语法；mismatch 必须带文件行号/形状/类型/契约版本 |
| `flow/fullscale_r1594/*` + `KNOWN_LIMITS.md` | 分层账本/债务 | `runtime-ledger` 与 C2 分列；每项 `supported/unsupported(identifier)/known/skipped/rejected`，owner+复评日，不永久豁免 |

## 7. 旧资产/AOT 关系
- 解释主线：`.m → AST → HIR → .mcbc → VM`；`.mcbc` 可缓存但必须经 verifier/版本/来源校验。
- AOT 桥：`matlabc-rustgen` 生成 Rust 函数/模块，经 `register_native` 注入 VM；与解释共用 Value/Error/Index/GC 语义；生成物只是加速/交付，不是第二语言。
- C 后端：冻结参考/嵌入式；不再扩 struct/union/位域；C2/旧 kernel 与新 Runtime 分层统计，禁止合成 100%。

## 8. 实施路线 M0–M8（进入/退出/回滚；方案未完成前不测试）
| 阶段 | 进入条件 | 交付/退出条件 | 回滚点 |
|---|---|---|---|
| M0 契约冻结 | 本设计评审通过 | `operators.contract.json` 规格、Runtime Contract/ABI、分层 ledger schema、旧 kernel 降级标注 | 仅规格/配置，不影响旧行为 |
| M1 语法前端 | M0 | `matlabc-rt-syntax` AST 节点表/词法语法/错误码/Unsupported（span）；保留 `load_mir` 桥 | syntax 独立 crate 可禁用 |
| M2 编译/字节码 | M1 | Resolver/HIR/Bytecode+verifier+.mcbc/cache/依赖失效/source map | 字节码版本可拒绝旧缓存 |
| M3 VM 垂直切片 | M2 | `eval_str/eval_file` 直接解析执行矩阵/索引/end/控制流/多返回/try-catch；不依赖 C 生成/m2c | 可回退 Oracle 对照（只读） |
| M4 动态对象 | M3 | Value 族/Heap/GC/COW、cell/struct/char/string/complex/int、varargin/闭包/eval/feval/REPL/workspace/path | 能力/动态特性 flag 可显式拒绝 |
| M5 类/包 | M4 | classdef/@class/+pkg/private/属性/方法/重载/继承/handle；未实现显式 Unsupported | 旧类路径拒绝逻辑不变 |
| M6 标准库/IO | M5 | stdlib/IO/格式化/时钟/随机/capability/序列化/MAT v5 子集 | capability 可关闭到安全默认 |
| M7 AOT 桥 | M3/M6 | rustgen 链接同一 facade，解释/AOT 互调，manifest 绑定版本/来源 | 可回退纯解释模式 |
| M8 硬化 | M7 | 模糊/属性/资源/panic 边界/SAN/FFI/跨平台；**此阶段前不恢复测试门禁** | 各门禁独立开关，失败不发布 |

## 9. 风险登记与设计决定
| 风险/歧义 | 决定/缓解 |
|---|---|
| `'` 转置 vs 字符串、命令语法、`end` 嵌套 | Lexer/Parser/Resolver 显式规则表 + span；不用正则猜；Unsupported 明确 |
| COW 别名/句柄循环引用 | 数值 Arc COW；对象 generational handle + 非移动标记清扫 GC；赋值右值先行 |
| path/类动态解析缓存过期 | 依赖图+hash+mtime；版本不匹配拒绝加载并重编译（显式 Warning） |
| nargout/cs-list 多返回错位 | OutputList 一等值；Call 带 nargout；verifier/测试设计覆盖 |
| panic/错误跨 FFI | 内部只用 Result；FFI 边界 C-ABI/Result + catch_unwind 最后防线 |
| 性能 vs 正确性 | 先语义/契约稳定；ModuleCache/帧复用/常量池/热点算子，JIT 后置 |
| C/AOT/旧前端诱使加功能 | 冻结旧 mir.py/rust m2c/C；新能力只加 Runtime；分层账本 |

## 10. 方案图/流程图/交互与追溯
- 架构图：`docs/diagrams/rust-language-runtime/rust-language-runtime-architecture.html`（本地 `D:/project/archify` v3.3.4；showcase pass；无 resolved crossover；未做人工知觉评审）
- 执行/交付流程图：`docs/diagrams/rust-language-runtime/rust-language-runtime-workflow.html`（showcase pass）
- 交互说明：`docs/RUST_ARCHITECTURE_INTERACTION.md`；契约：`docs/RUNTIME_CONTRACT.md`；机器计划/总览：`flow/fullscale_r1594/rust_language_runtime_plan.json` / `.html`。
- 本次为本方案最后一次 Archify 重绘；后续不更新 Archify 产物，仅本地文档原地迭代并保留 Git 历史。

## 11. 下一步建设性意见（P0）
1. 落地 `operators.contract.json` schema 与 `translate/operators.py` 逐字段映射规格（只做契约，不加算子）。
2. 冻结 AST 节点表、语法错误码表、Unsupported registry（含转置/字符串/命令语法/矩阵/匿名/嵌套/classdef/end 上下文）。
3. 冻结 `.mcbc` 指令表 + verifier 不变量 + ABI/version/cache key 策略，再进入编译器/VM 实现。
4. 评审 Runtime API + REPL 事件协议 + capability/GC 设计；通过后以 M3 `eval_str/eval_file` 垂直切片作为第一个可执行里程碑。
5. 方案完成前继续不跑测试；恢复测试须用户明确授权；每阶段只产出设计/契约/迁移/回滚文档。


---

# 方案完成判定与 M0 可开工工件规格（同一文档原地补充）

## A. 方案完成判定清单（设计层）
| 维度 | 完成状态 | 唯一落点 |
|---|---|---|
| 定位/边界/四层口径 | 完成 | 本文 §0–1；`docs/RUNTIME_CONTRACT.md` |
| 运行时总架构/分层 crate | 完成 | 本文 §2、§7；唯一架构图 |
| 端到端执行/错误/异常/REPL 流程 | 完成 | 本文 §3、§5；唯一流程图/交互说明 |
| Value/Heap/GC/COW/索引/类型规则 | 完成（设计决定已冻结） | 本文 §4；`RUNTIME_CONTRACT.md` |
| 现有资产深度融合（operators/mir/mir_eval/m2c/kernel/rustgen/gates/corpus） | 完成 | 本文 §6；资产映射表 |
| 迁移阶段 M0–M8 进入/退出/回滚 | 完成 | 本文 §8 |
| 风险/红线/不测试约束 | 完成 | 本文 §9；计划 JSON `redlines` |
| 唯一文档/图/计划追溯 | 完成 | `docs/` 三份文档 + `docs/diagrams/rust-language-runtime/` + 唯一计划 |
**结论：方案与流程设计已完成、可进入 M0 实施；运行时实现尚未开始（M0–M8），按约束未运行项目测试。**

## B. M0 契约工件 schema（规格，非实现）
### B1 `operators.contract.json`（由 `translate/operators.py` 单向导出）
字段：`schema`（operator-contract/1）、`source`（translate/operators.py + hash）、`semantics_version`、`operators[]`：
`{id, matlab, c_symbol, arity:{min,max}, dtype_rules:[{operands,result,promotion}], shape_rules:[{operands,result,broadcast}], errors:[identifier...], impl_status: c|python|rust|planned, source_ref}`。
生成物：Rust `op_contract.rs`（表驱动 dispatch/arity/dtype/shape）；Python/C 对账门禁只读同一 JSON；禁止手写第二份算子表。implementation status 必须显式 `implemented|unsupported|planned`，未实现走 `Unsupported`。

### B2 `unsupported.registry.json`
字段：`{id, kind: syntax|operator|class|method|io|capability|limit, identifier:"matlabc:Unsupported...", source_pattern, reason, owner, introduced_round, re_eval_date, tests_resume_after}`。任何 unsupported 节点/构件在 parser/resolver/VM 必须产出对应 identifier + file:line:col；禁止用 `KNOWN` 永久吞掉，复评日必填。

### B3 `runtime-ledger/v1`（单源报告 schema）
字段：`run_id, git_commit, contract_abi, runtime_abi, bytecode_version, source_hash, corpus_fp, layers{c_legacy, kernel_mvp, language_runtime, oracle}, supported, unsupported_by_id, known, skipped, rejected, failed, passed, skipped_not_pass:true, evidence_paths[]`。`passed/(passed+failed)` 为唯一通过口径；skipped/known/rejected 永不并入 pass；C legacy 与 language-runtime 分列。

### B4 AST 节点表（冻结清单：后续只增不改名）
- 源单元：`ScriptFile / FunctionFile / ClassFile / ScriptBody`；声明：`FunctionDecl{name,params,nargout,varargin,varnargout,nested[],private[],span}`、`ClassDecl{name,attrs,super,properties,methods}`、`Property/MethodDecl`。
- 语句：`ExprStmt / Assign{lhs,rhs} / MultiAssign / If{then,elseif,else} / For{var,range,body} / While / Switch / TryCatch / Break / Continue / Return / Global / Persistent / CommandSyntax / Unsupported`。
- 表达式：`Literal{Number|String|Char|Bool|Empty|Cell|Struct|Colon} / Name / End / IndexGet{callee,args} / FieldGet / DynamicField / Call / MethodCall / Binary / Unary / LogicalShortCircuit / Range / MatrixLiteral / AnonymousFn{captures} / FunctionHandle`。
- 规则不可省略：`'` 转置 vs 字符串、`.` 字段 vs `.*`/`./`、命令语法、块注释/续行、矩阵行分隔（`;`/换行）与空格分隔、`end` 上下文、索引 vs 调用由 resolver 决定；每个节点必带 span。
### B5 `.mcbc` 指令表（分组冻结；每条须有 stack_before/after、operands、verifier 约束）
`PushConst/Pop/Dup`；`LoadLocal/StoreLocal/LoadCapture/StoreCapture/LoadGlobal/StoreGlobal`；`MakeCell/MakeStruct/FieldGet/FieldSet/Colon/Empty`；`IndexGet/IndexSet/DeleteIndex/EndCtx`；`Binary/Unary/Compare/Logical`（经 op_contract）；`Call/Apply/Return/Nargout`；`Jump/JumpIf/ForInit/ForNext/Break/Continue`；`TryBegin/TryEnd/Throw/Catch`；`ImportPkg/LoadClass/MakeHandle`；`Disp/Assert`。`EndCtx` 必须成对且位于索引表达式内；`Return` 输出数需满足 nargout/varargout 契约。
### B6 错误 identifier 表（最小集）
`MATLAB:UndefinedFunction/UndefinedVariable/badsubscript/dimagree/nonLogicalConditional/TooManyOutputs/NotEnoughInputs/IndexOutOfBounds/ConversionTo*`；`matlabc:UnsupportedSyntax/UnsupportedOperator/UnsupportedClass/UnsupportedIO/CapabilityDenied/RuntimeLimit/InternalBudget/BytecodeInvalid/BytecodeVersionMismatch/SourceEncoding`。同一错误在 parser/RESOLVER/VM 只产 identifier+span，不互造别名。

## C. 开工顺序与退出评审（不变）
M0 输出以上 B1–B6 schema + `runtime-ledger` schema + 版本/ABI/回滚点并由评审冻结；M1 只做 AST/语法；M2 只做 Resolver/HIR/Bytecode/verifier/cache；M3 做 `eval_str/eval_file` 垂直切片；M4+ 动态/类/标准库/AOT/硬化。**方案完成前不测试；图/文档/计划只原地更新，不新建版本后缀副本，不再更新 Archify 产物。**

## 12. 实现进度（原地更新，方案图不重绘）
- 已实现垂直切片：`rust/matlabc-runtime`（Lexer→Parser→AST→解释执行；`Runtime::new/eval_str/eval_file/get_var`）：脚本、矩阵字面量、2-D 矩阵乘/标量广播、+ - * / .* ./ .^ ^ 比较/逻辑、1-based 线性/二维索引、`A(end)`/`A(:,end)`/`A(i,:)`/`A(:)`、一维索引赋值扩容、if/elseif/else、for range、while、break/continue/return、disp/size/zeros/ones/numel/length；错误 `RtError{identifier,line,col,kind}`；显式 `Unsupported`（函数定义、字符串/转置、cell/struct/类、矩阵除法、二维越界分配等）。
- 单测：runtime slice **9/9**、kernel **14/14**；账本 `flow/fullscale_r1594/rust_language_runtime_ledger.json`；M0 工件 `runtime_contracts/operators.contract.json`（68 ops）与 `unsupported.registry.json`（6 entries，含复评日）。
- 仍未实现（计划中）：M1 完整语法（函数/classdef/字符串转置/命令语法）、M2 `.mcbc`/verifier/ModuleCache、M3 函数/异常/多返回/REPL 切片扩展、M4+ 动态对象/类/标准库/AOT/硬化。未实现的项显式 Unsupported/登记，不计 pass。
- 按用户约束：本地 Archify 图已最终封存，本批不重绘；方案/流程设计仍为唯一基线，后续只做代码实现与原地文档状态更新。

- 追加实现（M0 工件齐备 + M1 函数切片）：新增机器契约 `runtime_contracts/ast.nodes.json`、`mcbc.opcodes.json`、`errors.contract.json`；`unsupported.registry.json` 7 条带复评。`rust/matlabc-runtime` 支持单返回用户函数（参数局部作用域、函数间调用、递归深度 64、缺返回值显式 UndefinedVariable）；多输出函数显式 `matlabc:UnsupportedSyntax`。单测 runtime **11/11**、kernel **14/14**；`.mcbc` 编译/verifier/ModuleCache、异常/多返回/REPL 仍 planned。

- 追加实现（M3 多返回切片）：支持多输出函数定义 `function [s,p]=sp(a,b)`、多赋值 `[x,y]=sp(2,3)`、`[r,c]=size(A)`（1/2 输出），单输出函数与递归保持；单输出函数被请求多于其返回数时报 `MATLAB:TooManyOutputs`；缺返回变量报 `MATLAB:UndefinedVariable`。单测 runtime **12/12**、kernel **14/14**；unsupported registry 更新 7 条（nested/strings/struct/class/matdiv/2D扩容/M2字节码与try-catch-REPL），`.mcbc` 编译/verifier/缓存仍 planned。

- 追加实现（M2 容器/校验/缓存起步）：`Runtime::compile(src,file)` 产出 `CompiledModule{McbcHeader(magic MCBC, format_version 1, contract_abi 0.2, runtime_abi 0.1, compiler_version 0.1, flags, checksum fnv1a64), file, source_len, function_count, stmt_count, cache_key}`；AST verifier 拒绝重复函数/参数/空返回（`matlabc:BytecodeInvalid`）；内存 ModuleCache 按 hash(file,src,版本) 命中并由 `cache_stats()` 计数；`eval_str/eval_file` 走编译缓存后执行。单测 runtime **13/13**、kernel **14/14**。仍待：AST→字节码指令流 lowering、`.mcbc` 磁盘序列化/反序列化、磁盘 ModuleCache/依赖失效、try-catch/varargin/REPL。

- 追加实现（参照 Octave 源码，非提交源码）：本地只读参照 `E:/matlabc/external/octave-src`（`https://github.com/gnu-octave/octave.git` commit `12346efce306`，GPL-3.0-or-later，仓库外未纳入 git，源码/二进制均不提交）；查阅 `libinterp/corefcn/numeric/mappers.cc`（round：最近整数且 .5 远离零；sqrt/exp/log/log10/sin/cos/tan 映射）与 `liboctave/numeric/lo-mappers.*` 实现依据。Rust 运行时新增内置 math：round/fix/floor/ceil/abs/sqrt/exp/log/log2/log10/sin/cos/tan 与 mod/rem（`mod=x-floor(x/y)*y`、`rem=x-fix(x/y)*y`、y==0 返回 x；标量广播/同形），参照清单 `flow/fullscale_r1594/runtime_contracts/octave_reference.json`。单测 runtime **14/14**、kernel **14/14**。
- 已知语法歧义确认：`[5 -7]` 当前被解析为 `5 - 7`（M1 矩阵空格/负号歧义待修）；测试使用逗号/分号或待后续 M1 处理。

- 追加实现（M1 矩阵空格/负号歧义）：Lexer 跟踪方括号深度与空白/前操作数状态；`[5 -7]` 解析为两列 `[5, -7]`，`[5 - 7]` 仍为减法 `-2`；测试覆盖。单测 runtime **14/14**（原 Octave math/mod/rem 测试同时验证该歧义）、kernel **14/14**。Octave 参照仍仅本地仓库外只读，不入库。

- 追加实现（M3 控制流/Octave 参照数学）：支持 `try ... catch ... end` 控制流（无 catch 绑定；捕获 RtError 后执行 handler，成功则跳过 handler；`catch err` 绑定 MException 仍显式 `matlabc:UnsupportedSyntax`）；补充 Octave 风格数学内建 `isnan/isinf/isfinite/sign/atan2/hypot`（元素级/标量广播）。单测 runtime **15/15**、kernel **14/14**；catch 绑定/异常对象栈与 M2 磁盘字节码/REPL 仍 pending。

- 追加实现（M3 调用上下文/REPL 基础）：函数调用维护 `nargin()/nargout()`（多赋值调用传 nargout；单调用为 1）；新增 `Runtime::repl(line)`（workspace/函数跨调用持久；REPL 仅行级接口，交互式续行/中断/事件协议待 M3）；单测 runtime **16/16**、kernel **14/14**。varargin/varargout/cs-list、catch 绑定 MException、M2 磁盘字节码/REPL 协议仍 pending。

- 追加实现（M3 参数/返回扩展，受限数值子集）：支持 `function y=sumvar(varargin)`（额外标量实参打包为数值向量 varargin，nargin() 返回总实参数；非标量 varargin 元素显式 Unsupported）与 `function varargout=multi(...)`（函数设置 varargout 数值向量，按调用方 nargout 展开为前 n 个输出；请求多于向量长度报 TooManyOutputs）。仍不支持 MATLAB 完整 cell/cs-list 语义（归 M4 动态对象，unsupported 登记）。单测 runtime **17/17**、kernel **14/14**。

- 追加实现（M2 磁盘容器/缓存）：`CompiledModule::to_mcbc_bytes` / `Runtime::dump_mcbc` / `Runtime::load_mcbc` 实现带 `MCBC` magic、format_version/contract_abi/runtime_abi/compiler_version、§fnv1a64 checksum、长度前缀 file/source 的磁盘容器 encode/decode；加载校验 magic/版本（`matlabc:BytecodeVersionMismatch`）/长度/checksum（`matlabc:BytecodeInvalid`）后重编译；`Runtime::eval_file_cached(path, cache_dir)` 以 `hash(file,source)` 命名 `.mcbc` 磁盘缓存、命中校验加载、源码变化自动新 key 失效。注意：当前 `.mcbc` 是**受校验的 source-backed 容器**（尚非 opcode 字节码流 VM），AST→opcode IR lowering 仍 pending；测试 runtime **19/19**、kernel **14/14**。

- 追加实现（M3 REPL 协议基础）：`Runtime::repl_submit(line) -> ReplResponse::{Complete(EvalOutput), Incomplete(buffer)}`，自动累积 `if/for/while/try/function` 未闭合块（ParseError missing end）直至 `end` 完成；`...` 续行无换行拼接；普通语法/运行时错误清空缓冲并显式返回；workspace/函数跨提交持久。仍待：中断/WorkspaceSnapshot 事件/完整 CLI、catch 绑定 MException、完整 cell/cs-list、AST→opcode 字节码 VM。测试 runtime **20/20**、kernel **14/14**。

- 追加实现（REPL/CLI 基础）：`request_interrupt()` 在 for/while 循环 safepoint 检查并返回 `matlabc:Interrupted`；`workspace_snapshot()/format_workspace()` 输出变量名/形状/numel；新增二进制 CLI `rust/matlabc-runtime/src/main.rs`（`--eval`/脚本文件/stdin REPL，调用 `repl_submit`，错误打印 `file:line:col: identifier: message`，退出码 1）。测试 runtime **21/21**、kernel **14/14**；完整 REPL 历史/中断 UI/事件协议、MException/catch 绑定、完整 cell/cs-list、opcode 字节码 VM 仍 pending。

- 追加实现（CLI/REPL/Octave mappers）：`Runtime::runtime_version()/manifest()/repl_history()`；CLI 支持 `--version`、`--manifest`、REPL `history`；REPL 输入历史内存记录；参照本地 Octave `mappers.cc` 语义新增 `log1p/expm1/sinh/cosh/tanh/asin/acos/atan`。测试 runtime **22/22**、kernel **14/14**；持久历史文件/事件协议、MException/catch 绑定、完整 cell/cs-list、opcode 字节码 VM 仍 pending。

- 追加实现（REPL 事件/持久历史/CLI help）：`repl_event_json(line)` 输出 JSONL 事件 `value_out/incomplete/error`（error 带 identifier/message/file/line/col）；`save_repl_history/load_repl_history` 文件持久化；CLI 支持 `--help`、环境变量 `MATLABC_HISTORY` 加载/退出保存与 REPL `history`。测试 runtime **23/23**、kernel **14/14**。仍待：M2 opcode IR/VM、MException/catch 绑定/error/rethrow、完整 cell/cs-list。

- 追加实现（REPL/CLI 事件流）：`workspace_json()` 输出 `{"event":"workspace","variables":[{"name","shape","numel"}]}`；`repl_event_json("workspace")` 可查询；CLI 新增 `--emit-events`（stdin 每行 -> JSONL value_out/incomplete/error/workspace），保留人类 REPL/--eval/文件/--version/--manifest/--help/MATLABC_HISTORY。测试 runtime **23/23**、kernel **14/14**。

- 追加实现（M4 错误/警告/返回 + 行为规范）：`error(code)` 抛 `matlabc:UserError`、`warning(code)` 记录 warnings 通道、`rethrow()` 重抛 last_error（无活动错误 `matlabc:NoError`）；try/catch 存 last_error；函数 early `return` 保留返回槽；`docs/RUNTIME_CONTRACT.md` 增行为规范/clean-room 许可证隔离，`runtime_contracts/failure_samples.json` 15 条 implemented/planned 失败样本。测试 runtime **24/24**、kernel **14/14**。Octave 仅本地只读语义参考、不入库、不作为运行时依赖；双 VM lowering/opcode VM 在当前仓库尚未存在（仅 AST 解释 + source-backed mcbc），不虚构已完成。

- 追加实现（M1/M3 字符串转置/切片范围）：单引号 char 行向量用数值 ASCII 表示（含 `''` 转义、length/index）；后缀转置 `A'`（2-D 行列互换，列主序）；索引切片范围 `A(lo:hi)`/`A(2:end-1)`（EndCtx 传入 Binary 表达式）；新增测试 runtime **25/25**、kernel **14/14**。仍待：完整 string 类/双引号字符串/空格转置歧义、MException/catch 绑定、完整 cell/cs-list、opcode 字节码 VM。

- 追加实现（M4 文本错误/警告 + 无括号 nargin/nargout）：`error('id','msg')`/`error('msg')`/`warning('id','msg')` 支持 ASCII char 行向量消息（长度>1 判为文本；单字符数值歧义显式记录）；表达式直接使用 `nargin`/`nargout`（无需括号）与 `nargin()`/`nargout()` 一致；failure_samples 新增 `ERROR-02`；测试 runtime **26/26**、kernel **14/14**。

## 14. MATLAB Runtime 一致 + 超集目标与深度联动（本轮方案更新）
- **目标口径**：以 MATLAB Runtime 语义为基线（动态类型族/数组、1-based/end/切片/删除/扩容、广播、类型提升、函数/多返回/cs-list、异常/警告/清理、cell/struct/char/string/classdef/包/路径/工作区/REPL），**超集**能力：确定性 Rust 内存/错误契约、Capability 安全策略、AOT+解释同 Core 混合、可回放事件 JSONL、结构化行为样本/失败契约、可嵌入/多会话隔离、后续探针/性能/硬件联动；不依赖 Octave 运行时/神谕，Octave 仅仓库外只读语义参考、clean-room 不复制/直译 GPL 源码。
- **深度联动**：M0 契约工件（operators/unsupported/AST/mcbc/errors/failure_samples/octave_reference）为唯一规范；现有 `translate/operators.py` 单源、旧 `mir.py` 只作 load_mir 桥、Python VM 语义原点+黄金语料/corpus_fp、C legacy 独立分层、rustgen 链接同一 Runtime Core；单源文档/图/计划原地更新，Archify 封存不更新。
- **当前实现**：`rust/matlabc-runtime` AST 解释 + source-backed `.mcbc` 容器/磁盘缓存；脚本/单多输出函数/递归/多返回/nargin/nargout/受限数值 varargs/控制流/异常捕获+受限 ErrorObject 字段/文本 error+warning/rethrow/early-return/char 行+转置/切片范围/矩阵空格负号消歧/Octave 参照 mappers/REPL JSONL 事件/历史/CLI。**未实现且显式登记**：AST→opcode 字节码 VM 与双 VM 对拍（当前无 opcode VM）、完整动态 Value（cell/struct/full string/ErrorObject stack/classdef）、完整 cs-list 展开等，分批 M4–M8 推进。
- **本轮新增**：`catch err` 受限 ErrorObject 字段（err.identifier/message/file 为 char 行；err.line/col 标量；stack/value-class 显式 Unsupported）；`error('id','msg')`/`warning` 文本；快速验证 runtime **27/27**、kernel **14/14**。
