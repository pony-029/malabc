# matlabc-rt：MATLAB 兼容语言运行时（解析并执行 .m）总设计

## 0. 定位纠正（最高优先级）
此前 S1 的 `rust/matlabc-rt` 只是一个**值内核/运行时核心原型**（数值 MdArray、基础算子、Result、COW），不是用户所说的“像 MATLAB 运行时那样解析并执行代码的运行时”。本设计把它降级定位为 **Kernel 层**，真正的 `matlabc-rt` 是**语言运行时 + 解释执行引擎**：
- 能加载 `.m` 源码/缓存字节码，**在运行时解析、解析名字/类/路径、构建作用域、执行**；
- 提供完整 MATLAB 动态语义：1-based/end、cell/struct/对象、函数句柄、可变参数、多返回、异常、动态路径与工作区、REPL；
- AOT 生成 Rust 工程只是**可选加速/交付模式**，必须链接同一 Runtime Core 并遵守同一契约；不再是“只能运行生成代码的辅助库”。
- 不把 toy 数值库/当前 MVP 冒充 MATLAB Runtime；所有文档/报告统一称当前为 `kernel-mvp`，新主线为 `language-runtime-当前`。

## 1. 目标与非目标
**目标**
- `matlabc-rt` 可作为库/CLI/REPL 嵌入：`Runtime::new(policy)`、`eval_str`、`eval_file`、`load_module`、`call`、`repl`。
- 语义对齐以 Python VM/Octave 真值与 `KNOWN_LIMITS` 为准；未实现语法必须**运行时显式 `Unsupported` 错误（identifier/file:line）**，绝不静默跳过、绝不假绿。
- 同一份 Runtime 同时支持解释执行与 AOT 注册函数；C 后端冻结为遗留/嵌入式参考，不与新运行时混算通过率。
- 动态、可扩展：类/包/私有目录解析、函数句柄/闭包、eval/feval、cell/struct 数组、异常栈、nargin/nargout、varargin/varargout、end 上下文、逻辑/线性/切片/删除/自动扩容、隐式扩展、整数/单精度/complex/char/string/bool 类型族。

**非目标（当前 显式拒绝并登记）**
- 完整 Simulink/App Designer/图形 UI/Java/Python 接口；完整 MEX 生态；全部工具箱；实时 JIT 编译器（当前 再做）；分布式/并行 pool；完整 MAT v7.3/HDF5（当前 先支持自研序列化 + 只读 MAT v5 子集）；动态类定义修改。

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
- 当前 GC：标记-清除/分代可选，safepoint 在语句/调用边界；支持循环引用（handle object/闭包互引）；REPL 空闲可增量。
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
- `eval_file`：脚本在 caller workspace 执行（MATLAB 语义），函数文件注册本地函数；`evalin/assignin` 明确作用域；`load/save` 自研格式 当前 + MAT 子集只读；`clear` 释放引用并触发 GC。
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
- **性能**：当前 以正确性优先；缓存 Module、帧复用、常量池、热点算子；JIT 仅 当前 议题。
- **不静默失败**：禁止 `except: pass`/空 catch；Unsupported/Undefined/TypeError 全带 identifier+stack；外部边界统一 Result。

## 10. 下一步建设性优先级
1. **L0 立即执行**：将当前 `matlabc-rt` 文档/图统一标注为 `kernel-mvp`，创建 `matlabc-rt-core` 迁移清单；本设计 v1.0 成为唯一运行时不变量基线。
2. **L1 先做语法前端**：按 MATLAB 语法分层（Token/AST 节点表/错误码）实现 lexer/parser，先覆盖语料常用子集，再扩匿名/classdef/命令语法；每个不支持节点显式错误。
3. **L2/L3 打通“runtime 解析代码并执行”垂直切片**：`Runtime::eval_str("y = [1 2;3 4] * [1;2]; disp(y)")`、脚本函数/if/for/while/index/end/多返回/异常，证明不是只跑生成代码。
4. **L4 动态对象模型**：Heap/GC、cell/struct/char/string/函数句柄/闭包/varargin，随后 L5 classdef。
5. **L6/L7 后置**：标准库/能力策略/AOT 桥在解释语义稳定后接入；继续保留 C 冻结与旧资产分层。
6. **持续评审**：每阶段用 Archify 更新架构/执行流程图 + 单源报告；不改断言/不删样本/known/skip 不计 pass。

---

# 深度融合与接口/字节码/REPL/迁移精化（并入同一份总设计）

## 1. 设计目标与边界
`matlabc-rt` 是**运行时直接解析并执行 MATLAB `.m`/字节码的语言运行时**（Loader/Lexer/Parser/Compiler/VM/Heap/Stdlib/Classes/REPL），不是只服务生成代码的数值辅助库。现有资产全部保留并分层：
- 新 Runtime（`language-runtime-当前`）：唯一主线；未知/未支持节点显式 `Unsupported`（identifier/file:line/span），不计 pass。
- 旧 `rust/matlabc-rt 0.1.0`：降级为 **Value Kernel 原型**（`matlabc-rt-core` 起点）。
- C 后端（`rust/m2c` + `c_runtime`）：冻结为遗留/嵌入式参考，只修致命安全/回归；C2 3180/3180 单独层。
- Python VM（`translate/mir_eval.py`）：保留为真值 Oracle/差分参照；不进入新 Runtime 依赖链。
- 旧文本 MIR（`translate/mir.py`）：作为兼容输入 dialects `load_mir` 与迁移期对照，不再充当唯一“语言”。

## 2. 现有项目资产 → 新 Runtime 的深度融合映射
| 现有资产（真实路径） | 新定位/接口 | 融合规则（不丢资产、不双源） |
|---|---|---|
| `translate/operators.py` | 单源算子/谓词/原型元数据 | 导出 `operators.contract.json`（op id/arity/dtype/shape/error），`matlabc-rt-semantics` 生成 Rust 表；新门禁校验 Python/Rust/C 三侧一致；不手抄第二份算子表 |
| `translate/mir.py` + `translate/operators.py` | 旧前端/旧 MIR(当前) 文本 | 只作为 `load_mir()` 兼容输入（用于老语料/差分）；新 `.m` 解析走 `matlabc-rt-syntax`；两条路共用 resolvers/VM 语义；禁用新特性只加在旧 mir.py |
| `translate/mir_eval.py` | Python VM Oracle | 仅测试/差分参照；输出带 corpus_fp/用例来源；新 Runtime 永不调用 Python |
| `tools/fullflow_classify.py` / `flow/fullflow-classify.json` | C2 语料口径/指纹 | 保留为 C legacy 3180 分层；新 Runtime 建立独立 ledger（run_id/contract semver/runtime version）不混算 |
| `rust/m2c`（`mir.rs/emit.rs/vm.rs`） | C 遗留工具链 | 冻结新增特征；`rust/m2c/src/vm.rs` 不再扩展；后续仅安全/回归/兼容修复 |
| `rust/matlabc-rt`（kernel MVP） | 迁移为 `matlabc-rt-core` / `matlabc-runtime-core` | 保留 MdArray/COW/Result 内核；新增 facade `matlabc-rt` 不破坏旧 AOT 快照；旧测试继续有效但只证 kernel，不冒充运行时不变量 |
| `tools/m2c_rust.py` / `rust_mvp_project` | AOT 桥 `rustgen` | 生成工程链接同一 `matlabc-rt` facade（解释/编译混合可调）；manifest 增加 contract_abi/runtime_abi/bytecode_version；不能绕过 runtime 语义 |
| `tools/check_all.py` / `flow/gates41.json` / `gate-count.json` | 门禁体系 | 新增门禁规划：`check_runtime_contract`（ABI/版本/未支持登记）、`check_runtime_sociology`（source_hash/corpus_fp/ledger 同源）、`check_runtime_no_skip`（禁止 known/skip 计 pass）；先规划不破坏现有 55 门 |
| `translate/examples/numeric/*.m`、`numeric.expected`、`modelscope` 语料 | 黄金语义样本/真值 | 作为 L1–L3 差分输入；动态语法样本逐步增补；所有不一致必须带文件行号/契约版本 |
| `docs/KNOWN_LIMITS.md` / `flow/fullscale_r1594/*` | 债务/账本/审计 | 统一 schema 分层：`supported / unsupported(identifier) / known / skipped / rejected`；每项有 owner+复评日，不永久豁免 |
| `docs/RUST_LANGUAGE_RUNTIME_DESIGN.md` + `docs/RUNTIME_CONTRACT.md` | 运行时总设计与契约 | 本文件补充与现有项目的接口/迁移/门禁深度融合；变更必须同步更新 |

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
- **术语/口径**：所有文档/报告统一 `kernel-mvp`、`language-runtime-当前`、`C legacy`、`Python VM oracle`；任何百分比分列，不合成 100%。
- **语义歧义**：`'` 转置/字符串、命令语法、`end` 嵌套、cs-list 多返回、nargout 传播、逻辑/线性索引/删除/扩容、隐式扩展、类型提升/舍入/整数规则必须建立表驱动测试（后续 M1–M4 验证），设计阶段先冻结规则表。
- **缓存与可追溯**：source hash + path + contract/runtime/compiler version 写入模块与报告；缓存失效不得静默用旧字节码。
- **性能**：先正确性/语义；字节码缓存、Frame/常量池、视图/COW、热点算子；JIT/并行仅在 M8 后评估。
- **落地顺序**：先 M0 契约和 M1 语法，不先扩 AOT/C；C 与旧 kernel 冻结，禁止新功能继续加到旧 mir.py/rust m2c emitter。

## 6. 方案图/流程图（本地唯一归档）
- 架构图：`docs/diagrams/rust-language-runtime/rust-language-runtime-architecture.html`（本地 `D:/project/archify` v3.3.4；showcase pass；无 resolved crossover，仅有可选 bend/stretch 提示；未做人工知觉评审）。
- 流程图：`docs/diagrams/rust-language-runtime/rust-language-runtime-workflow.html`（showcase pass）。
- 当前 图保存在 `docs/diagrams/rust-language-runtime/`；更早 `.archify/*` 为历史 kernel-MVP 交付图，均保留不覆盖。
- 交互说明：`docs/RUST_ARCHITECTURE_INTERACTION.md`；计划 JSON：`flow/fullscale_r1594/rust_language_runtime_plan.json`。

---

## 1. 目标不变量（当前方案冻结）
1. `matlabc-rt` 是**直接解析并执行 MATLAB `.m`/字节码的语言运行时**；生成 Rust 工程（rustgen）只是链接同一 Runtime facade 的 AOT 路径。
2. 四层口径永不混算：`C legacy (C2 3180/3180)`、`kernel-mvp (rust/matlabc-rt 0.1.0 数值原型)`、`language-runtime-v1（本设计）`、`Python VM Oracle（translate/mir_eval.py）`。
3. 所有错误/未支持项显式：`UnsupportedSyntax`/`Undefined*`/`TypeError`/`ShapeMismatch`/`RuntimeLimit` 带 `identifier/file:line:col/stack`；禁止静默 skip、`except: pass`、panic 跨 FFI；known/skip/rejected 不计 pass。
4. 方案未完成前不运行项目测试；每阶段只产出设计/契约/迁移/回滚材料（恢复测试须用户明确授权）。

## 2. 与现有项目接口冻结（真实文件 → 新接口）
| 现有资产 | 方向 | 冻结接口/规则 |
|---|---|---|
| `translate/operators.py` | 导出单源 | `operators.contract.json`：`[{id, arity_min, arity_max, dtype_rules, shape_rules, errors, impl_status}]`；Rust `matlabc-rt-semantics` 生成表；门禁校验 Python/Rust/C 枚举一致；禁止手写第二份 |
| `translate/mir.py` / MIR 文本兼容格式 | 兼容输入（只读） | `loader.load_mir_text(&str) -> Module` 把旧 `op:/if:/for:/while:/call:/func:` 映射到 Runtime HIR/Bytecode；旧前端冻结，不新增特性；新 `.m` 走 `matlabc-rt-syntax` |
| `translate/mir_eval.py` | Oracle（仅对照） | `OracleAdapter`（外部 Python 进程/冻结 JSON 真值）；Runtime 永不链接/调用 Python；差分报告记录 `corpus_fp`、源/行、契约版本 |
| `rust/m2c` + `c_runtime` | 冻结遗留 | 仅安全/回归；`rust/m2c/src/vm.rs` 不再扩展；C2 语料/门禁基线保留；禁止新特性继续写入 m2c emitter |
| `rust/matlabc-rt 0.1.0` | 演化起点 | 作为 `matlabc-rt-core`（MdArray/COW/Result/DType/算子内核）；新 `matlabc-rt` facade 不破坏旧 AOT 快照；旧测试只证 kernel |
| `tools/m2c_rust.py` / `rust_mvp_project` | AOT 桥 | 生成 Cargo 工程依赖同一 `matlabc-rt`；manifest 增 `contract_abi = "0.2"`, `runtime_abi`, `bytecode_version`, `semantic_hash`；AOT 函数经 `register_native` 注入函数表，解释器可互调 |
| `tools/check_all.py` / `flow/gates*` | 门禁 | 保留现有 55 门；规划：`check_runtime_contract`（ABI/版本/Unsupported registry）、`check_runtime_sociology`（source_hash/corpus_fp/ledger 同源）、`check_runtime_no_skip`（known/skip/rejected 不计 pass） |
| `flow/fullflow-classify.json` / `flow/fullscale_r1594/*` | 分层账本 | 新增 `runtime-ledger/当前`：run_id/commit/contract_abi/runtime_abi/bytecode_version/corpus_source_hash/supported/unsupported_reasons/known/skipped/rejected；与 C2 分列 |
| `translate/examples/numeric` / `numeric.expected` / `gen_cases.py` | 黄金输入 | L1–L4 差分语料；新 Runtime 先跑 numeric 子集，再扩动态语法；所有 mismatch 输出 `file:line` + 输入形状/类型 |

## 3. Rust API 契约（facade 建议签名）
```rust
pub struct RuntimeConfig { pub policy: RuntimePolicy, pub paths: PathConfig, pub caps: CapabilitySet, pub limits: Limits, pub locale: Locale }
pub struct Runtime { /* sessions, module registry, compiler, loader, stdlib */ }
pub struct ReplSession { /* persistent workspace + history */ }
pub type RtResult<T> = Result<T, RtError>;
impl Runtime {
  pub fn new(cfg: RuntimeConfig) -> RtResult<Self>;
  pub fn eval_str(&mut self, src: &str, ctx: EvalContext) -> RtResult<OutputList>;
  pub fn eval_file(&mut self, path: &Path) -> RtResult<OutputList>;
  pub fn load_module(&mut self, bytes: &[u8]) -> RtResult<ModuleId>;
  pub fn call(&mut self, name: &str, args: Vec<Value>, nargout: usize) -> RtResult<OutputList>;
  pub fn repl(&mut self) -> ReplSession;
}
pub trait SourceProvider { fn read(&self, path: &Path) -> RtResult<SourceFile>; }
pub trait Host { fn print(&mut self, text: &str) -> RtResult<()>; fn capability(&self, cap: Capability, req: &CapRequest) -> RtResult<()>; }
pub trait NativeFn { fn call(&self, vm: &mut Vm, args: Vec<Value>, nargout: usize) -> RtResult<OutputList>; }
```
`Value` 动态族：`Double/Single/Int8..64/UInt8..64/Bool/Char/String/Complex/Cell/Struct/FunctionHandle/Object/MException/Empty`；数组 `dims: Vec<usize>`（1-D/2-D；0-D 用 `[1,1]`），列主序 `Storage/View`，stride 支持切片视图；`Heap` 用 generational handle 防悬垂；GC 在语句/调用 safepoint 协作回收；`nargout` 沿调用传播，`OutputList` 支持 cs-list 展开。

## 4. 字节码 `.mcbc` 与 verifier
- 头部：`magic "MCBC" + format_version + contract_abi + runtime_abi + compiler_version + flags + checksum`。
- 段：Constants（Value 池去重）、Functions（name/signature/arity/varargin/varargout/nargin/nargout/local slots/exception table/bytecode/source_map）、Classes（name/super/attrs/methods/static/operator map）、Strings、Dependencies（file paths+pkg/private）、Provenance（source_hash/corpus_fp）。
- 指令族（栈式+局部槽混合）：`PushConst/Pop/Dup`、`LoadLocal/StoreLocal/LoadCapture/StoreCapture`、`LoadGlobal/StoreGlobal`、`MakeCell/MakeStruct/FieldGet/FieldSet`、`IndexGet/IndexSet/DeleteIndex/Colon/EndCtx`（携带 dim/n）、`Binary/Unary/Compare/Logical`（经 semantics 表）、`Call/Apply/Return/Nargout`（多返回/cs-list）、`Jump/JumpIf/ForInit/ForNext/Break/Continue`、`TryBegin/TryEnd/Throw/Catch`、`ImportPkg/LoadClass`、`Disp/Assert`。
- verifier 不变量：每个跳转/异常 handler 目标合法且栈深/局部类型槽一致；`EndCtx` 必须在索引表达式内闭合；`Return` 返回值个数与 nargout/varargout 契约一致；类引用在 ClassTable 内可解析；禁止未登记 opcode。
- 缓存 key：`sha256(source_bytes)|normalized_path|contract_abi|runtime_abi|compiler_version`；依赖路径/文件 hash 变更即失效；旧 `.mcbc` 版本不符拒绝并重编译（显式 Warning，不静默）。

## 5. 解析/调用/错误/REPL 协议
- 解析顺序（默认）：调用者 workspace（脚本）→ 当前函数局部/嵌套函数 → 当前类/父类方法 → 当前目录 → path 列表目录顺序（`+pkg/private` 规则）→ builtin；静态不可判定的名（动态 `eval`/`feval`/字段）运行时解析并缓存带依赖。
- 索引/赋值：`A(i)` 线性、`A(i,j)` 2-D、`A(:)` 列主序展平、`A(mask)` 逻辑筛选；`end` 在索引表达式内由 `EndCtx` 提供当前维长度；写越界按 MATLAB 零填充扩容；`A(idx)=[]` 删除；右侧先求值再写，COW 隔离别名。
- 异常：`RtError { id, message, file, line, col, stack, kind: Syntax|Resolve|Type|Shape|Index|Unsupported|Capability|Limit|Internal }`；`try/catch` 匹配 identifier；栈帧包括脚本/函数/方法/匿名调用点；host 边界统一 catch_unwind 仅作最后防线，内部不 panic。
- REPL 协议事件（JSON/行协议均可）：`EvalRequest{src,ctx}`、`Incomplete{continuation}`、`ValueOut{name,value,repr}`、`ErrorOut{...}`、`Interrupt`（协作式每 N 条指令检查）、`WorkspaceSnapshot`、`SetPath/AddPath`、`Shutdown`；多行块未闭合不报语法错而是请求续行。
- 能力策略：`Capability::{FsRead,FsWrite,Net,Process,Env,Time}` 默认仅 stdio/必要内存；每次访问记审计；AOT/FFI 不绕过；线程每 Session 独立，内建注册表启动后不可变。

## 6. 深度融合迁移流程与回滚（M0–M8）
| 阶段 | 进入条件 | 退出条件/交付 | 回滚点 |
|---|---|---|---|
| M0 契约冻结 | 设计文档/图通过评审 | `operators.contract.json` 规格、Runtime Contract v0.2/ABI、分层 ledger schema、旧 kernel 标记 | 仅文档/生成配置，无代码行为影响 |
| M1 语法前端 | M0 完成 | Lexer/Parser/AST 节点表 + 错误码 + span；不支持节点显式 Unsupported；保留旧 MIR 兼容桥接口 | 新 syntax 独立 crate，可禁用回退旧前端 |
| M2 编译 | M1 完成 | Resolver 顺序表/HIR/Bytecode/mcbc + verifier + cache key/依赖失效 + source map | 字节码 version 可拒绝加载旧缓存 |
| M3 VM 切片 | M2 完成 | `eval_str/eval_file` 直接解析执行矩阵/索引/end/控制流/多返回/try-catch（numeric 子集）；不依赖 C 生成/m2c | VM 可切换为旧 Oracle 对照，只读 |
| M4 动态对象 | M3 切片稳定 | Value 族/Heap/GC/COW/cell/struct/char/string/complex/int/varargin/闭包/eval/feval/REPL/workspace/path loader | 动态特性按 flag/capability 禁用显式 Unsupported |
| M5 类/包 | M4 完成 | classdef/@class/+pkg/private/属性/方法/重载/继承/handle；未实现显式 Unsupported | 旧类路径拒绝保持不变 |
| M6 标准库/IO | M5 完成 | stdlib/IO/格式化/时钟/随机/capability/序列化/MAT v5 子集 | capability 可关闭到安全默认 |
| M7 AOT 桥 | M3/M6 稳定 | rustgen 链接同一 facade，解释/AOT 互调，manifest 绑定 contract_abi/runtime_abi/bytecode_version | 生成工程可回退纯解释模式 |
| M8 硬化 | M7 完成 | 模糊/属性/资源/panic边界/SAN/FFI/跨平台；**仅此阶段恢复测试门禁** | 各门禁独立开关，失败不发布 |

## 7. 方案/流程可追溯图（本地 docs）
- 架构图：`docs/diagrams/rust-language-runtime/rust-language-runtime-architecture.html`
- 落地与回滚流程图：`docs/diagrams/rust-language-runtime/rust-language-runtime-workflow.html`
- 交互说明：`docs/RUST_ARCHITECTURE_INTERACTION.md`；机器计划：`flow/fullscale_r1594/rust_language_runtime_plan.json`。

## 8. 下一步建设性意见（P0）
1. **`operators.contract.json` 规格先落地**：与 `translate/operators.py` 字段逐一映射（含 arity/rule 文本/impl_status），先做 schema/一致性规格，不写新算子。
2. **AST 节点表 + 语法错误码 + Unsupported 清单**冻结（含转置/字符串/命令语法/矩阵字面量/匿名/嵌套/classdef）；这是 M1 的前提。
3. **Bytecode 指令表 + verifier 不变量 + `.mcbc` 格式**冻结后再写编译器，避免边写边改指令。
4. **REPL 协议与运行时 API 定稿评审**（含 nargout/cs-list/end/capability/中断），再进入 M3 垂直切片。
5. 保持“先契约后生成、先切片后扩面、C/Oracle 分层、方案未完成不测试”的纪律。

---

## 附：与旧迁移计划的融合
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
| S0 冻结与分层 | done_mvp | C 后端冻结声明；`docs/RUNTIME_CONTRACT.md`；口径分层（C2 3180 vs Rust 子集 15 vs known/skip 分开） | 文档/门禁持续 |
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

---

## 方案图、流程图与交互说明（本地唯一归档）
- 架构图：`docs/diagrams/rust-language-runtime/rust-language-runtime-architecture.html`
- 端到端执行/交付流程图：`docs/diagrams/rust-language-runtime/rust-language-runtime-workflow.html`
- 交互说明：`docs/RUST_ARCHITECTURE_INTERACTION.md`
- 机器可读计划：`flow/fullscale_r1594/rust_language_runtime_plan.json` / `.html`
- 契约：`docs/RUNTIME_CONTRACT.md`
