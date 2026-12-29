# Runtime Contract（matlabc-rt 语言运行时 · MATLAB Runtime 一致 + 超集目标）

## 1. 定位与口径
`matlabc-rt` 目标是**与 MATLAB Runtime 语义一致的完整 Language Runtime + 超集**：动态值族、1-based/end/切片/删除/扩容、广播、类型提升、函数/多返回/cs-list、异常/警告/清理、cell/struct/char/string/classdef/packages/路径/工作区/REPL；超集能力：确定性 Rust 内存与 Result 契约、Capability 安全策略、解释+AOT 共享同一 Runtime Core、JSONL 事件回放、失败行为样本/红蓝注入、多会话隔离、后续探针/硬件联动。本文件为唯一契约来源，原地更新，不新建版本文件。

## 2. 当前实现边界（不虚构）
- 当前 `rust/matlabc-runtime` 是 AST 解释器 + CoreVM 栈式 VM 垂直切片（CORE1 opcode payload/lowering/verifier/FUNCS）；`rust/matlabc-rt` 是数值 Kernel；主 `.mcbc` 仍是 source-backed 校验容器，CoreVM 使用独立 CORE1 opcode payload；Python VM（`translate/mir_eval.py`）是 clean-room 语义原点，不是仓库第二套执行 VM。
- 已实现：脚本/单多输出函数/递归/多赋值/`[r,c]=size`/`nargin/nargout`/受限数值 varargs/`try-catch`+受限 `catch err`（identifier/message/file/line/col）/error/warning/rethrow/early-return/char 行 ASCII/转置/`A(lo:hi)` 范围/矩阵空格负号消歧/Octave 参照 mappers/REPL JSONL/历史/CLI/source-backed mcbc 缓存；CoreVM 另实现 `switch/case/otherwise`、短路 `||/&&`、逻辑 mask/向量 gather/1D/2D 索引与赋值、`end`/切片/colon、多函数调用与多输出、常用内建（sum/mean/max/min/any/all/diff/zeros/ones/find/size/逻辑/谓词等）；AST/CoreVM 支持 `DType::Char` 与 `DType::String` 区分（单引号 Char、双引号 String 标量；`ischar`/`isstring`/`class` 按真实 dtype 判定；String 支持 `+` 连接与 `==/~=/<...` 比较、`disp` 文本、`char()`/`string()` 转换、`strcat`/`strcmp`/`strcmpi`/`strrep`/`strfind`/`strtrim`、`isrow`/`iscolumn`、1 字符字符串索引赋值，字符串索引保持 String dtype；多行 string 数组显式 `matlabc:UnsupportedSyntax`；String 与 char/数值混合运算显式 `matlabc:TypeError`；数值运算提升为 F64）；AST 另支持逻辑常量 `true`/`false`（含 `true()`/`false()`/`true(m,n)`，DType::Bool、`class` 返回 `logical`）与 `logical`/`islogical`；CoreVM 对 `true`/`false`/`islogical` 显式 `matlabc:UnsupportedSyntax`；AST 另实现最小 `cellfun` 白名单（文本函数名 `length`/`numel`/`isempty`/`iscell`/`isstruct`/`ischar`/`isstring`/`class`/`sum`/`mean`/`max`/`min` 与命名 `@` 句柄内置/用户函数调用，以及匿名 `@(x) expr`/`@(x,y) expr` 表达式句柄（环境捕获读取、错误传播、arity/类型校验），支持句柄变量存储/复制/直接调用 `f=@twice; f(3); g=@(x) x+k; g(4)` 及白名单内置句柄直接调用（`@length/@numel/@isempty/@ischar/@isstring/@islogical/@class/@sum/@mean/@max/@min/@plus`）、用户/匿名句柄 3+ Cell 输入、匿名/命名用户函数及白名单内置 `ErrorHandler`（错误结构 `identifier/message/line/col` + 原始入参，1 或 1+argv 参数；命名 handler 通过 Value 参数绑定调用函数体，内置逐元素错误可被 handler 映射）、内置白名单最多 2 个 Cell 输入、命名用户函数句柄真正多输出（`[p,q]=cellfun(@two,{1,2})`/句柄变量，`UniformOutput=true` 标量数值逐输出组织与 `UniformOutput=false` 每输出 CellTree，`MultiAssign` 已支持 `Value` 输出通道；多输出 `ErrorHandler` 支持命名 handler 多返回或匿名 handler 返回 Cell 按输出映射）、`UniformOutput` 0/1/false/true；`class` 文本输出要求 `UniformOutput` 0，内联句柄参与数值运算、非句柄/未知命名 `ErrorHandler`、多输出超限/匿名或内置句柄多输出/handler 数量不匹配/未知 handler 边界（详见 docs/STRUCT_SEMANTICS_DECISIONS.md 与 UIR 草案）、非白名单句柄直接调用、内置超过 2 个 Cell 与 CoreVM `cellfun` 显式 `matlabc:UnsupportedSyntax`）。AST 另支持最小 `Value::Struct`（`struct()` 空/字段值对构造、`s.a=1` 与嵌套 `s.a.b` 字段路径赋值/读取、字段存 Cell/String/数值、字段矩阵索引与赋值 `s.a(1)`/`s.a(1:2)`/`s.a(i)=v`、字段 Cell 读写删与括号赋值 `s.c={...}`/`s.c{i}`/`s.c{i}=v`/`s.c{i}=[]`/`s.c(1:2)={...}`、多赋值花括号 cs-list `[a,b]=s.c{1:2}`、值语义别名拷贝、子字段缺失/类型错误、`isfield`/`fieldnames`/`isstruct`/`class`/`logical`/`disp`、`ValueTree::Struct` 规范适配；`struct('a',{...})` 结构数组创建/索引、花括号范围 `{lo:hi}` 读写赋值与 CoreVM struct 操作仍显式 `matlabc:UnsupportedSyntax`）；AST 另支持嵌套 Cell 字面量赋值到 `Value::CellTree`（length/numel/iscell/class/isempty/递归 disp；`c{i}`/`c(i)` 读取与 `c(i)={...}`/`c{i}=...` 赋值/`[]` 删除支持；多参嵌套索引仍显式不支持）、Cell `()` 读取(标量/范围/mask/冒号返回 Cell 子集)与 `c(i)={v}`/`c(lo:hi)={...}`/`c(:)={...}` 赋值/增长及 `[]` 删除、StringArray 行/范围/mask 索引、赋值/拼接、`==/~=` 比较与文本工具 Value 方法层（strcat/strcmp/strcmpi/strrep/strfind/strtrim）、`cellstr`（Char 行/2D Char 矩阵按行→Cell，String 行/多行 StringArray→Char Cell）、Value 方法层（String `+`/比较/`class`/`isstring`/`ischar`/`iscell`）与最小 `Value::StringArray`（`string(2D char)->行`、数组索引仍显式 UnsupportedSyntax）与受限 Cell 切片（`c={...}` 字面量赋值、`d=c` Cell 复制、`c{i}` 读取、`c{end+1}/c{k}=v` 增长/覆写、`length/numel/iscell/disp`、矩阵内 `[c{:}]` 解包含 Cell-of-String 保持 String dtype、`strsplit(s[,delim])`→Cell 与 `strjoin(cell_or_literal, delim)` 消费 Cell；嵌套 Cell 等非切片使用/CoreVM 显式 UnsupportedSyntax）；`Runtime.env` 已是统一 `HashMap<String, Value>`（Numeric/Char/String/Cell），`Runtime::eval_value` 返回 Value，公开 `eval_expr` 统一经 `eval_value_expr -> Value -> MdArray`，`eval_expr_md` 为内部核心；Cell 索引/CellAssign/CellIdxAssign/disp/length/numel/iscell/isempty/`[c{:}]` 解包均经统一 Value 路径，`env_md`/`env_cell` 辅助均已移除，`get_var`/`get_value` 同源，数值路径零回归。
- 未实现/planned（显式登记）：完整动态 `Value` 枚举对齐（当前 Char/String 是真实 dtype 区分、Cell 为 AST 受限切片；string 类方法/连接/比较、struct、完整 cell/cs-list、ErrorObject stack/value-class、classdef/包、完整 REPL 事件/能力策略仍待做）；当前 114 项多目录对拍全部 passed、unsupported=0，未实现项仍不计 pass。

## 3. 输入/输出/错误契约
`Runtime::new(RuntimeConfig)`；`eval_str/eval_file/load_module/call/repl_submit/repl_event_json`；返回 `Result<OutputList/EvalOutput, RtError>`；`RtError{identifier,message,file,line,col,stack,kind}`；错误显式、可捕获、不静默 except/pass、不 panic 跨 FFI。

## 4. 值/索引/内存契约
Value 动态类型族（目标 Num/Char/Str/Complex/Cell/Struct/FunctionHandle/Object/MException/Empty；当前数值+ASCII char 受限）；列主序 dims/strides、1-based/end、逻辑/线性/切片/删除/扩容、广播/隐式扩展、类型提升/舍入/饱和规则、NaN/Inf/-0；数值 COW Arc、对象 Heap/GC（目标 generational handle + 非移动标记清扫）。

## 5. 执行/解析/字节码契约
Resolver 顺序：workspace→local/nested→class/parent→cwd→path/pkg/private→builtin；`end` 由 EndContext；唯一权威 lowering：AST/HIR→opcode IR→verifier→栈式 VM（`.mcbc` opcode payload；source-backed 仅 debug/fallback）；verifier 校验栈深/槽位/跳转/异常表/EndCtx/类引用/opcode 白名单；缓存 key=`sha256(source_bytes)|normalized_path|contract_abi|runtime_abi|compiler_version`，依赖失效拒绝旧模块重编译。

## 6. IO/能力/并发/安全/许可证
Capability（FsRead/FsWrite/Net/Process/Env/Time）显式授权与审计；每 Session 独立、内建表启动后不可变；中断协作、资源限额；内部禁止静默失败。Octave 源码仅仓库外只读语义参考（GPL-3.0-or-later，不复制/不直译/不链接/不入库/不作运行时神谕）；clean-room 规范来自 `failure_samples.json`，真值链为 Python VM 语义原点 + 黄金语料/corpus_fp + 契约 + 红蓝注入。

## 7. 行为样本与追溯
`flow/fullscale_r1594/runtime_contracts/`: operators.contract / unsupported.registry / ast.nodes / mcbc.opcodes / errors.contract / failure_samples / octave_reference；`flow/fullscale_r1594/rust_language_runtime_ledger.json` 分层记录当前实测（runtime 78/78、kernel 15/15、CoreVM 多目录对拍 114/114 passed mismatch=0 unsupported=0、Rust contracts 7/7 且 Rust 权威写入/严格失败/独立生成/编码 roundtrip 字节一致+Python 编码对拍三套 True+生成物聚合摘要四方一致三套 True、failure_samples 207 例结构化/分类（classified_cases=37）+verifiers 3 类全 fresh（source_digest+runtime_binary_sha256）通过/registry 17 条（8 guarded + 9 allowlisted，含 reason/owner/re_eval_date 到期门禁）/value_boundary 26 项（value_migrated 16、guarded_unsupported 8、md_core 1、implementation_detail 1，summary_ok）+独立门禁+篡改自检、selftest-red 全部正反向注入全捕获、passed 195、验收链 gen114 签名），未实现项显式 planned/unsupported/显式分桶，不计 pass。

## 8. 设计层收口
- 方案/契约/流程/唯一权威 lowering 目标/M0–M8/clean-room/唯一来源策略已冻结；运行时实现仅按当前实测切片计入 ledger，未实现项 planned/Unsupported 不计 pass；Archify 图已封存不更新；方案阶段不运行项目测试。
## 9. Stage6 口径分层与收口绑定（实测，不混算）
以下各层独立计数，禁止合并成“完整 MATLAB 100%”；未实现项只按 `unsupported.registry.json` 留账，且带 `reason/owner/re_eval_date`（当前复评日 `2027-01-25`：2026-12-25 逐条复评 25 条分桶与 18 条 registry，真值/工具链前置未变，全部延期并留记录；到期未处理退回红账；`boundary_buckets.check()` 另输出 `next_review_date`/`min_days_left` 预警）。

| 层 | 当前实测 | 计数口径 |
|---|---|---|
| AST/Value runtime | runtime 78/78 | `rust/matlabc-runtime` cargo test + clippy `-D warnings` 0 warning |
| 数值 Kernel | kernel 15/15 | `rust/matlabc-rt` 独立计数，不计入 runtime |
| CoreVM parity | 114/114，mismatch=0，unsupported=0 | Python clean-room VM 对拍 |
| Rust contracts | 7/7 | 契约结构/清单/边界/样本集成测试 |
| 工作区/嵌入式约束 | 3 workspaces / 6 mappings / 11 allocations；红样 12/12；same_source True | `workspace_pilot_ledger.json`，含超预算/对齐/禁 malloc/动态形状超限/scratch 冲突/DMA 越界/DMA-ISR 不可重入/嵌套 cell 峰值传播/嵌套 Cell-Struct 峰值传播 |
| 函数映射冲突与调用图 | 冲突 8/8；真实 MIR 调用图样本 1/1 | `mapping_pilot_ledger.json`（nargout/return_slot/varargout/symbol/same-name-different-signature/callgraph） |
| 行为样本/边界表 | 207 样本，`classified_cases=37`；边界 26（16/8/1+1）；registry 17（8 guarded + 9 allowlisted） | `content_binding.json` 摘要绑定 |
| UNKNOWN/UNSUPPORTED 分桶 | 32 条（design_boundary 18 / capability_gap 4 / deferred 9 / known 1）；registry 17/17 覆盖；无永久豁免，过期即红；`selftest-red` 反向注入 7 项（过期日期/非法 bucket/缺元数据/registry 覆盖缺口/重复 id/摘要篡改/文档计数漂移）全捕获 + `days_left_reported` 结构检查；`doc_counts_ok` 校验口径表与账本计数一致；`next_review_date=2027-01-25`/`min_days_left` 预警读数 | `contracts/boundary_buckets.py` 生成/校验 `flow/fullscale_r1594/runtime_contracts/boundary_buckets.json`；`--selftest-red` 自证；`VERIFY-ALL-BOUNDARY-BUCKETS` 门禁与 `selftest_red` 集成 |
| G2 小项（MIR 语义） | `G2 输出缓冲由调用方提供` [OK] | `docs/MIR_SEMANTICS.md`，不计入 runtime 分母 |
| 旧 C 基线 | 独立基线，不并入本切片 | 仅作参考，不宣称等价完整 MATLAB |
| 自检/签名链 | selftest-red 全部注入捕获（含 `bad_same_source_rc=1`、`registry_overdue_caught=True`、`boundary_buckets_selftest_ok=True`、`bb_doc_counts_caught=True`、`bb_days_left_reported=True`）；`VERIFY-ALL-CLIPPY-EXTRA`（rt/contracts `-D warnings`）均 True；验收链 generation 114 (`39bcdae17939e9d6…`) | `verify_chain_ledger.json`/history/anchor/acceptance report |
| UIR/Veriloom | `draft_only` | `docs/UIR_VERILOOM_INTERFACE_DRAFT.md`，未联合、不计 pass |

收口说明：本地真实工作区在收口前为干净状态（`git status --porcelain` 为空，0 个未提交改动，而非此前传入的 17 个）；旧 C 基线、kernel、runtime、pipeline 与 unsupported 分层记录，不互相替代。

## 10. 双主线完成度与计划实现度（2026-12-25 实测）
`python contracts/two_line_status.py` 现算并打印两主线读数；本节只记口径与实测，不把两线混成一个百分比。

| 主线 | 能力完成度（实测） | 计划实现度 | 主要缺口 |
|---|---|---|---|
| A MATLAB 工程→C 工程转换 | C2 规范语料 3180/3180；前端解析 64474/64474（parse_fail=0）；port_ledger 15/15；注册门禁 55（最近 full 55/55）；workspace 红样 12/12、冲突 8/8、调用图 1/1；外部四工程端到端可生成/编译/运行（error=0）：export_fig 86（numeric 0 / 50 reject / 35 shape / 1 桩）、jsonlab 382（numeric 1 / 313 reject / 64 shape / 4 桩）、YALMIP 1535（numeric 6 / 1287 reject / 229 shape / 13 桩）、signal-toolkit MIT 9 可驱动（8 函数含脚本入口 / 5 跨文件 call2 / shape 8 / reject 1 / numeric 0；CMake+Mingw 构建+ctest 1/1） | fullscale plan 批次 B0–B7：**7/8 done = 87.5%** | 外部工程 numeric 仍低（按 shape/unimplemented 推进）；signal demo 已入 MIR；MATLAB 真值与外部用户落地未开始 |
| B MATLAB 运行时（一致+超集） | runtime 78/78；kernel 15/15；Rust contracts 7/7；clippy 0；CoreVM parity 114/114（mismatch=0/unsupported=0）+ CoreVM math/logical(true/false/islogical) 切片(mod/rem/atan2/hypot/三角/双曲/对数) AST↔CoreVM 对拍；failure_samples 207（classified 37）；value_boundary 26（16/8/1/1）；boundary_buckets 32 | M0–M8 里程碑：**1 done + 7 partial + 1 planned = 50.0%** | classdef/包、完整 Heap/GC、Struct 单输出 cs-list/结构数组（需 MATLAB 真值）、CoreVM Struct/Cellfun/句柄、AOT 共享 Runtime Core、Miri/ASan/交叉工具链 |

本轮主线 A 真实修复（export_fig 从编译失败到可运行）：`translate/mir.py` 自拼接 HCAT 改临时量+`set:` 回写、标量字面量在左只声明一次 `var:i64`；`rust/m2c/src/emit.rs` 返回值作 `mlc_op_copy` 源时直接传指针；`mir.py --selftest` 44 项全过。本轮追加 `m2c` 形状求解记忆化（jsonlab emit >4min → 0.13s）、同名入参/返回值拷贝与目标 ret_cname、循环变量作边界/调用实参标量桥接；`m2c` cargo test 7/7。外部工程明细见 `flow/fullscale_r1594/external_projects_ledger.json`。

## 11. 运行时三层口径与能力矩阵（冻结）

- **MATLAB-Core 一致子集**：仅 `value_boundary` 中 `value_migrated` / `md_core` 样本与实现双向一致；不宣称完整 MATLAB 100%。
- **Superset 扩展**：确定性契约、签名验收链、嵌入式 workspace 约束（3 workspaces / 6 mappings / 11 allocations，红样 12/12，同源校验）、多 Session/审计能力按独立证据列账。
- **Unsupported Registry**：`boundary_buckets.json` **32 条**（design_boundary 18 / capability_gap 4 / deferred 9 / known 1）+ `unsupported.registry.json` 17/17 覆盖 + `value_boundary` guarded_unsupported 8；每项带 owner/reason/`re_eval_date=2027-01-25`；不永久豁免、不计 pass。
- **分层纪律**：旧 C 基线、新 Rust 基线、pilot 与运行时口径独立，不合并成“完整 MATLAB 100%”；skip/unsupported 显式留账。
- **依赖账本门禁**：`flow/fullscale_r1594/external_dependencies.json` 由 `contracts/external_dependencies.py --write` 生成，列出 `fft/ifft/hilbert/interp1/randn/cumsum/square` 的 `counted_in_numeric=false`、`stub_policy=explicit_unimplemented_only`；`verify_all` 含 `VERIFY-ALL-EXTERNAL-DEPS`，`--selftest-red` 注入计入 numeric/覆盖缺口必须变红；新增 `C-RANGE-STEP3` 显式边界（步长 1 的 OP-RANGE 不静默近似 `start:step:stop`）。 多工程扫描：`project_scans` 记录 signal-toolkit（fft1/ifft2/hilbert1/interp1 1/randn1/cumsum1/square1）、YALMIP（interp1 6/randn36/cumsum13/square1）、exportfig（interp1 3/square1）与 jsonlab（randn2/cumsum5）的 MIR 调用计数，`--scan-mir <mir> [--project <name>]` 可复算并比对；`verify_all` 的 `VERIFY-ALL-EXTERNAL-DEPS-SCAN` 在设置 `MALABC_SIGNAL_MIR`/`MALABC_YALMIP_MIR`/`MALABC_EXPORTFIG_MIR`/`MALABC_JSONLAB_MIR` 时强制 drift=0，未设置或文件缺失时显式输出 skipped+skip_reason。
- **外部 toolbox 依赖策略（C-EXTERNAL-TOOLBOX-DEPS）**：`fft/ifft/hilbert/interp1/randn/cumsum/square` 等外部工具箱调用登记为环境依赖边界，不计入 `numeric` 通过率；禁止静默映射为 0/恒等/近似桩；如确需桩，只允许显式 `MLC_UNIMPLEMENTED` 或等价拒绝并携带依赖名/版本信息，由依赖账本单独统计。
- **三段 range 决策（2026-12-28）**：`start:step:stop` 继续保持 `C-RANGE-STEP3` 显式拒绝，不在 legacy C 管线引入 `OP-RANGE-STEP`；`stress_fullflow` 的 `range_step3` 负样本锁定“不得近似为步长 1”，复评日 `2027-01-25` 再评估。
- **到期复评清单门禁**：`flow/fullscale_r1594/runtime_contracts/review_plan.json` 由 `contracts/review_plan.py --write` 从 boundary_buckets（32 条）与 registry（17 条）合并生成 32 个复评项（含 sources/bucket/owner/re_eval_date/reason/review_status），策略字段 `no_guessing_without_truth=true`、`all_entries_require_review_by_date=true`，允许状态 pending/reviewed/deferred/accepted/closed；`verify_all` 含 `VERIFY-ALL-REVIEW-PLAN`，到期后仍 pending 或状态非法会报错；`--selftest-red` 注入复评日期篡改/条目缺失必须变红。
- **真值来源账本**：`flow/fullscale_r1594/runtime_contracts/truth_sources.json` 记录语义变更的真值来源（`matlab_recorded`/`octave_recorded`/`math_identity`）与输入/期望/推导；`review_plan` 校验该文件 schema/摘要/策略/样本引用并输出 `truth_sources/truth_ok`，`selftest-red` 注入非法 `source_type` 必须变红；当前 5 条：`TRUTH-OP-01-MRDIV`、`TRUTH-OP-03-MLDIV`（`A/[1 2]` 满行秩最小二乘 `x=[1,2.2]`）、`TRUTH-IDX-05-GROWTH`（2D 索引增长零填充 `[1,3,2,4,0,9]`）、`TRUTH-LOGICAL-04-ISLOGICAL`（`islogical(1)=0`）、`TRUTH-OP-03-MLDIV`（`A\b` 满秩方阵高斯消元 `x=[1,2]`）、`TRUTH-OP-05-LSMLDIV`（超定满列秩最小二乘 `x=[1,2]`）。真值类型白名单决策：仅 `matlab_recorded / octave_recorded / math_identity`，**不新增 `spec_derived` 等自证类型**，新增来源类型必须单独评审并更新 truth_sources 策略。四工程扫描收口模板：`MALABC_SIGNAL_MIR=<signal.mir> MALABC_YALMIP_MIR=<yalmip.mir> MALABC_EXPORTFIG_MIR=<exportfig.mir> MALABC_JSONLAB_MIR=<jsonlab.mir> python contracts/verify_all.py --with-runtime --selftest-red`；复评流转：`python contracts/review_plan.py --review <ID> --status reviewed|deferred|accepted|closed [--note 文本]`（自动写 `reviewed_at` 并重封内容摘要）。
- **legacy C 字符实参边界**：f64-only C 切片不表达 MATLAB `char`/`string` 对象；`Call/Call2` 的字符字面量仅物化为 `1×N` ASCII/码点 `mlc_array` 临时实参（`tests/test_multi_return.py` 有 build+gcc+run 夹具），不得据此宣称完整 char/string 语义。
- **能力矩阵**：`flow/fullscale_r1594/capability_matrix.json` 由 `python contracts/capability_matrix.py --write` 生成，覆盖值为 58 项（unsupported_registry 40 / matlab_core 17 / implementation_detail 1 / superset_extension 3）；`verify_all` 含 `VERIFY-ALL-CAPABILITY-MATRIX`，`--selftest-red` 对层篡改与覆盖缺口做双向红蓝自证。

<!-- CHAIN-ANCHOR generation=114 sha=39bcdae17939e9d6ec32c67b3eaa4b52d4378fb9ed3da2879a46de33f31861c1 -->
