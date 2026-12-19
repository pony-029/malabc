# matlabc-rt：MATLAB 兼容语言运行时（解析并执行 .m）总设计 v1.0

## 0. 定位纠正（最高优先级）
此前 S1 的 `rust/matlabc-rt` 只是一个**值内核/运行时核心原型**（数值 MdArray、基础算子、Result、COW），不是用户所说的“像 MATLAB 运行时那样解析并执行代码的运行时”。本设计把它降级定位为 **Kernel 层**，真正的 `matlabc-rt` 是**语言运行时 + 解释执行引擎**：
- 能加载 `.m` 源码/缓存字节码，**在运行时解析、解析名字/类/路径、构建作用域、执行**；
- 提供完整 MATLAB 动态语义：1-based/end、cell/struct/对象、函数句柄、可变参数、多返回、异常、动态路径与工作区、REPL；
- AOT 生成 Rust 工程只是**可选加速/交付模式**，必须链接同一 Runtime Core 并遵守同一契约；不再是“只能运行生成代码的辅助库”。
- 不把 toy 数值库/当前 MVP 冒充 MATLAB Runtime；所有文档/报告统一称当前为 `kernel-mvp`，新主线为 `language-runtime-v1`。

## 1. 目标与非目标
**目标**
- `matlabc-rt` 可作为库/CLI/REPL 嵌入：`Runtime::new(policy)`、`eval_str`、`eval_file`、`load_module`、`call`、`repl`。
- 语义对齐以 Python VM/Octave 真值与 `KNOWN_LIMITS` 为准；未实现语法必须**运行时显式 `Unsupported` 错误（identifier/file:line）**，绝不静默跳过、绝不假绿。
- 同一份 Runtime 同时支持解释执行与 AOT 注册函数；C 后端冻结为遗留/嵌入式参考，不与新运行时混算通过率。
- 动态、可扩展：类/包/私有目录解析、函数句柄/闭包、eval/feval、cell/struct 数组、异常栈、nargin/nargout、varargin/varargout、end 上下文、逻辑/线性/切片/删除/自动扩容、隐式扩展、整数/单精度/complex/char/string/bool 类型族。

**非目标（v1 显式拒绝并登记）**
- 完整 Simulink/App Designer/图形 UI/Java/Python 接口；完整 MEX 生态；全部工具箱；实时 JIT 编译器（v2 再做）；分布式/并行 pool；完整 MAT v7.3/HDF5（v1 先支持自研序列化 + 只读 MAT v5 子集）；动态类定义修改。

## 2. 总体架构（语义三明治 + 分层 Runtime）
```
用户/CLI/REPL/宿主 Rust
        │ eval_str / eval_file / call / load_path
        ▼
┌──────────────── matlabc-rt（门面 + Session）────────────────┐
│ Workspace/Global · PathManager · ModuleCache · Capability   │
│ Error/MException · Diagnostics · Policy · Interrupt         │
└───────┬────────────────────────────────────────────────────┘
        ▼
┌──── matlabc-rt-loader ────┐   ┌──── matlabc-rt-syntax ────┐
│ .m/.mat/.mir/.mcbc 读取  │→ │ Lexer → Parser → AST       │
│ 哈希/依赖/增量缓存       │   │ 括号/转置/命令语法/注释   │
└───────────────────────────┘   └──────────┬────────────────┘
                                           ▼
┌──── matlabc-rt-compile ────────────────────────────────────┐
│ NameResolver（path/pkg/private/@class/嵌套函数/闭包）      │
│ TypeHint/StaticCheck(可选) → HIR → Bytecode Module         │
│ 常量池/FuncTable/ClassTable/SourceMap/EndContext 分析      │
└──────────┬─────────────────────────────────────────────────┘
           ▼
┌──────────────── matlabc-rt-vm（执行引擎）───────────────────┐
│ Frame/CallStack · Dispatch · OperatorTable · nargout 传递   │
│ cs-list/多返回 · try/catch/unwind · break/continue/return  │
│ For/While/If/Switch · FunctionHandle/Feval · eval/evalin   │
│ EndResolver · workspace 隔离/脚本共享 · 深度/步数/内存限额  │
└──────┬───────────────────┬──────────────────────┬──────────┘
       ▼                   ▼                      ▼
┌ matlabc-rt-core ─┐ ┌ matlabc-rt-stdlib ─┐ ┌ matlabc-rt-classes ─┐
│ Value 动态值族    │ │ 内建函数/算子/数学  │ │ classdef/@class/包  │
│ MdArray/Shape/COW │ │ 字符串/元胞/结构    │ │ 方法分派/handle类   │
│ Heap/GC(Arena)    │ │ 类型转换/异常       │ │ 继承/属性/事件(子集)│
│ Error/Result      │ │ 文件/IO（capability）│ │ 运算符重载          │
└───────────────────┘ └────────────────────┘ └──────────────────────┘
           ▼
┌──── AOT 桥：matlabc-rustgen ────┐   ┌──── Host/FFI ────────────┐
│ 生成 Cargo 工程/注册函数/元数据│   │ C-ABI/MEX 薄边界、stdio、 │
│ 链接同一 core/VM；非另一语义   │   │ 文件、时钟、env、中断     │
└─────────────────────────────────┘   └──────────────────────────┘
```

## 3. 运行时执行流程（端到端）
```text
[1] 启动 Runtime::new(policy) → 初始化 builtins/classes/path/workspace/error registry
[2] 输入源（REPL 行 / .m 文件 / 字节码模块）
      → 完整性/能力检查 → SourceLoader（编码/CRLF/路径规范化/哈希）
      → 缓存命中？是：取已校验 Bytecode Module；否：进 [3]
[3] Lexer → TokenStream（保留行/列；区分 ' 转置 vs 字符串、命令语法、...续行、块注释）
[4] Parser → AST（脚本/函数文件/classdef/嵌套函数/匿名函数/矩阵字面量/索引/end）
      → 语法错误：MException(identifier=MATLAB:... , file:line:col)，不 panic
[5] Compiler/NameResolver
      → 解析路径顺序（workspace→script locals→nested→current dir→path→builtins）
      → HIR 降级（索引/切片/end 插桩、运算符重载候选、nargout 标记）
      → Bytecode Module（常量池/函数表/类表/source map/调试行号）
      → 字节码 verifier（栈深度、跳转目标、局部槽、异常表）
      → 写入 ModuleCache（key=source_hash+path+policy_semver）
[6] VM 执行 entry
      → 压入 Frame{locals, operand_stack, nargout, end_ctx, callsite, try_stack}
      → fetch/decode/execute 循环：
           • 纯值操作走 core 算子（1-based/end、广播、类型提升）
           • 索引 get/set 经由 IndexContext（ndim/线性/逻辑掩码/切片/删除/扩容）
           • Call：解析 callee（绑定函数/句柄/类方法/内置/闭包）→ 参数绑定
             （nargin/nargout/varargin/varargout、默认参数、多返回 cs-list）
           • EndContext 由访问点传入（A(end-1:end) 等）
           • try/catch/throw：Result/MException 异常表展开，填充 stack trace
           • if/for/while/switch/break/continue/return：结构化跳转
           • 运行时限/步数/内存/递归深度检查 → 超限可中断错误
      → 返回 Result<Value, RtError> / 多返回 tuple / 打印规范
[7] REPL/脚本收尾：更新 workspace（脚本共享/函数隔离）、输出、错误格式、持久化可选
[8] 缓存与清理：依赖失效（mtime+hash）、GC 回收、flush IO/capability 审计、关闭会话
```
**错误处理路径**：任何层只返回 `RtError`（或 `MException` 可捕获）；宿主边界统一 `catch_unwind` 仅作最后防线；不 `except: pass`、不吞错。未被 `try` 捕获的异常终止该次 eval，保留 stack（function/file/line/call）并给 CLI 非零退出码。

## 4. 核心数据与内存契约
### 4.1 Value（动态类型族）
`Value = Double(MdArray<f64>) | Single | Int8/16/32/64 | UInt8/16/32/64 | Bool | Char | String | Complex | Cell | Struct | FunctionHandle | Object | MException | Empty`
- 所有数组统一 `dims: Vec<usize>`（1-D/2-D 为主，0-D 标量=MdArray[1,1]，nonconforming 拒绝策略显式）；列主序 storage + strides；逻辑索引与非连续视图支持 `View{Arc<Storage>, offset, dims, strides}`。
- 类型提升/整数饱和/舍入（MATLAB round-half-away-from-zero 对 `round`；`int32(2.5)` 等规则显式表）、char/string 双模型、complex 存储；`NaN/Inf/-0` IEEE；比较/逻辑输出 Bool。
- COW 数值数组；cell/struct/object 通过 `Handle` 进入 `Heap`；闭包捕获环境显式 `EnvHandle`。
### 4.2 堆/GC/生命周期
- `RuntimeHeap`：slab object table（handle = generational index 防悬垂），数值大数组独立 Arc。
- v1 GC：标记-清除/分代可选，safepoint 在语句/调用边界；支持循环引用（handle object/闭包互引）；REPL 空闲可增量。
- 临时值/表达式栈优先 arena 复用；对象 handle 不暴露裸 Rc；AOT/FFI 边界只出 `ValueRef` 受控视图。
### 4.3 索引/赋值语义
- 1-based/end 由 `IndexContext` 计算；`A(i)` 线性、`A(i,j)` 二维、`A(:)` 列主序展平、`A(mask)` 逻辑筛选（输出行向量规则显式）；切片返回视图+COW；`A(idx)=[]` 删除；越界写自动零填充扩容（MATLAB 语义），越界读报错；赋值右侧先求值再写（别名安全）。
- 隐式扩展（广播）规则；空数组维数/拼接（`[]` 消除规则）；`end` 在嵌套索引/函数调用内的作用域绑定。
### 4.4 调用/多返回/动态分派
- 多返回以 `OutputList`（cs-list）传递；`nargout` 沿调用链传播，`varargout` 控制。
- 名字解析顺序（脚本/函数/嵌套/闭包→当前类/父类→path 目录顺序→builtin）；缓存记依赖，文件变更/路径变更失效。
- 类：classdef 值类/句柄类、属性访问、方法重载、运算符重载、继承/抽象/静态、`@class` 旧式目录、`+pkg`、`private/`；对象方法调用统一走 `Object::dispatch`；未实现特性 -> `UnsupportedFeature`（带类/方法/行号）。
- 函数句柄/匿名函数：捕获值(值类型拷贝/句柄对象引用)与 `nargin` 元数据；`feval`/`func2str`/`str2func`；递归深度/尾调保护。

## 5. Session / REPL / 文件与路径 / 能力
- `Session`：workspace（全局/基础/调用者）、path 列表、加载缓存、输出 sink、中断标志、policy、RNG 状态、当前目录。
- `eval_file`：脚本在 caller workspace 执行（MATLAB 语义），函数文件注册本地函数；`evalin/assignin` 明确作用域；`load/save` 自研格式 v1 + MAT 子集只读；`clear` 释放引用并触发 GC。
- REPL：多行续输（`...`/块未闭合）、命令历史、`whos`/`workspace`、Ctrl+C 协作取消（VM 每 N 指令查中断，不杀线程）、错误格式化带行/栈；支持非交互 `-e`/脚本执行/测试模式。
- 能力策略（Capability）：`fs.read/write`、`net`、`process`、`env` 显式授权；默认受限；每次 IO 记录审计；禁止隐式逃逸。线程：每会话独占执行上下文；跨线程调用需 `Send` 包装/新 Session，全局内建注册表不可变（OnceLock）。

## 6. AOT / MIR / C 遗产关系
- **解释主线**：`.m → AST → HIR → Bytecode → VM`，运行时现解析/执行（用户要求）。
- **预编译**：`Bytecode Module (.mcbc)` 序列化+校验，缓存给重复启动；不是绕过运行时语义。
- **AOT 桥**：`matlabc-rustgen` 输出 Rust 函数/模块，调用同一 `matlabc-rt` core/Value/Error；运行时可将 AOT 函数注入函数表（解释调用/AOT 互调），覆盖/反射/工作区仍遵守 Runtime 契约。禁止生成只支持固定数值子集的“另一套语言”。
- **C 后端**：冻结为遗留/嵌入式参考；只修安全/回归，不再扩 struct/union/位域；C2 3180/3180 保留为独立层，不与新 Runtime 覆盖率混合。

## 7. Crate / 目录规划
```
rust/matlabc-rt-core       Value/MdArray/Heap/GC/Index/Error 契约（由当前 MVP 演化）
rust/matlabc-rt-syntax     lexer/parser/AST/source span
rust/matlabc-rt-compile    resolver/HIR/bytecode/verifier/cache
rust/matlabc-rt-vm         VM loop/frame/call/exception/end-context
rust/matlabc-rt-stdlib     builtins/operators/math/string/cell/struct/IO(capability)
rust/matlabc-rt-classes    classdef/@class/package/private/oop dispatch
rust/matlabc-rt-loader     file/package path/cache/serialization
rust/matlabc-rt            facade: Runtime/Session/Policy/Error/REPL API
rust/matlabc-rt-cli        CLI + interactive REPL binary
rust/matlabc-rustgen       AOT 工程生成器（链接同一 runtime）
```
当前 `rust/matlabc-rt` 改名为演化起点 `core`（保留提交与测试资产），不删除旧资产。

## 8. 实施路线（以运行时为主体，分阶段可停）
| 阶段 | 目标 | 验收判据 |
|---|---|---|
| **L0 定位/契约修正** | 旧 MVP 标注 kernel；发布 Runtime Contract v0.2；修正文档/图/报告口径 | 无“toy 库冒充 Runtime”；所有报告分层 |
| **L1 语法前端** | Lexer/Parser/AST（完整 MATLAB 常用语法：矩阵/命令/转置歧义/块/函数/classdef/匿名/嵌套） | 全语料解析错误分桶；AST roundtrip 代表集 |
| **L2 编译/字节码** | Resolver/HIR/bytecode/verifier/source map/ModuleCache | 每个 .m 可编译或显式 Unsupported；不静默 |
| **L3 VM 最小解释** | 执行函数/脚本/控制流/矩阵索引/1-based/end/多返回/错误 | 运行时现解析并执行已有 numeric 全部样例，VM↔Rust 对拍（与 kernel/旧 VM 对照） |
| **L4 动态语义** | cell/struct/char/string/complex/int、varargin/varargout、句柄/闭包、feval/eval、try/catch、path/loader、REPL/workspace | 动态语料通过；错误栈；REPL 交互验收 |
| **L5 类与包** | classdef/@class/package/private、属性/方法/重载/继承/handle | OOP 最小套件；未支持显式拒绝并登记 |
| **L6 标准库/IO/能力** | 常用内置函数、文件/格式化/时间/随机、capability、MAT v5 子集、序列化 | 能力审计；IO 错误路径；locale/编码 |
| **L7 AOT 桥/性能** | Rustgen 链接 runtime、解释/AOT 互调、字节码缓存、arena/probe、性能基线 | AOT 与解释同语义；热点/内存；探针可回放 |
| **L8 硬化** | 模糊测试/属性测试、panic 防火墙、资源限额、SAN/FFI、跨平台 | 红队 0 静默失败；无 UB/泄漏；CI 全绿 |
每阶段必须输出单源报告：run_id/commit/contract semver/runtime version/corpus/supported/rejected/known/skip（分层不混算）。

## 9. 关键难点与对策
- **转置 `'` vs 字符串、命令语法、`end` 嵌套作用域、cs-list 多返回、nargout 传播**：在 Parser/Resolver/VM 显式建模，不用正则猜；所有歧义带 source span 与显式错误。
- **COW/别名/句柄对象/循环引用**：数值 COW + handle heap/GC；每次赋值先右值求值再写，红队覆盖 aliasing。
- **路径/包/类动态解析与缓存失效**：依赖图（文件 hash+path entry+mtime），变更即失效；解析失败回退规则可审计。
- **性能**：v1 以正确性优先；缓存 Module、帧复用、常量池、热点算子；JIT 仅 v2 议题。
- **不静默失败**：禁止 `except: pass`/空 catch；Unsupported/Undefined/TypeError 全带 identifier+stack；外部边界统一 Result。

## 10. 下一步建设性优先级
1. **L0 立即执行**：将当前 `matlabc-rt` 文档/图统一标注为 `kernel-mvp`，创建 `matlabc-rt-core` 迁移清单；本设计 v1.0 成为唯一运行时不变量基线。
2. **L1 先做语法前端**：按 MATLAB 语法分层（Token/AST 节点表/错误码）实现 lexer/parser，先覆盖语料常用子集，再扩匿名/classdef/命令语法；每个不支持节点显式错误。
3. **L2/L3 打通“runtime 解析代码并执行”垂直切片**：`Runtime::eval_str("y = [1 2;3 4] * [1;2]; disp(y)")`、脚本函数/if/for/while/index/end/多返回/异常，证明不是只跑生成代码。
4. **L4 动态对象模型**：Heap/GC、cell/struct/char/string/函数句柄/闭包/varargin，随后 L5 classdef。
5. **L6/L7 后置**：标准库/能力策略/AOT 桥在解释语义稳定后接入；继续保留 C 冻结与旧资产分层。
6. **持续评审**：每阶段用 Archify 更新架构/执行流程图 + 单源报告；不改断言/不删样本/known/skip 不计 pass。

## 11. 可追溯架构/流程图（Archify 本地归档，R1594 v1.1）
- 架构图（语言运行时 + 深度融合）：`docs/diagrams/rust-language-runtime/rust-language-runtime-architecture.html`（candidate/summary/delivery 同目录；`review-2` 无 resolved crossover；showcase pass）。
- 执行流程图：`docs/diagrams/rust-language-runtime/rust-language-runtime-execution-workflow.html`（showcase pass）。
- 生成工具：本地 `D:/project/archify`（v3.3.4）；交互说明：`docs/RUST_ARCHITECTURE_INTERACTION.md`；机器计划：`flow/fullscale_r1594/rust_language_runtime_plan.json`。


## 12. 深度融合 v2（与现有项目接口/门禁/M0–M8）
- `docs/RUST_RUNTIME_DEEP_INTEGRATION.md`；本地 Archify 图 v2 归档于 `docs/diagrams/rust-language-runtime-v2/`。


## 13. v3 精化
- 契约/API/字节码/REPL/M0–M8 回滚矩阵见 `docs/RUST_RUNTIME_V3_REFINEMENT.md`；v3 图见 `docs/diagrams/rust-language-runtime-v3/`。
