# Multi-Function Mapping / Wiki / Workspace-Embedded Memory Contract 分层架构与最小试点方案

## 1. 目标与确认门
- 目标：把 MATLAB→C/Rust 工程转换中的「多函数映射 + Wiki 解释 + Workspace/嵌入式内存契约」做成**分层契约**，同一份语义资产同时服务 C/Rust 工程生成、Workspace 预算校验、证据审计与 UI/Wiki 展示；**不把全部内容塞进裸 JSON**。
- 本文件是唯一设计稿；**当前仅出方案与 Schema 草案，等待用户确认后再实现**（不写生成器/不迁移现有 profile/不改门禁/不跑测试）。

## 2. 四层真源（职责与边界）
```text
L1 人读源（TOML，可注释/可 diff，禁止作为执行真源）
   contracts/targets/<profile>.target.toml
   contracts/workspaces/<algo>.workspace.toml
   contracts/functions/<group>.functions.toml
        │ 严格解析/未知字段拒绝/单位显式
        ▼
L2 强类型规范（唯一 Schema，跨语言）
   contracts/capnp/contract.capnp（Cap'n Proto schema）
   Rust: matlabc-contract（由 capnp 生成 + 编译期校验器）
   Python: 仅生成/读取 TOML 与导出，不手写第二套字段定义
        │ 校验/规范化/稳定 ID/预算汇总/事务写入
        ▼
L3 本地权威索引（机器权威，非手改）
   contracts/index/contracts.sqlite（SQLite：WAL/外键/事务/快照）
   - 函数三元映射、稳定 ID、别名/改名、版本、预算汇总、规则/证据锚点 ID、unsupported
   - Wiki/图数据库仅为**派生视图**：保存解释/证据定位/失败样本链接，不作执行真源
        │ 确定性导出（不跑 JSON 运行时解析）
        ▼
L4 编译/运行时载荷（生成器消费）
   .mcbc / manifest：Cap'n Proto 确定性二进制 + SHA-256 校验（JSON 仅报告/导出/仪表盘）
   生成：C -> workspace_config.h + linker.ld + audit.json；Rust -> config.rs + audit.json
```
- **真源优先级**：L2 Schema 定义形状；L3 SQLite 是映射/预算/版本的本地权威索引；L1 TOML 是人读作者源并可重建 L3；Wiki/Graph 只能引用 L3 的稳定 ID 和证据锚点，**不得参与编译真源判定**。
- **JSON 只允许**：报告、CI 导出、可视化/仪表盘、互操作；生成器与运行时**禁止**解析 JSON 决定内存布局/ABI/预算。

## 3. 代码库深度融合与迁移
| 现有资产 | 新定位/接口 | 迁移规则 |
|---|---|---|
| `tools/targets/mcu_256k.json`、`cortex_a_tcm_ddr.json`、`vendor_dsp.op-map.json` | 旧手写 JSON profile | 试点转成 `.target.toml` + Cap'n Proto 校验；过渡期只读适配器并做字段级对比；不得两套并行修改 |
| `tools/mlc_project.py`（SQLite workspaces 表） | 旧分析器专用本地库 | 不合并为第二权威；新索引 `contracts/index/contracts.sqlite` 独立 schema；旧表只读迁移/视图 |
| `tools/mem_sections.py`、`tools/hw_brain.py`、`tools/ntp.py`、`tools/op_backends.py` | 由 JSON profile 读取 | 后续统一经 `matlabc-contract` 读取 typed target profile / budget；先兼容包装，再切唯一入口 |
| `translate/operators.py` → `runtime_contracts/operators.contract.json` | 算子单源 | 映射契约的资源/溢出/ABI 规则引用算子 ID + 规则 ID；不复制算子表 |
| `flow/fullscale_r1594/runtime_contracts/mcbc.opcodes.json`、`errors.contract.json`、`failure_samples.json`、`unsupported.registry.json` | 字节码/错误/失败样本单源 | manifest/.mcbc 只引用这些契约 ID 与证据锚点；未支持项显式登记+复评日 |
| `rust/matlabc-runtime`（CoreVM/contract 读取）、`rust/matlabc-rt`（kernel） | 上游消费者 | 生成 `config.rs` 常量与静态断言；运行时禁止 JSON 解析预算；CoreVM 行为对拍继续绑定 run_id/commit/corpus_fp |
| `tools/m2c_rust.py`/rustgen、`rust/m2c` C emitter、`c_runtime/` | 工程生成器/遗留 C | 生成 `workspace_config.h`/`linker.ld`/`config.rs` 的薄适配；C 冻结层只接安全修复不扩特性 |
| `docs/RUST_LANGUAGE_RUNTIME_DESIGN.md`、`docs/RUNTIME_CONTRACT.md`、`flow/fullscale_r1594/*` | 语言/运行时总契约与账本 | 本文件只定义映射/Wiki/Workspace 内存契约；执行仍由总设计与 runtime contract 约束；报告绑定规则 ID、target_profile 版本、workspace 版本 |

## 4. 稳定 ID 与三元映射契约
**ID 方案（确定性、非路径）**：
- `matlab_symbol_id = "ms:" + hex(BLAKE3_128("matlab-symbol/v1\0" + canonical_matlab_fqn + "\0" + canonical_signature))`
- `mir_func_id = "mir:" + hex(BLAKE3_128("mir-func/v1\0" + ms_id + "\0" + canonical_hir_abi_signature + "\0" + contract_semver))`
- `target_symbol_id = "ts:" + hex(BLAKE3_128("target-symbol/v1\0" + target_profile_namespace + "\0" + canonical_target_abi_symbol + "\0" + target_profile_version))`
- 约束：ID 输入**绝不包含**文件路径/行号；源码路径与行号只进证据锚点 `ev:<sha256:path:line:col>`；函数改名/移动路径不变 ID，旧 ID 入 `aliases(old_id,new_id,reason,commit)`；同名不同签名 / 不同 target profile 得不同 ID；构建记录碰撞检测与冲突清单。
- **映射表字段（三元）**：`mapping_id, ms_id, mir_func_id, target_symbol_id, target_backend(c|rust), target_profile_id+version, workspace_id+version, status(mapped|partial|unsupported|planned), unsupported_reason, re_eval_date, contract_version, abi{cc, calling_conv, return_slot(ptr|ptrptr|sret|result), arg_slots[], return_count/nargout_min/nargout_max, varargin, varargout, nargout_checked, varargout_checked, reentrant(bool), isr_safe(bool), recursion_allowed(bool), mutability/alias, alloca_flags}, semantics{params[name,dtype,rank,shape_static,dynamic_dims,unit?], returns[...], error_model}, resources{stack_peak_bytes, heap_bytes, section_budgets, scratch_refs[], alignment_bytes, dma_transfers, overflow_policy(wrap|saturate|error)}, rules[], evidence_anchors[], versions{...}}`。
- 三端对拍/审计绑定：mapping 的 `rules[]` 引用 `operators/errors/mcbc/failure_samples`，每次生成写 `run_id/commit/corpus_fp/bytecode_fp/target_profile_version/workspace_version`；缺失 mapping/证据/未支持原因 → fail-fast 或显式 unsupported，**不静默降级**。

## 5. Workspace / 内存契约拆分与单位
三实体独立建模（L2 Schema 内明确引用关系）：
1. **TargetProfile**（硬件事实）：`profile_id, version, arch, abi, endianness, pointer_bits, align_bytes, isa{order[], accel}, sections[{name, kind(ram/tcm/ddr/rom?), capacity_bytes, align_bytes, dma_capable, executable, max_array_bytes}], stack_limit_bytes, heap_limit_bytes, malloc_allowed(false default), dma_granularity_bytes, overflow_default`；现有 `tools/targets/*.json` 字段保留映射，`_comment` 转 TOML 注释。
2. **AlgorithmWorkspace**（算法级预算）：`workspace_id, algorithm_id, algo_version, target_profile_ref{id,version}, units("bytes" 等显式枚举), budgets{section: bytes, stack_bytes, heap_bytes, cycles?, latency_ms?}, allocations[{alloc_id,name,section,shape{static[],dynamic_bounds[]},dtype,elem_bytes,count_bytes,align_bytes,dma,owner,mutable}], scratch_pools[{pool_id,section,bytes,align_bytes,reuse_group}], lifetime{live_intervals}, constraints{no_malloc,no_dynamic_shape_unbounded,max_stack_bytes,overflow_policy_required}`。
3. **FunctionContract**（函数级资源/ABI）：`ms_id/mir_func_id, params/returns shapes+bounds, stack_peak_bytes, heap_bytes=0 enforced, allocations refs, scratch_refs, section_usage map, alignment_bytes, dma refs, return_slots, reentrant/isr_safe/recursion, overflow_policy, error_model, rules/evidence`。
- **单位规则**：所有数量字段带显式单位后缀 `_bytes/_words/_cycles/_ms`（Schema 用 `Quantity{value:u64, unit: enum(bytes,words,cycles,ms)}`，索引/生成器内部规范化为 bytes/cycles 等并保留原单位用于审计显示）；禁止裸数字/混用 bytes/words；1 word = target profile `word_bytes` 必须在 TargetProfile 声明。
- **构建期 fail-fast 校验（示例错误码）**：
  - `MW-ALIGN-001` 对齐非 2 的幂 / 超架构对齐；
  - `MW-BUDGET-002` section/stack/heap 峰值预算超限；
  - `MW-MALLOC-003` malloc 未授权但分配/运行时开关请求；
  - `MW-DYNSHAPE-004` 动态形状缺少上界或超 `max_array_bytes`；
  - `MW-SCRATCH-005` scratch 复用生命周期重叠/别名冲突；
  - `MW-DMA-006` DMA 对齐/粒度/段能力不符；
  - `MW-OVF-007` 整数溢出策略缺失；
  - `MW-MAP-008` 三元映射缺失/版本不匹配/证据锚点缺失；
  - `MW-UNIT-009` 单位缺失/混用；
  - `MW-NARGOUT-011` nargout 越界或与 MIR 返回数不符/缺少 varargout；
  - `MW-RETSLOT-012` return_slot 未知或多输出仍用单槽位；
  - `MW-SYMBOL-013` 同一 backend/profile 下符号重复；
  - `MW-CALLGRAPH-014` 非 reentrant 函数处于调用环中。
- 校验失败必须**构建期 fail-fast**并输出 `rule_id + stable_id + target_profile_version + workspace_version + evidence anchor`；生成器不降级为运行时猜测。

## 6. Schema 草案（确认后实现为唯一文件）
```capnp
# contracts/capnp/contract.capnp （节选；实现时由 capnp 生成 Rust/Python）
enum Unit { bytes @0; words @1; cycles @2; ms @3; }
struct Quantity { value @0 :UInt64; unit @1 :Unit; }
struct TargetProfile {
  id @0 :Text; version @1 :Text; arch @2 :Text; abi @3 :Text; pointerBits @4 :UInt8;
  alignBytes @5 :UInt32; wordBytes @6 :UInt32; mallocAllowed @7 :Bool;
  isaOrder @8 :List(Text);
  sections @9 :List(Section);
}
struct Section { name @0 :Text; kind @1 :Text; capacity @2 :Quantity; alignBytes @3 :UInt32; dmaCapable @4 :Bool; maxArray @5 :Quantity; }
struct Workspace {
  id @0 :Text; algorithmId @1 :Text; version @2 :Text; targetProfileId @3 :Text; targetProfileVersion @4 :Text;
  budgets @5 :List(Budget); allocations @6 :List(Allocation); scratchPools @7 :List(ScratchPool); noMalloc @8 :Bool; constraints @9 :List(Text);
}
struct Allocation { id @0 :Text; name @1 :Text; section @2 :Text; dtype @3 :Text; staticShape @4 :List(UInt64); dynamicBounds @5 :List(UInt64); alignment @6 :Quantity; dma @7 :Bool; }
struct Budget { section @0 :Text; bytes @1 :Quantity; stackBytes @2 :Quantity; heapBytes @3 :Quantity; cycles @4 :Quantity; latency @5 :Quantity; }
struct FunctionMapping {
  msId @0 :Text; mirFuncId @1 :Text; targetSymbolId @2 :Text; backend @3 :Text; profileId @4 :Text; profileVersion @5 :Text;
  workspaceId @6 :Text; workspaceVersion @7 :Text; status @8 :Text; contractVersion @9 :Text; unsupportedReason @10 :Text; reEvalDate @11 :Text;
  nargoutMin @12 :UInt32; nargoutMax @13 :UInt32; varargin @14 :Bool; varargout @15 :Bool; reentrant @16 :Bool; isrSafe @17 :Bool;
  stackPeak @18 :Quantity; heap @19 :Quantity; alignBytes @20 :UInt32; overflowPolicy @21 :Text;
  rules @22 :List(Text); evidenceAnchors @23 :List(Text);
}
```
- 人读 TOML 示例（target/workspace）字段与上面同名，带 `schema_version = 1`；解析器 `deny_unknown_fields`；数值必须写单位后缀（如 `capacity_bytes = 262144`、`stack_limit_bytes =`）。
- **SQLite 权威索引**（`contracts/index/contracts.sqlite`，WAL+FK+事务）：
  `schema_meta, target_profiles(id,version,hash,path_ref), matlab_symbols(id,canonical_key,signature_hash,display_name), mir_functions(id,ms_id,abi_sig_hash,contract_version), target_symbols(id,backend,profile_id,profile_version,abi_name), mappings(ms_id,mir_id,target_id,...), aliases(old_id,new_id,reason,commit,created_at), rules(id,version,scope), evidence_anchors(id,kind,locator_sha256), workspaces(id,version,profile_id,profile_version), allocations(workspace_id,alloc_id,section,bytes,align), budgets(...), unsupported(...), generation_snapshots(run_id,commit,corpus_fp,bytecode_fp,profile_version,workspace_version,rule_set_hash,manifest_hash)`；所有写入单事务并记录快照，禁止 UI 直写表绕过校验器。
- **Wiki/Graph 视图**：按稳定 ID 聚合解释、证据 `ev:` 锚点、失败样本、规则命中与历史；仅查询/展示，生成 manifest 时必须回查 SQLite + Schema 校验并冻结哈希。

## 7. 生成产物契约（C 与 Rust）
- **C 工程**：`generated/workspace_config.h`（`#define`/`static const` 预算与对齐常量、`_Static_assert` 编译期断言）、`generated/linker.ld`（MEMORY 区域/容量、`.stack/.heap/.scratch` 保留，不生成可变运行时解析）、`audit/workspace_audit.json`（仅导出报告，含 rule_id/evidence/versions/hashes）；禁止把 JSON 丢给运行时解释。
- **Rust 工程**：`src/config.rs`（`pub const`/`const _: () = assert!(...)` 对齐/预算/无 malloc 检查）、`config` 通过 `matlabc-rt`/CoreVM 引用同一 `Manifest` 二进制；生成 `audit/workspace_audit.json`。
- **`.mcbc`/manifest 二进制**：Cap'n Proto 确定性序列化（固定字段顺序/无默认省略/规范化文本），封装 `magic "MCBC" + format_version + contract_abi + runtime_abi + target_profile_id/version + workspace_id/version + compiler_version + rule_set_hash + evidence_root + checksum(SHA-256)`；校验失败 fail-fast；`manifest` 与生成 `workspace_config.h`/`config.rs` 由同一 build snapshot 派生。
- **可追溯**：每个生成产物包含/伴随 `run_id, commit, corpus_fp, bytecode_fp, target_profile_version, workspace_version, rule_ids, evidence_anchor_ids, manifest_hash`。

## 8. 最小试点方案（待确认后实现）
**范围（pilot 只做一条竖切，不铺全量）**：
1. **TargetProfile 试点**：`mcu_256k` 与 `cortex_a_tcm_ddr` 从现有 `tools/targets/*.json` 转 TOML；生成 Cap'n Proto Schema/Rust 类型；保留旧 JSON 只读适配器对拍字段（sections/isa/tcm_max_array/accel）。
2. **映射试点**：从 numeric 语料选 3 个已有 C/Rust/Python VM 对照的函数（建议 `plus1`、`hcat2`、`sum_by_row`），生成 `ms_id/mir_func_id/target_symbol_id(c)/target_symbol_id(rust)` 三元映射、ABI/返回槽/varargin/nargout/资源字段、规则与证据锚点；验证路径移动不改 ID、改名触发 alias、同名异签名分离。
3. **Workspace 试点**：一个 2 数组+scratch+栈/堆约束的最小算法 workspace；产物：`workspace_config.h`、`linker.ld`、`config.rs`、`audit/workspace_audit.json`、Cap'n Proto manifest；生成后再用 C/Rust 工程编译期静态断言检查。
4. **红蓝失败样本**：故意输入 5 类非法 contract（对齐、预算超限、动态上界缺失、malloc 禁止违反、scratch 生命周期冲突），必须构建期 fail-fast 报对应 `MW-*`，不得生成可运行工程。
5. **索引/证据试点**：SQLite 事务写入两份 target + 3 条映射 + 1 workspace + snapshot；Wiki/Graph 页面只读这些 ID，断网可重建；JSON 报告仅导出。
**验收判据**：TOML→typed schema→SQLite→manifest→生成产物 hash 一致且可重现；非法 contract 0 漏过；运行时不解析 JSON；三端映射/证据/版本绑定齐全；不改断言/不删样本/不静默降级；不依赖 Octave；既有 C2/Rust 账本分层不混算。
**试点不包含**：完整全量函数迁移、完整 linker 脚本目标工具链适配、完整 Wiki 前端、全自动工作区求解、classdef/cell 完整映射（归后续，显式 unsupported/planned）。

## 9. 需确认决策（然后才实现）
1. Schema 主语言选 **Cap'n Proto + Rust 生成校验**是否接受（还是坚持纯 Rust serde + Postcard/CBOR）？
2. Workspace/Profile 人读格式选 **TOML** 是否接受（旧 JSON 只读适配过渡）？
3. 稳定 ID 哈希与命名前缀 `ms:/mir:/ts:` 是否接受？ID 是否要持久化随机 UUID 而非内容派生（改名不换 ID 通过 alias）？
4. 试点函数选 `plus1/hcat2/sum_by_row` 或指定其他 3 个；目标 profile 是否用现有 `mcu_256k`+`cortex_a_tcm_ddr`？
5. 生成 C 是否允许新增 `workspace_config.h`/`linker.ld` 布局与现有 `c_runtime` 的接口（在 `c_runtime` 外生成，不破坏 legacy C2 基线）？

## 10. 红线与下一步
- 红线：不改断言、不删样本、不静默降级、不支持项显式登记+复评日；clean-room（Octave 只读本地参考不入库/不链接/不作神谕）；报告绑定 `run_id/commit/corpus_fp/rule_id/target_profile_version/workspace_version`；JSON 不做运行时真源；确认前不实现、不跑项目测试。
- 下一步（确认后）：按试点 1→2→3→4→5 分批实现，每批产物入 `contracts/`（唯一 schema/索引/审计）与 `flow/fullscale_r1594/` 账本；单源文档原地更新、不更新 Archify、保持工作区干净与推送一致。

## 11. 试点实现进度（P0 已落地部分，原地更新）
- **已完成（L1→L3 最小试点）**：`contracts/targets/mcu_256k.target.toml`、`cortex_a_tcm_ddr.target.toml`（从 `tools/targets/*.json` 原字段转换）；`contracts/schema/sqlite_schema.sql`（target_profiles/target_sections/mappings/workspaces/allocations/rules/evidence_anchors/unsupported/generation_snapshots 等表）；`contracts/pilot_validate.py` 用 `tomli` 严格解析 TOML 并写入 `contracts/index/contracts.sqlite`，校验 `schema_version/version/pointer_bits/word_bytes/malloc_allowed/sections/align_bytes`，并做旧 JSON 字段对拍。
- **实测**：profiles=2、errors=0、`legacy_json_same=True`（mcu_256k 2 sections；cortex_a_tcm_ddr 3 sections）；账本 `flow/fullscale_r1594/mapping_workspace_pilot_ledger.json`。注意：`pointer_bits/word_bytes/malloc_allowed` 为试点默认假设（mcu 32/4/false，cortex 64/8/false），硬件事实需确认后修正。
- **显式待做（不伪造完成）**：Cap'n Proto Schema/Rust 强类型 codegen（本机无 `capnp` 工具链，L2 暂以 Python 严格校验器托管）；三元映射/3 函数试点、Workspace/allocations 与 5 类 `MW-*` 红样本、`.mcbc` manifest、C `workspace_config.h`/`linker.ld` 与 Rust `config.rs` 生成、SQLite snapshot/Wiki 只读视图；按确认后的试点 2→5 继续。

## 12. 试点 P1 映射落地（原地更新）
- 新增人读映射源 `contracts/functions/mvp.functions.toml`：`plus1/hcat2/sum_by_row` 三函数（profile、C/Rust 目标符号、调用约定、返回槽、nargout/varargin/varargout、reentrant/ISR、溢出策略、规则 ID、证据锚点）。
- `contracts/pilot_mappings.py`：MIR/`mir_eval.parse` 提取规范化签名 → 内容派生三元稳定 ID（`ms:/mir:/ts:`；pilot 用 SHA-256-128 作为哈希实现，最终哈希算法待 Schema 确认）→ SQLite 写入 `matlab_symbols/mir_functions/target_symbols/mappings/evidence_anchors/aliases/generation_snapshots`。
- 实测：3 函数 × C/Rust = **6 条 mapping 行**；`alias_ok=True`（改名 alias 解析）；ID 不含路径、同规范输入确定性一致；账本 `flow/fullscale_r1594/mapping_pilot_ledger.json`（`all_green=True`）。
- 仍未做：Cap'n Proto/L2 codegen（无 `capnp` 工具链）、L4 二进制 manifest、Workspace/allocations 5 类红样本、C `workspace_config.h/linker.ld` 与 Rust `config.rs` 生成、Wiki 只读视图。

## 13. 试点 P2/P3 Workspace 预算与红蓝/生成落地（原地更新）
- 新增人读 `contracts/workspaces/pilot_sum_by_row.workspace.toml`（target `cortex_a_tcm_ddr:1.0.0`、algorithm `sum_by_row`、bytes 单位、malloc_allowed=false、stack_limit=2048/peak=1024、heap=0、overflow_policy、budgets itcm/dtcm/ddr、allocations A/y/tmp、scratch pools s0/s1 生命周期）。
- 新增 `contracts/pilot_workspace.py`：先运行 target/mapping 试点建库；校验单位/对齐(2 的幂且≤section align)/section 预算与峰值/stack/heap/malloc/动态 shape 上界/scratch 生命周期重叠/DMA 能力/overflow/映射存在；校验通过写 SQLite `workspaces/allocations/workspace_budgets/scratch_pools` 并生成 `contracts/generated/pilot_sum_by_row/{workspace_config.h,linker.ld,config.rs,workspace_audit.json}`（C `_Static_assert`、Rust `const assert!`、linker MEMORY/stack/scratch；生成物不依赖运行时 JSON）。
- 红蓝 5 样本（`contracts/workspaces/invalid/`）：`bad_align→MW-ALIGN-001`、`bad_budget→MW-BUDGET-002`、`bad_dynshape→MW-DYNSHAPE-004`、`bad_malloc→MW-MALLOC-003`、`bad_scratch→MW-SCRATCH-005` 全部 fail-fast 捕获 **5/5**；合法 workspace errors=0；账本 `flow/fullscale_r1594/workspace_pilot_ledger.json` `all_green=True`，生成 sha16：h=`02466170c1caced9`、ld=`b0b3918544307f8f`、rs=`8ffd3a1db917f893`。
- 仍显式 pending：L2 Cap'n Proto/Rust codegen（缺 capnp 工具链；当前 Python 严格校验过渡）、L4 `.mcbc`/manifest Cap'n Proto 二进制 + SHA 校验、Wiki 只读视图、完整 linker 目标工具链编译验证、系列 3 函数 workspace 扩展。

## 14. 试点 P4 Wiki 只读视图 + 生成物编译校验（原地更新）
- `contracts/export_wiki.py`：只读 SQLite 导出 `contracts/wiki/index.md`（workspace/allocations/6 triple mappings/evidence/snapshots；声明非执行真源、不可反写）。
- 编译级校验：`gcc -std=c11 -Wall -Wextra -Werror -fsyntax-only` 检查生成 `workspace_config.h`（含 `_Static_assert`）**rc=0**；`rustc --crate-type lib --emit=metadata` 检查生成 `config.rs`（含 `const assert!`）**rc=0**；账本 `flow/fullscale_r1594/wiki_compile_pilot_ledger.json` `all_green=True`，Wiki sha256=`2bd1d39d46afe73b…`。
- 仍显式 pending：L2 Cap'n Proto/Rust 强类型 codegen（缺 capnp 工具链）、L4 `.mcbc` manifest 二进制+校验、完整目标 linker/工具链运行、多函数 workspace 扩展。

## 15. 多 Workspace + 确定性 L4 Manifest + 全量 Wiki/编译校验（原地更新）
- 新增 3 个试点 workspace：`pilot_sum_by_row`（`cortex_a_tcm_ddr`，2 数组+scratch）、`pilot_plus1`（`mcu_256k`，x/a/y/tmp 4 个分配）、`pilot_hcat2`（`mcu_256k`，a/b/y/tmp 4 个分配）；修复两处 `MW-MAP-008` 的根因：workspace `function` 字段必须引用映射表中的真实函数名（`plus1`/`hcat2`，不是 workspace 名 `pilot_plus1`/`pilot_hcat2`）。
- **单一管线收敛**：`contracts/pilot_workspace.py` 改为扫描 `contracts/workspaces/pilot_*.workspace.toml` 全量校验/写库/生成/编译检查；删除临时并行脚本与双账本，`export_wiki.py` 重跑该管线后权威索引、Wiki 与生成物一致（3 workspaces、6 mappings、11 allocations）。
- **确定性 L4 manifest pilot（format v2）**：`contracts/contract_manifest.py`（`MCBC` magic + format_version=2/contract_abi + `schema_version`/`schema_hash`（32 字节，来自 `typed_schema.py` 规范字段签名）+ compiler_version + target/workspace 版本 + `rule_set_hash`/`evidence_root` 32 字节 + canonical JSON payload + SHA-256 校验和）；`pilot_workspace.py` 为每个 workspace 绑定其函数映射规则与证据锚点生成 `manifest.mcbc` 并做 roundtrip 校验，模块自检对单比特篡改 fail-fast（`MANIFEST-003 checksum mismatch`）。注：capnp 工具链本机不可用（`shutil.which('capnp') is None`），当前为确定性二进制 pilot，Schema 确认后若切 Cap'n Proto/serde 可替换编码层而不变绑定字段。
- **实测**：`pilot_workspace.py` → workspaces=3、errors=0、red 7/7、manifest selftest `{roundtrip:true, tamper_rejected:true, selftest_ok:true}`、`all_green=True`；`schema_version=2`、`schema_hash=14df3265dd5df6be…`；`manifest_sha16` 当前分别为 `pilot_hcat2=79139e6329c9f3d8`、`pilot_plus1=050911189a91bb85`、`pilot_sum_by_row=937bc8dd07f888a0`（以 `flow/fullscale_r1594/workspace_pilot_ledger.json` 为准）；三份生成物 `gcc -std=c11 -Wall -Wextra -Werror -fsyntax-only` 与 `rustc --emit=metadata` 全部 rc=0；`export_wiki.py` 记录 Wiki sha256（按实际写盘字节，随快照 commit 变化，当前值以 `flow/fullscale_r1594/wiki_compile_pilot_ledger.json` 为准）、`all_green=True`。
- 仍显式 pending：L2 Cap'n Proto/Rust 强类型 codegen（缺 capnp 工具链）、完整目标 linker/工具链运行、动态 Value/classdef/cell 的 workspace 映射（后续阶段）。

## 16. 一致性门 + 严格字段校验 + 真实链接校验（原地更新）
- **修复真实生成缺陷**：`mcu_256k` profile 区域为 `DDR`/`TCM`，但旧生成器把 `.stack/.scratch` 硬编码 `> DTCM`；已改为按 profile 大小写无关地选择 `DTCM→TCM→首个区域` 并输出大写 MEMORY 区域名，三套 `linker.ld` 与 profile 一致。
- **SQLite schema 补预算事实**：`allocations` 表新增 `bytes`/`elem_bytes` 列并写入；一致性门可直接从权威索引重算 `used_bytes` 与预算 map，不再只信 TOML 文本。
- **L1 严格字段校验（deny_unknown_fields）**：target/function/workspace TOML 对未知字段与类型错误 fail-fast，错误码 `MW-SCHEMA-010`；已集中到 L2 类型化 schema `contracts/typed_schema.py`（stdlib `dataclass` 严格模型：TargetProfile/Section/Workspace/Budget/Allocation/ScratchPool/FunctionMapping）。红样本 `bad_unknown.workspace.toml` + `bad_type.workspace.toml`；非法契约捕获 **7/7**。
- **新增一致性门 `contracts/verify_consistency.py`**：校验 SQLite 计数（2 profiles / 6 mappings / 3 workspaces / 11 allocations）、映射 ID 可重算且不含路径、alias 回指有效、TOML↔DB↔audit 一致、分配/scratch 汇总 equals `used_bytes`、生成物 `sha256[:16]`、`manifest.mcbc` 绑定（workspace/target 版本、`rule_set_hash`/`evidence_root` 由 DB 重算、payload 与 TOML/audit 一致、实际字节单比特篡改拒绝）、Wiki 含全部 workspace/mapping/snapshot 标记，以及本机 `gcc -c` + `ld -T linker.ld` 真实链接 rc=0、无未声明区域告警，并做坏 linker 反向样本捕获。已挂到 `export_wiki.py` 末尾，每次刷新自动执行；账本 `flow/fullscale_r1594/contracts_consistency_ledger.json`。
- **实测**：`verify_consistency.py` → counts 全对、`mapping_ids_deterministic_no_path=True`、`alias_rollforward_valid=True`、`wiki_contains_all_workspaces_and_mappings=True`、三 workspace `linker_rc=0 / linker_ok=True / linker_red_caught=True`、`all_green=True`。
- **Rust 权威 manifest 写入 + 独立生成/编解码闭环**：`pilot_workspace.py` 默认要求 Rust `generate-manifest` 成功（失败即 `MANIFEST-ERROR`，不再静默回退）；仅显式 `MATLABC_CONTRACT_WRITER=python` 时走 `python-explicit`，Python 编码器还用于 `verify_all` 的 `PY-ENCODER-PARITY` 字节回归（三套全 True）。三套 `manifest_writer=rust`；`workspace_audit.json`/workspace ledger/一致性 ledger 均记录 `generated_artifacts_sha256`（`manifest.mcbc`/`workspace_config.h`/`linker.ld`/`config.rs` 聚合 SHA-256，当前 `65ffcf09b021210e…`），`verify_consistency.py` 的 `gen_art_sha` 验证与逐文件 hash 口径等价，`verify_all` 的 `VERIFY-ALL-GENERATED-ARTIFACTS` 校验四方一致且三套全 True；`selftest-red` 注入 audit 摘要、一致性 ledger 摘要、workspace ledger 摘要篡改、helper/真实 parity ledger 副本的 `source_digest`/`runtime_binary_sha256` 与 passed/compared 阈值、边界表证据/registry/summary/status/type、allowlist reason/evidence/coverage/ledger_checks(阈值与 canonical_fields/digest) 与 string_array_design 篡改，全部被捕获。该 crate 与 `typed_schema.py` 同字段集合、全部 `deny_unknown_fields`、SHA-256 `SCHEMA_HASH=14df3265dd5df6be…` 一致，支持 v2 decode/encode/独立生成/roundtrip；三套工作区 Rust 独立生成与已有 manifest 逐字节一致。Rust 测试 **7/7**（4 lib + 3 integration：`failure_samples.json` **110 例**全部 `check_kind` 分类（53 structured + 31 executable + 6 corevm_executable（classified_cases=25） 实际执行），19 个分类样本带 `verifier_id` 并解析顶层 `verifiers` 证据文件/ledger `all_green`；`unsupported.registry.json` **16 条**逐条实际触发；`value_boundary.json`/unsupported.registry.json/failure_samples.json 均带 content_sha256 自校验，并由 `content_binding.json`（runtime-contracts-bundle/v1，含自身 content_sha256，写入 workspace audit/ledger 的 runtime_bundle_sha256 与 parity/consistency ledger 互链，并由 verify_chain_ledger.json 聚合 11 项输入摘要、verify_chain_history.jsonl 记录多代链、workspace audit、verify_chain_anchor.json 与 docs CHAIN-ANCHOR 三位置锚点并启动校验）跨文件绑定；value_boundary **21 条**（13 value_migrated/6 guarded_unsupported/1 md_core/1 implementation_detail），registry **16 条**（6 guarded+10 allowlisted，含 U-CORE-STRARRAY）含 `summary`、9 条带 `ledger_checks`（含 canonical fields/digest）等证据的 `registry_allowlist` 与 `string_array_design=implemented_minimal_rows`，覆盖全部 16 条 registry（7 guarded + 9 allowlisted，互斥无遗漏），Rust 与 `VERIFY-ALL-VALUE-BOUNDARY` 双重校验）；`verify_all` 的 `SAMPLES-VERIFIERS` 校验新鲜度：本轮实际运行两份 cargo test + parity ledger 的 `source_digest`（EOL 归一化，含 runtime/rt `Cargo.toml`、MIR 与 parity runner）与 `runtime_binary_sha256` 均与当前一致，陈旧源码/二进制直接失败；`.github/workflows/ci.yml` 固定 Rust **1.89.0**、`Swatinem/rust-cache@v2` 并运行固定验收。
- **单入口**：`contracts/verify_all.py`（默认跑完契约构建/一致性、核对 5 份账本 `all_green`、构建 runtime 并现场执行 runtime/contracts cargo tests、Python 编码字节回归、边界表独立门禁、生成物聚合摘要四方校验、fresh 分类样本 verifier 证据并做 parity/runtime/plan 三账本计数交叉对账；加 `--with-runtime` 会重建 runtime 二进制并跑 `cargo test`、CoreVM 多目录对拍与 Rust contracts 校验；加 `--selftest-red` 在临时副本注入坏 manifest/坏哈希/坏 linker/坏生成物摘要、两端 ledger 摘要、真实 parity ledger 副本 source/binary/阈值/字段与 canonical 摘要、边界表证据/registry/summary/status/type、allowlist 与 string_array_design 篡改）。CI（`.github/workflows/ci.yml`）新增 Rust toolchain/缓存与固定步骤 `python contracts/verify_all.py --with-runtime --selftest-red`。当前读数：3 workspaces / 6 mappings / 11 allocations / red 7/7 / consistency True / selftest-red 上述篡改全部捕获 / runtime 52-52 / parity 114-114 / Rust contracts 7-7、verify+roundtrip+generate 三套全 True、`manifest_writers` 全 `rust`、Python 编码对拍三套 True、生成物聚合摘要四方一致三套 True、fresh verifier 19/19 True（`source_digest=fa18a8e14b9d2816…`、`runtime_binary_sha256=5ae551c5044260e1…`）、`VERIFY-ALL-VALUE-BOUNDARY` entries 17 statuses 13/6/1+1 guarded 7 registry 16=7+9 allowlist 9 (canonical ledger digest verified) string_array_design implemented_minimal_rows summary_ok True errors [] / crosscheck parity_ledger=114, runtime_ledger=114, plan=114, parity_match=True, plan_match=True；`all_green=True`。
- **边界**：本机无 `arm-none-eabi-gcc/ld`，真实链接验证用宿主 MinGW `gcc -c` + `ld -T` 验证脚本区域/段绑定与语法（宿主架构告警 `section below image base` 属 ORIGIN=0 目标脚本的正常现象）；交叉工具链实机链接仍显式 pending。

## 17. 函数映射冲突拒绝（Stage6 增量）
- `contracts/pilot_mappings.py` 新增真实 MIR 校验：读取 `mir_eval.parse` 返回数校验 `nargout_min/max`，检查 `return_slot` 与多输出一致性、同一 backend/profile 的 C/Rust 符号重复，并扫描 MIR `call:/call2:` 行构建调用图，对非 `reentrant` 环报 `MW-CALLGRAPH-014`。
- 反向样本 6 条（ledger `conflict_samples`）：nargout 上限超返回数、nargout_min=0、未知 return_slot、多输出单槽位、重复 c_symbol、非重入调用环；全部 caught，正向可重入环通过；`mapping_pilot_ledger.json` `all_green=True`。
## 18. Stage6 增量：DMA/ISR 重入与嵌套 cell 峰值传播约束
- 目标 profile 的 `ddr` 段在 `contracts/targets/*.target.toml` 与 legacy `tools/targets/*.json` 同步标记 `dma_capable = true`，区分“段支持 DMA”与“函数映射是否可重入/ISR 安全”。
- `contracts/pilot_workspace.py` 新增两条构建期 fail-fast 规则：`MW-DMAISR-015`（存在 `dma=true` 分配时，函数映射必须 `isr_safe=true` 且 `reentrant=true`）；`MW-CELLPEAK-016`（解析 `dtype="cell(RxC:...)"` 嵌套描述，按 target `pointer_bits/8` 与 `elem_bytes` 递归计算峰值，对比段容量/`max_array_bytes`/workspace budget，并把峰值计入 section 用量）。
- 新增红样 `bad_dma_isr.workspace.toml` → `MW-DMAISR-015`，`bad_nested_cell.workspace.toml` → `MW-CELLPEAK-016`（同时触发 `MW-BUDGET-002`）；红样总计 **9/9** 捕获；`constraint_selftest` 记录 `dma_isr_positive_ok=true`、`dma_isr_negative_caught=true`、`nested_cell_peak_sample=784`；`verify_all` 增加 `VERIFY-ALL-WORKSPACE-CONSTRAINTS` 门禁。
- `verify_all.py` 将映射冲突与工作区约束抽成 `mapping_conflicts_check`/`workspace_constraints_check`，`selftest-red` 在临时副本注入篡改（`mapping_conflict_tamper_caught`、`workspace_constraints_tamper_caught`）均捕获；当前验收链 generation 53 全绿。

## 19. Stage6 收口增量：动态形状上限/DMA 越界/生成物同源/真实调用图
- `contracts/pilot_workspace.py` 增补：动态分配 `dynamic_bounds` 超过段容量或 `max_array_bytes` → `MW-DYNSHAPE-004`；`dma=true` 分配 bytes≤0/超段容量/超 `max_array_bytes` → `MW-DMA-006`；新增 `bad_dynshape_max.workspace.toml`、`bad_dma_bounds.workspace.toml`，红样 **11/11** 捕获。
- 新增 `generated_same_source_check`：解析 `workspace_config.h` 的 `#define`、`config.rs` 的 `pub const`、`linker.ld` 的 MEMORY LENGTH，与 workspace TOML 预算/段容量逐项比对，结果写入 `workspace_audit.json.same_source_check` 与 workspace ledger `same_source_ok`，失败即构建期 fail-fast；当前 3 workspaces `same_source_ok=True`。
- `contracts/pilot_mappings.py` 新增真实 MIR 多函数调用图提取样本 `mir_multi_function_call_extract`（`demo_call_graph→plus1/hcat2`，`call:y:plus1:x` / `call:z:hcat2:x,y`），`call_graph_samples` 1/1 捕获；`verify_all` 映射门禁校验调用图样本。
- 收口层：runtime 74/74、kernel 15/15、parity 114/114、contracts 7/7、workspace 3/6/11 red11/11、samples 163/classified34、boundary 26（16/8/1+1）、chain gen63；UIR/Veriloom 接口草案 `docs/UIR_VERILOOM_INTERFACE_DRAFT.md` 仅留 draft_only。

## 20. Stage6 增量：生成物同源篡改自检与命名句柄边界
- `verify_consistency.py` 读取 `workspace_audit.json.same_source_check`，`ok` 非 True 或存在 issues 即红；`verify_all.selftest-red` 新增 `bad_same_source_rc=1`（临时副本篡改 same_source_check）与原有坏 manifest/hash/linker/generated digest/workspace bundle 注入全部捕获。
- `cellfun` 命名 `@` 句柄落地：支持 `@length` 等白名单内置与用户函数（`@twice`/`@add2`），匿名句柄与句柄值赋变量、未知句柄、>2 Cell、ErrorHandler、CoreVM 保持显式 `UnsupportedSyntax`；新增 CELLFUN-18..25、STRUCT-29..31（`s.c{1:2}` 读写赋值/`s(1)` 结构数组索引边界）共 173 样本/分类 34；clippy `-D warnings` 0、runtime 75/75、workspace 11/11、same_source True、签名链 gen64。

## 21. Stage6 增量：匿名句柄与扩展 clippy 门禁
- `cellfun(@(x) expr, cells)` 最小匿名表达式句柄已实现（闭包读取、最多 2 参数、均匀/非均匀输出、异常传播与 arity/类型校验）；句柄值赋变量、ErrorHandler、未知句柄、>2 Cell 与 CoreVM 保持显式边界。
- `verify_all --with-runtime` 新增 `VERIFY-ALL-CLIPPY-EXTRA`：对 `matlabc-rt` 与 `matlabc-contracts` 运行 `cargo clippy -- -D warnings`；当前 runtime/kernel/contracts 三者均 0 warning。
- 当前读数：runtime 75/75、kernel 15/15、parity 114/114、contracts 7/7、samples 177/classified 34、boundary 26（16/8/1+1）、workspace red 11/11、same_source True、call_graph 1/1、验签链 gen66。

## 22. Stage6 增量：句柄变量/直接调用与结构体 cs-list 多输出
- Runtime 新增句柄表 `HandleDef::Named/Anon`，支持 `f=@twice`、`g=@(x) x+1`、闭包捕获 `h=@(x) x+k`、句柄复制 `g2=f`、`cellfun(f/g/h,...)` 与直接调用 `f(args)`；内置句柄直接调用与内联句柄数值运算保持显式边界。
- `eval_multi` 支持 `[a,b]=s.c{1:2}` / `[u,v]=c{1:2}` 花括号范围 cs-list 多输出，数量不匹配 `MATLAB:TooManyOutputs`；单输出 `s.c{1:2}` 与范围赋值仍显式边界。
- 当前读数：runtime 76/76、kernel 15/15、parity 114/114、contracts 7/7、clippy runtime/rt/contracts 全 0 warning，samples 181/classified 34、boundary 26、workspace 11/11、same_source True、chain gen67。

## 23. Stage6 增量：白名单内置句柄直接调用
- `call_handle` Named handle 支持用户函数、匿名句柄及白名单内置直接调用（length/numel/isempty/ischar/isstring/islogical/class/sum/mean/max/min/plus），非白名单内置保持显式 `UnsupportedSyntax`；样本 CELLFUN-32 成功、CELLFUN-30 边界。
- 当前读数：runtime 76/76、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 182/classified 34、boundary 26、workspace 11/11、same_source True、chain gen68。

## 24. Stage6 增量：匿名 ErrorHandler 与多 Cell 用户/匿名句柄
- `cellfun` 新增匿名 `ErrorHandler`（错误结构 + 原始输入，1 或 1+argv 参数，捕获环境/恢复 env/异常映射）；命名与非句柄 `ErrorHandler` 保持显式 `UnsupportedSyntax`。
- 用户/匿名句柄支持 3+ Cell 输入（如 `sum3(a,b,c)`、`@(x,y,z) x+y+z`），白名单内置仍最多 2 个 Cell；新增 CELLFUN-33/34 成功样本与 CELLFUN-35 命名 ErrorHandler 边界。
- 当前读数：runtime 77/77、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 185/classified 34、boundary 26、workspace 11/11、same_source True、chain gen69。

## 25. Stage6 增量：命名用户函数 ErrorHandler
- `call_user_values` 支持以 `Value` 参数（含错误 Struct）调用用户函数；`cellfun` 命名 `ErrorHandler` 支持 1 参数或 1+argv 参数形式，示例 `h1(e)=length(e.message)`、`h2(e,x)=x+100`。
- 未知命名 handler 与非句柄 ErrorHandler 保持显式 `UnsupportedSyntax`；样本 CELLFUN-35 成功、CELLFUN-36 边界；samples 186/classified 34、boundary 26、runtime 77/77、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、chain gen70。

## 26. Stage6 增量：CoreVM 边界样本、复评日过期自检与 UIR 草案评审
- 新增 STRUCT-37..39、CELLFUN-37..38 `corevm_executable` 样本（结构数组索引/花括号范围/cs-list/匿名句柄/句柄变量）锁定 CoreVM 显式 `UnsupportedSyntax`，样本 191/classified 39。
- `selftest-red` 新增 `registry_overdue_caught=True`（重算 registry/bundle 摘要后篡改 U-STRUCT `re_eval_date` 为 2000-01-01，确认 overdue 被 value_boundary_check 捕获）。
- `docs/UIR_VERILOOM_INTERFACE_DRAFT.md` 收录 2026-12-24 评审记录：维持 `draft_only`；CoreVM 边界、Struct 未定语义、arm-none-eabi/Miri 不可用未满足联合门槛。
- 当前读数：runtime 77/77、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 191/classified 39、boundary 26、workspace 11/11、same_source True、chain gen71。

## 27. Stage6 增量：内置白名单 ErrorHandler 与真多输出边界
- `cellfun` 内置一元/二元白名单逐元素错误接入 `ErrorHandler`（匿名/命名 handler），样本 CELLFUN-39 成功；CELLFUN-40 锁定真正多输出 `cellfun` 的 `MATLAB:TooManyOutputs` 显式边界。
- 当前读数：runtime 77/77、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 193/classified 39、boundary 26、workspace 11/11、same_source True、chain gen72。

## 28. Stage6 增量：cellfun 真正多输出用户句柄
- `[p,q]=cellfun(@two,{1,2})` 与句柄变量多输出支持（UniformOutput=true 标量数值输出）；超限输出、UniformOutput=false、ErrorHandler、匿名/文本多输出保持显式边界。
- 样本 CELLFUN-40 转成功，新增 CELLFUN-41..43 边界；samples 196/classified 39、boundary 26、runtime 78/78、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、chain gen73。

## 29. Stage6 增量：MultiAssign Value 通道与多输出 UniformOutput=false
- `MultiAssign` 改为接收 `Value` 输出（兼容数值/字符/字符串/CellTree）；`cellfun` 多输出 `UniformOutput=false` 返回每输出 CellTree；样本 CELLFUN-42 成功、CELLFUN-44 输出超限边界。
- 当前读数：runtime 78/78、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 197/classified 39、boundary 26、workspace 11/11、same_source True、chain gen74。

## 30. Stage6 增量：多输出 cellfun ErrorHandler
- `call_error_handler_multi` 支持命名多返回 handler 与匿名返回 Cell 的 handler，按输出列映射；`UniformOutput=true/false` 均适用；CELLFUN-43 成功样本、CELLFUN-45/46/47 边界样本。
- 当前读数：runtime 78/78、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 200/classified 39、boundary 26、workspace 11/11、same_source True、chain gen75。

## 31. Stage6 增量：多输出匿名/内置边界与 Struct 决策记录
- CELLFUN-48/49 锁定匿名/内置句柄多输出为 `MATLAB:TooManyOutputs`；样本 202/classified 39、boundary 26。
- 新增 `docs/STRUCT_SEMANTICS_DECISIONS.md`（M4，复评日 2026-12-26），记录 Struct 已实现切片与未定语义边界及升级条件。
- 当前读数：runtime 78/78、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 202/classified 39、boundary 26、workspace 11/11、same_source True、chain gen76。

## 32. Stage6 增量：分桶账本、Cell-Struct 峰值与映射冲突补齐
- `boundary_buckets.py`/`boundary_buckets.json` 建立 UNKNOWN/UNSUPPORTED/known 分桶（25 条，registry 18/18 覆盖，re_eval_date 到期红账）。
- workspace 新增 `bad_nested_cell_struct`（Cell-Struct 嵌套峰值 784 → `MW-CELLPEAK-016`），红样 12/12；同源检查 bool 继续 True。
- mapping 新增 `MW-VARARGOUT-015`（varargout 需 ptrptr/result）与 `MW-SIG-017`（同名异签名），冲突 8/8；真实 MIR 调用图 1/1。
- 读数：runtime 78/78、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 202/classified 39、boundary 26、chain gen77。
## 33. Stage6 增量：分桶账本反向自证（selftest-red）
- `contracts/boundary_buckets.py` 新增 `selftest_red()` + `--selftest-red`：临时副本上分别注入过期日期、非法 bucket、缺 owner 元数据、删除 registry 覆盖条目、重复 id、改摘要六类篡改，各自须报对应错误（`overdue:`/`bucket:`/`missing_owner:`/`registry_not_bucketed:`/`id:`/`content_sha256`），复原后 `clean_restored=True`。
- `verify_all.selftest-red` 接入 `BB.selftest_red(ROOT)`：checks 新增 `boundary_buckets_selftest_ok` 与 `bb_*` 7 项，`ok` 要求全 True；`VERIFY-ALL-SELFTEST-RED` 打印负向与正向结果。
- 边界复查：cellfun 剩余边界样本已存在（CELLFUN-48/49 匿名/内置多输出、CELLFUN-25 内置 >2 Cell、CELLFUN-45..47 多输出 ErrorHandler 不匹配/未知/长度不匹配）；`UIR_VERILOOM_INTERFACE_DRAFT.md` 评审记录刷新为 runtime 78/78、冲突 8/8、红样 12/12，工具链仍缺，保持 `draft_only`。
- 读数：runtime 78/78、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 202/classified 39、boundary 26、boundary_buckets 25、chain gen78。
## 34. Stage6 增量：分桶账本与文档口径表同步校验
- `boundary_buckets.check()` 追加 `doc_counts_ok`：按账本现算 `25 条（design_boundary 17 / capability_gap 3 / deferred 4 / known 1）；registry 18/18 覆盖` 口径串，必须在 `docs/RUNTIME_CONTRACT.md` 中逐字出现，否则报 `doc_counts_mismatch:`。
- `selftest_red()` 新增 `doc_counts_caught`（文档篡改 `design_boundary 17`→`99` 必须报 `doc_counts_mismatch`，复原后 clean），`verify_all.selftest-red` checks 增加 `bb_doc_counts_caught` 并纳入 `ok`。
- 读数：runtime 78/78、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 202/classified 39、boundary 26、boundary_buckets 25、chain gen79。
## 35. 边界复评记录（2026-12-25）：25 条分桶 / 18 条 registry 延期至 2027-01-25
- 复评结论：逐条核对后，前置条件均未变化（无新的 MATLAB 语义真值、`arm-none-eabi-gcc` 与 `cargo miri` 仍不可用、M4/M5 里程碑未启动），25 条分桶与 18 条 registry 全部保持原 bucket/owner/reason，仅将 `re_eval_date` 从 `2026-12-26` 延至 `2027-01-25`；无永久豁免，到期仍未处理则门禁退回红账。
- registry 18 条（bucket 归属不变）：capability_gap 2 条 `U-STRUCT` `U-CELLFUN`；design_boundary 16 条 `U-SYN-NESTED` `U-SYN-STR-TRANSPOSE` `U-SYN-CELL-STRUCT` `U-SYN-CLASSDEF` `U-OP-MATDIV` `U-OP-IDX2-GROWTH` `U-M2-BYTECODE` `U-CORE-CELL` `U-STR-OP` `U-CORE-STRCELL` `U-STR-ARRAY` `U-STR-JOIN-INPUT` `U-STR-SPLIT-ARGS` `U-NESTED-CELL` `U-CELL-PAREN-ASSIGN` `U-CORE-STRARRAY`。
- 额外分桶 7 条：design_boundary `COREVM-STRUCT-HANDLE`；capability_gap `STRUCT-ARRAY-OBJECT`；deferred `STRUCT-SINGLE-CSLIST` `STRUCT-BRACE-RANGE-ASSIGN` `CELLFUN-MULTI-EDGE` `UIR-VERILOOM-DRAFT`；known `LEGACY-C-BASELINE`。
- 预警读数：`boundary_buckets.check()` 输出新增 `next_review_date: 2027-01-25`、`min_days_left`（相对当天的剩余天数）；`selftest_red()` 增第 8 项结构检查 `days_left_reported`；`verify_all.selftest-red` 增 `bb_days_left_reported`。
- 读数：runtime 78/78、kernel 15/15、parity 114/114、contracts 7/7、clippy 全 0、samples 202/classified 39、boundary 26、boundary_buckets 25、chain gen80。
