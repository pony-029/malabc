# Runtime Contract（matlabc-rt 语言运行时）

## 1. 定位
`matlabc-rt` 是运行时解析并执行 MATLAB `.m`/字节码的语言运行时。当前 `rust/matlabc-rt 0.1.0` 仅为数值 Value Kernel 原型（演化起点 core），不冒充完整 Runtime。本文件是唯一契约来源，原地更新，不再拆分版本文件。

## 2. 输入/输出契约
`Runtime::new(RuntimeConfig)`；`eval_str(&str, EvalContext)`；`eval_file(path)`；`load_module(bytes)`；`call(name,args,nargout)`；`repl() -> ReplSession`；全部返回 `Result<OutputList, RtError>`；`RtError{identifier,message,file,line,col,stack,kind}`，kind∈Syntax|Resolve|Type|Shape|Index|Unsupported|Capability|Limit|Internal；错误必须显式、可捕获、不 panic 跨 FFI。

## 3. 值/对象/内存契约
动态 Value 族：Double/Single/Int8..64/UInt8..64/Bool/Char/String/Complex/Cell/Struct/FunctionHandle/Object/MException/Empty；数组 dims（1-D/2-D，0-D 即 `[1,1]`）+列主序 storage+strides/View；数值大数组 Arc COW；对象 Heap=slab+generational handle，GC=非移动标记-清扫（写屏障灰对象），safepoint 在语句/调用/分配阈值；1-based/end、逻辑/线性/切片/删除/扩容、隐式扩展、nargout/cs-list/多返回、varargin/varargout、类型提升/舍入/整数规则、函数句柄/闭包/惰性求值由运行时统一承载。

## 4. 执行/解析/作用域契约
脚本共享 caller workspace；函数/nested/匿名按词法作用域；Resolve 顺序：workspace→local/nested→当前类/父类→cwd→path(+pkg/private)→builtin；动态 eval/feval/字段运行时解析并记录依赖；`end` 由 EndContext 绑定；解析/缓存 key=`sha256(source_bytes)|normalized_path|contract_abi|runtime_abi|compiler_version`，版本/依赖变更拒绝旧字节码并重编译。

## 5. 字节码与 verifier
`.mcbc`：magic+format_version+contract_abi+runtime_abi+compiler_version+checksum；段 Constants/Functions/Classes/Strings/Dependencies/Provenance；指令覆盖值栈/局部/索引/EndCtx/运算/比较/调用/多返回/控制流/异常/包类；verifier 检查栈深、槽位、跳转/异常目标、EndCtx 闭合、类引用、opcode 白名单；违规拒绝加载。

## 6. IO/能力/并发/安全
Capability（FsRead/FsWrite/Net/Process/Env/Time）默认受限、显式授权+审计；stdio sink 可注入；每 Session 独立上下文，内建/类注册表启动后不可变；中断协作式（每 N 指令检查）；AOT/FFI 边界只出受控 ValueRef/C-ABI，不绕过 capacity/权限；内部禁止静默 except/pass、未支持项必须 `Unsupported`。

## 7. 兼容与变更
契约语义版本在文档内元数据维护（当前 0.2.0）；收紧/扩展必须更新本文件与 `docs/RUST_LANGUAGE_RUNTIME_DESIGN.md`、计划/图；旧 kernel/C/Oracle 分层；Unsupported/known/skip/rejected 不计 pass；方案未完成前不运行项目测试。

## 8. 契约冻结判定
- 设计层方案/流程/契约/迁移/回滚/融合/红线已齐备（见总设计 A 节）；契约工件：operators.contract.json、unsupported.registry.json、runtime-ledger/v1、AST 节点表、.mcbc 指令表、错误 identifier 表。
- 开放设计决策：无 P0；实现按 M0→M8，方案完成前不运行项目测试；唯一文档/图/计划原地更新，不生成版本后缀副本，后续不再更新 Archify。

## 9. 行为规范/失败样本与许可证隔离（clean-room）
- Octave 源码仅本地仓库外 `E:/matlabc/external/octave-src` 只读研究语义；**不复制/不直译 GPL 源码、不链接 Octave、不作为运行依赖/差分神谕**；运行时主权在 Rust Runtime，行为规范独立沉淀。
- 行为/失败样本清单：`flow/fullscale_r1594/runtime_contracts/failure_samples.json`（索引/end、切片、广播、类型提升、警告/错误、varargin/varargout、cell、字符串/转置、清理）；每条标注 implemented/planned 与期望 identifier。
- 自研真值链：Python VM 语义原点 + 黄金语料/corpus_fp + Runtime Contract + 红蓝注入；不依赖 Octave 运行；未实现项显式 Unsupported/planned，不计 pass。
- 本轮 M4 已实现：`error(code)->matlabc:UserError`、`warning(code)->warnings 通道`、`rethrow()->last_error/NoError`、try/catch 存储 last_error、函数 early return 返回槽传播；catch 绑定 ErrorObject、完整 cell/cs-list、字符串/转置、`A(2:end)` 切片、opcode 字节码 VM 仍 planned/显式登记。

## 10. MATLAB Runtime 一致 + 超集契约（目标与当前分层）
- 一致性目标：MATLAB Runtime 语义（动态值/索引/end/切片/广播/类型/函数/异常/cell/char/string/classdef/REPL）；超集：确定性 Rust 内存/Result、Capability、AOT+解释混合、JSONL 事件回放、行为失败样本、跨平台嵌入。
- 当前已实现切片与未实现 planned 以 `flow/fullscale_r1594/runtime_contracts/failure_samples.json` 与 `unsupported.registry.json` 为准；known/skip/rejected/planned 不计 pass；Octave 仅本地只读语义参考、不链接/不复制/不依赖。
