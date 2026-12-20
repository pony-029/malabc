# Matlabc Rust 运行时方案与实现：本次会话全记录

- 归档时间：2026-12-20 19:37:16
- 工作区：E:/matlabc/malabc；归档时 HEAD：9af6415e
- 范围：按时间顺序归档本次对话全部用户请求与助手最终交付的完整要点/核心原文；系统提示、沙箱/安全提醒、隐藏记忆、内部工具原始日志不纳入；助手长回复以最终结论+证据读数归档（非逐字聊天日志）。
- 唯一来源纪律：本文件仅一份，后续如需维护原地更新；不生成 v2/v3 等版本后缀副本。

---

## 1. C2 收口复核（实际状态 vs 外部快照）
**用户请求**：以 Matlabc C2 收口总指挥身份核对 3180 vs 3150+30 known、vm.skip=3(84/51/58)、55/56 门禁、30 例 matmul_mat2x3_mat2x3、corpus_fp 变更、WSL2/sanitizer 复核；分层、不改断言、不删样本、known/skip 不计 pass、打 Tag、推送一致。
**助手交付**：
- 实测初始 HEAD 888b058b，不存在 b4e529d；C2 3180/3180，VM checked/ok/mismatch/skip=3180/3180/0/0，corpus_fp=8a1289387318441d；C1 归档 3150/3180/30 fail（760dc70c6ed89edd，历史层）。
- 30 例 matmul：2x3*2x3 内维 3!=2 非法；前端 reject:matmul-shape-mismatch → ④ 策略拒收（不走 MLC_ERR/VM skip）；生成器改 mat2x3×mat3x2、新增 mat3x2；C2 旧非法模板 0、合法 30；旧样本归档。
- vm.skip=3 实际为 B3-REJ-01 varargin、B3-REJ-02 cell、B3-UNSUP-04 method（能力缺口/策略拒收，复评 2026-12-26）；C2 skip=0；QF2 未放宽。
- 55/56：tools/check_*.py 56 含 runner check_all.py，真实门 55（gate-count.json=55）；全量 check_all 55/55 rc=0（198.5s，无 skipped）。
- corpus_fp 重生成一致；冷缓存 cold 5.37s/warm 0.20s、fields_equal=True、缓存恢复；WSL 被安全策略黑名单阻断；gcc sanitizer rc=1（缺 libasan/libubsan，无 clang）；复评 2026-12-26。
- 新增 C2_closeout.json/C2_CLOSEOUT_R1594.md/probe；更新 final-report-c2/KNOWN_LIMITS/plan；打 tag 推送。

## 2. 战略转向 MATLAB→Rust 工程 + Rust 运行时（S0–S2 MVP）
**用户请求**：升级为 MATLAB 语义原点+统一 MIR/HIR+可切换后端（VM/C/Rust）+Rust 运行时 matlabc-rt+Rust 工程生成器；S0 冻结分层、S1 最小核心、S2 生成器 MVP、S3 三端对拍、S4 探针/性能；输出精美 HTML/流程/计划。
**助手交付**：
- rust/matlabc-rt 0.1.0 Value Kernel（列主序 MdArray/stride、1-based/end、切片、广播、Result、COW、dtype promote、基本算子），红队测试。
- tools/m2c_rust.py MIR→Cargo 工程（模块/manifest/tests/truth）；15 numeric 示例 truth 15/15、mismatch=0；C 冻结 legacy、Python VM Oracle、operators.py 单源、rustgen AOT 桥。
- 全量 check_all 55/55 rc=0；文档/计划/html 更新。

## 3. 澄清“真正的 MATLAB 语言运行时”（非玩具库）
**用户请求**：matlabc-rt 必须像 MATLAB 运行时解析并执行代码；方案未完成前不测试，最高优先级方案/流程设计。
**助手交付**：旧 matlabc-rt 降级 kernel-mvp；唯一总设计 docs/RUST_LANGUAGE_RUNTIME_DESIGN.md、契约 docs/RUNTIME_CONTRACT.md，覆盖 Loader/Syntax(AST+span)/Resolver-HIR/Bytecode+Verifier/VM/Value-Heap-GC/Stdlib/Classes/Capability/REPL/AOT 桥、错误模型、license 隔离、M0–M8；不静默 skip/except、不 panic 跨 FFI。

## 4. Archify 方案图与深度融合（本地 D:/project/archify）
**用户请求**：用本地 D:/project/archify 画方案图/流程图，保存本地文档可追溯，同一文档只出现一次，不出现 v2 等；优化深度融合。
**助手交付**：
- 本地 Archify v3.3.4 最终重绘两图 showcase pass：docs/diagrams/rust-language-runtime/rust-language-runtime-architecture.html、rust-language-runtime-workflow.html；visualReview not-requested；图候选/回执/HTML 本地归档并封存（后续不再更新 Archify）。
- 单源合并删除旧版本文档/图（V0_1/V0_2、RUST_BACKEND_MIGRATION_PLAN、RUST_RUNTIME_DEEP_INTEGRATION、RUST_RUNTIME_V3_REFINEMENT、DESIGN_RUST_RUNTIME、旧 rust_migration_plan、v2/v3 图、旧 .archify 运行时图）；唯一文档/契约/交互/计划/两图。
- 交互说明 docs/RUST_ARCHITECTURE_INTERACTION.md（Guide/?、Live/Still、Reading Depth、Semantic Passport、Lens、Node Finder、Route Probe、Export/深链）。

## 5. Octave 源码本地只读参照 + Rust 原创实现
**用户请求**：参照 Octave 源码用 Rust 实现，下载到本地但不提交 Octave 源码到 GitHub；深度融合；持续规划。
**助手交付**：
- 本地仓库外 E:/matlabc/external/octave-src（github.com/gnu-octave/octave commit 12346efce306，sparse，GPL-3.0-or-later，未入库/未提交/未推送）。
- 追溯清单 flow/fullscale_r1594/runtime_contracts/octave_reference.json；clean-room：不复制/不直译 GPL、不链接、不作为 Runtime 依赖/差分神谕。
- Rust 原创 math：round/fix/floor/ceil/abs/sqrt/exp/log/log2/log10/sin/cos/tan、mod/rem、isnan/isinf/isfinite/sign/atan2/hypot、log1p/expm1/双曲/反三角等。

## 6. M1/M3 连续垂直切片（函数/多返回/字符串/切片/REPL/CLI/M0/M2 起步）
**用户请求**：按项目实现情况分批真正实现，完成下一步建议，持续 30 轮/60 分钟。
**助手交付（逐步，每批 crate 测试 + fast 门禁）**：
- rust/matlabc-runtime AST 解释切片：脚本/单输出函数/递归/多输出函数与 [x,y]=f 多赋值/[r,c]=size；nargin/nargout（括号与无括号）；受限数值 varargin/varargout（非标量显式 Unsupported）；try/catch（无绑定）；catch err 受限 ErrorObject 字段 identifier/message/file/line/col/stack（单帧）；error/warning 数值与 char 行消息；rethrow；early-return；单引号 char 行 ASCII/转义；后缀转置；A(lo:hi)/A(2:end-1) 切片（EndCtx 入 Binary）；矩阵空格负号消歧；Octave 参照 mappers。
- REPL/CLI：repl_submit 续行 .../未闭合块 Complete/Incomplete；repl_event_json JSONL value_out/incomplete/error/workspace；workspace_snapshot/format_workspace；save/load 历史；request_interrupt；CLI --eval/--emit-events/--version/--manifest/--help/文件/stdin REPL/MATLABC_HISTORY/history。
- M2 起步：Runtime::compile→CompiledModule（MCBC header/ABI/checksum）、AST verifier（BytecodeInvalid）、内存 ModuleCache/cache_stats、source-backed .mcbc 磁盘容器 dump/load、eval_file_cached 源码 hash 缓存/失效。
- M0 工件：runtime_contracts/operators.contract.json(68)、unsupported.registry.json、failure_samples.json、ast.nodes.json、mcbc.opcodes.json、errors.contract.json、octave_reference.json；ledger flow/fullscale_r1594/rust_language_runtime_ledger.json；behavior samples implemented/planned，不计 pass。
- 单源文档/计划原地更新；最终累计 runtime 28/28、kernel 14/14、fast 门禁 54/54（跳过 check_generated_compiles，非完整门禁）。

## 7. 方案重设计为 MATLAB Runtime 一致+超集 + M2 CoreVM 子集落地
**用户请求**：方案更新为与 MATLAB Runtime 一致且超集 + 深度融合；明确先打穿最小垂直切片：.m→AST+span→HIR 唯一权威 lowering→opcode+verifier(.mcbc)→栈式 VM→动态 Value(最小)→1-based/end/索引/切片/广播→if/for/while/break/continue/return→最小错误模型带栈→Python VM/corpus_fp 对拍 mismatch=0；暂缓 classdef/完整 OOP/完整 cell/struct/高级字符串/完整 AOT/JIT/完整库均入 unsupported；工作区干净。
**助手交付**：
- 重写唯一 docs/RUST_LANGUAGE_RUNTIME_DESIGN.md、docs/RUNTIME_CONTRACT.md、docs/RUST_ARCHITECTURE_INTERACTION.md、flow/fullscale_r1594/rust_language_runtime_plan.json/html；目标口径/当前真实基线/唯一权威 lowering/深度融合/clean-room/M0–M8/P0 收口；Archify 最终封存不更新。
- 本轮 M2 CoreVM 脚本子集：
  - CoreOp=Push/Load/Store/Pop/Unary/Binary/Range/MakeRow/MakeMatrix/Jump/JumpFalse/IndexGet/CallBuiltin/Return；Runtime::compile_core 从 AST 唯一 lowering，支持脚本矩阵/算术/if/for/while/break/continue/return/内建（disp/numel/length/abs/sqrt/exp/log/sin/cos/floor/ceil/round）；for 用隐藏迭代变量+线性索引。
  - verify_core_ops 校验栈深/跳转/参数数量，非法 → matlabc:BytecodeInvalid。
  - CoreModule：MCBC header/v1/contract0.2/runtime0.1/core-vm-0.1/checksum；CORE1 opcode payload；bytecode_fp；CoreOp 文本行编码/解码（Push f64 bits）。
  - dump_core_mcbc/load_core_mcbc/run_core_module：magic/版本/ABI/checksum/未知 opcode 校验 fail-fast（BadOp→BytecodeInvalid、版本→BytecodeVersionMismatch）；bytecode_fp 往返一致。
  - eval_core_vm 栈式执行（200k 步限额，最小错误 badsubscript/UndefinedVariable）；AST 解释器 oracle vs CoreVM：A=[1 2;3 4]; B=A*[1;2]; ...控制流脚本 → B=[5,11]、s=9、w=4、mismatch=0；failure_samples 新增 COREVM-01/02/03。
  - 测试 runtime 28/28、kernel 14/14；fast 门禁 54/54 rc=0；工作区干净，提交已推送。

---

## 当前分层状态
- 旧 C/C2 基线：3180/3180 保留为独立 legacy 层。
- Rust kernel：matlabc-rt 0.1.0，14/14 测试。
- Rust 语言运行时切片：matlabc-runtime，28/28 测试；AST 解释 + M2 Core 脚本子集 opcode lowering/verifier/CORE1 .mcbc payload/栈式 VM + source-backed .mcbc 缓存 + REPL/CLI JSONL；AST↔CoreVM mismatch=0。
- 未实现/planned（显式登记，不计 pass）：动态 Value 枚举（Num/Char/Str/Cell/Struct/完整 ErrorObject/Handle）、完整 cell/cs-list/varargs、双引号 string/完整 string 类、classdef/@class/+pkg/private/重载/继承、多帧 Error stack/cause、CoreVM 函数/参数/多返回/索引范围/EndCtx/类、完整 opcode .mcbc payload 与主 source-backed 整合、Python VM+corpus_fp 对拍闭环、M5–M8 其余。
- 唯一文档/图/计划：docs/RUST_LANGUAGE_RUNTIME_DESIGN.md、docs/RUNTIME_CONTRACT.md、docs/RUST_ARCHITECTURE_INTERACTION.md；docs/diagrams/rust-language-runtime/{rust-language-runtime-architecture,rust-language-runtime-workflow}.html（本地 Archify v3.3.4 最终封存，不再更新）；flow/fullscale_r1594/rust_language_runtime_plan.json/html、rust_language_runtime_ledger.json、runtime_contracts/*.json。
- 许可证/真值链：Octave 仅本地 E:/matlabc/external/octave-src 只读研究（commit 12346efce306，GPL，未入库/不复制/不直译/不链接/不作运行时神谕）；真值链=Python VM 语义原点+黄金语料/corpus_fp+Runtime Contract+红蓝注入。
- 红线：不改断言、不删样本、不静默 except/pass、known/skip/rejected/planned 不计 pass；单源文档/计划原地更新、不再更新 Archify；方案未完成前不跑项目测试。

## 下一步建议（P0）
1. CoreVM 扩函数/参数/调用栈/多返回/索引范围/EndCtx/类，把脚本+函数统一唯一权威 lowering；.mcbc 主 payload 切 opcode 格式（source-backed 保留 fallback），非法字节码 fail-fast 样本齐全。
2. CoreVM 扩到函数后接入 Python VM 语义原点+黄金语料/corpus_fp 对拍，账本记 run_id/commit/corpus_fp/bytecode_fp/passed/failed/unsupported，目标 mismatch=0。
3. 动态 Value{Num,Char,Str,Cell,Struct,ErrorObject,Handle} 重构+Heap/GC/COW；补完整 cell/cs-list/varargs、双引号 string、多帧 ErrorObject stack/value-class。
4. M1/M3 补命令语法、nested 函数、classdef/包、完整切片/广播/类型提升、能力策略/REPL 事件；先写 failure_samples 红样本再 clean-room 实现。
5. 纪律保持：单源原地更新、Archify 封存不更新、Octave 不入库/不作神谕；每批 crate 测试+fast 门禁，集成节点跑完整 check_all。
