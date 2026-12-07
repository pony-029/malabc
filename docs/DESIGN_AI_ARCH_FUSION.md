# 设计：把四种 AI 架构机制融进 Matlabc 流水线

> **这份文档是设计账，不是宣传稿。** 它回答一个具体问题：
> 「AST 地基 / 对抗校验 / 加噪去噪 / 残差与位置编码」四条想法，
> 在这条流水线里**各自落在哪一行代码、由哪一条判据证明、失败会红在哪一档**。
>
> 三条纪律（与 `docs/MIR_SEMANTICS.md` 同源）：
> ① 只有**能被判据说"不"**的机制才进计划；② 采纳的是**机制**，不是论文的外形；
> ③ 每条机制都必须说清"不采纳的那部分是什么、为什么"。

---

## 0 先把四条想法做一次减法

四条想法原样搬进来会立刻撞上三件本仓已经量清的事实：

| 原始想法 | 采纳为 | **不采纳**的部分 | 为什么 |
|---|---|---|---|
| 用 AST 枚举表达 MATLAB 计算模型（列主序 / 动态类型 / NaN-Inf） | **MIR 的元数据层**：在既有行文本 MIR 上加三个字段（`depth` / `dist` / `slot`），并给「列主序 ⇄ 行主序」这一处换算配判据 | 重写成 `NodeType` 大枚举、把 MIR 换成树 | MIR 现在是**已验证的 42 算子 × 行文本**（`docs/MIR_SEMANTICS.md`、`translate/mir.py`），换树等于把 49 条复现（`tools/fix_roundtrip.py` 的 `CASES`）全部作废 |
| GAN：生成器（MIR→C）+ 判别器（静态分析器）+ Loss 反哺 | **三档判别器 + Loss 结构化**：编译档（gcc）/ 行为档（VM ⇄ C 差分）/ 审计档（`fe_audit.py`），Loss 写进失败台账反哺下一轮 | 训练一个判别器网络、用梯度改 AST | 本仓的"梯度"是**真实的失败读数**（差分第几个元素、第几行 C），比任何学习信号都精确且可复现 |
| 扩散模型：给 C AST 加噪 / 去噪到最简 | **变异—幂等两向**：加噪必须改变产物（否则空转），去噪后必须与加噪前**逐字节相等** | 训练去噪网络、用 time steps 做优化 | 「最简」没有定义 ⇒ 不可判；「幂等」有定义 ⇒ 可判（`--reproducible` 已存在，`test_r95_audit_idempotence` 已守） |
| ResNet 残差 + Transformer 位置编码 | **补丁结构 + 三维位置元数据**：`Base + Delta` 对应已有的 patch/undo 链路；位置编码进 MIR 的 `# @m2c` 元数据行 | 在 UIR 里做真正的残差反向传播、注意力机制 | 本仓的"优化"是**规则改写**（可枚举、可回退），不是可微优化；残差在这里的价值是**可回退**，不是梯度流 |

**一句话**：四条想法都**落地**，但落地形态是「判据 + 元数据 + 闭环」，不是「训练 + 网络」。

---

## 1 机制一：地基 —— 列主序在哪一行断掉

### 1.1 事实（不是设想）

- MATLAB 是**列主序**；本仓 C 运行时是**行主序**：
  `docs/MIR_SEMANTICS.md` 的不变量 1 写死 `strides[ndim-1] == 1`，并记了一条真实事故
  （`mlc_op_col` 用 `i + (j-1)*strides[1]`，2×3 上算成 `2 3`，正确是 `2 5`）。
- 于是「列主序 ⇄ 行主序」的换算**发生在哪一行**，是这条流水线最容易被沉默吞掉的边界：
  换算写错时，**方阵夹具照样过**（因为 2×2 的两种序长得一样），只有非方阵才露头。

### 1.2 判据设计（三向，全部可造）

| 判据 | 造法 | 反例会长什么样 |
|---|---|---|
| A1 非方阵索引 | 2×3 夹具，取 `A(2,1)` 与 `A(1,3)` | 序写错时两个读数**互换** |
| A2 线性索引 | `A(:)` 在 2×3 上是列优先序列 `1 2 3 4 5 6` | 行优先会给出 `1 4 2 5 3 6` |
| A3 转置幂等 | `A'` 两次回到原值 | 只换 shape 不换 data 时 `A''≠A` |

三条都在 `tools/fix_roundtrip.py` 的 `CASES` 里有同类先例（C42 的"1 维当行向量"、
C43 的"数组当标量取首元素"）。**新增判据必须挂在已有门上**，不新开文件：
`check_translate_port.py` 已经有黄金用例通道。

### 1.3 元数据字段（MIR 的扩展面）

MIR 现在是行文本，元数据只以 `#` 注释行存在（实测样例里是 `# src:4`）。
三个新字段按同一形状追加，**不改变 `version 3` 的解析器**：

```
# @m2c meta depth=2 dist=1 slot=3
```

| 字段 | 来源（现成的量） | 谁会用 |
|---|---|---|
| `depth` | 循环/条件嵌套层数（HIR 降级时已知） | 机制四的位置编码 |
| `dist` | 该 op 的输入到输出之间隔了几条 op（数据流距离） | 机制四的位置编码、机制二的 Loss 定位 |
| `slot` | 该 op 落在 C 侧的第几条语句（物理映射） | 机制三的"换序"变异、机制二的差分定位 |

**红线**：这些字段是**只读派生量**。任何判据若因它们改变而改变结论，说明它们被当成了语义 —— 那是错的。

---

## 2 机制二：对抗闭环 —— 判别器三档，Loss 反哺

### 2.1 映射（把 GAN 的三个部件对上本仓的三个真件）

| GAN 部件 | 本仓对应物 | 现状 |
|---|---|---|
| 生成器 G | `translate` 把 MIR 降级成 C（`m2c`） | 已有，49 条复现在跑 |
| 判别器 D | **三档**：① gcc 编译（语法/类型）② VM ⇄ C 差分（行为）③ `fe_audit.py`（站点审计） | 三档都在，但**没有统一的 Loss 结构** |
| Loss | 现在的失败读数只是一段 stderr | 缺结构：不知道"第几个元素、第几行、期望 vs 实际" |

### 2.2 Loss 的结构（这是本轮真正要加的东西）

```text
Loss := {
  criterion: 判据族 + 半边（例：DT3b）
  hinge:     第一个分叉的位置（元素序号 / C 行号 / slot）
  expect:    参考轨读数（VM 或 Octave）
  actual:    生成轨读数（C 或 m2c 产物）
  retry:     可执行的下一步（改哪一条规则、重跑哪一条命令）
}
```

**为什么 `hinge` 必须是"第一个分叉"**：整段 diff 无法反哺 —— 一条 C 文件里
失败可能来自三个不同算子，把所有差异一起喂回去，生成器只能靠猜。
只要第一个分叉，就能把责任**唯一**落到一条规则上。

### 2.3 反哺链路（已经存在，只是没被命名）

```text
差分红 → Loss{hinge,expect,actual} → F 表条目（tools/brain.py record）
       → round_close 的 goal/result → 下一轮的改动目标 → 复现（fix_roundtrip 的 CASES）
```

这条链路**已经在跑**（`docs/TASK_TO_BRAIN.md` 的 BG9 要求每轮有 goal/result/evidence）。
本设计的贡献只有两点：**Loss 结构化**、**hinge 必须是第一个分叉**。

### 2.4 判据（闭环要能证明自己不是恒真）

- **D-1**：注入一个已知缺陷（把某个 `strides[1]` 换成 `strides[0]`），闭环必须在**一轮内**产出
  带 `hinge` 的 Loss，而不是一段 diff。
- **D-2**：同一个缺陷注入两次，Loss 的 `hinge` 必须**相同**（否则反哺不可复现）。
- **D-3**：只改 `slot`（语句顺序）不改变语义时，Loss **不得**出现（否则判别器把噪声当缺陷）。

---

## 3 机制三：加噪 / 去噪 —— 采纳为「变异—幂等」两向

### 3.1 加噪清单（全部是"MATLAB 语义保持"的噪声）

| 噪声 | 造法 | 期望 |
|---|---|---|
| 冗余声明 | 插入 `tmp = 0;` 且 `tmp` 从不被读 | 产物**不变** |
| 死代码 | 插入 `if false; x = 1; end` | 产物**不变** |
| 无关换序 | 交换两条**无数据依赖**的 op | 产物**不变**（但 `slot` 变） |
| 常量折叠残渣 | 写 `0 + x` 而不是 `x` | 产物**不变** |

### 3.2 去噪 = 规范化（不是"训一个去噪器"）

本仓已有两条现成的"去噪出口"：

- `--reproducible`：同一输入两次运行产物**逐字节相等**（已被站点生成与 `test_r95_audit_idempotence` 守）。
- MIR 是**行文本**：规范化 = 在降级前把噪声消掉（`0 + x` → `x`），而不是在 C 侧做 AST 重写。

### 3.3 判据（两向，缺一向就是空转）

- **N-1**：`noise(src)` 与 `src` 的产物**逐字节相等**。
- **N-2**：`noise` 真的改了东西 —— 加噪后的**中间产物**（MIR 文本或 `slot` 序列）必须与原来不同。
  没有 N-2，N-1 是恒真判据（噪声根本没注入）。

---

## 4 机制四：残差节点 + 位置编码

### 4.1 残差 = `Base + Delta`（本仓已有同形物）

| 想法 | 本仓对应物 | 现状 |
|---|---|---|
| `ResidualNode{Base, Delta}` | `--gen-apply-patch` 的 patch 链 + `fix_roundtrip --undo` | 已有，但两处各写一套 |
| 安全局部优化 | 补丁**只增不改**：`Base` 的 sha256 在打补丁前后必须相等 | 未显式判据化 |

**判据**：
- **R-1**：应用 `Delta` 后，`Base` 的 sha256 **不变**（残差不是覆盖）。
- **R-2**：`undo(Delta)` 之后，整体 sha256 与打补丁前**逐文件相等**（本仓已有同款判据：Phase E 的"拒绝即回退"）。

### 4.2 位置编码 = 三个维度，存进元数据

| 维度 | 含义 | 取值来源 | 判据 |
|---|---|---|---|
| 控制流位置 | 循环/条件嵌套深度 | HIR 降级时已知 | 同一 op 在两个不同深度的夹具里 `depth` 必须不同 |
| 数据流距离 | 读写依赖隔了几条 op | 降级时的 def-use 距离 | 依赖链上相邻两条 `dist` 必须 ≥ 1，且链外为 0 |
| 硬件物理映射 | 落在 C 侧第几条语句 | 降级顺序 | 换序后 `slot` 变、而**语义判据不变** |

**为什么是这三档而不是 128 维向量**：本仓的读者是**人**（看 `--json` 与图）与**判据**
（比对两个产物）。三维整数够用且可打印、可 diff；稠密向量在这两个用途上都是负资产。

---

## 5 四机制 ⇄ 既有门禁（谁能说"不"）

| 机制 | 现成的对手方 | 新增的判据落在 |
|---|---|---|
| 机制一（列主序/元数据） | `check_translate_port.py`（黄金用例）、`docs/MIR_SEMANTICS.md` 不变量 | A1/A2/A3 三向 |
| 机制二（对抗闭环） | `test_vm_differential.py`、`test_roundtrip.py`、`fe_audit.py` | D-1/D-2/D-3 |
| 机制三（加噪/幂等） | `--reproducible`、`test_r95_audit_idempotence` | N-1/N-2 |
| 机制四（残差/位置） | `--gen-apply-patch`、Phase E 回退判据 | R-1/R-2 + 三档位置 |

**没有任何一条新机制需要新开一道门** —— 这是刻意的：本仓的门数下限是棘轮，
新开门的成本是"再配一套自证"，而四条机制都能挂在**已有门的判据族**上扩半边。

---

## 6 流程图（三张已渲染的可交互图）

三张图都用 archify 渲染并过了 validate / deliver / check / browser-check 四道闸，
产物在 `docs/architecture/fusion/`（规格在同目录 `specs/`）：

| 图 | 它回答什么 | 文件 | 状态 |
|---|---|---|---|
| **F20 接入点总览** | 四条机制各插在哪一站；三档判别器如何汇进同一个 Loss | [`20-fusion-overview.html`](architecture/fusion/20-fusion-overview.html) | **已登记**（v2 workflow，中文 SVG + 英文 SVG + ADR） |
| **F21 一轮对抗闭环** | 从 MIR 到带 `hinge` 的 Loss，再回到"只改一条规则"；三档判别器各自能说"不"的分工 | [`21-fusion-adversarial.html`](architecture/fusion/21-fusion-adversarial.html) | **已登记**（`FLOW_INDEX` 第 21 条，含中文 SVG / 英文 SVG / ADR） |
| **F22 加噪幂等** | 加噪必须改变中间态但不能改变产物（N-1 / N-2 串联） | [`22-fusion-noise-residual.html`](architecture/fusion/22-fusion-noise-residual.html) | **已登记**（第 22 条） |
| **F23 计算模型地基** | 列主序在哪一行断掉；`dtype` / NaN·Inf / 元数据三字段各挂在哪一层 | [`23-fusion-foundation.html`](architecture/fusion/23-fusion-foundation.html) | **已登记**（v2 workflow，中文 SVG + 英文 SVG + ADR） |
| **F24 残差与位置编码** | `Base + Delta` 补丁链与 R-1/R-2；`depth`/`dist`/`slot` 三档只做派生 | [`24-fusion-residual-position.html`](architecture/fusion/24-fusion-residual-position.html) | **已登记**（第 24 条） |
| **F25 Phase F 六轮路线** | 42–47 各轮的出口判据；为什么判据轮排在 schema 迁移前 | [`25-fusion-roadmap.html`](architecture/fusion/25-fusion-roadmap.html) | **已登记**（第 25 条） |
| **F26 判据地图** | 四条机制各由哪条判据证明、挂哪道已有门、反例怎么造 | [`26-fusion-criteria-map.html`](architecture/fusion/26-fusion-criteria-map.html) | **已登记**（v2 workflow，中文 SVG + 英文 SVG + ADR） |

> 读法：三张图是**设计图**，不是"现有实现"的拓扑图 —— 它们画的是**要接进来的四根线接到哪个口**。
> 现有实现的拓扑仍看 `docs/ARCHITECTURE_MAP.md` 的 14 张登记图（`00-overall` … `13-sequence`）。
> 两者用两套 schema 渲的（登记图是 v2 `nodes/edges` 结构，这三张是新渲染器 schema），
> 所以它们**没有**进 `FLOW_INDEX.json` —— 合并进那 14 张需要先做一次 schema 迁移，
> 那是一次独立改动（见 §8 的"未完成项"）。

### 6.1 总体：四条机制各插在哪一站

```mermaid
flowchart LR
  M["MATLAB .m"] --> HIR["HIR（语义化）"]
  HIR --> MIR["MIR 行文本 + 元数据<br/>depth / dist / slot"]
  MIR --> CODEGEN["降级器（生成器 G）"]
  CODEGEN --> C["C 源 + 运行时"]
  C --> GCC["判别器①：gcc 编译"]
  C --> DIFF["判别器②：VM ⇄ C 差分"]
  C --> AUDIT["判别器③：fe_audit 站点审计"]
  GCC --> LOSS["Loss{hinge, expect, actual}"]
  DIFF --> LOSS
  AUDIT --> LOSS
  LOSS --> FB["F 表 + 轮次台账"]
  FB --> NEXT["下一轮改动目标（复现先行）"]
  NEXT --> MIR
  NOISE["变异器：冗余声明 / 死代码 / 无关换序"] -.-> MIR
  MIR -.-> IDEM["幂等判据：noise 前后逐字节相等"]
```

### 6.2 对抗闭环的时序（一轮）

```mermaid
sequenceDiagram
  participant G as 生成器（MIR→C）
  participant D1 as 判别器①gcc
  participant D2 as 判别器②差分
  participant L as Loss 结构
  participant B as F 表 / 台账
  G->>D1: 产出 C
  D1-->>G: 编译通过 / 首个错误行
  G->>D2: 产出可执行 + MIR
  D2-->>L: 第一个分叉（元素序号 + 期望 vs 实际）
  L->>B: 记一条 Loss（含 hinge）
  B->>G: 下一轮目标：只改被 hinge 点到的那条规则
```

### 6.3 加噪 / 去噪的两向

```mermaid
flowchart LR
  S["干净源码"] --> P1["流水线"]
  P1 --> O1["产物 A（逐字节）"]
  S --> NZ["加噪（语义保持）"]
  NZ --> P2["同一条流水线"]
  P2 --> O2["产物 B（逐字节）"]
  O1 --> EQ{"A == B ?"}
  O2 --> EQ
  EQ -->|否| RED["红：去噪不收敛 / 噪声不是无害的"]
  EQ -->|是| OK["绿"]
  NZ -.-> NEED{"中间态真的变了吗"}
  NEED -->|没变| VAC["红：判据空转"]
```

### 6.4 残差补丁与位置编码

```mermaid
flowchart TB
  BASE["Base（sha256 记下）"] --> APPLY["apply Delta"]
  APPLY --> AFTER["Base' + Delta"]
  AFTER --> CHK1{"Base sha256 未变？"}
  AFTER --> UNDO["undo Delta"]
  UNDO --> CHK2{"整体回到 Base sha256？"}
  META["元数据 depth/dist/slot"] --> APPLY
  META --> CHK3{"换序后 slot 变、语义判据不变？"}
```

### 6.5 三张渲染图的逐图说明

**F20 接入点总览**（architecture，四带布局）：
左带是「MATLAB 前端 → HIR → MIR」，中带是「MIR 图结构（含 `depth/dist/slot`）→ 输出降级器 → C 源」，
右带是**三档判别器并列**（编译门 / 验证差分 / 审计工具），底带是「Loss → 台账 → 下一轮目标」，
另有一条虚线从「变异工具」回指 MIR（加噪走同一条流水线）。
读法：三条实线箭头从 C 汇向 Loss，说明**三档判别器共用一个 Loss 结构**；
唯一的反馈实线是 `下一轮目标 → MIR`，即"改一条规则"。

**F21 一轮对抗闭环**（workflow，三条泳道）：
生成侧（MIR → 降级）、判别侧（三道 decision 依次问"编译过没过 / 差分一致没 / 审计过没过"）、
记账侧（Loss → 台账 → 下一轮目标）。三个"否"分支都汇到同一个 `Loss 结构` 节点 ——
这是这张图最重要的一件事：**三个不同的失败来源，产出同一种可反哺的读数**。
最后一个 decision 的"全绿"直接结束本轮，不产生 Loss。

**F23 计算模型地基**（architecture，三条支路汇入 HIR）：
左上「MATLAB 计算模型」分两路 —— 「动态类型结构」与「NaN / Inf 语义」—— 汇入 HIR，
再进「MIR 图结构」；MIR 下方挂「元数据结构」（`depth/dist/slot`），
右侧是**唯一换算点**「列主序 ⇄ 行主序边界」→「C 运行时输出」，
最右一列三条**判据**（A1 非方阵索引 / A2 线性索引 / A3 转置幂等）由虚线从换算点指过去。
读法：三条判据全部挂在**同一个换算点**上 —— 那是本页唯一的风险集中处；
方阵夹具抓不住它（2×2 的两种序长得一样），所以 A1 必须用 2×3。

**F24 残差与位置编码**（workflow，三条泳道）：
残差道 `Base 结构 → 生成 Delta → 应用 Delta → undo`，判据道两条（R-1 `Base` sha256 不变、
R-2 undo 后逐文件相等），位置道三档（`depth` 控制流位置 / `dist` 数据流距离 / `slot` 硬件映射）。
读法：位置道只有**派生**用途（诊断与排序），不得反过来改变任何分析结论；
残差道的价值是**可回退**，不是梯度流。

**F25 Phase F 六轮路线**（workflow，单泳道六节点）：
42 元数据 → 43 列主序三夹具 → 44 Loss 带 hinge → 45 加噪两向 → 46 残差补丁 → 47 迁进登记表。
读法：前五轮**不改产物形状**，只让判据能说"不"；第六轮才动不可逆的那一步（schema 迁移 + `MANIFEST`）。

**F22 加噪幂等**（workflow，三条泳道）：
加噪侧画两条并行路径（干净源 → 产物 A；加噪 → 同一流水线 → 产物 B），
判据侧两个 decision 依次问「A 与 B 逐字节相等吗」（N-1）与「中间态确实变了吗」（N-2），
残差侧画「Base 记 sha256 → 应用 Delta → undo」。
读法：N-1 与 N-2 是**串联**的两问 —— 只过 N-1 说明"噪声根本没生效"，只过 N-2 说明"噪声改变了产物"，
两边都过才叫"去噪收敛"。

**F26 判据地图**（architecture，四行四列）：
每一行是一条机制，四列依次是「机制 → 判据编号 → 挂在哪道已有门 → 反例怎么造」。
四行的共同形状写在右下角：**造一个反例必须红**；本图的自我约束是
「第 4 列空着 = 这一轮不该做」「反例必须能在一分钟内造出来」。

### 6.6 与既有架构图（F01–F21）的关系

`flow/INDEX.md` 里那 13 张交互图回答的是**既有流水线**的形状（能力、归因、层、修复闭环、CI 退出码）。
本页的四张图回答的是**这四条机制插在哪**。两者不重叠：
**F01–F21 是"现在有什么"，本页是"要接进来的四根线接到哪个口"**。
接入完成后，F06（修复闭环）与 F10（护栏登记）会各多一条来自 `LOSS` 的入边 —— 那是一次
**图的重渲染**（`flow/figures/*` + `docs/architecture/*` + `MANIFEST` 都要更新），属独立改动。

---

## 7 分轮计划（已写进 `docs/EVOLVE_ROADMAP_360.md` 的 `ROUNDS:PLAN v1`）

| 轮 | 线路 | 动作 | 出口判据 |
|---|---|---|---|
| 42 | `t6` | `fusion_meta_fields` | ✅ **已完成**：`translate/mir_meta.py`（`annotate` / `strip_meta` / `fields_of`）+ `C51` 三向；变异体（关掉 depth 跟踪）⇒ 当场红 |
| 43 | `t6` | `fusion_column_major` | ✅ **已完成**：`fix_roundtrip` 的 `C50` 三向（位置索引 / `A(:)` 列优先 / 转置幂等）；变异体（FLATTEN 改行主序直出）⇒ 当场红 |
| 44 | `t6` | `fusion_loss_struct` | ✅ **已完成**：`translate/diff_loss.py`（`first_fork` / `from_error`）+ `C52`（D-1/D-2/D-3）；差分测试的失败读数已改成 Loss 形状；变异体（hinge 改 0 基）⇒ 当场红 |
| 45 | `t6` | `fusion_noise_idem` | ✅ **已完成**：`translate/mir_noise.py`（`noise`/`denoise`）+ `C53`（N-1 逐字节、N-2 确实注入、N-3 只动注释行、含真实 MIR）；变异体（denoise 保留噪声行）⇒ 当场红 |
| 46 | `t6` | `fusion_residual_patch` | ✅ **已完成**：`C54` 用**真实 unified diff**（`git apply` / `-R`）—— R-1 只增不改（difflib opcodes 不许有 delete/replace）、R-2 undo 后 sha256 回原值；变异体（改成"替换一行"）⇒ 当场红 |
| 47 | `t6` | `fusion_arch_refresh` | ✅ **已完成**：`09-gates` 加判据族卡片；`08-fix-loop` **已迁到 v3 lifecycle**（补 `mainPath` / `states[].type·step` / `transitions[].id`，删 `lanes·col·width`），本机渲得动了 —— `test_r1386` 的例外表因此**清空、cap=0** |

**第 42 轮的前提已量（2026-12-07）**：`rust/m2c/src/mir.rs` 有一行
`if line.is_empty() || line.starts_with('#') { continue; }` —— **所有 `#` 开头的行整行跳过**。
所以 `# @m2c meta depth=…` 这类注释行：① 不改 C 输出；② 不改 `--reproducible` 的逐字节相等；
③ 不改旧 MIR 的读法。结论：第 42 轮**不需要**额外的"元数据不进产物"约束。

**第 42 轮为什么能做成"零副作用"**：注记走**注释行**（`# @m2c meta depth=… dist=… slot=…`），
而 `rust/m2c/src/mir.rs` 的解析器有一行 `if line.is_empty() || line.starts_with('#') { continue; }`
—— 整行跳过。所以它不改 C 输出、不改 `--reproducible`、不改旧 MIR 的读法。
`C51` 的 D 档就是这条：`strip_meta(annotate(x)) == x` **逐字节**（连 CRLF 都不许动）。

**这六轮一条产品行为都不改**：42–47 全部只加**元数据**与**判据**，
不改算子语义、不改产物形状。理由：四条机制的共同风险是"把判据当语义"，
所以第一阶段只允许"让判据能说'不'"，不允许"改分析结果"。

---

## 7bis 现状 ⇄ 目标（每条机制"现在有什么 / 还缺什么"）

| 机制 | 现在已存在 | 本计划要补的 | 补齐后的判据 |
|---|---|---|---|
| 一 元数据 | MIR 行文本 + `# src:N`；`docs/MIR_SEMANTICS.md` 三条不变量 | `depth`/`dist`/`slot` 三字段 + 列主序三条夹具 | A1/A2/A3 |
| 二 对抗闭环 | 三档判别器各自能跑（gcc / 差分 / fe_audit） | **Loss 结构**（`hinge` 取第一个分叉）+ 反哺链路命名 | D-1/D-2/D-3 |
| 三 加噪幂等 | `--reproducible`、`test_r95_audit_idempotence` | 语义保持噪声清单 + N-2（中间态必须变） | N-1/N-2 |
| 四 残差与位置 | `--gen-apply-patch`、`fix_roundtrip --undo`、HIR 已知嵌套深度 | 两处合并成一套 + 三档位置元数据 | R-1/R-2 + 三档 |

**风险与回退**（每轮都能单独回退，因为都不改产物形状）：

| 轮 | 主要风险 | 回退方式 |
|---|---|---|
| 42 | 元数据进了产物 ⇒ 与 `--reproducible` 冲突 | 元数据只进台账/诊断，不进产物（写死这条） |
| 43 | 夹具造错（红了别的判据） | 每条夹具只允许红在**指定**判据上（D-9 式纪律） |
| 44 | `hinge` 不稳定（同一缺陷两次分叉点不同） | D-2 直接把它判红，不允许"偶发也算过" |
| 45 | 噪声无意中改变了语义 | N-1 逐字节相等是硬门槛 |
| 46 | 补丁改了 `Base` 却"看起来对" | R-1 比 sha256，不比"看起来" |
| 47 | `MANIFEST` 与 `AD5`/`AD8` 同时动 | 单独一轮，不与判据混 |

## 8 合并结果（已完成，2026-12-07）

七张图**全部进 `FLOW_INDEX.json`**（索引 21 条 = 原 14 条 + 这七条），AD1–AD11 全绿。
做法不是"硬塞"，而是**把图形重写成登记面能读的 v2 workflow 结构**：四带/四行这类
"分区"改写成"泳道"，节点落 `lane + col` 网格。语义没有丢：分区带 → 泳道行，读法一致。

> 唯一的代价：`architecture` 类型里"任意落点"的示意（例如 F20 原来把三个判别器并排
> 放在右侧一列）在 workflow 里只能取整到网格列。所以 F20 的"三档判别器"**合并成一个节点**
> （子标签列出三档），细节由 F21 承担 —— 那本来就是分工。

历史记录（为什么当初卡住）：

| 维度 | 登记的 14 张 | 本页三张 |
|---|---|---|
| 规格结构 | 旧渲染器 v2：`nodes`/`edges`/`lanes` | 新渲染器：`components`（架构）或 `nodes`+`mainPath`（流程） |
| 静态图 | `svg/<id>.svg` + `svg/MANIFEST.json`（sha256 三方对账） | 只有 HTML（SVG 未导） |
| 双语 | `en/candidates/<id>.json` + `en/svg/<id>.svg`（AD8 逐 id/边/计数核对） | 未做 |
| 决策记录 | `decisions/ADR-*.md`（AD11 要求 Context/Decision/Consequences） | 未挂 |
| 术语 | `GLOSSARY.md` 机器块（AD10 要求中文 label 100% 命中） | 未核对 |

**迁移的动作**（第 47 轮）：先把 `specs/*.json` 转成 v2 结构（`nodes`/`edges`），
再走一遍 `docs/architecture/REVIEW_CHECKLIST.md` 的七步；否则 AD2（未登记）或
AD6/AD10（读不懂/术语未命中）必红其一。

**配方已在 21 / 22 / 24 / 25 四张上跑通**（2026-12-07），按序是：
`specs/<id>.json` → 加 `meta.output` 后落到 `candidates/<id>.json` → 用新渲染器
`finalize workflow` 出 `html/<id>.html` → `export_arch_svg.py --all`（出中文 SVG +
`MANIFEST`）→ `en/candidates/<id>.json`（英文标签、**边标签去掉**）→
`build_arch_svg_en.py`（出英文 SVG）→ `FLOW_INDEX.json` 加条目（`adr` 复用既有 ADR）→
`docs/architecture/README.md` 加一行 → 跑 AD1–AD11。

四个坑（都已踩过并写进配方）：① 英文 `meta.output` 必须是 `.html`；
② 英文 `subtitle` / `lanes` / **边标签**也要英文（AD8 只看"有没有中文字符"）；
③ 中文 label 必须命中 `GLOSSARY.md` 的术语（AD10 要求 100%），英文 label 必须含该术语的英文写法（AD9）；
④ 同一个输出路径二次 `finalize` 会因回执绑定旧字节而失败，要换 `--out-dir`。

**剩下三张（20 / 23 / 26）是 architecture 类型**（`components` 结构）：新渲染器
不接受 v2 的 `nodes/edges` 写法的 architecture 图，而把它们改成 workflow 会把
"分区带"压成"泳道行"、丢掉分组语义。所以它们**仍是设计图** —— 要么等 v2 渲染器回来，
要么接受一次语义降级（第 47 轮再决定）。

## 8bis 新增模块（截至 2026-12-07）

| 模块 | 作用 | 对手方 |
|---|---|---|
| `translate/mir_meta.py` | `annotate` / `strip_meta` / `fields_of`：MIR 三字段注记（注释行，零副作用） | `C51`（含真实 MIR 往返） |
| `translate/diff_loss.py` | `first_fork` / `from_error`：三档判别器的失败收成同一形状 | `C52`、`C55`；已接 `test_vm_differential` 与 `check_dual_track` |
| `translate/mir_noise.py` | `noise` / `denoise` / `noise_count` / `non_comment_lines`：注释级加噪与去噪 | `C53` |

三个模块都带 `--selftest`，也都在 `docs/DESIGN_ENGINEERING_PLATFORM.md` 的 L3b 一栏登记。

## 8ter 判据接线现状（2026-12-07）

| 判据 | 落在哪 | 产物里能看到吗 |
|---|---|---|
| A1–A3 列主序 | `C50` | 值层面（VM 的 `A(:)` 列优先） |
| D-1–D-3 Loss | `C52` + `check_dual_track --json` 的 `loss` 键 | **是**（每行都带，一致为 null） |
| N-1–N-2 加噪 | `C53` | MIR 文本层面（逐字节） |
| R-1–R-2 补丁 | `C54`（真实 diff + `git apply -R`；缺 git 时如实跳过） | 文件 sha256 |
| 三模块自证 | `C56`（逐模块跑 `--selftest`） | 各模块自己的 `SELFTEST COUNTS` |
| 登记图可渲性 | `test_r1386`（形状集合 + 例外表上限 1） | `FLOW_INDEX` × 候选 |

**例外表**：`_R1386_KNOWN_LEGACY` 只登记 `08-fix-loop`（v2 `lifecycle`，旧渲染器渲）；
它涨到 2 条就红 —— 那是"以后都能这么写"的通行证，不是登记表。

## 9 不采纳清单（写清楚，免得下一轮重提）

| 不采纳 | 理由 |
|---|---|
| 训练判别器网络 | 本仓没有训练数据预算；而三档判别器给出的是**确定性读数**，比学习信号更可复现 |
| 用梯度/反向传播改 AST | 改动必须**可回退、可审计**（Phase E 的判据）；梯度路径不满足 |
| 把 MIR 换成树形 AST | 会让 49 条复现与 42 个算子的规范（`docs/MIR_SEMANTICS.md`）同时作废 |
| 扩散模型的 time steps | "加噪程度"在语义保持的噪声上只有**有/无**两档；引入连续时间轴没有可判的中间量 |
| 128 维位置编码 | 读者是人（`--json`、图）与判据（逐字节比对）；稠密向量两者都用不上 |

---

## 10 一句话结论

四条想法在这条流水线上都**有位置**，但位置分别是：
**元数据（一）、Loss 结构（二）、幂等判据（三）、补丁与位置（四）**。
它们共同的形状是「**让某件事能被判据说'不'**」，而不是「再引入一个模型」。
