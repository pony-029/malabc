# 文档索引：改了哪一块，该看哪一份

`docs/` 下有一百多份文档。真正影响改代码的只有十几份，按"你动了什么"列在这里。
其余是历史记录与评估报告，按需检索即可。

## 一、动转换链路（MIR / HIR / 发射器）

| 你动了 | 先读 |
|---|---|
| `translate/mir.py` 的语句降级 | `MIR_SEMANTICS.md`（语句形态与算子的对应） |
| 算子表 / 新增算子 | `OPERATOR_CHECKLIST.md`、`GATE_REGISTRATION.md` |
| **"这个写法转不了"** | **`OP_IDENTITIES.md`**（先查恒等式，能组合就别新增算子） |
| HIR 表达式与回降 | `DESIGN_HIR.md` |
| `rust/m2c` 发射 | `DESIGN_CODEGEN_LESSONS.md`（每条都是踩过的坑） |
| 参考解释器 `mir_eval` | **`VM_VALUE_CONTRACT.md`**（env 值类型 / 装箱 / 拷贝 / 可驱动） |

## 二、动边界与口径

| 你动了 | 先读 |
|---|---|
| 支持范围（拒绝什么） | `KNOWN_LIMITS.md` —— 数字来自实测，改它要有新实测 |
| 覆盖率 / 对拍读数 | `COVERAGE_BASELINE.md` |
| 与 MATLAB 的语义差异 | `MIR_SEMANTICS.md` 末节 |

## 二·五、动"演进机制"（元数据 / 对抗闭环 / 加噪 / 残差）

| 你动了 | 先读 |
|---|---|
| 计划引入 AST 元数据、对抗校验、加噪去噪、残差与位置编码 | **`DESIGN_AI_ARCH_FUSION.md`**（四条想法各自"采纳为机制 vs 不采纳为训练"，含四张接入图与判据） |
| 想知道这四条分别落在哪一轮 | `EVOLVE_ROADMAP_360.md` 的 `ROUNDS:PLAN v1` 第 42–47 行（线路 `t6`） |

## 三、动流程与判据

| 你动了 | 先读 |
|---|---|
| 每轮收尾怎么记录 | **`TASK_TO_BRAIN.md`**（目标/做法/证据/结果四段 + BG9） |
| 新增一道门 | `GATE_REGISTRATION.md`（README 两侧 + 门数下限） |
| 计划文档里的进度行 | `EVOLVE_ROADMAP_360.md` 的机器块（有专用门） |

## 四、前端与工具

| 你动了 | 先读 |
|---|---|
| JavaScript 侧四个缺口 | `JS_GAP_ASSESSMENT.md`（含工时与复评条件） |
| 站点 / 报告页 | `FRONTEND.md`、`ARCHITECTURE_MAP.md` |

## 五、三条读文档的规矩

1. **数字必须带出处**：文档里的每个百分比都应能由一条命令重算；不能重算的，标注日期。
2. **"已修"要有复现**：任何写着"已修"的段落，必须能指到 `tools/fix_roundtrip.py` 里的一条用例。
3. **文档过期比没有更贵**：改了行为却留着旧文档，下一轮的人会照着旧文档改回去 —— 这就是为什么每轮收尾要跑 `python tools/roundup.py`。
