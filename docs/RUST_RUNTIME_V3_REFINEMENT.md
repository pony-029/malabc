# matlabc-rt 语言运行时 v3：契约/接口/字节码/REPL 精化与深度融合

## 1. 目标不变量（v3 冻结）
1. `matlabc-rt` 是**直接解析并执行 MATLAB `.m`/字节码的语言运行时**；生成 Rust 工程（rustgen）只是链接同一 Runtime facade 的 AOT 路径。
2. 四层口径永不混算：`C legacy (C2 3180/3180)`、`kernel-mvp (rust/matlabc-rt 0.1.0 数值原型)`、`language-runtime-v1（本设计）`、`Python VM Oracle（translate/mir_eval.py）`。
3. 所有错误/未支持项显式：`UnsupportedSyntax`/`Undefined*`/`TypeError`/`ShapeMismatch`/`RuntimeLimit` 带 `identifier/file:line:col/stack`；禁止静默 skip、`except: pass`、panic 跨 FFI；known/skip/rejected 不计 pass。
4. 方案未完成前不运行项目测试；每阶段只产出设计/契约/迁移/回滚材料（恢复测试须用户明确授权）。

## 2. 与现有项目接口冻结（真实文件 → 新接口）
| 现有资产 | 方向 | 冻结接口/规则 |
|---|---|---|
| `translate/operators.py` | 导出单源 | `operators.contract.json`：`[{id, arity_min, arity_max, dtype_rules, shape_rules, errors, impl_status}]`；Rust `matlabc-rt-semantics` 生成表；门禁校验 Python/Rust/C 枚举一致；禁止手写第二份 |
| `translate/mir.py` / MIR 文本 v3 | 兼容输入（只读） | `loader.load_mir_text(&str) -> Module` 把旧 `op:/if:/for:/while:/call:/func:` 映射到 Runtime HIR/Bytecode；旧前端冻结，不新增特性；新 `.m` 走 `matlabc-rt-syntax` |
| `translate/mir_eval.py` | Oracle（仅对照） | `OracleAdapter`（外部 Python 进程/冻结 JSON 真值）；Runtime 永不链接/调用 Python；差分报告记录 `corpus_fp`、源/行、契约版本 |
| `rust/m2c` + `c_runtime` | 冻结遗留 | 仅安全/回归；`rust/m2c/src/vm.rs` 不再扩展；C2 语料/门禁基线保留；禁止新特性继续写入 m2c emitter |
| `rust/matlabc-rt 0.1.0` | 演化起点 | 作为 `matlabc-rt-core`（MdArray/COW/Result/DType/算子内核）；新 `matlabc-rt` facade 不破坏旧 AOT 快照；旧测试只证 kernel |
| `tools/m2c_rust.py` / `rust_mvp_project` | AOT 桥 | 生成 Cargo 工程依赖同一 `matlabc-rt`；manifest 增 `contract_abi = "0.2"`, `runtime_abi`, `bytecode_version`, `semantic_hash`；AOT 函数经 `register_native` 注入函数表，解释器可互调 |
| `tools/check_all.py` / `flow/gates*` | 门禁 | 保留现有 55 门；规划：`check_runtime_contract`（ABI/版本/Unsupported registry）、`check_runtime_sociology`（source_hash/corpus_fp/ledger 同源）、`check_runtime_no_skip`（known/skip/rejected 不计 pass） |
| `flow/fullflow-classify.json` / `flow/fullscale_r1594/*` | 分层账本 | 新增 `runtime-ledger/v1`：run_id/commit/contract_abi/runtime_abi/bytecode_version/corpus_source_hash/supported/unsupported_reasons/known/skipped/rejected；与 C2 分列 |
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
| M0 契约冻结 | 设计文档/图 v3 通过评审 | `operators.contract.json` 规格、Runtime Contract v0.2/ABI、分层 ledger schema、旧 kernel 标记 | 仅文档/生成配置，无代码行为影响 |
| M1 语法前端 | M0 完成 | Lexer/Parser/AST 节点表 + 错误码 + span；不支持节点显式 Unsupported；保留旧 MIR 兼容桥接口 | 新 syntax 独立 crate，可禁用回退旧前端 |
| M2 编译 | M1 完成 | Resolver 顺序表/HIR/Bytecode/mcbc + verifier + cache key/依赖失效 + source map | 字节码 version 可拒绝加载旧缓存 |
| M3 VM 切片 | M2 完成 | `eval_str/eval_file` 直接解析执行矩阵/索引/end/控制流/多返回/try-catch（numeric 子集）；不依赖 C 生成/m2c | VM 可切换为旧 Oracle 对照，只读 |
| M4 动态对象 | M3 切片稳定 | Value 族/Heap/GC/COW/cell/struct/char/string/complex/int/varargin/闭包/eval/feval/REPL/workspace/path loader | 动态特性按 flag/capability 禁用显式 Unsupported |
| M5 类/包 | M4 完成 | classdef/@class/+pkg/private/属性/方法/重载/继承/handle；未实现显式 Unsupported | 旧类路径拒绝保持不变 |
| M6 标准库/IO | M5 完成 | stdlib/IO/格式化/时钟/随机/capability/序列化/MAT v5 子集 | capability 可关闭到安全默认 |
| M7 AOT 桥 | M3/M6 稳定 | rustgen 链接同一 facade，解释/AOT 互调，manifest 绑定 contract_abi/runtime_abi/bytecode_version | 生成工程可回退纯解释模式 |
| M8 硬化 | M7 完成 | 模糊/属性/资源/panic边界/SAN/FFI/跨平台；**仅此阶段恢复测试门禁** | 各门禁独立开关，失败不发布 |

## 7. 方案/流程可追溯图（本地 docs）
- v3 架构图：`docs/diagrams/rust-language-runtime-v3/rust-language-runtime-architecture-v3.html`
- v3 落地与回滚流程图：`docs/diagrams/rust-language-runtime-v3/rust-language-runtime-roadmap-v3.html`
- v2/v1 与旧 `.archify` 历史图保留；交互说明：`docs/RUST_ARCHITECTURE_INTERACTION.md`；机器计划：`flow/fullscale_r1594/rust_language_runtime_plan.json`。

## 8. 下一步建设性意见（P0）
1. **`operators.contract.json` 规格先落地**：与 `translate/operators.py` 字段逐一映射（含 arity/rule 文本/impl_status），先做 schema/一致性规格，不写新算子。
2. **AST 节点表 + 语法错误码 + Unsupported 清单**冻结（含转置/字符串/命令语法/矩阵字面量/匿名/嵌套/classdef）；这是 M1 的前提。
3. **Bytecode 指令表 + verifier 不变量 + `.mcbc` 格式**冻结后再写编译器，避免边写边改指令。
4. **REPL 协议与运行时 API 定稿评审**（含 nargout/cs-list/end/capability/中断），再进入 M3 垂直切片。
5. 保持“先契约后生成、先切片后扩面、C/Oracle 分层、方案未完成不测试”的纪律。
