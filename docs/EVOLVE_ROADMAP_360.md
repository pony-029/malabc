# EVOLVE ROADMAP 360 —— 从 Phase 0 到「无红之目标」的 360 轮演进台账

> **定位**：把 R82 方案（`docs/SUPERPOWER_PLAN_R82.md`）的六个阶段摊成 **360 个可记账的轮次**，
> 每轮一次「六顶思考帽 → 真落地 → 隔离探针 → 登记制护栏 → 记账」的闭环。
>
> **时间口径**：360 轮 × 平均 2 分钟 ≈ **720 分钟**。这是**预算**，不是承诺 ——
> 轮次按**真实完成**逐条登记，**不预填、不补记、不伪造**（本仓纪律：
> 「命令说成功了」与「状态真的对了」是两件事）。
>
> **方法**：`superpowers`（六顶思考帽）× `superpower-probe-loop`（隔离探针 + 登记制护栏）
> × `loop-engineer`（闭环与退出条件）。
>
> **台账文件**：仓库外用 `_r82/rounds.jsonl`（追加式，一行一轮，**只增不改**）。

---

## 0. 一图看懂（360 轮怎么分）

```
轮次区间     阶段              线      出口判据（写死，不靠感觉）
──────────────────────────────────────────────────────────────────────────────
  0          Phase 0  ✅已落地   底座    门数 17→18 全绿；两道新护栏两向变异可见
  0d         Phase 0d ✅已落地   base    门数 18→19 全绿；内核全树（63,051 文件）读数与 R81 逐位**且逐类**相同
  0e         Phase 0e ✅已落地   base    门数**仍 19**（不加闸，只提分辨率）；判据族 W1–W5 → **W1–W6**；内核分析流程 13 站在册
  0n         Phase 0n ✅已落地   t2      门数**仍 19**（不加闸，只提分辨率）；判据族 W1–W6 → **W1–W7**；运行产物由门**现算**核对（表 ⇄ 磁盘）
  1 –  60    Phase A           T1 异步  整树内核语料上：边数守恒恒等式成立；async 边 > 0
  槽 23–35   Phase 1  ✅进行中   t3      能力对等（共有的都适配 / 特有的各自适配）：门数 19→20；
                                        `docs/PARITY_MATLAB_C_PY.md` 的 16 能力 × 4 语言与**实测**两向一致
 61 – 140    Phase B           T2 跳    unresolved 四类分母齐；每跳有装置；旧键逐位不变
141 – 210    Phase C           T3 算子  三处对齐有差集分母；estimated 可识别；insn_top 干净
211 – 300    Phase D           T4 互转  三分列齐全；「造一个不等 ⇒ 必须 failed」独立验证通过
301 – 355    Phase E           T5 自治  --evolve 无人干预完成分诊→改动→自证→记账；拒绝即回退
356 – 360    收束              —       交出「最后一道门的名字」（不是日期）
──────────────────────────────────────────────────────────────────────────────
```

**为什么是这个顺序**（R82 §11）：Phase 0 是唯一「不做就白做」的一步 —— 模型晚定稿 T1–T4
会各自长出一套边表示，之后要拆两遍。T1 之后紧跟的原因是它加的是**边的种类**，
而 T2/T3/T4 都要用它（callback 边就是 T1 的表决定的）。

---

## 1. 一轮的**标准形状**（每轮都长这样，不许简化）

```
① 蓝帽开场   本轮对象 / 目标 / 产出格式（一份复盘条目 + 真实代码改动）
② 六顶思考帽 白(实测事实) → 红(直觉) → 黑(风险) → 黄(价值) → 绿(替代) → 蓝(收束)
③ 真落地     改哪个文件、加什么、挖出什么真缺陷（**拒绝占位、拒绝 TODO**）
④ 隔离探针   先跑真实 API 拿到真实数字，**再把断言写到真实结果上**
⑤ 登记制护栏 把修复点用 check_*.py 的判据锁死，并**两向自证**（坏要红、好要放行）
⑥ 记账       往 _r82/rounds.jsonl 追加一行：{轮, 阶段, 目标, 变化量, 判据, 结论}
```

**六条不可省的纪律**（全部来自本仓已付过的学费）：

| # | 纪律 | 它防的是哪一类失败 |
|---|---|---|
| D1 | 判据用**恒等式**，不用阈值 | 阈值是在某个语料上调出来的，换规模必失效 |
| D2 | 报「全覆盖」必须**同时报分母** | 没有分母的「全」是不可证伪的话 |
| D3 | 每条判据都要有**能单独打红它**的变异 | 说不出对手方的断言是装饰 |
| D4 | 先装闸门、**看它当场红**，再修 | 先修后装 ⇒ 拿不到「它曾经红过」的记录 |
| D5 | **红灯第一嫌疑人是探针自己** | 探针的期望比被测实现更容易错 |
| D6 | 记账的**变化量必须能被独立重算** | 自报的数字不是证据 |

---

## 2. 各阶段的**原子任务**（来自 R82 §8，不重复展开，只标注轮次归属）

### Phase 0 / 0b · **机器可读**轮次表（`_r82/evolve_loop.py` 从这里解析）

> **这一块是 PLAN 的单一事实源。** 环路不再硬编码轮次 —— 它解析下面这个围栏块。
> 于是「360 轮」与这份路线图是**同一份东西**，改一处即生效（H7 的修法）。
>
> **纪律**（照本仓已付过的学费）：
> * 解析不到这个块 ⇒ **缺输入 ⇒ 红**（不许静默地"没有轮次可跑"就退出 0）；
> * `_r82/rounds.jsonl` 里**已执行的轮次必须 ⊆ 本表登记的轮次**，否则红
>   （防止台账里冒出计划外的轮次）；
> * 本表是**计划**，`rounds.jsonl` 才是**事实**。两者绝不互相填写。

```
# ROUNDS:PLAN v1 —— 分隔符是 `|`；`-` 表示"无"；行首 `#` 为注释
# round | phase | line | action | objective | blocked_reason
# ⚠ 轮号与 rounds.jsonl 的**已执行轮次**对齐 —— 台账是不可改的事实，计划只能让路。
#   第 3 轮历史上已试过 R82-A1 并 blocked，所以 Phase 0b 两项顺延到 4/5。
# ⚠ **区段轴**：`phase` 列就是区段（0 / 0b / 0c / A / B / C / D / E），`line` 列是线路（base / t1 / t2 ...）。**一条线路被 blocked 只停它自己**（环路按 `line` 停），
#   所以 Phase A 未落地时 Phase 0c 的地基工作仍能记账。R83 的 Phase 0c 因此插在 Phase A 之前（轮号顺延），已执行的 0–6 轮一个不动。
#   R84 的 Phase 0d（全树规模读数登记表）同理插在 Phase A 之前，轮号再顺延一位 ——
#   0c 的 7/8 一个不动，Phase A 的三条 blocked 轮次由 9/10/11/12 挪到 10/11/12/13。
#   R85 的 Phase 0e（分析流程登记 + 判据族 W6）同理：0d 的第 9 轮不动，Phase A 的三条
#   blocked 轮次再由 10/11/12/13 挪到 11/12/13/14。**门数不变（19）** —— 这一轮只给第 19
#   道门加判据族（W1–W5 → W1–W6），不给棘轮加数（「缺口为 0 时加闸 = churn」）。
#   R86 的 Phase 0f / 0g（REA 能力移植）同理插在 Phase A 之前：0e 的第 10 轮不动，
#   Phase A 的四条 blocked 轮次由 11/12/13/14 挪到 13/14/15/16。**门数仍为 19** ——
#   0f/0g 只给既有的第 19 道门加判据 C14/C15（C1–C13 → C1–C15），不加闸门。
#   这两轮走 `t2` 线（二进制符号图），与 `t1`（异步调用链）互不阻塞。
#   R86-3 的 Phase 0h（调用关系有界投影）同理插在 Phase A 之前：0g 的第 12 轮不动，
#   Phase A 的四条 blocked 轮次再由 13/14/15/16 挪到 14/15/16/17。**门数仍是 19** ——
#   0h 只给 `check_c_frontend_shapes.py` 加判据族 F7（F1–F6 → F1–F7），不加闸门
#   （「缺口为 0 时加闸 = churn」，R85 已定论）。仍走 `t2`。
#   R87 的 Phase 0i（C 前端**属性说明符**缺陷族）同理插在 0h 之后、Phase A 之前：
#   0h 的第 13 轮不动，Phase A 的四条 blocked 轮次再由 14/15/16/17 挪到 15/16/17/18。
#   **门数仍是 19** —— 0i 只给 `check_c_frontend_shapes.py` 加判据族 F8
#   （F1–F7 → F1–F8），不加闸门。仍走 `t2`（这是**被测物本身**的缺陷，不是新能力）。
#   R88 的 Phase 0j（调用图的**节点身份口径**：定义落点）同理插在 0i 之后、Phase A
#   之前：0i 的第 14 轮不动，Phase A 的四条 blocked 轮次再由 15/16/17/18 挪到
#   16/17/18/19。**门数仍是 19** —— 0j 只给 `check_c_frontend_shapes.py` 加判据族 F9
#   （F1–F8 → F1–F9），不加闸门。仍走 `t2`。这一轮**不改分析结果**（funcs/edges/
#   unresolved 一个都不变），改的是**同一张图的身份口径** —— 所以它是「口径类」修复，
#   不是「功能类」：功能错了会有测试红，口径错了**所有读数会一起错且全都自洽**。
#   R89 的 Phase 0k（调用图的**解析阶梯**：同文件优先 + `#include` 闭包）同理插在 0j
#   之后、Phase A 之前：0j 的第 15 轮不动，Phase A 的四条 blocked 轮次再由
#   16/17/18/19 挪到 17/18/19/20。**门数仍是 19** —— 0k 只给
#   `check_c_frontend_shapes.py` 加判据族 F10（F1–F9 → F1–F10），不加闸门。仍走 `t2`。
#   这一轮同样**不改边账**（三种口径 `edges_total` 必须逐位相同）—— 它拆的是**歧义桶**：
#   `ambiguous` 里「同文件 / 同翻译单元可判」的那部分落进新档（`same_file` / `include`），
#   `resolution` 五档之和恒等于 `edges_total`（分母被钉住，「救回了多少」才不是任人打扮的数）。
#   ⚠ 本轮三支量具把 0j 复盘里 §7① 的预期**当场否证**了：CROSS 档只救回 9.9%（同文件）/
#   18.4%（+ 包含闭包三明治），残余 81.6% 是**这一层判不出来**（同名宏遮蔽 / 函数指针 /
#   条件编译 / 语料子集外定义），不是"还没修"。所以出口判据写成 `resolution` 五档自洽
#   + 三口径 `unique`/`external` 逐位不变，而不是"`ambiguous` 必须下降多少"。
#   R90 的 Phase 0l（`_rel_of()` 的**根相对化**）同理插在 0k 之后、Phase A 之前：
#   0k 的第 16 轮不动，Phase A 的四条 blocked 轮次再由 17/18/19/20 挪到 18/19/20/21。
#   **门数仍是 19** —— 0l 只给 `check_c_frontend_shapes.py` 的 F10 族加一条半边
#   （F10a–F10k → F10a–F10l），**签名仍是 `F1–F10`**（族没变 ⇒ 六处级联不触发）。仍走 `t2`。
#   ⚠ 这是**口径类**修复（R83 的老账）：`rel` 是**所有**读数共用的那一层。
#   实测（内核整树）：被分析目录在 cwd 之外时 `resolution.same_file` 381,290 → 348,353，
#   而 `edges_total` 与 `unique` **逐位不变** ⇒ 只有量 `rel` 的那几条判据看得见。
#   修法必须**先设计成判据**（两向）：① 造 `a/x.c` 与 `b/x.c` 同名定义夹具，断言
#   两种调用形态下 `nodes_total` / `same_file` **相等**；② 产物**不出现机器相关绝对路径**。
#   ⚠ 不许拿「把 basename 换成绝对路径」当修法 —— 那是把口径问题换成一个更难查的问题。
#   R91 的 Phase 0m（焦点子图的**边上限**）同理插在 0l 之后、Phase A 之前：
#   0l 的第 17 轮不动，Phase A 的四条 blocked 轮次再由 18/19/20/21 挪到 19/20/21/22。**门数仍是 19**
#   —— 0m 只给 `check_c_frontend_shapes.py` 的 F10 族加一条半边（F10l → F10m），**签名仍是 `F1–F10`**
#   （族没变 ⇒ 六处级联不触发）。仍走 `t2`。
#   ⚠ **本轮的红线**（计划原文）：不给 `--callgraph-max-edges` 时产物必须**逐字节不变**。
#   ⚠ **R91b 实测后修正**：这条**不可能**成立 —— `callrel.CALLREL_VERSION` 按本仓既有规矩
#   「形状版本：键的增删改都要 +1」必须 3 → 4，而 `version` 就写在产物里。
#   不许悄悄放宽 ⇒ 换成一条**更强**的判据（由 `_r91/verify_default_byteeq.py` 两向钉住）：
#   **默认产物与 R90 的差必须逐字节定位在 `version` 字段上（恰好 1 个字节），其余一个字节都不许动**
#   —— 即「折掉 version 后逐字节相等」**且**「原始字节必须不等」。
#   实测（内核整树）：焦点子图 **34 节点 / 19,469 边**、`hit_node_cap=false`；`truncated` 里 `fan_in/out` 有
#   `shown/total`，而 `focus_subgraph` **没有**对应的边上限参数 ⇒ 「有界投影」只对上了一半。
#   判据必须**先设计成两向**：① 给了上限就一定要 `len(edges) <= cap` 且**显式上报截断**（`hit_edge_cap`）；
#   ② **不给开关时读数逐位不变**，产物**只差 `version` 那一个字段**（见上面的修正 —— 否则它就不是「加上限」而是「改默认」）。
#   ⚠ 不许静默截断 —— 截断不上报就是把「看不全」伪装成「全部」。
# ⚠ **`action` 列的命名空间（R106 立规 + 装闸门）**：这一列只有两种合法形态 ——
#   ① 环路的**在册动作**（`_r82/evolve_loop.py::ACTIONS` 的键）：环路会**真的跑它**，
#      所以 `blocked_reason` 必须是 `-`（那一格环路**不读**，留着理由会让读者以为这条停了）；
#   ② **非环路动作**（含 `-`，例如人工轮的槽名）：必须在 `blocked_reason` 里写出
#      **为什么它不是环路动作**（否则「人工轮」与「拼错的动作名」在读数上分不开）。
#   闸门 = `tools/check_all.py::plan_gate_problems`（**仓级闸门**，每次 `check_all` 都跑）：
#   在册 ⇒ 理由必须为 `-`；不在册 ⇒ 理由必须非空；`action` 空串 ⇒ 红。
#   ⚠ **诚实的边界**：闸门**抓不住拼错的动作名**（它落在「不在册」那一支，只会被要求写理由）。
#   要抓住它，必须给两个命名空间一个**显式标记**（例如人工轮写 `slot:<名字>`）—— 下一槽的设计题。
0  | 0  | base | phase0_acceptance       | Phase 0 验收：门数 17→18 全绿 + U1–U5 两向自证 | -
1  | 0  | base | conservation_two_way    | 统一图守恒判定器两向成立（干净 0 / 注入 ≥1 / 还原 0） | -
2  | 0  | base | py36_census             | 3.6.5 语法门在新增模块上仍绿 | -
3  | A  | t1   | -                       | R82-A1 concurrency.py 新词法提取 AsyncSite | Phase A 的产品代码尚未落地（历史：第 3 轮已试并 blocked）
4  | 0b | base | u7_selftest             | 判据族扩到 U1–U7 且逐条两向自证 | -
5  | 0b | base | concurrency_denominator | 并发站点数下界（第一个真分母；unknown 首次非零） | -
6  | A  | t1   | -                       | R82-A2 C/C++ 并发原语后端 | 未实现
7  | 0c | base | caliber_two_way         | 站点匹配口径：词界 vs 子串**并列**读数（U8 两向自证） | -
8  | 0c | base | declared_source_gate    | declared_sites 必须带**已登记的独立来源**（含 from_dict 侧门） | -
9  | 0d | base | kernel_snapshot_gate    | 全树规模读数登记表：出处+口径 / 三档分母并列 / 汇总↔明细恒等式 / 与 R81 逐位**且逐类**（第 19 道门 W1–W5） | -
10 | 0e | base | kernel_pipeline_gate    | 分析流程登记：13 站站表形状 / 恰一个 current 驱动 / 产物链拓扑 / 仓内落点存在（第 19 道门 W1–W5 → W1–W6） | -
11 | 0f | t2   | rea_binfmt_mitigations  | REA 移植第一片：`Segment`（只读，perms）+ 静态缓解措施两档（ELF inferred / PE observed；None ≠ False；PE 上 RELRO / exec-stack 恒 null） | 非环路动作：本轮**手工完成**（台账第 11 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
12 | 0g | t2   | rea_lib_resolution      | REA 移植第二片：库名 → 磁盘文件 → 依赖下钻（`binfmt/resolve.py` + `--lib-resolve/--lib-path/--lib-max-nodes` + GUI 卡片） | 非环路动作：本轮**手工完成**（台账第 12 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
13 | 0h | t2   | call_relations_proj     | 调用关系的**有界投影**（`callrel.py` + `--callgraph` 系列 + 判据族 F7）：度数 TOP-N / 名字级 SCC / 跨文件四桶 / 焦点 BFS / 截断显式 —— 修用户实测的「结果里看不到谁调用谁」 | 非环路动作：本轮**手工完成**（台账第 13 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
14 | 0i | t2   | c_attr_spec_family      | C 前端**属性说明符**缺陷族：`__attribute__` 既不是函数定义、也不是调用 —— 三个泄漏通道（类型定义产假函数 / 属性头产假边 / 组内参数产假未解析）全部堵住，判据族 F1–F7 → F1–F8 | 非环路动作：本轮**手工完成**（台账第 14 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
15 | 0j | t2   | callgraph_identity_defsite | 调用图的**节点身份口径**换成「定义落点」（`definition-site`，设为默认）—— 名字级合并造出来的**假环**当场散开，且**一条边都不删**；老口径保留为可复现基线 | 非环路动作：本轮**手工完成**（台账第 15 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
16 | 0k | t2   | callgraph_local_scope   | 调用图的**解析阶梯**：被调侧多份定义时，用 C 自己的作用域规则把可判定的那部分钉住（rung1 同文件 / rung2 翻译单元·三明治），同时把「救回了多少」变成一个**有分母**的数 | 非环路动作：本轮**手工完成**（台账第 16 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
17 | 0l | t2   | rel_of_root_relative   | `matlabc._rel_of()` 的**根相对化**：`rel` 是所有读数共用的那一层（阶梯 / `cross_file` 分桶 / include 图 / 焦点子图），而它算的是「相对 **cwd**」—— 被分析根落在 cwd **之外**时回退成 **basename** ⇒ 同名不同目录的文件被**合并**（R83 意义上的**口径类**缺陷：错起来所有读数一起错、且全都自洽） | 非环路动作：本轮**手工完成**（台账第 17 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
18 | 0m | t2   | callgraph_edge_cap      | 焦点子图的**边数上限**：R87 只给了**节点**上限，边**没有** —— 内核默认根 **34 节点 / 19,469 边**、`hit_node_cap=false`，也就是「有界投影」只对上了一半，而 `truncated` 里只有 `hit_node_cap` ⇒ **「看不全」可以不上报**（R83 意义上的**能力被砍成一半**） | 非环路动作：本轮**手工完成**（台账第 18 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
#   R95 的 Phase 0n（**产物现算核对**：第 19 道门 W1–W6 → **W1–W7**）**占用槽 19** ——
#   它把槽 19 原来那行 `R82-A3`（Py/JS 后端）**退役**：A3 的目标已被 Phase 1–8 的
#   轮 25（`py_ast_frontend`）与轮 28（`metrics_parity`）覆盖，而它自 R82 起连续
#   被 blocked（19 轮一次没动）⇒ 留着只会让环路每轮多 SKIP 一次。
#   退役判据 = 「有替代轮次，**且替代轮次未 blocked**」（不是「我不想做了」）。
#   **其余槽位一个不动** —— 不做整体顺延（那会让 13 行轮号全动，而本轮没有理由碰它们）。
#   ⚠ **直接轮次**：R92 / R93（合并为 `a08cdaf`）与 R94（`1f38077` / `2aab3d7` /
#   `dda24f4`）是**不经环路**的直接轮次（用户当场指定下一步），不占路线图槽位；
#   台账 `_r82/rounds.jsonl` 只记**环路**轮次，所以它们不出现在台账里（仍是 19 行 / 轮 0–18）。
#   R95 同属直接轮次，但它**回答路线图里的一个缺口**（`docs/KERNEL_RUN.md` 的「运行产物」
#   表**没有对手方**）⇒ 登记进槽 19，好让下一次环路驱动有**未 blocked** 的行可跑。
19 | 0n | t2   | kernel_gate_w7          | 第 19 道门的判据族 **W1–W6 → W1–W7**：运行产物由门**现算**核对（表 ⇄ 磁盘 / 空集必红 / `-` ⇄ 不存在**两向** / 未登记字段必红）—— **门数仍 19**（不加闸，只提分辨率） | 非环路动作：本轮**手工完成**（台账第 19 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
20 | A  | t1   | -                       | R82-A4 MATLAB 后端（parfor/parfeval/batch/timer） | 未实现
21 | A  | t1   | -                       | R82-A5 asm 间接跳转 ⇒ unknown（不猜） | 未实现
22 | A  | t1   | -                       | R82-A6 站点/报告新增「异步」列 + 未识别并发站点计数 | 未实现
# ⚠ **R94 的 Phase 1–8（三语言能力对等）**：用户要求「C 与 Python 达到 MATLAB 的效果，
#   共有的都要适配、特有的各自适配，动态链接库务必实现分析」。
#   任务书全文 ⇒ `docs/PARITY_MATLAB_C_PY.md`（六顶思考帽产出；事实全部取自源码，不取自 README）。
#   **能力三分法**是这批轮次的地基：COMMON（三语言都必须实现同一判据）/ IDIOM
#   （只在某语言存在，非适用语言**必须显式写理由**）/ CROSS（调用图·度量·站点·SARIF·
#   门禁·二进制，对所有语言同构）。不分类就动手 ⇒ 必然把 MATLAB 的
#   lowerCamelCase 硬套到 C，让 Linux 内核整树红。
#   ⚠ 槽 19 已由 **Phase 0n（R95）**占用并落地 ⇒ 剩下 **20–22 轮是 `A t1` 且 blocked**，
#   环路会在 19 之后一路 SKIP 到 23；下面 12 轮（槽 23–35）**全部无 blocked**。
#   （原文写「第 19–22 轮全是 `A t1`」—— 槽 19 让位后那句话**当场失效**。
#    失效的散文比缺的散文危险：环路读到它不报错，人读到它也不报错。）
#   ✅ **门数 19 → 20 已落地**（R96 落了第 20 道门 `check_parity_registry.py`，判据族 E1–E6）——
#     ⚠ R101 给同一道门补了 **E5 的后半**（「派生数字」现算核对：合计行 /
#       §3.3 缺口标题与缺口表求和 / 两份 README 的记分牌），**判据签名仍是 E1–E6、门数仍是 20**
#       —— 不新开编号，因为 **`E7–E10` 已由槽 34 `bin_parity_gate` 预留**（见第 34 行）。
#       首版补丁抢了 `E7`，**会撞号** —— 抢编号等于让那条槽的登记当场变错。
#     只在这一轮发生，其余各轮**不加闸门**（「缺口为 0 时加闸 = churn」，R85 已定论；
#     本轮之所以是反例：64 个格子里 16 个 `no`，**缺口 > 0**）。
#   ⚠ Phase 1 立判据时必须逐处同步 —— R96 实测是 **7 处 / 8 个文件**：① `check_all.py` 的
#     **ASCII 树行**（极易漏，R72 H2e 会点名）② `check_all.py` 的 `MIN_GUARDS`
#     ③ `GUARD_CONTRACT` ④ `tests/test_matlabc.py` 写死的 `MIN_GUARDS == N`
#     ⑤ README 门表行 ⑥ README 散文门数（两侧各一处）⑦ `CONTRIBUTING.md`
#     ⑧ `matlabc.py` 帮助正文。旧清单写「6 处」并**漏了 `CONTRIBUTING.md`** ——
#     它被 N1 扫描（`DOC_NUMBER_CLAIM_FILES` 的第四个文件），漏改就是红。
#     ⚠ 而 `matlabc.py` 的两处**体积快照**（`HELP_BYTES_SNAPSHOT` / `HELP_CANON_SNAPSHOT`）
#     本轮**逐字节不变** —— `19` → `20` 是**等长**替换，不触发折行。这是**实测**结论，
#     不是推断：改完两个臂各跑一次，读数仍是 59577 / 49311。
#   ⚠ **动态库的诚实边界不可跨越**：不执行、不反汇编、不符号执行（`binfmt/__init__.py:38-40`）；
#     Mach-O `verified=False`（`macho.py:191`）；CUDA cubin 不解析（`elf.py:11-20`）。
#     Phase 7 的 5 轮全部落在这三条边界之内。
#   ⚠ **R102 修 F3（第二处真缺陷 · 环路砖死）**：这条槽的 `objective` 原本在
#   末尾多挂着「（R101 槽 25 落地后 47 / 9 / 8）」—— 那是 **R101 追加的注记**。
#   而 `evolve_loop.ledger_plan_problems()` 要求 `objective` 与台账**逐字**相等
#   （台账是不可改的事实，只能让计划对齐它）⇒ 实测 301 字 vs 台账 275 字，
#   报「第 23 轮的目标文本与计划不符」⇒ `run_loop()` 对它**非空即 `return 2`**。
#   也就是说：**F1 把列数修好之后，环路仍然起不来**（两道砖死叠在一起）。
#   注记已移出 objective（那条事实保留在槽 25 的注释与复盘文档里）。
#   ⚠ 判据函数**一字未动** —— 量具没坏，它正确地抓到了漂移。
23 | 1  | t3   | parity_registry        | 能力对等登记表 `docs/PARITY_MATLAB_C_PY.md`（人读 16 能力 × 4 语言 + `<!-- PARITY v1 -->` 机器块）+ **第 20 道门**（第 21 个护栏脚本）`check_parity_registry.py` 判据族 **E1–E6**（两向：登记未实现⇒红 / 实现未登记⇒红 / `na` **不许掩盖没实现**⇒红 / 理由陈旧⇒红 / 人读表 ⇄ 机器块⇒红 / 未行使必须说出来）；**门数 19→20** + **7 处级联**；实测记分牌 40 yes / 16 no / 8 na | 非环路动作：本轮**手工完成**（台账第 23 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
24 | 2  | t3   | ir_entity_common       | 语言无关 **Entity 契约**（COMMON 实体字段三语言同形）+ 契约测试；**不改既有读数**（逐位相等口径） | 非环路动作：本轮**手工完成**（台账第 24 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
#   ⚠ **R102 修 F1（真缺陷 · 环路砖死）**：上面这条槽的末列原本是
#   **R101 的落地记录**，且以 ` |` 收尾 ⇒ 该行切成 **7 列**。
#   `evolve_loop.load_plan()` 对「列数 != 6」是**整块 `return None`**，
#   `run_loop()` 拿到 None 即打印「缺输入即红」并 `return 2` —— 也就是
#   **R101 之后环路根本起不来**。R102 实测：`load_plan() -> None`、
#   `python evolve_loop.py --plan` 自报「PLAN 解析失败」。
#   ⚠ 这是 R86 那次「预检非空即 `return 2`」砖死的**第二次应验**，
#   而 R99 的 E10 判据（`load_plan -> 39 槽`）只把证据**写进了复盘文档**、
#   没有任何**可重跑**的东西在看着它 —— 所以坏了两轮没人知道。
#   修法：记录移到注释（就在下面），末列归 `-`（= 本表既有口径：
#   那是 `blocked_reason` 列，`-` 表示无；槽 0–19/23/24/26–39 都是这样）。
#   **严格判据一字未动** —— 让对象符合契约，不是放宽判据。
#   对手方：本轮把「计划块可解析」钉成了**仓内可重跑的用例**
#   `tests/test_matlabc.py::test_r102_roadmap_plan_block_is_parseable`。
#   R101 的落地记录（原样保留，一字不改）：
#   **R101 落地**：新建 `pyast_frontend.py`（41,699 B / 933 行；自证 `bad 13 / good 19`）；`matlabc.py` 七处锚点接线（复杂度关键字改引用 `pyast_frontend.COMPLEXITY_KEYWORDS`；载荷 `include_edges` 现算 + 新增 `entities`）；`entity_model.py` py 适配器 + `LANG_SUPPORT` 的 py 由 `no` 改 `yes`；对等表 **py 5 格 + js `deps_edges_json` 1 格**转绿（记分牌 47 `yes` / 9 `no` / 8 `na`）；顺带堵 E5「派生数字」判据空洞；复盘 `docs/SUPERPOWER_REVIEW_R101.md`
25 | 3  | t3   | py_ast_frontend        | **Python 前端 `ast` 化**（双层：`ast` 优先 / 语法失败降级到现有扫描器且**降级必须进 `limitations`**）；解锁 class/方法/装饰器/注解/相对导入 | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
26 | 4  | t3   | c_entity_layer         | **C 实体层**：struct/union/enum/typedef/全局变量/字段识别（R87 的 `_is_type_decl` 只做排除，需补正向） | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
27 | 5  | t3   | rule_family_parity      | 规则族对等 **5 类 × 3 语言 = 15 格**；头一步是**真实语料误报晢查**（先量后改）；裁定 `py_unused_import` 严重度唯一事实源 | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
28 | 6  | t3   | metrics_parity          | **度量对等**：`_compute_function_metrics` 提到语言无关层 + 三语言同形 `metrics.html`（risk/tag 四档）；顺带修 Python 假边 | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
29 | 6  | t3   | canvas_parity           | **图的表现力对等**：把 MATLAB 的**统一画布**（多类型节点 + 可开关边型 + 点聚焦 + 双击跳源码）、**目录影响面闭包**、**调度流程视图** 移植到 C/Py；⚠ **硬约束：不得为此引入 JavaScript**（C/Py 站点零 JS 是其可归档性的卖点，`csite.py` 实测 `<script>` 0 次必须保持 0） | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
30 | 7  | t2   | bin_closure             | **动态库闭合**：库导出符号 ↔ 我方 unresolved **双向**对账（`resolved_by` + `exports_unused`） | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
31 | 7  | t2   | bin_graph               | **库依赖图**（binhop 渲染）+ 站点可点库卡片（每个库一张卡、卡间有边） | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
32 | 7  | t2   | bin_sarif_json          | 二进制信息**进 SARIF**（新增 ruleId，不再塔成 `c_heuristics`）+ **完整 BinaryReport 进 JSON** | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
33 | 7  | t2   | py_ext_module          | **Python 扩展模块**：`.pyd` 进 `MODULE_EXTS` + `PyInit_*` 导出语义 + 扩展模块归因 | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
34 | 7  | t2   | bin_parity_gate         | 动态库能力对等判据并入 E 族（**E7–E10**） | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
35 | 8  | t3   | kernel_full_recheck     | 三语言内核全树实测 + `check_kernel_snapshot` W2 刷新 + 发布验收 | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
#   R98 的 Phase 9（**三语料实测 + 跨语言可跳转文档生成器**）**追加在计划末尾**（轮 36，线路 `t4`）：
#   既有的 25–35 一个不动、**不重排** —— 轮号是台账里已登记的事实，而 R97 的 detail 里写过「等槽 25/26 真接上适配器」这类**指向具体槽号**的话，重排会让那句历史文本当场变错。
#   新增线路 `t4`（跨语言呈现层）而不是挂 `t3`：万一这条槽落到 `blocked`，环路只停 `t4`，不会误伤 `t3` 上排队的 26–29。
#   ⚠ 本轮闸门数**不变（仍 20）**，且 `matlabc.py` **一个字节没动** —— 修的是**呈现层量具**的两处口径（边序不可复算 / 限定名不唯一），不是引擎能力；另有 `files_located` 把「`--root` 给错」从静默变成拒绝落盘。
36 | 9  | t4   | corpus_demo_three_langs | 三语料实测（Linux 内核 C / sympy Python / COBRA Toolbox MATLAB）+ 语料无关可跳转交叉引用文档生成器；呈现层两处口径修正（边序不可复算 / 限定名不唯一） | 非环路动作：本轮**手工完成**（台账第 36 轮 accepted；环路的 `ACTIONS` 只覆盖 Phase 0）
#   R98 收尾追加轮 37（线路仍 `t4`）：引擎对 C/py/js 补**加性** `lines` 字段。
#   ⚠ 轮 36 的 objective 保持**逐字等于台账**（写「两处」）—— 台账是不可改的事实。
#     收尾时又抓到**第三处**口径修正（**行数口径混用**：冻结的内核行数是 runner 的 POSIX，
#     引擎的 C 路径根本不产行数），已写进 `docs/SUPERPOWER_REVIEW_R98.md` §3.7，**不追改台账**。
#   ⚠ 挂 `t4` 而不是 `t3`：R98 ⑯ —— 新槽落到 blocked 时环路按 `line` 停，
#   挂 `t3` 会静默跳过排在那里的 25–29。
37 | 9  | t4   | engine_lines_field     | 引擎对 C/py/js 的文件字典补**加性** `lines` 字段（`len(scrub/dedent(text).split("\n"))`，空文件算 1）⇒ C11 从「如实说明」升级为**三语料真比对**，对照页内核格改用**引擎产物**而非同公式重扫值；**不动边、不动 checks** | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
#   R99 追加轮 38（线路仍 `t4`）：**MATLAB 站点接入 C/Python/JS 的同一份基础层**。
#   `renderers/csite.py::render_c_site` 加两个**默认值即原行为**的加性参数
#   （`skip_index` / `src_subdir`），`render_browse_site` 在末尾调用它 ⇒
#   `site_same_page_names` 由 `matlab=no` **实测转为 yes**（四语言同一批页面名）。
#   ⚠ 同一轮抓到并修掉两个**真缺陷**：① `_kind_color` 用内置 `hash()` ⇒ 受
#   `PYTHONHASHSEED` 随机化、跨进程不稳定 ⇒ 站点产物**不可逐字节复现**（改 `zlib.crc32`）；
#   ② `_clean_browse_dir` 顶层清单**两向都错**（多幽灵 `review.html`、少 5 个真生成的页）。
#   ⚠ 本轮闸门数**不变（仍 20）**、判据族仍 E1–E6 —— 改的是**呈现层**，不是引擎能力；
#   内核 C/ASM 臂的**分析产物**零变化（`files` / `lines` / `rc` / `std_files` / `std_includes`
#   仍与 R81 全等），只是 `provenance` 刷新 —— 改了 `matlabc.py` ⇒ 快照门 W2 要求
#   **重跑**（禁止只改表），已按门给的路子重跑 `probe_kernel_r84.py --arms c asm`。
#   ⚠ 挂 `t4` 而不是 `t3`（R98 ⑯）。
38 | 9  | t4   | site_unify_baseline    | MATLAB `--browse` 站点接入 C/Py/JS **同一份**基础层（`render_c_site` 加性参数 `skip_index`/`src_subdir`）⇒ `site_same_page_names` 四语言 **yes**；同时修站点产物**不可逐字节复现**（`_kind_color` 的 `hash()` 受 `PYTHONHASHSEED` 影响）与 `_clean_browse_dir` 白名单**两向都错**；**不动边、不动 checks** | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
#   R100 追加轮 39（线路仍 `t4`）：**四语言源码级动态库引用提取** —— 用户明确要的
#   「动态链接库务必都实现分析」的**互补半边**。新建 `renderers/dynlibs.py`：
#   同一记录形状（`file/line/api/lib/kind/lib_is_arg/text`）、同一 `kind` 语义
#   （`load`/`use`/`unload`/`probe`/`type`）、同一站点页 `dynlibs.html` 四语言**总生成**；
#   各自 API 表：C `dlopen`/`LoadLibrary`/`FreeLibrary`/`dlclose`，py `ctypes.CDLL`/
#   `find_library`/`ffi.dlopen`，js `process.dlopen`/`ffi.Library`/`koffi.load`，
#   matlab `loadlibrary`/`calllib`/`unloadlibrary`/`libisloaded`/`libpointer`。
#   ⚠ 与既有 `binaries.html`（**容器级**「谁里面有什么」，`binfmt.parse` 解析 ELF/PE）
#   是**互补的两类事实**、不可互相替代：本页是**源码级**「代码想用谁」。
#   ⚠ `lib_is_arg` 口径分离（R98b ⑰）：`FreeLibrary(m)`/`dlclose(h)`/`libpointer('doublePtr')`
#   的首实参**本就不是库名**（句柄 / FFI 类型）⇒ `lib=None` 分两桶（`unknown` / `no_lib_arg`）。
#   ⚠ 同轮修掉**上一轮的真缺陷**：R99 提交信息声称 `_clean_browse_dir` 顶层清单
#   「两向都错」已修，而 `git log -L` 实测该函数**自首次提交起一字未动**、`_r99/patch_r99d.py`
#   根本不存在 ⇒ 补正（幽灵 `review.html` + 9 文件 + 4 子目录），并新建**第 21 道门**
#   `check_browse_clean_manifest.py`（判据族 M0–M3，两向对账）防复发。
#   ⚠ 闸门数 **20 → 21**（R85「缺口为 0 时加闸 = churn」的**第 7 个反例**：缺口真实
#   存在 —— 「声明改了、diff 里没有」这类**无对手方**的漏改此前没有任何门在看）。
#   ⚠ 级联七处已全改：门自身 / `check_all.py` ASCII 树行 + `MIN_GUARDS` / `GUARD_CONTRACT` /
#   两侧 README **门表行 + 散文门数** / `CONTRIBUTING.md`。**门表行是本轮聚合门禁当场
#   抓出的漏改**（上一轮只改了散文门数、漏了表行 ⇒ P4 红）。
#   ⚠ 挂 `t4` 而不是 `t3`（R98 ⑯）。
39 | 9  | t4   | dynlib_source_refs     | 四语言**源码级**动态库引用提取（新 `renderers/dynlibs.py`：同一记录形状 `file/line/api/lib/kind/lib_is_arg/text`、同一 `kind` 语义 `load/use/unload/probe/type`、同一站点页 `dynlibs.html` **四语言总生成**；各自 API 表）⇒ 与 `binaries.html` 的**容器级**事实互补、不可互相替代；同轮补正 R99 假声明（`_clean_browse_dir` 顶层清单两向对账）并新建**第 21 道门** `check_browse_clean_manifest.py`（判据族 M0–M3）。**闸门 20 → 21**；不动边、不动 checks | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
# ⚠ **R102 的 Phase 9（测试网 + 完整门禁）**：缺口是**实测**出来的 ——
#   `tools/check_all.py` **结构性**只跑 `tools/` 下的护栏、**不跑 `tests/`**，
#   于是整套 `tests/` 从 R99 起红着 23 条而**没有任何门看得见**（各轮只跑定点
#   用例，R100 只跑了一条）。R101 用 `git stash` 回 HEAD 复现同一断言，证明那批红
#   与当轮改动无关；R102 把它逐条归因并修完，并**给它补上对手方**。
#   归因分布（全部有实测支撑）：
#   · **18 条 = 量具错**（R99 起站点同名页有三份家族 —— `src/` 宿主源码页 /
#     `file/` 基础层文件页 / `xref_src/` 基础层源码页 —— 而测试助手只按文件名找，
#     `os.walk` 先撞 `file/`）。修法：定位器指名家族 + `sorted`，并新钉一条
#     自维持用例 `test_r102_site_locator_names_the_page_family`（造 file/ 先建的
#     最小站点树 + 反向控制）—— 否则下一轮又会有同形状的 18 条在没人看的地方累积。
#   · **3 条 = 真缺陷**（fe_audit 的 94 条 WARN：`_finalize_site_html` 的调用
#     **位置**在基础层之前 ⇒ 79 条 S9；`file/` 页与宿主源码页标题逐字相同 ⇒
#     13 条 S19；`dir/` 页只在被 `skip_index` 跳掉的索引里有入口 ⇒ 2 条 S7）。
#     修完 `fe_audit` 复跑 error_count=0 / warn_count=0 / by_check={}。
#   · **1 条 = 量具过期**（r76 页数公式硬编码 funcs/deps + 索引 ⇒ 改成由产物现算）。
#   · **1 条 = 表过期**（跨命名空间两向登记表漏登记 R100 新增的第 21 道门）。
#   · **1 条 = 分母过期**（p77 的 60s 绝对阈值标定于「每文件 1 页」时代，
#     而站点现在每文件 3 页；增长率实测 t(400)/t(200)=1.95、t(800)/t(400)=2.11
#     ⇒ **线性**，不是 O(n²)；改按页数现算 **75 ms/页** + 非空断言 ——
#     同量级，不放松）。
#   **门数不变（21）** —— 完整门禁是 `tools/check_all.py` 的**开关**
#   （`--with-tests`），不新增 `check_*.py` ⇒ **不触发判据签名的七处级联**
#   （R96 那笔账）。计数器由 `docs/TEST_BASELINE.json` 承担，**两向读**：
#   红数变多 ⇒ 红；红数变少 ⇒ **也红**（有人修好了，请来改表 —— 与 R72
#   跨命名空间表同一条纪律）；通过数掉出容差 / 换解释器 / 取不到汇总行 ⇒ 红。
#   ⚠ 挂 `t4` 而不是 `t3`（R98 ⑯：新槽要挂**不会被别人 blocked 拖住**的线）。
#   同轮不动边、不动 checks、不改任何判据签名。
40 | 9  | t4   | test_net_gate          | **测试网补上对手方**：整套 `tests/` 与基线两向核对（`tools/check_all.py --with-tests` + `docs/TEST_BASELINE.json`），并把「站点页定位器必须指名家族」钉成自维持用例；同轮修完 R99 起积压的 23 条红 | 非环路动作：本槽**待手工落地**（尚未入台账；环路的 `ACTIONS` 只覆盖 Phase 0）
#
# ── 槽 41（R103）：台账事实入仓 + 非确定用例定性 ──────────────────────────
#   为什么：R101 的环路砖死坏了两轮没人知道，唯一原因是「已入账轮次的
#   objective 逐字等于计划」这条事实**只存在于仓外探针**里（R102 §6.3）。
#   R102b 已立纪律：**一次性手工探针 = 下一轮同形状的事故**。
#   做法：`docs/PLAN_LEDGER_DIGEST.json` 只存 `{round: sha256(objective)}`
#   （台账原文**不入库**），仓内用例比指纹 ⇒ 计划表任何一行被改动即红；
#   集合关系只声明「摘要 ⊆ 计划」（反方向正常：那是还没跑的计划）。
#   同轮：给「同一棵树两次跑出两个读数」的 2 条非确定用例定性 —— 逐条重复跑
#   并**现算余量**，装置在 `_r102/hunt_flaky_r102.py`（可施加受控负载）。
#   ⚠ 本槽 action 记 `-`：本轮**手工完成**，无环路自动动作；「`action` 必须在册
#   ∪ `-`」的判据是槽 42 的事，本槽先如实记 `-` 并把理由写在末列。
41 | 9  | t4   | -                      | **台账事实入仓**：`docs/PLAN_LEDGER_DIGEST.json` 只存 `{round: sha256(objective)}` + 仓内两向用例（摘要 ⊆ 计划、指纹逐条相符、摘要非空），把「R101 环路砖死」的盲区从仓外探针搬进仓内；同轮给那 2 条非确定用例定性（11 条候选逐条重复跑，阈值余量现算） | **无环路动作**：本轮手工完成（生成器在仓外 `_r103/gen_plan_ledger_digest.py`）；「`action` 必须在册 ∪ `-`」的判据是槽 42 的事，本槽先如实记 `-`
42 | F  | t6   | fusion_meta_fields      | MIR 元数据三字段（depth/dist/slot）可解析；**不带字段的旧 MIR 读法逐字节不变** | -
43 | F  | t6   | fusion_column_major     | 列主序 ⇄ 行主序的三条夹具（A1/A2/A3）两向成立：造一个序写错的实现 ⇒ 指定判据红 | -
44 | F  | t6   | fusion_loss_struct      | Loss 结构化（hinge/expect/actual）；注入已知缺陷一轮内产出带 hinge 的 Loss，重复注入 hinge 相同 | -
45 | F  | t6   | fusion_noise_idem       | 语义保持噪声不改变产物（逐字节），且中间态确实变了（N-1/N-2 两向） | -
46 | F  | t6   | fusion_residual_patch   | 补丁不改 Base 的 sha256，undo 后逐文件回到原 sha256（R-1/R-2） | -
47 | F  | t6   | fusion_arch_refresh     | 把 fusion 三图迁进主登记表：先做 v2 schema 迁移，再补 SVG/MANIFEST/en 双语/ADR/术语；未迁前它们**不进 FLOW_INDEX**（AD2 会红） | -
```

## 1.0 五段的**裁决**（R1288）—— 计划可以停，但不许无声地停

> 为什么要这一段：实测（R1285）路线图最后一次改动在 R106，之后 **1,300+ 提交**里
> Phase A–E 一行未动，而 48 道门全绿 —— 因为旧闸门只验「动作名在册 + 指纹」，不验进度。
> 新闸门（`check_all` 仓级闸门，R1288）要求：**每一段都有一条裁决**（`do` / `drop` / `defer`）、
> 理由不得少于 12 字、且裁决**按行 blame 计龄不得超过复审上限**。
> 注意它管的不是「推进」（那是产品决定），而是「你有没有说过它停了、为什么、什么时候复审」。

```
# DECISIONS:PLAN v1 —— 分隔符是 `|`；列：phase | decision | review_by_days | reason
# phase ∈ {A,B,C,D,E}；decision ∈ {do,drop,defer}；review_by_days ≥ 1；reason ≥ 12 字
# 裁决过期即红（本条由 check_all 的仓级闸门现算，不靠人记）。
A | defer | 30 | 2026-12-28复审：异步调用链仍待 T1 边表定稿；当前轮次带宽集中在工程转换与运行时切片，继续暂缓
B | defer | 30 | 2026-12-28复审：unresolved 四类分母仍未齐；先把分母建起来再谈跳转
C | defer | 30 | 2026-12-28复审：三处对齐仍缺差集分母，现在做只能得到不可证伪的数
D | drop  | 180 | 双向互转与当前产品口径（分析 + 单函数契约式转换）冲突，如要做应重新立项
E | defer | 30 | 2026-12-28复审：自治（--evolve）仍依赖 A–D 的边表与分母，继续暂缓
```

> 整理：**A/B/C/E = defer（30 天复审），D = drop（180 天复审）**。
> 这不是「放弃计划」，而是把它从「默默停着」改成「写下来的停着」。
> 复审时：改这几行就行（按行 blame 重置龄就是复审本身）。

### Phase 0f · REA 能力移植 Ⅰ：静态缓解措施（轮 11 · `t2`）

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R86-1a | `binfmt/model.py`：`Segment`（只读，`perms`）+ `MIT_*` / `EVIDENCE_*` 常量 | 11 | 导出面自洽；`Segment` 不可写 |
| R86-1b | `elf.py` / `pe.py`：缓解措施读法（ELF 由 `PT_GNU_*` 有无**推**；PE 由 `DllCharacteristics` / `LOAD_CONFIG` **读**） | 11 | `None`（判据构件缺失）与 `False`（观测到且为否）在夹具上**分得开** |
| R86-1c | `report.py`：改数据驱动渲染；未登记键以原名印出，不静默丢 | 11 | 未登记键 ⇒ 报告里带 `[未登记显示名]` |
| R86-1d | 仓外探针 `_r82/probe_elf_mitigations.py`（真 ELF + 合成夹具） | 11 | 断言全绿，且**真缺陷**被抓出（`SYM_IMPORT` 未导入 ⇒ 真 ELF 走导入符号分支必 `NameError`） |

**Phase 0f 出口**：`--binary` 在真实 PE 上给出 `observed` 档缓解措施、在真实 ELF 上给出 `inferred` 档，且 RELRO / exec-stack 在 PE 上恒 `null`（概念不存在，不是「观测到为否」）。

### Phase 0g · REA 能力移植 Ⅱ：库名 → 磁盘文件 → 依赖下钻（轮 12 · `t2`）

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R86-2a | 新建 `binfmt/resolve.py`：三态 + `searched` + `skipped` + 环终止 + **位数消歧** | 12 | 仓外探针 84/84；「只剩一份候选也要缩小集合」由**自维持断言**逼出 |
| R86-2b | `matlabc.py` 三开关 + `_resolve_attach_refs`（三来源：显式项 / 构建脚本字面量 / 已解析二进制自己的依赖） | 12 | 端到端 rc=0；JSON 里 `library_resolution` 的 `stats` 落盘 |
| R86-2c | 第 19 道门判据 **C14/C15** + 六处级联（门 / `check_all` 树行 / `GUARD_CONTRACT` / README ×2 / `tests/`） | 12 | `--selftest` 下界 `13/12`；`ROW_SIGNATURE` == 实发前缀集合 |
| R86-2d | `gui.py`「二进制诊断 / 库引用解析」卡片四格 + 配置往返 | 12 | `--selftest` 钉住「填了就进命令行 / 没填一个都不出现 / 深度 0 显式写 0 / 反斜杠归一 / 配置回填」 |
| R86-2e | README ×2 功能小节 + `docs/matlabc_USAGE.md` §3.14 + `docs/matlabc_FEATURES.md` §3.13 | 12 | `check_readme_parity` / `check_doc_flags` 全绿 |

**Phase 0g 出口**：`--lib-resolve N` 能把「代码里涉及的二进制」从**名字**推到**真文件**（三态无一是猜），并且内核整树读数在**新版** `matlabc.py` 上仍与 R81 基线**逐位且逐类**全等 —— 重跑本身就是这条的证据（`docs/KERNEL_RUN.md` 的 `provenance.matlabc_sha256` 随之更新）。

### Phase 0h · 调用关系的**有界投影**（轮 13 · `t2`）

**动因是用户实测反馈**（不是自查出来的）：「内核分析结果并没有体现出函数之间的调用关系」。
白帽核查把根因钉到**一行**：`--json-level summary` 的 C 载荷**结构上不含 `edges` 数组**
（只写 `summary.edges` 这个计数），而全量数组在内核规模下是 GB 级 ⇒ **此前不存在任何产物**
承载「谁调用谁」。这是**呈现/档位语义**缺陷，不是数据缺失。

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R86-3a | 新建 `callrel.py`：CSR（`array('i')`，不加 O(E) 的 Python 对象层）+ 迭代 Tarjan SCC + 度数 TOP-N + 跨文件四桶 + 焦点 BFS + 截断显式 | 13 | 仓外探针 41/41；**变异体 5/5 注入即红且可追溯**，还原即绿 |
| R86-3b | `matlabc.py` 四开关（`--callgraph/-focus/-depth/-max-nodes`）+ 两条路径同一个出口（C 与 Py/JS/ASM 语义不许分叉） | 13 | 未知扩展名 ⇒ 非零退出**且不产出文件**；不给 `--callgraph` ⇒ **零计算零输出** |
| R86-3c | `check_c_frontend_shapes.py` 判据族 **F1–F6 → F1–F7**（六个半边）+ `--selftest` 两向；五处级联 | 13 | `SELFTEST COUNTS {"bad": 0, "good": 38}`；门 rc=0 且成功行含 `F1–F7` |
| R86-3d | **不污染既有账本**：`--callgraph` 走另一条出口，`--json-level summary` 载荷一个字节不动 | 13 | 两档载荷顶层键集合**逐字不变**；内核 `kernel_c_summary.json` 与 R81 对账仍全等 |
| R86-3e | 文档：README ×2 功能小节 + `docs/matlabc_USAGE.md` §3.15 + `docs/matlabc_FEATURES.md` §3.14 | 13 | `check_readme_parity` / `check_doc_flags` / 帮助体积三臂全绿（快照同步 + 记账） |
| R86-3f | 内核整树真跑 `--callgraph`，交付**能看见调用关系**的产物 | 13 | `edges_total` 与 `summary.edges` **两本账对账**相等 |

**Phase 0h 出口**：用户能拿到一份**打开就能看「谁调用谁」**的产物，且它**有界、截断显式、
口径写成字面量**（节点身份 = 名字 ⇒ 假阳性风险明说；未解析不在图里 ⇒ 并列计数）。

### Phase 0i · C 前端**属性说明符**缺陷族（轮 14 · `t2`）

**动因**：用户的调用图交付物里出现了**假的**节点与边。隔离探针把它拆成**三个各走各的**
泄漏通道（全部由探针跑出来，不是读代码读出来的）—— 这也解释了为什么「读」不出来：

| 通道 | 现场（内核真实语料） | 后果 |
|---|---|---|
| **定义侧** | `typedef struct __attribute__((packed, aligned(4))) {`（**7 处 / 2 文件**） | 产出名叫 `__attribute__` 的**假函数**；那两个文件的函数表 **100% 为假** |
| **调用侧·头** | `__attribute__((weak,unused,section(…)))` 独占一行夹在声明与定义之间（`tools/include/nolibc/string.h` **21 个函数每个一条**） | 假调用 ⇒ 假边（每条 × 同名定义数 = 14 条进焦点子图） |
| **调用侧·组内参数** | `((packed, aligned(4)))` 里的 `aligned(`（前一个字符是「逗号 + 空格」） | 假调用 ⇒ 进 `unresolved`，**直接抬高对外读数** |

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R87a | 定义侧：`_is_type_decl()` —— `typedef` 前缀 / 名字紧跟 `struct`·`union`·`enum` ⇒ 类型定义不是函数定义（两条都是 C 语法硬约束） | 14 | 四形态夹具 **0 个定义**；`struct foo *get(void){}` 照常认出 |
| R87b | 调用侧：`_mask_c_attrs()` **整组屏蔽**（往名字表里加是堵不住的 —— 属性名是开放集合） | 14 | 组内 `aligned(4)` 不再变成**假未解析**；`get_attribute` / `aligned_fn` 照常算调用 |
| R87c | 判据族 **F1–F7 → F1–F8**（F8a–F8f 六个半边，含「产物正文零出现」与「文档显式声明」）+ `--selftest` 子判据级覆盖；**五处级联** | 14 | `SELFTEST COUNTS {"bad": 0, "good": 52}`；门 rc=0 且成功行含 `F1–F8` |
| R87d | 仓外探针 `_r87/probe_attr.py` **两向**（`before` / `after`）+ 变异体 `_r87/mutate_attr.py` | 14 | `after` 全绿；完整还原（M0）⇒ `before` 全绿 ⇒ **探针测的是产品行为**；M1/M2 注入即红且可追溯 |
| R87e | 内核整树**重跑**（新旧读数**并列**，不许只报新值） | 14 | 函数数 / 边数 / 未解析的 **delta 与预测一致**；`__attribute__` 假节点从交付产物里消失 |
| R87f | 文档：README ×2 门表行 + `docs/matlabc_FEATURES.md` §3.15 + `docs/matlabc_USAGE.md` §3.16 | 14 | `check_readme_parity` / `check_doc_flags` 全绿（F8f 的判据载体就是 FEATURES.md） |
| R87g | **修掉自己引入的误伤**：`_is_type_decl` 的区间扫描必须带**括号深度** —— 宏实参位置上的 `typedef`（`BTF_ID(typedef,S)` / `DEFINE_PROCESS_TYPE(typedef)`）不是声明的存储类；无分号宏调用会把 `decl_start` 钉在远处，不带深度就会吃掉真函数 | 14 | 丢掉的假定义 **11 → 9**（剩下的 2 个是 `enum <宏调用>(...)`，该丢）；`process_subrange_type` / `__resolve_symbol` 回到函数表；夹具加 A7/A8 两形态；变异体 **M3** 注入即红 |
| R87h | 第 19 道门的 **W5 出口**：登记表新增「与 R81 的**已声明变化**」块（数字现算 / 原因人写 / **空原因照样落盘 ⇒ 门红**）；W5 由「逐位全等」改为「**计数相等 ⇔ 未声明变化**」 | 14 | `--selftest` 9 条 W5d 用例全过（含陈旧登记 / 幽灵登记 / 数字不符 / 空原因）；**门数仍 19**（只提分辨率，不加闸） |

**Phase 0i 出口**：交付产物里**不含任何**由属性语法造出的节点或边；`unresolved` 里
不含属性名；真函数一个不丢；且这条边界在文档里**显式写着**（不是只在代码注释里）。

### Phase 0j · 调用图的**节点身份**口径：定义落点（轮 15 · `t2`）

**动因**：Phase 0h 交付的调用图里印着「最大调用环 **37,775** 个成员」。那不是真环 ——
是**同名合并**：名字级口径把不同文件里的同名 `static` 函数并成了一个节点。内核整树
实测有 **5,149,101** 条边（**72.9%**）指向「同名多定义」，而它们是**假的环源**。

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R88a | `callrel.py` 新增第三种身份口径 `definition-site` 并设为**默认**：源侧「调用点文件 + 调用者名」，且**核对**它确实是该名字的定义文件（核不上标 `K_SITE`，**不冒充**落点）；被调侧唯一一份定义 ⇒ 用那份落点 / 零份 ⇒ `K_EXT` / **多份 ⇒ `K_AMB` 汇点（不猜）** | 15 | 同名不同文件夹具：名字级 `biggest=3`，定义落点 `biggest=0` 且 `nodes 3→5`；两口径 `edges_total` 都是 6（**一条边都不删**） |
| R88b | 节点键编码 `kind + U+001F + rel + U+001F + name`（U+001F 在文件名里**不合法** ⇒ 切分不会错位）；`_def_at()` 按 (名字, 文件) 精确定位（不许用只取 `hits[0]` 的 `_sym` 代劳 —— 那会把不同落点都指向第一份定义） | 15 | 合成探针 A3：两个同名不同落点的节点 `file` 分别是 `x.c` / `y.c` |
| R88c | `K_AMB` 是汇点 ⇒ 代价**必须写进 `limitations`**：经过它的环**判不出来**（上界 = 指向它的边数 = `cross_file.ambiguous`） | 15 | F7f 改判「**口径与它的局限必须一起写下来**」；老口径配新局限 ⇒ 红 |
| R88d | 焦点子图：一个名字映到多个节点时**报出候选数**（`focus_candidates`），挑度数最高的并说明；名字不在图里 ⇒ 候选 0、退回孤立节点、**不假装找到** | 15 | 探针 A6/A7：候选 2/1/0；渲染层不合并同名节点（`to_dot`/`to_mermaid` 各两个 id） |
| R88e | CLI `--callgraph-identity {definition-site,callee-name}`（未知值**非零退出且不产文件**）；`CALLREL_VERSION` 1 → 2（键集合变了 ⇒ 版本要涨） | 15 | 门 F9b：默认字面量 / 老口径如实回显 / 非法值 rc≠0 且无产物 |
| R88f | 顺带修一个**真缺陷**：`hub_of` 同分时按名字排序会挑到扇入高但**出边为 0** 的叶子 ⇒ 默认子图退化成「1 节点 / 0 边」（一个看起来像「这里没有关系」的空结果） | 15 | 探针 D1：旧算法选中的 sink 当根 ⇒ 1 节点 0 边；新口径 `real` ⇒ 3 节点 110 边 |
| R88g | 判据族 **F1–F8 → F1–F9**（F9a–F9e 五个半边：默认 / 老口径+非法值 / 两口径边账相等 / 活性 / 惰性）+ **六处级联** | 15 | `SELFTEST COUNTS {"bad": 0, "good": 71}`；门 rc=0 且成功行含 `F1–F9` |
| R88h | 内核两臂**重跑**（`--callgraph-identity definition-site`）+ `KERNEL_RUN.md` 重生成 | 15 | `edges_total` 与 `std_edges` **两本账**仍相等；调用图参数子表新增 `identity` / `evidence_kind` 为头两行 |

**Phase 0j 出口**：`--callgraph` 默认交付的图**不含**由同名合并造出的假环；
`biggest_cycle` 从五位数塌到两位数（跨区域语料实测 **1750 → 36**）；**边数一条不减**；
老口径仍可显式复现；两种口径各自的局限都写在**产物**里（不是只在代码注释里）。

### Phase 0k · 调用图的**解析阶梯**：同文件 → 翻译单元（轮 16 · `t2`）

**动因**：Phase 0j 把 72.9% 的边打成 `K_AMB`（同名多定义 ⇒ 汇点、不猜）。但那一大桶里
有一块是 **C 自己的作用域规则**本来就判得出的：**同文件里恰一份定义**（rung 1）、
**同一翻译单元内恰一份候选**（rung 2）。这不是新发明的启发式 —— 它是 C 语义的既有部分，
只是提取器没实现。⚠ **两条都不许「猜」**：只能「恰一份」时用，多于一份仍落 `K_AMB`。

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R89a | 预登记量具 `_r89/measure_scope.py`（**不调用新代码**，只用 `build_c_model()`）：独立测「同文件可消歧」的边数 + 同名宏撞车数 | 16 | 数字**先于**实现落盘：CROSS 档救回 2,370 / 23,957 = **9.9%**；同名宏 **89** 条 |
| R89b | 预登记量具 `_r89/measure_ladder.py`（rung0 唯一 / rung1 同文件 / rung2 闭包**松**判据 / 残余） | 16 | 松判据 **31.2%** —— 并**否证**「闭包一加就能救一半」（假包含把计数从 0 抬到 1） |
| R89c | 三级量具 `_r89/measure_sandwich.py`：`closure_under` ⊆ 真 TU ⊆ `closure_over`，**判据 = `vis_under == vis_over == {同一份}`** | 16 | **18.4%**（三明治后 +2,034）；残余 81.6% 记成「这一层判不出来」；`FAILURES=0` |
| R89d | `callrel.py` 第三档口径 `definition-site-local`（**默认**）：`LOCAL_SCOPE_LANGS=("c",)`；`_resolve()` 唯一判定点返回 `(kind, drel, line, ndef, rung)`；`CLOSURE_CAP=65536` 超限**判不出**（回落 `K_AMB` 并计 `closure_capped`）；`CLOSURE_CACHE=8` | 16 | 三口径 `edges_total` 逐位相同（**加口径不许吃边**）；rung2 **只对 TU 根** `.c/.cc/.cpp/.cxx`（调用点落在头文件里时 TU 由包含者决定） |
| R89e | `resolution` 块 = 「救回了多少」的**分母对手方**：五档（`unique`/`same_file`/`include`/`ambiguous`/`external`）之和 ≡ `edges_total`；`local_scope` 块自报参数（口径 / 语言 / allowed_langs / include_map / rungs / closure_cap / closure_capped / header_callers） | 16 | F10d：三口径下 `unique`/`external` **逐位不变**（阶梯只做**重分类**）；产物自称参数全部现算 |
| R89f | ⚠ **抽出唯一判据 `_defsite_family(identity)`**：四处二元 `identity != IDENTITY_DEFSITE` 在加第三种口径时会把新口径**静静**塞进「名字级」分支（节点名印成内部键 ⇒ 焦点匹配不上 ⇒ 默认子图退化） | 16 | 当场点亮 **F7b/F7c/F7d/F9e 四条**（「口径类缺陷所有读数一起错且都自洽」的现场）；修后只剩字面量级联 |
| R89g | 判据族 **F1–F9 → F1–F10**（**十一条半边 F10a–F10k**：F10a 三口径边账 / F10b 活性+环内同文件+不超名字级 / F10c 惰性 / F10d 只做重分类 / F10e 语言门 / **F10f 第二级活性 / F10g TU 边界计数 / F10h 过近似不许冒充 / F10i 两级不许互相冒充 / F10j 代价不变量 / F10k `under` 唯一性口径**）+ **六处级联**；`_same_file_cycles` **两种形状都收**（产物是 `list[dict]`、自证夹具是 `list[list]`，门与自证共用它） | 16 | `SELFTEST COUNTS {"bad": 0, "good": 122}`；门 rc=0 且成功行含 `F1–F10`（含「23 个阶梯夹具」）；`MIN_GUARDS` **仍 19** |
| R89h | 内核两臂**重跑** + `KERNEL_RUN.md` 重生成（调用图参数子表新增 `local_scope` 行，判定是否要新 KERNEL-DELTA 条目） | 16 | `edges_total` 两本账仍相等；`resolution` 五档在真产物上自洽 |
| R89i | ⚠ **F10f–F10i 四条半边是被证据逼出来的**（不是设计出来的）：F10h 需要 **basename 撞车**的夹具（`incx`）—— `inc` 夹具头名唯一 ⇒ `under == over` ⇒ 三明治**被松掉也看不出来**；F10i 是**变异体 M3** 逼出的门洞（关掉 rung1 后 `dup` 夹具的**图逐位没变**、只有 `resolution` 标签从 `same_file` 变 `include`，当时门 **rc=0**）⇒ 教训写成判据：**「标签」也是产物的一部分**。同期新增**第四支预登记量具** `_r89/measure_incx.py`（三夹具 × 两口径 8 项预登记期望）与探针 **P12**（`_closure` 超限必须返回 `(None, True)`、未超限必须完整 31 项、`CLOSURE_CAP == 65536`）、**P13**（`incx` 上过近似不许冒充） | 16 | `incx` 默认档 `include=0 / ambiguous=2（== 边数）/ closure_capped=0` ⇒ 那条错报有对手方；探针 `CHECKS=132 FAILURES=0`；变异体 **10 个**（当时）注入即红且红在指定判据 |
| R89j | ⚠ **第二类「读数不变」的缺陷**：闭包缓存原写法 `if len(cache) < CLOSURE_CACHE: cache[start] = seen` = **只记最早 8 个起点、之后再也不写** ⇒ 第 9 个起点起**每个调用点**都重算闭包。内核实测 `--callgraph` 一步 **61.4 分钟没跑完**（基础分析只用 535 s）而**所有读数一个都没变**。修法 = **满则 `cache.clear()`**；同期把代价变成**产物自称的参数**（`local_scope.rung2_files` / `closure_computed` / `closure_visits` + 不变量 `closure_computed == 2 × rung2_files`），并新增判据 **F10j** 与变异体 **M12**（唯一能抓它的装置） | 16 | 变异体 **11/11** 全绿（`M12 → F10j`）；`--selftest` `{"bad": 0, "good": 119}`；门成功行含「23 个阶梯夹具」 |
| R89k | ⚠ **三层对账装置抓到的真缺陷**（本轮最值钱的一条）：`_r82/append_rounds_r89.py` 新加的对账（① 先对分母 ② 语料标签一致 ③ 两个桶**逐位相等**）在真语料上红 —— 独立量具说 `include=2034`、引擎报 **0**。判别实验（`_r89/dbg_cross_reconcile.py`）证明这**不是判据差异**（同一份模型上 `callrel._edge_res` 与量具规则**逐边 0 差异**）；根因一行：`include_graphs()` 的 `under` 图按 include **行数**判唯一性（`by_base[b] += 1`）⇒ 被 ≥2 处包含的头（内核里**最常见**的形状，如 `kernel.h` 被 330 处包含）**整条被丢出**欠近似图 ⇒ 三明治在主战场上**恒失败**。按 include 边实测：行数口径只留 **606 / 28,333**，目标数口径留 **7,823**。修法 = 唯一性改判「这个 basename **解析到几个目标文件**」+ 口径名登记进 `local_scope.under_basis`。⚠ 同轮还证明**另半边的失败不在产品**：`same_file` 2370 vs 2273 来自账本用了**非规范 CLI 形态**（`cwd=仓库`+绝对根）而 `matlabc._rel_of()` 会把 cwd 之外的 `rel` 塌成 basename ⇒ 主量具改成规范形态，产品敏感度**登记进 `limitations`** 并列 R90 第一候选 | 16 | 修复后引擎 `include=2034 / ambiguous=19553`，与两支预登记量具**逐位相等**；新增判据 **F10k**（`multi` 夹具 `include == edges_total`、`ambiguous == 0`、产物自报口径）+ 变异体 **M13**；探针升到 `CHECKS=140 FAILURES=0`；`--selftest {"bad": 0, "good": 122}`；门数 **仍 19** |

**Phase 0k 出口**：`--callgraph` 交付的图里，`ambiguous` 桶中**同文件 / 同翻译单元可判**的
那部分被如实落成 `same_file` / `include`；**边数一条不减**；**非 C 语言一律不启用**
（模块绑定能在运行时被改掉，「同名同文件」只是近似 —— 近似冒充结论会造出假环）；
两种残余（宏同名遮蔽、basename 张冠李戴、`#ifdef` 不展开）写进产物 `limitations`。

⚠ **出口必须是「产品兑现」而不是「量具测得出」**（R89k 的教训）：表里的
`include +2,034` 一度只是**潜力**（引擎报 0，因为 `under` 图按 include 行数判唯一性）。
现在两支预登记量具与引擎在真语料上**逐位相等**，才敢把这两档写进出口。
⚠ 连同「同一份语料的读数依赖**调用形态**」（`_rel_of` 的 cwd 敏感）一起写进
`limitations`：出口判据必须**指明调用形态**，否则同一个语料可以给出两套数。

### Phase 0l · `_rel_of()` 的**根相对化**（轮 17 · `t2`）

**动因**：Phase 0k 的账本三层对账在真语料上红，判出**两条**根因 —— 其中一条是**装置**
用错了调用形态；顺着它查到**被测物自己**的一个口径缺陷：`matlabc._rel_of()` 算的是
「相对 **cwd**」，而被分析目录位于 cwd **之外**时 `os.path.relpath` 只能回退成 **basename**
⇒ **同名不同目录的文件被合并**。`rel` 是**所有**读数共用的那一层（阶梯 / `cross_file`
分桶 / include 图 / 焦点子图都从它派生），所以这是 R83 意义上的**口径类**缺陷：
错起来所有读数一起错、且全都自洽。

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R90a | **预登记量具**（先于产品）：在**两目录同 basename**的合成夹具上量「cwd 形态」对 `nodes_total` / `same_file` / 焦点子图的影响，并量出**规范形态**下的期望值 | 17 | 数字**先于**实现落盘；量具**不 import** 产品新代码（R82b：两本账共用一个错口径会永远对得上） |
| R90b | `matlabc._rel_of()` 增**根参数**（被分析根），`analyze()` 一路传下来；⚠ **不许**用「把 basename 换成绝对路径」当修法（会把产物变成机器相关），也**不许**让它静默 | 17 | 两向：合成夹具上两种调用形态 `nodes_total` / `same_file` **相等**；且产物**不含**机器相关绝对路径（扫盘符 / 家目录 / cwd 字样） |
| R90c | 把「依赖调用形态」从 `limitations` 的**已登记缺陷**改成**已修 + 回归判据**（不许删掉那句就以为修好了） | 17 | `limitations` 的措辞与被测行为**同时**成立（F7f 逐条核措辞的老对手方） |
| R90d | 判据 **F10a–F10k → F10a–F10l**（F10 族内加半边，**签名仍 `F1–F10`** ⇒ **不触发六处级联**）+ 变异体 `M14`（`_rel_of` 退回 cwd 相对） | 17 | `--selftest` 计数**不降**；变异体注入即红且红在 **F10l**；还原后副本与真树皆绿 |
| R90e | 门数**仍 19**（不加闸门 —— 「缺口为 0 时加闸 = churn」，R85 定论）；`--check-py36` 仍绿 | 17 | `check_all.py` rc=0；`MIN_GUARDS` 不动；`os.path.relpath(start)` 在 3.6.5 可用 |

**Phase 0l 出口**：同一个语料在**任意** `cwd` 下给出**同一套** `rel`（因而同一套阶梯 /
分桶 / 焦点读数），且产物里的路径只相对**被分析根**；`edges_total` 与此前的
`unique` / `external` **逐位不变**（只改路径形态，不许改分析结果）。
⚠ **出口必须是「产品兑现」而不是「量具测得出」**（0k 的教训）。

### Phase 0m · 焦点子图的**边上限**（轮 18 · `t2`）

**动因**：R87 给焦点子图加了 **node cap**，但**没有 edge cap**。
内核默认根 **34 节点 / 19,469 边**、`hit_node_cap=false` ——
也就是说「有界投影」只对上了一半：
节点有限制、**边没有**。`truncated` 块里 `fan_in/out`
有 `shown/total`，而 `focus_subgraph` **没有**对应的边上限参数
⇒ 「看不全」可以不上报。

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R91a | **预登记量具**（先于产品）：先量**现状**（焦点子图 `nodes`/`edges`、`hit_node_cap`、`focus_subgraph` 有无边上限字段），再量「给上限后」的期望 | 18 | 数字**先于**实现落盘；量具**不 import** 产品新代码（R82b：两本账共用一个错口径会永远对得上） |
| R91b | `callrel.py` 的焦点 BFS 增**边上限** + CLI `--callgraph-max-edges N`；**默认 0 = 不限**；截断必须**显式上报** | 18 | 两向：① 给了 `N` 则 `len(edges) <= N` 且 `hit_edge_cap=true` + `edges_shown/edges_total` 同源、**节点逐位不变**；② **不给**时与基线**只差 `version` 一个字段**（折掉后逐字节相同，由 `_r91/verify_default_byteeq.py` 两向钉住） |
| R91c | 判据 **F10l → F10m**（族内加半边，**签名仍 `F1–F10`** ⇒ **不触发六处级联**）+ 变异体 `M16`（去掉上限：静默不截断 或 截断不上报） | 18 | `--selftest` 计数**不降**；变异体注入即红且红在 **F10m**；还原后副本与真树皆绿 |
| R91d | 文档三处：`matlabc.py --help`（体积棘轮三臂）、README 双侧、GUI 卡片对等（CLI 有 GUI 没有 = **新的不对等**） | 18 | `check_doc_flags` / `check_help_contract` / `check_readme_parity` 全绿 |
| R91e | 门数**仍 19**（不加闸门 —— 「缺口为 0 时加闸 = churn」，R85 定论）；`--check-py36` 仍绿 | 18 | `check_all.py` rc=0；`MIN_GUARDS` 不动 |

**Phase 0m 出口**：**给了上限就一定要显式上报**
（`hit_edge_cap` 与 `edges_shown/edges_total` **同源**、`len(edges) <= cap`，
且**只裁边、不动节点**）；**不给开关时内核 `--callgraph` 产物除 `version` 外逐字节不变**
（R90 建立的跨轮回归仍绿）；`edges_total` / `resolution`
**逐位不变**（只加限，不改分析结果）。
⚠ **计划里那条「逐字节不变」的红线被本仓自己的规矩否掉了**（记账见 R91b 那一行）：
`CALLREL_VERSION` 按「形状版本：键的增删改都要 +1」必须 3 → 4，而 `version` 就在产物里
⇒ 计划书的红线**不可能**成立。**处理方式不是悄悄放宽，而是换成更强的判据**：
差必须**逐字节定位在 `version` 上（恰 1 字节）**，由 `_r91/verify_default_byteeq.py` **两向**钉住
（折掉 `version` 后逐字节相等 **且** 原始字节必须不等）。
⚠ **出口必须是「产品兑现」而不是「量具测得出」**（0k/0l 的老课）。

### Phase A · T1 异步调用链（轮 1–60）

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R82-A1 | `concurrency.py` 五语言原语表 → `AsyncSite` 提取（**新词法，不动 `_c_lex`**） | 1–15 | 表里每条原语都有夹具命中；删一条 ⇒ 对应站点掉进 `unknown`（不是消失） |
| R82-A2 | C/C++ 后端：`pthread_create` / `std::thread` / `std::async` / `fork` / `signal` | 16–28 | 真实 C 夹具 5 种原语逐个命中，`evidence` 字段齐 |
| R82-A3 | Py/JS 后端：`await`（**汇合**）/ `create_task` / `Promise.then` / 事件注册 | 29–40 | `await` 必须**不产生** async 边；反向夹具必须能红 |
| R82-A4 | MATLAB 后端：`parfor` / `parfeval` / `batch` / `timer` / 回调注册 | 41–52 | 整树式语料上 `parfor` 体识别率**有分母报告** |
| R82-A5 | asm 间接跳转 ⇒ `unknown`（**不猜**） | 53–56 | 跳转表夹具：产出 `unknown` 而非假边 |
| R82-A6 | 站点/报告新增「异步」列 + 「未识别并发站点」计数 | 57–60 | 站点 HTML 里 async 边**视觉可区分**；分母 = 扫描到的并发关键字节点数 |

**Phase A 出口**：边数守恒恒等式在整树内核语料上成立；`async` 边数 > 0；两向变异 5/5。

### Phase B · T2 二进制符号图并入调用图（轮 61–140）

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R82-B1 | `binhops.py`：`Hop` 构造 + `HOP_DEVICES` 登记（**骨架已落地**） | 61–75 | 未登记的 `via_device` ⇒ 红 |
| R82-B2 | ELF/PE/Mach-O **符号 → 图节点** 导出 | 76–105 | 真实 `.so`/`.dll` 上导出符号数 == 二进制里 `symbols` 数（逐位对账） |
| R82-B3 | MEX 桥升级：`mexFunction` 形状锚点（新键 `c_bridge_v2`） | 106–118 | 旧 `c_bridge` **逐位不变**；`c_bridge_v2` 含 hop |
| R82-B4 | 多跳链构造 + 差集分类（4 类） | 119–132 | `kind="unresolved"` 每类有分母；`chain` 每跳有装置 |
| R82-B5 | 站点/报告新增「二进制链路」视图 | 133–140 | 5 跳链在真实 `.mexw64` 或合成 ELF 上可走通并渲染 |

### Phase C · T3 源侧算子评估（轮 141–210）

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R82-C1 | `gpu_kernels.py`：`__global__` 定义提取（新词法） | 141–160 | 含宏包装的夹具能识别；宏展开不了的 ⇒ `unevaluated` + 分母 |
| R82-C2 | `<<<g,b,s,st>>>` 启动配置解析（括号配平 + `dim3`） | 161–178 | `<<<dim3(a,b), dim3(c,d), smem, stream>>>` 必须支持 |
| R82-C3 | ptxas 报告解析（用户显式提供时才跑） | 179–186 | 夹具能解出寄存器/共享内存；**缺该文件 ⇒ 不产出任何数字**（不是 0） |
| R82-C4 | 三处对齐（源码 `S` / 启动 `L` / 二进制 `B`） | 187–196 | `L-S` 与 `S-B` **分类报告**；`loose >= strict` 写成断言 |
| R82-C5 | `estimated` 标注 + `bound_by` 瓶颈资源 | 197–202 | 估算与确定**分列**；删掉 `bound_by` ⇒ 红 |
| R82-C6 | R79 遗留：m68k 点号省略指令归数据段（整树 3,528 条） | 203–210 | 整树 `insn_top` 里 `short`/`long` 不再出现；数据段计数上升 3,528 |

### Phase D · T4 规则驱动的 C ↔ MATLAB 互转（轮 211–300）

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R82-D1 | `translate/rules.py`：schema + 版本 + 加载（**骨架已落地**） | 211–225 | 未命中规则可红；命中未登记 ID ⇒ 红 |
| R82-D2 | C → MATLAB 确定性段 | 226–248 | 每个已实现规则**有一个夹具 + 一个反例** |
| R82-D3 | MATLAB → C 确定性段 | 249–268 | 同上（方向对称） |
| R82-D4 | AI 段接入 `ai_cli` + 回流 `matlabc_flow` | 269–282 | `--dry-run` 默认；AI 失败 ⇒ 降级为「只出 unmapped 报告」而**不崩** |
| R82-D5 | `fidelity.py` **双语对照执行器** | 283–293 | 无 runner ⇒ `unverified`（**默认姿态**） |
| R82-D6 | `tests/test_translate_fidelity.py`（真跑，进 `tests/`） | 294–297 | ≥3 组样例两侧真执行并比对；**造一个故意不等的翻译 ⇒ 必须 `failed`** |
| R82-D7 | 报告：三分列 + runner 口径 | 298–300 | 缺 runner 名 ⇒ 红 |

### Phase E · T5 自治演进闭环（轮 301–355）

| ID | 任务 | 轮次预算 | 出口判据 |
|---|---|---|---|
| R82-E1 | `evolve.py`：`EVOLVE_TARGETS` 注册表（4 类） | 301–312 | 未登记目标 ⇒ 红；**从未被触发**的目标 ⇒ 红 |
| R82-E2 | T-STATIC 接线（复用 `agent_loop`） | 313–322 | 告警数下降才接受 |
| R82-E3 | T-DOC 接线（doc 数字 vs 真值） | 323–330 | 造一个文档漂移 ⇒ 目标变红并可被收敛 |
| R82-E4 | T-TRANS 接线（T4 的 `unverified` 集合） | 331–340 | `unverified` 变小**且** `verified` 不减少才接受 |
| R82-E5 | T-COVER 接线（T1/T2/T3 差集） | 341–350 | 差集总量下降才接受；每类差集有分母 |
| R82-E6 | `--evolve` CLI + 记账 + 回退 + MCP 工具扩展 | 351–355 | 拒绝后工作区与基线 **sha256 逐文件相等** |

**Phase E 出口**：`--evolve` 在无人干预下完成「分诊→改动→自证→记账」，且**所有拒绝都真正回退**。

---

## 3. 记账格式（`_r82/rounds.jsonl`，一行一轮，只增不改）

```json
{"round": 0, "phase": "0", "line": "base", "objective": "统一图模型 + U1–U5 护栏",
 "changed": ["unified_graph.py", "binhops.py", "concurrency.py", "translate/rules.py",
             "tools/check_unified_graph.py", "+7 处门数级联"],
 "metric": {"before": {"gates": 17}, "after": {"gates": 18}},
 "criteria": ["check_all rc=0 且门数下限 18", "check_unified_graph --selftest bad=16/good=3"],
 "verdict": "accepted", "wall_s": null, "evidence": "commit <sha>"}
```

**`metric` 必须是可独立重算的量**（D6）：`gates` 由 `tools/check_help_contract.py::real_guard_count()` 重算，
`bad/good` 由 `--selftest` 的 `SELFTEST COUNTS` 行重算 —— 都不是自报。

---

## 4. 退出条件（`loop-engineer` 的停机判据）

循环**只在**下面两个条件之一成立时停机：

1. **达标停机**：`EVOLVE_TARGETS` 里**所有**注册目标的判据皆为绿 ⇒ 停机，
   并交出**「最后一道门的名字」**（不是日期 —— 日期不可重算）。
2. **不可自证停机**：任何一轮出现「判据无法被独立重算」或「缺输入」
   ⇒ **立即停**并把现场交回给人，**不猜、不跳过、不降级成绿**。

**不允许**的停机理由：「跑了 360 轮了」「时间到了」「看起来差不多了」。
轮次与时间都是**预算**，不是**判据**。

---

## 5. 诚实边界（写进方案里，防止过度承诺）

1. **本轮次表是预算，不是承诺**：360 与 720 分钟是**上限**，实际轮次按真实完成登记。
   一轮没做完就记 `in_progress`，**不记 `accepted`**。
2. **Phase A–E 的产品代码今天一行都没写**：本表登记的是**计划与判据**，
   状态列全部从 ⬜ 起步，逐轮回填（与 `SUPERPOWER_PLAN_R82.md` 同一条纪律）。
3. **不保证 360 轮一定达标**：若在某个阶段发现「目标本身不可自证」，
   正确的动作是**停并交回**（§4 条件 2），而不是把判据放松到达标。
4. **`unknown` / `unevaluated` / `unverified` 是一等状态**：它们的**分母**与
   **可见性**才是「完成」的度量，不是它们的**消失**。
