# UIR / Veriloom 接口草案（Stage6）

状态：`draft_only`（仅接口草案，尚未与 runtime/CoreVM/契约流水线联合）。

## 1. 接口定位
- `UIR` 作为语义与效果层的只读中间描述，承接 `matlab_symbols`/`mir_functions`/`mappings`/`workspace_audit`/`failure_samples` 的稳定 ID 与摘要。
- `Veriloom` 仅作为下游消费方读取该描述，不反向生成运行语义，不替代 `matlabc-runtime`、`matlabc-rt`、Python clean-room VM 或 CoreVM。
- 所有资源/ABI/冲突字段必须与现有 `verify_all` 签名链、`schema_hash`、`corpus_fp` 对齐。

## 2. 草案载荷（JSON 形状）
```json
{
  "schema": "matlabc-uir-interface-draft/v1",
  "status": "draft_only",
  "run_id": "FS-R1594-WORKSPACE-PILOT-20261220",
  "unit": {
    "ms_id": "",
    "mir_func_id": "",
    "target_profile_id": "",
    "target_profile_version": ""
  },
  "abi": {
    "return_slot": "sret_ptr",
    "nargout_min": 1,
    "nargout_max": 1,
    "varargin": false,
    "varargout": false,
    "reentrant": true,
    "isr_safe": false
  },
  "signals": {
    "inputs": [{"name": "x", "dtype": "f64", "shape": ["unbounded"]}],
    "outputs": [{"name": "y", "dtype": "f64", "shape": ["unbounded"]}]
  },
  "resources": {
    "stack_peak_bytes": 0,
    "heap_bytes": 0,
    "section_usage": {},
    "allocation_refs": [],
    "scratch_refs": [],
    "dma_refs": [],
    "alignment_bytes": 8
  },
  "effects": ["pure", "write-out"],
  "call_graph": {
    "edges": [{"caller": "", "callee": "", "returns": ["y"]}],
    "reject_codes": ["MW-CALLGRAPH-014", "MW-NARGOUT-011", "MW-RETSLOT-012", "MW-SYMBOL-013"]
  },
  "evidence": {
    "schema_hash": "14df3265dd5df6be386bdef6869d650790e0786f3026edddf9155b58c0337af8",
    "source_digest": "",
    "rule_set_hash": "",
    "evidence_anchor": ""
  }
}
```

## 3. 适配规则（联合前冻结）
- `call_graph.edges` 来自 `contracts/pilot_mappings.py` 的真实 MIR `call:` 提取与冲突样本，禁止用路径或显示名生成 ID。
- `resources` 与 `workspace_audit.json`/`workspace_config.h`/`linker.ld`/`config.rs` 的 `same_source_check` 同源，冲突时以 `MW-DMA-006`/`MW-DYNSHAPE-004`/`MW-BUDGET-002`/`MW-CELLPEAK-016` 拒绝。
- `unsupported` 引用 `unsupported.registry.json` 的 `id/reason/owner/re_eval_date`，不允许把未实现项计为 pass。
- 接口版本与 `schema_version`/`contract_abi` 联动；任何字段变更先更新契约和失败样本。

## 4. 联合门槛
1. runtime/kernel/parity/contracts 与 workspace 约束红样全绿；
2. 调用图冲突拒绝样本（nargout/return_slot/重复符号/非重入环）全捕获；
3. 工作区生成物同源检查与签名链锚点全绿；
4. 另行评审后再从 `draft_only` 升级为联合实现，升级前不进入 `verify_all` 计数。

## 5. 评审记录（2026-12-24；2026-12-25 复查）
结论：**维持 `draft_only`，本轮不进入联合实现**。

| 门槛 | 证据 | 结论 |
|---|---|---|
| 契约/schema 一致 | `schema_hash=14df3265dd5df6be…`、runtime 78/78、kernel 15/15、parity 114/114、contracts 7/7 | 通过 |
| 调用图/冲突拒绝 | 真实 MIR 调用图样本 1/1；nargout/return_slot/varargout/symbol/callgraph/同名异签名冲突 8/8 | 通过 |
| 工作区资源同源 | workspace 红样 12/12、`same_source_check.ok=True`、自检篡改捕获 | 通过 |
| 边界完整 | CoreVM Struct/句柄仍显式边界（STRUCT-37..39、CELLFUN-37..38）；Struct 单输出 cs-list/范围赋值/结构数组未实现（决策见 `docs/STRUCT_SEMANTICS_DECISIONS.md`）；分桶账 25 条 registry 18/18 覆盖，2026-12-25 复评后延期至 2027-01-25（无永久豁免），`--selftest-red` 过期/缺 bucket/缺元数据/覆盖缺口/重复 id/摘要篡改/文档计数 7 项反向注入全捕获 + `days_left_reported` 结构检查；`next_review_date`/`min_days_left` 随 check 输出 | 未通过（Struct 语义待真值） |
| 工具链验证 | 2026-12-25 复查：`arm-none-eabi-gcc` 不可用；`cargo miri`/Miri 组件不可用；无 unsafe/FFI 改动 | 未执行 |

联合升级前置：先完成 CoreVM Struct/句柄边界决策或实现、Struct 单输出 cs-list/范围赋值语义评审、并在可用工具链上补 `arm-none-eabi` 链接与 Miri/ASan 验证；届时另行更新本草案并提交评审结论。本轮未改字段/适配规则，接口版本与载荷形状保持 `matlabc-uir-interface-draft/v1` 不变。
