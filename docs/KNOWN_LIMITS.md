# 已知限制（v1.0.0-preview）

> 每一条都给出**数量、判据、以及"为什么不做"或"怎么做"**。
> 数字来自 YALMIP（1204 个函数，1114 个 `.m`），由
> `python tools/runnable_report.py <工程> --recursive` 与 MIR 的 `# why:` 标注得出。

## 0. 一句话总览

```
1204 个函数
  ├─ 1043 被整函数拒绝（struct/cell/varargin…）  ← 结构性，本架构不做
  └─  161 可转
        ├─    3 真正算出数值
        ├─   37 能跑但函数体是桩（差最后一条语句）
        └─  121 不可驱动（返回值形状未知）
```

## 1. 整函数被拒（1043 个）—— 结构性，不打算做

| 原因 | 函数数 | 含义 | 为什么不做 |
|---|---|---|---|
| `struct` | 866 | 函数签名或体内用了 struct | C 没有对应物；要支持得先有类型系统与反射，等于重写半个前端 |
| `cell` | 557 | 用了 cell 数组 | 异构容器，C 里只能用 tagged union + 动态派发 |
| `method` | 364 | 类方法 / `@obj` | 需要对象模型（vtable、生命周期） |
| `varargin` | 228 | 可变入参 | C 签名无法表达；只能引入 `(argc, argv)` 约定并改调用方 |
| `varargout` | 170 | 可变出参 | 同上 |

> 一个函数可能命中多个原因，故合计 > 1043。
> **降低 `reject` 计数不是进展** —— 这 1043 个不是"还没做"，是"这个架构不做"。

## 2. 语句未映射（27680 条）—— 按原因

| `# why:` | 条数 | 含义 | 怎么做 |
|---|---|---|---|
| `struct` / `cell` | 14606 | 同上，出现在被拒函数体内 | 不做（随 1 类） |
| `slice2d` | 3424 | 2-D 切片（`A(i,:)` 已支持，`A(:,j:k)` 等未全） | **可做**：补 `OP-SLICE` 的两维变体 |
| `strlit` | 2946 | 参与运算的字符串字面量 | 部分可做：纯输出/日志已丢弃；参与数值的按"不支持"拒绝 |
| `other` | 2466 | 未归类（多为拼接、嵌套调用） | 需逐类抽样后定 |
| `control` | 1345 | 控制流形态（`break`/`continue`/多重 `if`） | `break` 已支持；`continue` 可做 |
| `blockmarker` | 1218 | `end`/`else` 等块标记失配 | 部分已由"占位 if"修复 |
| `cond` | 961 | 条件里的库函数（`all`/`any`/`isequal`/`size`） | **可做**：每个都是纯函数，四层各一次 |
| `nested` | 659 | 嵌套表达式（多于两个运算符） | 已支持两运算符；可扩到 N |
| `sideeffect` | 55 | 副作用调用 | 已丢弃纯输出类 |

## 3. 能跑但函数体是桩（37 个）—— 离可用最近

| TODO 类 | 函数数 | 典型 | 状态 |
|---|---|---|---|
| `shape` | 12 | `key` 的形状推不出来 | 需更多算子的「空输出→运行时分配」 |
| `ret` | 9 | 返回值形状推不出 | 同 `skipped_shape` |
| `call` | 9 | `find(x,2)` 参数个数不符 | 内置函数与同工程同名 `.m` 的消歧 |
| `set` | 8 | `df = latest_df`（**全局变量**） | **不做**：忽略 `global` 会读到局部 0，静默算错 |

### 3.1 「形状推不出」的三种来源（实测归类）

按"这个名字是怎么写出来的"分组（228 处空形状返回值 / 151 个函数）：

| 来源 | 处数 | 能否静态定形 | 处置 |
|---|---|---|---|
| 分支里赋值（`if ... a = ...; end`） | **71** | ❌ 需要形状注解 | 如实拒绝（桩） |
| 多返回 `call2:` | 32 | 取决于被调方 | 可做（传递性） |
| 字面量 `const:` | 18 | ✅ 1x1 | **已支持** |
| `OP-SETIDX` 写入 | 14 | 取决于目标 | 需运行时分配 |
| `fill:` / `set:` | 11 / 10 | ✅ / 全局变量 | fill 已支持；set 不做 |

**样本与更正**：此前把「无写入」判定为"分支里赋值"，**这是错的**。
核对样本后发现，那些返回值**根本没有写入语句**，因为赋值本身就没被映射：

```matlab
properties = setfield(properties, checkfor, default);   % struct -> 不做
tbasis     = spalloc(n^2, 1+nvari, 2);                  % 稀疏构造
tbasis     = [BasisReal BasisImag];                     % 拼接
```

也就是说：**「形状推不出」很多时候是症状，真因是上游那条语句没被映射。**
（这就是为什么本轮把 `/* unmapped: ... */` 改为**始终**列在生成的 C 头部 ——
否则返回值一走 dynshape，这些注释就消失，桩看起来像"只差一条形状"。）


## 4. 语义边界（不是 bug，是未实现）

| 项 | 现状 | 风险 |
|---|---|---|
| **全局变量** `global x` | 不支持，`x` 变局部 | 静默算错 —— 已如实拒绝而非放行 |
| **数组别名** `y = x` | 不支持（`const:` 只接数字） | 如实落 unmapped |
| **`str` 相关** | 不做 | 参与数值时报错，不猜 |
| **整型/逻辑类型** | 一律 `double` | 溢出语义与 MATLAB 不同 |
| **`end` 在索引里** | 部分支持 | 复杂表达式里未支持 |

## 5. 性能（如实）

| 负载 | 相对 Octave | 说明 |
|---|---|---|
| 手写循环 | **快 ~90×** | 解释器吃亏的地方，C 赢最多 |
| 归约 `sum`/`max` | 持平 | 都被内存带宽限制 |
| **矩阵乘** | **慢 ~4.5×** | Octave 走 BLAS；我们的 4×4 微内核到标量上限 |

> 对照的是 **Octave**，不是 MATLAB。MATLAB 有 JIT，循环差距会明显缩小。
> **不要把"翻译成 C 就会变快"当默认结论** —— 只有原文本身是"解释器吃亏"的写法才快。

## 6. 验证边界

| 项 | 现状 |
|---|---|
| 真值来源 | **全部来自 Octave**，没有 MATLAB 真值 |
| 浮点比对 | 相对误差 1e-9（`sum` 累加顺序可能与 MATLAB 不同） |
| 覆盖 | 语料 26 个函数 + 4 个示例工程；YALMIP 只跑通、不比结果 |
| `--max-files` | **已移除**：它曾经存在但不起作用（F008）。现在没有这个开关，也没有"看起来能限、其实不限"的假参数 —— 要限流请自行切分输入。|

## 数组当标量用：静默取首元素

```matlab
y = zeros(1, k);      % 若 k 是 [1 2 3 4]（数组）
```

MATLAB 会**报错**（尺寸必须是标量）。本仓两侧都**不会**报错 ——
`setb:__n1:add:k:0` 取 `k` 的第一个元素，于是 `zeros(1, k)` 变成 `zeros(1, 1)`。

* **为什么允许**：语料里 `k` 是"标量形状"的入参（`arg:k:f64` 无形状），
  C 侧按 4 元默认输入喂进来，就变成数组；两侧口径一致，数值对拍不报错。
* **风险**：这是**静默变义** —— `zeros(1, [1 2 3 4])` 在真实 MATLAB 里跑不通，
  迁到本仓却能过编译、能跑出结果。
* **判据**：`tools/fix_roundtrip.py` 的 **C43** 把当前行为钉住（取首元素、结果 1 元），
  一旦有人改成"报错"或"按元素逐个分配"，那条会红 —— 换行为必须同时改判据和本节。
* **下一步**：在 MIR 层给 `setb` 的数组实参加一条 `# why: scalar-from-array` 标注，
  让"静默"变成"显式"。

## 比较结果当值用（逻辑数组）—— 部分支持

```matlab
y = sum(x > 0);      % ✅ 已支持（R1339）：降成 numel(find(x>0))
y = x(x > 0);        % ✅ 已支持：掩码走专用算子 OP-MASK
y = mean(x > 0);     % ❌ 仍不支持（不是计数，不能套 numel(find(·))）
y = max(x > 0);      % ❌ 同上
```

* **做法**：`sum(比较)` 不需要新算子 —— `sum(x>k) == numel(find(x>k))`，
  复用 `OP-FIND3` + `OP-NUMEL`。`mean/max/min` 不是计数，硬套会算错，
  所以**只放行 `sum`**，其余仍按 `unmapped` 处理。
* **实测**：1M 压测里这个形状从"整类 unmapped"变为可驱动，
  `full` 占比 95.59% → **97.06%**，且 C 与 VM 逐值一致。
* **要真正补全**，得给 MIR 加布尔值类型（或把比较结果物化成 0/1 的 f64 数组），
  再把 `mean/max/min` 接上 —— 那是值类型的事，不是算子的数量问题。

## 统计/私有函数（真实缺口尾部，R1591 抽样）

`gap_attrib.py` 过滤被 `reject:` 的函数后（oct_num 真缺口 289 条、reject 函数内 1854 条单独计），
剩余尾部的 `call-assign` / `call-unknown` 主要是**统计函数与工程私有函数**，不是语法/算子级缺口：

```text
call-assign  : cov(7) mean(X(idx,:))(5) szx(4) prod(4) zeros(4) length(4) sqrt/median/chi2inv/false(3)
call-unknown : print_usage(4) isnan(4) ispdmat(4) chi2cdf(2) mad(2) strcmp(2)
```

这些属于**诚实边界**：统计分布（chi2inv/chi2cdf）、工程私有函数（ispdmat/szx/print_usage）以及
带逻辑索引/逗号切片的复合实参（`mean(X(idx,:))`），不靠猜实现；若后续要补，应一次补一个
带真值与对拍的完整算子族。


## 全流程测试 R1594 遗留边界（B6 后登记）

- **3180 语料模板缺陷（B6-F1，F-COUNT，30 条）**：`gen_cases` 的 `matmul` 组合含 `mat2x3` × `mat2x3`（内维 3≠2），
  按 MATLAB 语义现为正确 fail-fast `MLC_ERR`；旧 3180/3180 依赖无注解 `*` 降级 OP-MUL 逐元素假绿。
  冻结 `corpus_fp=760dc70c6ed89edd` 不删样本；修模板并生成新 corpus_fp 需用户授权后复评（`check_fullflow_classify` QF2 真红留档）。
- **无注解局部矩阵 `*`**：已在 `c330fe13` 由 `mir.py::_infer_local_shape` 支持 HCAT/VCAT/一元/广播链推导并升级 OP-MATMUL，
  内维不匹配发 `fail`（C `MLC_ERR` / VM None）；未注解且非字面量构造链仍按旧规则处理。
- **长链形状深度**：下标列表 OP-HCAT 已改平衡树（`acd6f401`，500 项通过）；其它非平衡构造链或超长字面量仍受
  `resolved_shape_d depth<=16` 保护，超出会 TODO(shape) 桩（见 B6-P1-03）。
- **缓存键**：`gate_cache` 指纹含文件 mtime+内容哈希；实际门 READS 未统一绑定 rules/corpus_fp（见 B6-P1-01）。
- **严格编译与 sanitizer**：严格编译 51/51 成功但 147 条 `-Wall -Wextra` warning 未清零（B4-P1-02）；
  Windows/MinGW 缺 libasan/libubsan，ASan/UBSan 为环境级 skipped（B4-P1-03，含复评条件）。
- **尚未支持的语法边界（fail-fast unmapped）**：浮点字面量直接二元运算（`a + 0.5`）、条件里的算术下标（`a(i+1)`）、
  `continue`、多输出 `[r,c]=size(A)`、自递归调用、对象方法 `obj.method(x)`（B2/B3 的 P1 清单）。
- 单源报告：`flow/fullscale_r1594/final-report.html` / `final-report.json`；绑定 run_id=`FS-R1594-20261218-b5fd16b2`、
  corpus_fp=`760dc70c6ed89edd`。


### C2 复议结果（R1594/B7 后续，run_id `FS-R1594-C2-20261218-b26cbb29`）

- 3180 语料模板已修：`gen_cases.matmul` 组合 `mat2x3×mat2x3` → `mat2x3×mat3x2`（新增 `mat3x2` 形状），重生成 `ff_c10`：
  **3180/3180 通过、VM 3180 ok / skip 0，corpus_fp=`8a1289387318441d`**；旧 `ff_c9`（3150/3180，30 F-COUNT）与
  `flow/fullscale_r1594/backup/fullflow-classify.c1_3150.json` 归档。`check_fullflow_classify QF2` 转绿，`check_all --fast` 54/54 rc=0。
- 缓存绑定已闭环：`gate_cache` v5 指纹新增 `_binding_salt`（`flow/failures.json` 内容哈希 + `flow/fullflow-classify.json` 稳定 `corpus_fp`），
  冷/热 test 通过；仅 ts 变化不使语料指纹变，corpus_fp/rules 变即失效。
- 仍遗留（P1 未闭）：B4 147 warning 基线、ASan/UBSan 不可用、B5 变异仅 6 点、B6 更大规模/非平衡长链、B2/B3 语法边界；
  详见 `flow/fullscale_r1594/C2_ledger.json`。


## P1/30 例 matmul_mat2x3_mat2x3 归因与前端拒绝（R1594/P1 审计）

- 旧 C1 的 30 个失败例全是 `a=[2×3]; b=[2×3]; y=a*b`：MATLAB `*` 是**标准矩阵乘**，内维 `3 != 2` 属**非法形状**；旧 C1 30 failed 与 `check_fullflow_classify QF2 vm.skip=30` **同源**（无形状推导→逐元素假绿，B4-P0 后→运行时 MLC_ERR→VM 无对照 skip）。
- 现行为：已知形状内维不匹配的 `*` 由 `mir.py` 发 `reject:matmul-shape-mismatch(RxC*CxR)`，C 桩输出 `skipped (reject:...)`，**不再发 `const+fail` 流入运行时 MLC_ERR**；`mir_eval.drivable` 对 `func.reject` 返回 False；`fullflow_classify` 单列 `④ 策略拒收（前端拒绝/不支持特性）`（未过、不计 pass，不混 ②）。
- VM skip 门禁：`fullflow_classify` 在 `vm.skip_details` 逐条记录 `{name,bucket,reason,re_eval_cond}`；`check_fullflow_classify QF2` 对 `skip>0` 直接判红，并要求 details 数量/字段齐全；**skip 永不算通过**。当前 C2 语料 `vm.skip=0`、`skip_details=[]`、QF1–QF2 OK。
- 归档：旧 C1（`corpus_fp=760dc70c6ed89edd`，3150/3180）与 `backup/fullflow-classify.c1_3150.json` 保留；C2 新语料 `corpus_fp=8a1289387318441d`，3180/3180、VM skip=0；`run_id=FS-R1594-C2-20261218-b26cbb29`（P1 后续提交 `011d12e9`）。
- P1-1 追加：已知形状的不可广播逐元素二元运算（如 `a+b` 形状 3 vs 2、`A+v` 2x3 vs 1x2）也改为前端 `reject:shape-mismatch(RxC*CxD)`，C 桩 `skipped (reject:...)`，不再流入运行时 MLC_ERR；B4-ERR-01/02 期望同步为 reject，B1 reval 57/57、B4 reval 51/51（warning 151 条）。
- P1-3 追加（run_id C2 后续，commit 7815cc2a）：151 条 strict warning 已建分类零基线（`flow/fullscale_r1594/B4_warnings.json`：unused-function 100 / unused-variable 49 / unused-parameter 2，均为 `main.c` 生成物未用符号；清零/Werror 仍待办）；B5 变异扩至 **12/12 killed**（M7–M12 覆盖缓存 corpus/rules/ts 绑定、reject 原因前缀、不可广播前端拒收、策略拒收分类；临时副本回滚 sha+diff clean）；B6 规模扩到 **9/9**（新增 256×256 add 65536 值 VM ok、literal24、17×2 矩阵；HCAT/VCAT 平衡树修复长字面量链）；`run_full` 截断上限 20k→2MB 修复大输出假 mismatch。
- P1-4 已闭环（commit c303ed17）：生成 `main.c` 的 151 条 unused-function/variable/parameter 已清零（`B4_warnings_zero.json` total 0），B4 严格编译在 `-Werror=unused-function/-variable/-parameter` 下 **51/51 passed、warnings=0**。

- P1-5 已实现（commit ee124eea）：`continue`（for/while；Rust mir/emit/vm + Python mir/mir_eval/C `continue;`；VM 与 C 同值 8，B3 复验 22/22、vm_skip=5）；浮点/科学计数字面量二元表达式（`a + 0.5` → 1.5 2.5 3.5、`0.5 * a` → 0.5 1 1.5、`1.5 / 0.5` → 3，B2 复验 46/46、vm_skip=0）。旧 `B3-UNSUP-01` 由期望失败升级为值测试并补 while continue；历史 ledger 保留，新结果见 `reval_c2_b2.json` / `reval_c2_b3.json`。
- P1-6 已实现（commit a9185a88）：`[r,c]=size(A)` 多输出复用 OP-SIZE 两维（2×3→23，B3 23/23）；条件/表达式算术下标 `a(i+1)` 经 `_compile_arith` i64 临时量 + OP-INDEX（B2 SC-08 47/47，VM ok）；`obj.method(x)` 进入 `reject:method`（④ 策略拒收，B3 reject/method）；旧 B3-UNSUP-02/04 期望同步升级，审计 `unsupported_*` 探针改为递归。
- P1-7 已实现（commit `21b6798c`，见 git log P1-7）：递归自调用 `n * rec(n-1)` 实参算术经 `_lower_expr` 先降临时量 + `call:`（多函数）；VM call/call2 支持字面量实参（`rec(5)→120`，B3 24/24、vm_skip=3；旧 `B3-UNSUP-03` 升级为 base `n=1→1`、新增 `B3-REC-01` 120）。审计 unsupported 探针改为未知库调用 `foo(1)`（① unmapped）。
- 残余 P1：ASan/UBSan 环境仍缺 libasan/libubsan（探针 rc=1，环境级 skipped + 复评条件）；B5 12/12 非全 R1–R12 穷举/随机变异；未登记/未实现库函数调用（如 `foo(1)`）仍 fail-fast unmapped；所有 skip 必须带 reason/bucket/re_eval_cond，禁止当通过。

- P1-8 已实现（commit 1405fb9c）：`run_feature_gate.py` 11 项功能门禁（continue for/while、浮点字面量 add/mul、size 多输出、条件算术下标、递归 rec(5)=120、matmul/bcast reject、method reject、unknown call unmapped）；`run_b5_random.py` 固定种子 1594 从 10 个变异池随机抽 8（pool 顺序 [3,2,0,4,5,9,8,7]），**8/8 killed、0 survived、rollback_clean_all=True、baseline/post_rollback green**；加上 B5-extra 6 + 历史 6 共 **20/20 killed**（仍非 R1–R12 全笛卡尔穷举）。
- 残余 P1：ASan/UBSan 环境不可用（探针 rc=1）；B5 非全 R1–R12 笛卡尔穷举；未登记库函数调用 `foo(1)` 仍 fail-fast unmapped；所有 skip 必须带 reason/bucket/re_eval_cond，禁止当通过。

- P1-8 完整门禁复核（commit 9f405fbd）：`python tools/check_all.py`（不带 --fast）**rc=0，55/55 护栏全绿**（generated_compiles 70.6s 等，无跳过）；补齐全量门禁暴露的历史债务：`mir.rs OP_ARITY` 68 条、Rust VM 13 个缺失算子/DIFF 空语义、`cmir` 反推 `mlc_cond_cmp(_arr)`、`unmir` 算子映射、`MIR_SEMANTICS` 12 算子、`PLAN_TRACKER` 87/87 与覆盖率 60.77%/49.05%、16 张滞后图刷新、col_1d R1590 强断言、Rust VM `%.17g`、OP-SCALAR 豁免登记。残余仍仅：ASan/UBSan 环境缺库、B5 非全笛卡尔穷举、未知库函数调用 `foo(1)` fail-fast unmapped。

- P1-9 已实现（commit ff2314e2）：未知函数调用 `foo(1)` 的 MIR 原因由误报 `# why:shadowed` 改为明确 `# why:unknown-call`（基名未声明 + 字面量实参），仍 ① 解析/未映射 fail-fast、不计通过。B5 随机补充种子 1595/1596 各 8/8 killed（rollback_clean_all/baseline/post green），定点 12 + 随机 3 种子×8 = **36/36 killed**。
- 残余 P1：ASan/UBSan 环境不可用（MinGW 缺 libasan/libubsan、clang 不存在）；B5 36/36 仍非全 R1–R12 笛卡尔穷举；所有 skip 必须带 reason/bucket/re_eval_cond，禁止当通过。

## R1594 C2 收口复核（TAG `r1594-c2-closeout-20261219`）

- **口径分层（不合并成 100%）**：A 当前规范 C2 ff_c10 = **3180/3180**（rate 1.0，`corpus_fp=8a1289387318441d`，VM checked3180/ok3180/skip0）；B 历史 C1 ff_c9 归档 = **3150/3180 / 30 fail**（`760dc70c6ed89edd`，30 例 `matmul_mat2x3_mat2x3` 非法形状，只作历史）；C `vm.skip=3` 属于 **B3 套件**（`B3-REJ-01 varargin`、`B3-REJ-02 cell`、`B3-UNSUP-04 method`，桶=能力缺口/策略拒收，infra 0/依赖 0；C2 全量 corpus vm.skip=0）；D 当前仓库无 `sim` 依赖失败项（`test_check_command` 2 个 jsonlab 条件用例在 jsonlab 存在时实跑 3 passed）。
- **30 例 matmul 复核（不属 KNOWN/P1 永久豁免）**：MATLAB `*` 标准矩阵乘，2×3×2×3 内维 3≠2 非法；现已前端 `reject:matmul-shape-mismatch(2x3*2x3)` → C `skipped (reject:...)` → `④ 策略拒收`（不计 pass、不流入运行时 MLC_ERR/VM skip）；生成器模板修为 `mat2x3×mat3x2`，C2 中该非法模板 0 例、合法模板 30 例；旧样本归档 `backup/old_c1_matmul_mat2x3_mat2x3_v0.m`。
- **55/56 门禁口径**：`tools/check_*.py` 共 56 个，含 runner `check_all.py`；真实门 `gate-count.json=55`，全量 `check_all` **55/55 全绿 rc=0**（无失败、无 skipped）。若看到「55/56 1 项未过」是把 runner 计入门，或来自不在本仓的 `b4e529d` 快照；当前仓无未过门。
- **corpus_fp 变更**：C1 `760dc70c6ed89edd` → C2 `8a1289387318441d`，原因=gen_cases matmul 组合修正并新增 `mat3x2` 形状；从生成器重算 3180 例复现同一 fp；旧报告/备份保留；`gate_cache` v5 `_binding_salt` 绑定 rules（failures.json hash）+ 稳定 `corpus_fp`（忽略 ts）。冷缓存重算实测：cold 5.37s → warm 0.20s，`fields_equal=True`、冷写缓存/热命中/原缓存恢复。
- **跨平台/sanitizer 复评（2026-12-26）**：`wsl.exe` 存在但被安全策略 Program Blacklist 阻断（禁止重试/绕过）；MinGW 缺 `libasan/libubsan`、无 clang；替代验证=Windows Git Bash+MinGW 全量 check_all 55/55、portability、EOL、py36 门禁。复评条件=WSL2/Ubuntu 或 Linux CI 跑全量 check_all + B4 sanitizer 探针 + B5 随机。
- **R1–R12 长尾**：R1 短路/数组真值、R2 continue/浮点二元、R3 多输出 size/算术下标/method reject、R4 递归、R5 warning 151→0、R6 unknown-call 标签、R11 C1 30 例/归档、R12 55 门禁口径均 **closed**；**开放/部分**：R7 ASan/UBSan（env skip）、R8 WSL2/Linux（blocked）、R9 B5 全笛卡尔/大批量随机（当前定点12+随机3种子×8=36/36 killed）、R10 unknown 库函数白名单/按需实现（保持 fail-fast `# why:unknown-call`）→ 复评日 **2026-12-26**。

- P1-10 复核（commit 见 git log）：B5-random 固定池全量覆盖（seed1597 count=10，10/10 killed）+ 种子1598（8/8），累计 **5 种子随机 42/42 killed + 定点 12 = 54/54 killed**，全池 10/10 索引覆盖，回滚/基线/回滚后复跑全 True。审计新增 `unknown_call_reason` 判据（`foo(1)` MIR `# why:unknown-call`），checks 9 项全 True；白名单=内建算子/谓词，其余保持 fail-fast unmapped（复评 2026-12-26）。R9 仍为 partial（非全 R1–R12 笛卡尔穷举）；WSL 黑名单与 sanitizer 缺库仍 open，复评 2026-12-26。

## R1594 Rust 主线 MVP（S0–S2）与口径声明
- `rust/matlabc-rt 0.1.0`：列主序 MdArray + stride、1-based/end、切片/广播/Result 错误/COW/dtype promote，`cargo test` **14/14**（越界/形状/NaN/访问别名等红队）。
- `tools/m2c_rust.py`：MIR→可构建 Cargo 工程（模块/依赖 matlabc-rt/manifest/tests/truth）；对 15 个 numeric 示例生成工程 `cargo test` **15/15 passed**，VM↔Rust **mismatch=0**（绑定 `corpus_fp=8a1289387318441d`，run_id `FS-R1594-RUST-MVP-20261219`）。
- **口径**：Rust MVP 15/15 仅是 **samples 子集**，不等于 C2 全量 3180/3180，也不拿它覆盖 C legacy；三端全量对拍/S4 性能探针未完成（复评 2026-12-26）。
- Rust 生成器对未支持语法（cell/struct/varargin、多输出 tuple、高级脚本）逐函数 `skipped` 并写原因，不计 pass；C 后端冻结为遗留参考（只修致命安全/回归）。

## R1594 设计定位更正：matlabc-rt = MATLAB 兼容语言运行时（解析 .m 并执行），当前仅 kernel-mvp
- 当前 `rust/matlabc-rt 0.1.0` 是**数值 Value Kernel 原型**（MdArray/算子/基础错误/COW），**不是**用户要求的“像 MATLAB 运行时那样解析并执行代码的运行时”；此前将 MVP 称为完整运行时属于口径不严，现明确降级为 Kernel 层。
- 新主线设计：`docs/RUST_LANGUAGE_RUNTIME_DESIGN.md`（Lexer→Parser→Resolver/HIR→Bytecode→VM→Stdlib/Classes/Loader→REPL/AOT 桥）；契约：`docs/RUNTIME_CONTRACT_V0_2.md`。
- 目标能力：运行时现解析 `.m`/字节码；动态 Value/Heap/GC；1-based/end/切片/删除/扩容/广播；cell/struct/char/string/complex/类型族；varargin/varargout/多返回/nargout；函数句柄/闭包/eval/feval；try/catch/MException 栈；path/package/private/classdef/@class；REPL/workspace/能力策略；AOT 与解释共享同一 Runtime Core。
- 实施阶段 L0–L8（见设计文档）；L0 定位修正已落文档，L1–L8 未实现部分在报告中显式记为 planned，不计 pass；现有 C2/门禁等旧资产保持分层，不与新 Runtime 混算。
