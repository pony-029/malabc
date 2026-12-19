# R1594 C2 收口复核与新方案（与项目深度融合）

生成 2026-12-19 10:48:28 · 实际 HEAD `888b058b` · 规则红线保持，工作区要求干净。

## 0. 状态核对

用户提示的 HEAD b4e529d / corpus_fp f8f129387318641d / 5213 tests / vm.skip=3(84/51/58) / 2例 sim 依赖不在本仓库当前对象库；实际 HEAD=888b058b、corpus_fp=8a1289387318441d、全量门禁 55/55。本收口严格按当前仓库实测记录，不伪造外部快照数字。

## 1. 口径分层（禁止混成一个 100%）

### A 当前规范语料 C2（ff_c10）

```json
{
  "scope": "当前规范语料 ff_c10（gen_cases mat2x3×mat3x2 修正后）",
  "total": 3180,
  "passed": 3180,
  "failed": 0,
  "rate": 1.0,
  "corpus_fp": "8a1289387318441d",
  "vm": {
    "checked": 3180,
    "ok": 3180,
    "mismatch": 0,
    "skip": 0
  },
  "source": "flow/fullflow-classify.json"
}
```

### B 历史 C1 归档（ff_c9，仅历史证据）

```json
{
  "scope": "历史 C1 语料 ff_c9（禁止混入 A）",
  "total": 3180,
  "passed": 3150,
  "failed": 30,
  "rate": 0.9906,
  "corpus_fp": "760dc70c6ed89edd",
  "vm": {
    "checked": 3150,
    "ok": 3150,
    "skip": 30
  },
  "fail_reason": "30/30 matmul_mat2x3_mat2x3 非法矩阵乘模板（内维 3!=2）",
  "archive": "flow/fullscale_r1594/backup/fullflow-classify.c1_3150.json"
}
```

### C vm.skip（当前 C2=0；B3 套件=3）

```json
{
  "C2_corpus_vm_skip": 0,
  "B3_suite_vm_skip": 3,
  "items": [
    {
      "case": "B3-REJ-01",
      "type": "reject/varargin",
      "bucket": "能力缺口/策略拒收",
      "observed": {
        "kind": "skipped",
        "values": null
      },
      "reason": "varargin/cell 可变签名不可用固定 C 签名表达 → reject:varargin，无 C 数值可比",
      "re_eval_date": "2026-12-26"
    },
    {
      "case": "B3-REJ-02",
      "type": "reject/cell",
      "bucket": "能力缺口/策略拒收",
      "observed": {
        "kind": "unmapped",
        "values": null
      },
      "reason": "cell 类型不支持 → reject:cell + 2 条未映射；无 C 数值可比",
      "re_eval_date": "2026-12-26"
    },
    {
      "case": "B3-UNSUP-04",
      "type": "reject/method",
      "bucket": "能力缺口/策略拒收",
      "observed": {
        "kind": "unmapped",
        "values": null
      },
      "reason": "对象方法分派 obj.method(x) → reject:method（MIR 有拒收标签，加载仍留 1 条未映射），无 C 数值可比",
      "re_eval_date": "2026-12-26"
    }
  ],
  "counts": {
    "capability_policy_reject": 3,
    "infra": 0,
    "dependency": 0
  },
  "note": "vm.skip=3 实际属于 B3 reject/unsupported 用例，不是 C2 语料；skip 门禁未放宽（QF2 vm.skip>0 即红）"
}
```

### D 外部 sim 依赖

```json
{
  "count": 0,
  "note": "当前仓库 ledgers/classification 无 sim 依赖失败项；test_check_command 的 2 个 jsonlab 条件跳过测试在 E:/temp/matlabc/jsonlab 存在时当前实跑 3 passed；若外部快照有 2 例 sim 依赖需以该快照独立登记，不并入本口径"
}
```

## 2. 30 例 matmul_mat2x3_mat2x3 复核

{
  "status": "closed_frontend_reject_not_KNOWN_exemption",
  "legacy_count": 30,
  "shape_pair": "2x3 * 2x3",
  "semantics": "MATLAB * 是标准矩阵乘，内维 3!=2 属非法形状",
  "frontend_behavior": "MIR reject:matmul-shape-mismatch(2x3*2x3) → C skipped (reject:...) → fullflow_classify ④ 策略拒收（不计 pass，不走运行时 MLC_ERR/VM skip 充数）",
  "generator_fix": "gen_cases matmul 组合 mat2x3×mat2x3 → mat2x3×mat3x2（新增 mat3x2）；C2 中 mat2x3_mat2x3=0、mat2x3_mat3x2=30",
  "evidence": [
    "flow/fullscale_r1594/P1_attribution_R1594.json",
    "flow/fullscale_r1594/backup/old_c1_matmul_mat2x3_mat2x3_v0.m"
  ]
}

## 3. vm.skip=3 逐条分桶

| 用例 | 桶 | 理由 | 复评日 |
|---|---|---|---|
| B3-REJ-01 | 能力缺口/策略拒收 | varargin/cell 可变签名不可用固定 C 签名表达 → reject:varargin，无 C 数值可比 | 2026-12-26 |
| B3-REJ-02 | 能力缺口/策略拒收 | cell 类型不支持 → reject:cell + 2 条未映射；无 C 数值可比 | 2026-12-26 |
| B3-UNSUP-04 | 能力缺口/策略拒收 | 对象方法分派 obj.method(x) → reject:method（MIR 有拒收标签，加载仍留 1 条未映射），无 C 数值可比 | 2026-12-26 |

## 4. 55/56 门禁口径

tools/check_*.py=56 含 runner check_all.py；真实门 55 道=gate-count.json；全量 check_all 全绿（55/55, 0 failed）。55/56「1项未过」要么把 runner 误当门，要么来自不在本仓的 b4e529d 快照；当前无未过门。

## 5. corpus_fp 变更与冷缓存复核

{
  "from_C1": "760dc70c6ed89edd",
  "to_C2": "8a1289387318441d",
  "reason": "gen_cases.matmul 模板组合修正（mat2x3×mat2x3 非法 → mat2x3×mat3x2；新增 mat3x2 形状）后重新生成 ff_c10 3180 例",
  "generator_recompute": {
    "rc": 0,
    "n": 3180,
    "fp": "8a1289387318441d",
    "expected": "8a1289387318441d",
    "same": true
  },
  "backup_old": "flow/fullscale_r1594/backup/fullflow-classify.c1_3150.json",
  "backup_before_b6": "flow/fullscale_r1594/backup/fullflow-classify.before_b6.json",
  "truth": "numeric.expected / TP7 真值与模板修正无关，回归通过（TP1–TP11）",
  "cache": "gate_cache v5 _binding_salt 绑定 rules(failures.json) sha + corpus_fp（忽略 ts）",
  "cold_warm_probe": {
    "cold_rc": 0,
    "warm_rc": 0,
    "cold_secs": 5.37,
    "warm_secs": 0.2,
    "cache_written_cold": true,
    "warm_hit": true,
    "fields_equal": true,
    "cache_restored": true
  }
}

## 6. Linux/WSL2 与 sanitizer 复核

{
  "wsl": {
    "available": false,
    "path_exists": true,
    "reason": "调用 wsl.exe 被安全策略黑名单阻断（Program Blacklist：wsl.EXE），不可重试/绕过",
    "re_eval": "在允许的 WSL2/Ubuntu 或 Linux CI 上跑全量 check_all + B4 sanitizer + B5 随机"
  },
  "sanitizer": {
    "gcc_asan_rc": 1,
    "gcc_ubsan_rc": 1,
    "clang": "missing",
    "reason": "MinGW 缺 libasan/libubsan；无 clang/wsl 可用",
    "re_eval": "安装 sanitizer 运行库或 Linux 容器/CI 复跑"
  },
  "alternative_checks": [
    "full check_all 55/55 on Windows Git Bash + MinGW gcc",
    "check_portability OK",
    "check_eol_convention OK",
    "check_py36_clean OK（门禁缓存）"
  ],
  "re_eval_date": "2026-12-26"
}

## 7. R1–R12 长尾分桶与复评日

| ID | 项 | 状态 | 复评日/证据 |
|---|---|---|---|
| R1 | 短路/数组全元素条件/标量左方向 | closed | B2 43→47/47；audit checks |
| R2 | continue for/while + 浮点字面量二元 | closed | B2 47/47、B3 24/24 |
| R3 | 多输出 [r,c]=size(A) + 条件算术下标 + method reject | closed | B3 24/24、B2 SC-08 |
| R4 | 递归自调用 rec(n-1)=120 | closed | B3-REC-01/24-24 |
| R5 | B4 warning 151→0（-Werror=unused-*） | closed | reval_c2_b4_warnzero 51/51 warnings=0 |
| R6 | 未知库调用明确 # why:unknown-call | closed_diagnostic_boundary | foo(1) ① unmapped |
| R7 | ASan/UBSan 实跑 | open_env_skip | 2026-12-26 |
| R8 | Linux/WSL2 跨平台全量复核 | open_blocked | 2026-12-26 |
| R9 | B5 全 R1–R12 笛卡尔/大批量随机 | partial | 2026-12-26 |
| R10 | 未知库函数白名单/按需实现 | open_known | 2026-12-26 |
| R11 | C1 30例与模板/归档/前端拒绝 | closed | P1_attribution checks=True；C2 无 mat2x3_mat2x3 |
| R12 | 55/56 门禁口径与全量 check_all | closed | 55 真实门全绿，runner 不计门 |

## 8. 新方案（收口优先，不盲加功能）

1. **先收口**：已打 annotated Tag `r1594-c2-closeout-20261219`（指向收口提交 b47cb157）并 `git push origin main` + 推送 tag 成功（`main -> main`，工作区干净）；元数据更新提交 b47cb157。
2. **口径永分层**：C2 3180/3180 与 C1 3150+30、B3 vm.skip3、jsonlab/外部依赖分开列；任何报告不得合并成 100%。
3. **红线门禁**：QF2 对 vm.skip>0 直接判红；未知调用保持 `# why:unknown-call` fail-fast；任何 skip/rejected/known 不计 pass。
4. **跨平台与 sanitizer**：2026-12-26 复评 WSL/Linux+libasan/libubsan；Windows 侧保留全量 check_all + 端口/编码门禁。
5. **长尾**：R1–R12 中仅 R7/R8/R9/R10 属开放/部分项，按复评日推进；其余已闭环不重开。
