# JavaScript 侧四个缺口的实现评估

> 结论先说：**四格全部维持 `defer`**，但每一格都给出了"要做的话是什么样"的工时与判据。
> 评估的依据是 `docs/PARITY_MATLAB_C_PY.md` 的机器块（`cap.*=no` 共 4 格，全部在 js 列）。

## 一、为什么是这四格

| 能力 | 现状 | 说明 |
|---|---|---|
| `call_edges_qualified` | js=no | 成员调用 `obj.m()` 的边收不到；`class_cls.js` 实测 0 条 |
| `call_edges_oneline_body` | js=no | 花括号单行函数体的调用点收不到（定义行被跳过） |
| `classes` | js=no | 载荷没有 `classes` 键：`class` 语法被识别成 `constructor` 方法 |
| `entities` | js=no | 对象字面量与类字段不进载荷，没有实体层 |

## 二、逐格评估（要做的话）

| 能力 | 改哪里 | 工时 | 判据（做完必须能红→绿） |
|---|---|---|---|
| `call_edges_qualified` | `analyzer/` 的 JS 边抽取：把 `.m(` 形态从"跳过"改成"成员调用"，并区分属性访问 | 2–3 天 | 新增 `class_cls.js` 夹具 ≥1 条边；`PARITY` 该格 `js=yes`；两向：属性访问 `a.b` 不得被计成边 |
| `call_edges_oneline_body` | 定义行扫描：允许在同一行内继续找调用点（现在整行被跳过） | 1–2 天 | `oneline.js` ≥1 条边；反向：定义名本身不得被当成调用 |
| `classes` | JS 适配器：把 `class` 收集成 `files[].classes`（name/bases/methods/fields） | 3–4 天 | 载荷出现 `classes` 键且 `class_cls.js` 命中；反向：普通对象字面量不得变成类 |
| `entities` | 在 `classes` 之上建实体层（字段/类型/读写） | 4–6 天 | `entities` 键非空；反向：未使用的字段声明不得凭空造实体 |

合计 **10–15 人日**，且 `entities` 依赖 `classes` 先落地。

## 三、为什么现在不做

1. **没有消费方**：本仓的 JS 语料只服务站点自身的少量脚本，类/实体视图没有真实需求；
   "在册即承诺"的教训（F036）说明：做了没人用的能力，比没做更容易腐化。
2. **收益/成本比低**：四格里三格是"边与结构"，它们只影响 JS 侧的图质量，
   不影响 MATLAB→C 这条主链路（当前唯一有百万次压测与数值对拍的部分）。
3. **有替代**：JS 的类/实体需求一旦出现，先按文件级 `classes` 抓下来（第一格），
   实体层等真有查询再建。

## 四、复评条件（写死，避免无限 defer）

- 出现 **≥1 个真实 JS 工程**需要类视图或成员调用边（由使用者提出，不是"想到了"）；
- 或站点侧要展示 JS 类图（此时 `classes` 先做，`entities` 仍可缓）；
- 复评时先跑 `python tools/completion_audit.py`，看 `analysis` 域是否因此从 partial 变 done。

## 五、怎么验"评估没有过期"

```bash
python tools/check_parity_registry.py   # 4 格仍是 no，且 why 里写着「决定：defer」
python tools/completion_audit.py        # analysis 域：4 no（均有裁决）
```

> 这两条命令一旦有一条说的和本文件不一样，就是本文件过期了 —— 请重写它，而不是改判据。
