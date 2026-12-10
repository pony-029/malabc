# 新增一条门：要动 7 处（实测定稿）

本仓为防止「门写了却没人跑 / 文档说了却对不上」，围绕 `tools/check_*.py` 建立了
一组互相咬合的约束。**加一条新门 = 改七处**，而且其中两处只有撞到才会知道。

> 这份清单是 R489（撤回）+ R490（完成）两次实测换来的。R489 只找到 6 处就变红，
> 于是整体撤回；R490 按这份清单**一次改完**，只剩两处语义细节要修。

## Phase F 的判据族挂在哪（2026-12-07）

这六轮**没有新增门**，四条机制都挂在已有门的判据族上"扩半边"：

| 判据族 | 挂在哪道门 | 由哪条复现钉住 | 产物里能看到吗 |
|---|---|---|---|
| **A1–A3**（列主序：位置索引 / 线性下标 / 转置幂等） | `check_translate_port.py` 的黄金用例通道 | `fix_roundtrip` 的 `C50` | VM 的 `A(:)` 列优先序列 |
| **D-1–D-3**（Loss 带 `hinge`、重复注入同 `hinge`、只换序不出 Loss） | `test_vm_differential.py`（差分档） | `C52` | `check_dual_track --json` 的 `loss` 键 |
| **N-1–N-2**（噪声不改产物、中间态确实变了） | `--reproducible` / `test_r95_audit_idempotence` | `C53` | MIR 文本逐字节 |
| **R-1–R-2**（补丁只增不改、undo 逐字节回原值） | `--gen-apply-patch` 的补丁链路 | `C54` | 文件 sha256 |

**门表行（复制用）**：`check_translate_port.py` 的签名是 `TP1–TP11`，列序 A1–A3 挂在它的
黄金用例通道上；`test_vm_differential.py` 不是门、是门内的判据（D-1–D-3）；
`--reproducible` / `--gen-apply-patch` 是 CLI 开关，N/R 两族写在
`tools/check_subprocess_hygiene.py` 与 `tools/check_generated_compiles.py` 的文档串里。

配套：`C57` 让四族判据在 `fix_roundtrip --json` 的产物里逐条可见；
`C56` 让 `translate/*.py` 里凡带 `--selftest` 的模块逐个自证；
`test_r1386` 保证登记图的候选形状本机渲得动（例外表 cap=1）。

## 五条与判据自身有关的纪律（R1391 / R1394 / R1395 补记）

1. **带缓存的门必须声明 `READS`，且指纹**由它派生**：模块级 `READS = (...)`，
   调用点只写 `gate_cache.fingerprint(root, list(READS), __file__)`；
   `test_r1394` 用 AST 核"第二个实参就是 `list(READS)`"—— 调用点再抄一遍 glob 会分叉。
2. **glob 是路径语义（globstar），不是 `fnmatch`**：`fnmatch` 的 `*` 跨 `/`，
   会让 `translate/**/*.py` **盖不住** `translate/mir.py`（实测，R1395 修）。
   口径钉在 `test_r1395`：`*` 单层、`**/` 零或多层。R1392 那种"扫源码 `flow/` 字面量"的做法
   只能盖住 `flow/`，`translate/`、`docs/architecture/` 一概管不到 —— **声明为数据**才可持续。
3. **缓存重放的行必须含当前签名**：`gate_cache.has_line(hit, must=ROW_SIGNATURE)`。
   EO4 上线时 `check_translate_port` 命中旧缓存、重放了一行没有 `TP1–TP11` 的文本，
   `r62` 立刻红 —— 那不是缓存过期，是**重放内容的契约变了**。
4. **性能排查先 `time`，再 `cProfile`**：`check_ane` 21 秒里 19 秒在
   `subprocess.run(fix_roundtrip --fast)`，`time` 只能看到总量（`user` 仅 0.077s）。
   凡"某道门变慢"，先看它是否**嵌套重跑了另一道门**。
5. **判据第一次上线就抓到真问题，要记下来**：`EO4`（双 CR）首跑就抓到
   `docs/SUPERPOWER_REVIEW_R105.md` 一处 —— 说明扫面够宽，也说明这类"格式病"
   只靠人眼总会漏。

## `flow/` 的产物：哪些可删、哪些必须留（R1392）

| 文件 | 谁写 | 能删吗 |
|---|---|---|
| `flow/last-roundtrip.json` | `fix_roundtrip --json`（每跑一次覆盖） | **可删**：删了下一跑重建 |
| `flow/selftest-failures.txt` | `check_tool_selftests` 失败时（保留最近 20 段） | **可删**：只是现场 |
| `flow/eol-cache.json` | `check_eol_convention` | **可删**：删了只是慢一次 |
| `releases/.gate-cache.json` | 各门的 `gate_cache`（30 天裁剪） | **可删**：删了只是慢一次 |
| `releases/.tool-selftest-cache.json` | `check_tool_selftests` 的逐工具结论 | **可删**：删了那道门从 0.3 s 回到 17.6 s |
| `flow/failures.json` | `tools/brain.py`（大脑台账） | **禁删**：146+ 条教训的唯一来源 |
| `flow/fix-roundtrip.jsonl` | `fix_roundtrip --record` | **禁删**：ANE 的 7 天新鲜度靠它 |
| `flow/brain-usage.jsonl` | `brain.py consult` | **禁删**：AN4 的留痕 |
| `flow/rounds.jsonl` | `round_close.py` | **禁删**：每轮目标/结果/证据 |
| `flow/status-history.jsonl` | `check_all`（快照有变化才写） | **禁删**：退化/形态的唯一时间线 |
| `flow/gate-timing-history.jsonl` | `check_all`（每次都写） | **禁删**：逐门秒数趋势 |
| `flow/gate-timing.json` | `check_all`（每次都覆盖） | **可删**：下一跑重建 |
| `flow/roundtrip-families.json` | `fix_roundtrip --json`（盖时间戳） | **禁删**：四族"上次真跑"的唯一来源 |
| `flow/roundtrip-families-history.jsonl` | 同上（每次追加一行 coverage） | **禁删**：覆盖面斜率 |
| `releases/.ane-silent-cache.json` | `check_ane`（AN4 逐文件计数） | **可删**：删了慢一次（2.0→0.7 s 的那一层） |
| `flow/demo/**`（`.exe`/`.o`/`.hir`…） | `tools/demo_chain.py --all` | **可删**：R1427 起**不进版本控制**（每次真跑重生，避免工作区常年有噪声） |

判定口径：**"删了之后还能重建吗"** —— 能重建的都可删，不能的都是台账。

## `gate-cache` 的 30 天裁剪：代价写在这里（R1394）

`save_hit` 会丢掉 `at` 超过 30 天、或时间戳坏掉的条目。**代价**：某道门若长期不跑
（例如只在发版才跑），它的条目会在 30 天后消失，下一次要**重算一遍**（只是慢，不是错）。
这是可接受的：缓存的作用是省时间，不是留档案。

## 速度账（2026-12-08 实测，`--fast`）

| 门 | 冷跑 | 热跑 | 手段 |
|---|---|---|---|
| `check_ane` | 21.9 s | **2.0 s** | 读 `flow/last-roundtrip.json`（`fp` 一致 + `failed==[]`） |
| `check_tool_selftests` | 17.6 s | **0.32 s** | 逐工具缓存（`名字|size|mtime_ns`，只缓存通过，30 天裁剪） |
| `check_figure_glyphs` | 27.3 s → 0.63 s | 0.33 s | `_glyph_missing` 按（字体×字符）记忆化 |
| `check_translate_port` | **21.2 s**（R1410 前 107.9 s） | 命中即重放 | 修掉"用 `%TEMP%` 当 cwd 起 Octave"（111.8 s → 0.8 s 启动） |
| `check_c_frontend_shapes` | 11.0 s | **0.25 s** | 门级缓存（29 次子进程跑公开 CLI；指纹含 CLI/前端/夹具） |
| `check_ir_attribution` | 13.2 s | **2.8 s** | 算法：`_owner` 从"线性扫区间"改成"按行号二分"（111 万次调用） |
| `check_parity_registry` | 4.4 s | **0.25 s** | 门级缓存（4 次子进程跑公开 CLI；指纹 = CLI + 前端 + 本门） |
| `check_dual_track` | 3.8 s | **0.23 s** | 门级缓存（每例编一次 C 再跑；`--json` 分支不缓存） |
| `check_runtime_static` | 2.6 s | **0.22 s** | 门级缓存（cppcheck + gcov 共 6 次子进程） |
| `check_import_graph` | 1.85 s | **0.23 s** | 门级缓存（纯 AST 扫描；输入全仓 `*.py` + CONTRIBUTING） |
| `check_import_graph` | 1.85 s | **0.23 s** | 缓存键只含 `CONTRIBUTING.md` 的**单据标记集合**哈希（改无关段落不再作废） |
| `check_py_js_frontend_shapes` | 1.0 s | **0.25 s** | 门级缓存（2 次公开 CLI；与 `c_frontend_shapes` 同款） |
| `check_adversarial` | 4.6 s | **0.2 s** | 门级缓存；17 条边界/极限探针（AV1–AV4） |
| `check_ane` | 2.0 s | **0.70 s** | 逐文件 AST 计数缓存（AN4 扫 380 个 `.py`，只重解析改过的） |
| `check_doc_flags` | 1.66 s → **0.46 s**（R1417 收窄键后首次） | **0.25 s** | 门级缓存（5 次 `--help` 实测确定性；键含解释器版本） |
| `check_cerebellum` | 1.64 s | **0.23 s** | 门级缓存（先证确定性：两次 detail 逐字相同；**仓外 MIR 的身份也进键**） |
| `check_ir_attribution` | 2.86 s | **0.24 s** | 门级缓存（纯 AST 扫描；与上一条同款） |
| `check_boundary_reverse` | 2.6 s | **0.24 s** | 门级缓存（6 次公开 CLI；**原写的"必须每次真跑"是推脱** —— 用例是固定数据） |

**整体**：缓存全失效一次约 **200 s**；稳态 **13.2 s**（R1414 实测；趋势
56.4 → 45.1 → 32.6 → 28.2 → 22.3 → 19.0 → 16.4 → **13.9**）。

**指纹里放"被判据用到的部分"，不是整份文件**（R1415 / R1417）

已按这条改过的两道：

| 门 | 原来放什么 | 现在放什么 | 实测 |
|---|---|---|---|
| `import_graph` | 整份 `CONTRIBUTING.md` | `MARKER_RE` 抓出的**单据标记集合** | 加一行注释，键不变 |
| `doc_flags` | 三份 Markdown 全文 | `(脚本, 开关)` **配对集合** | 无关段落不改键；新增配对立即改键 |

⚠ `help_contract` **仍是整份 `*.md`**（R1431 又验了一次：源码里的 `.md` 字面量只有
`README.md` / `README_CN.md` / `CONTRIBUTING.md` 与一个 `*.md` 通配，但 `docs/KERNEL_RUN.md`、
`docs/PARITY_MATLAB_C_PY.md`、`vscode/README.md` 都是 `os.path.join` 拼出来的 ——
按字面量收窄**一定漏检**）。所以保留宽键，代价是文档轮 3.5 s：它要读"门表 + 退出码"段落，而那两段的边界
没有稳定标记，硬切会漏检 —— 所以保留宽键，代价是"文档轮"付 3.6 s。：`import_graph` 只用
`CONTRIBUTING.md` 里 `MARKER_RE` 抓出的标记集合 ⇒ 键里放集合的哈希即可，
改一句无关的话不再作废 1.9 s（已实测：加一行注释，键不变）。

**`ane` 不加整门缓存，但里面有逐文件缓存**（R1418）：整门不缓存是因为
ok/red 真的依赖每轮都变的台账；而 **AN4 的"`except: pass` 计数"只是逐文件 AST 统计**，
按 `(路径, size, mtime_ns)` 记忆后，只重解析改过的文件 —— 2.0 s → **0.70 s**。

**为什么 `ane` 不加整门缓存（R1416 复核）**：它的 ok/red **真的**依赖
`flow/failures.json`（AN3 要逐条校验"经验有没有见证"）—— 而这份台账
每轮 `brain.py record` 都会改。把台账放进键 ⇒ 每轮必重算；不放 ⇒ 可能会给出
**过期的见证结论**。所以选择不缓存、如实付 2.0 s。这比"看起来快了但结论可能旧"划算。

**`--json` 产物现在带四族汇总**（R1420 / R1421）：`families` 给出 `A/D/N/R` 各自

| 字段 | 回答的问题 |
|---|---|
| `rep` / `ran` / `ok` | 这一族**这次**跑了吗、过了吗 |
| `coverage` | 这一族**这次跑了几条 / 共几条**（例：冒烟档 `D=1/2`，因为 C55 在快档） |
| `last_ran` / `last_ok` | 这一族**上一次真跑/通过**是什么时候（读 `flow/roundtrip-families.json`） |
| `stale` | `last_ran` 超过 **14 天**（或从没跑过）⇒ `true` —— 不必人算日期 |

**`stale` 为什么是 14 天**：复现族是"时刻可重跑"的证据，两周不跑就足以让
"它还好使吗"变成猜测；再长（如 30 天）会让过期的结论冒充新鲜结论。
这个数字刻意保守 —— 代价只是多跑一次，而不是少一条证据。

**趋势**：每次真跑往 `flow/roundtrip-families-history.jsonl` 追加一行
`{"at":…,"coverage":{"A":"1/1","D":"1/2",…}}` —— 单点看不出"覆盖面在缩"，斜率才看得出。

`check_all` 汇总里也会打一行，**并标明档位**：
`四族覆盖 A1/1 D1/2 N1/1 R1/1（smoke 档）；无过期族（产物时间 …）`
—— 冒烟档的 `D 1/2` 与全量的 `2/2` 是两件事。趋势文件保留最近 **200 行**。

⚠ `coverage` 的分母来自**手写常量** `FAMILY_MEMBERS`：新加 `C5x` 用例若忘了登记，
分母会漏、`coverage` 会永远显示"满覆盖"。`test_r1422` 双向核对（缺登记 / 登记了不存在）。

`test_r1421` 保证这份台账**四键齐全且有时间戳** —— 缺文件不是"通过"，是"还没真跑过"。

**性能三档（`--fast`）**：稳态 **13.2 s** / 文档轮 **15.7 s** / 改工具轮 **20.0 s**。
口径：47 道门（跳过 `check_generated_compiles`）。

**"≥1s 且未走缓存"通常为空**：正常轮次 0 道；`help_contract` 只在"文档改过"那一轮出现（3.5–3.7 s）。：它是刻意的（读数必须新鲜，见下）。

**ANU 的指纹不含 `flow/failures.json`**（R1408）：它只影响"覆盖率读数"，不参与 ok/red；
放进去会让 ANE 每轮 `brain.py record` 之后都重算 19 s。代价是读数可能旧一轮。

**没有缓存的门必须写出理由**（R1401，`test_r1401`）：跑子进程却不缓存的，
要有 `NO_CACHE_REASON`；R1402 起还要求**含因由词**（不只是凑字数），
防止"不需要"这种空话。现为 7 道（`boundary_reverse` 已证明"必须每次真跑"是推脱，
加了缓存后退出这张表）。

**每次会多打一行"≥1s 且未走缓存 N 道"**（R1406）：那是**待办清单**——
指出"慢且没有缓存"的门。现在通常是 `ir_attribution` / `ane` / `import_graph` / `cerebellum`。
⚠ 该行的"命中"判定靠门输出里的 `[增量]` 字样；`gate_cache.hit_output` 一改文案，
这里就会全线误报（R1406 实测：46/47 全被记成"未命中"，把 20 s 读成 38 s）。

**两个"看起来没缓存、其实有"的门**（R1413 复核）：

| 门 | 慢的样子 | 真相 |
|---|---|---|
| `check_help_contract` | `check_all` 里 3.6 s | **已有门级缓存**，热跑 **0.26 s**；3.6 s 只在 `docs/`/`tools/` 变过时出现 |
| `check_architecture_docs` | 偶发 6.7 s | 单跑 0.25 s；系统扫描（见下） |

**`check_ane` 刻意没有外层缓存**：它打印的就是"此刻的读数"（台账条数、用量次数），
缓存会把读数停在上一轮。真正的判定（AN1–AN7）已由内部"复现重跑"缓存承担。

**"读文档"的门会偶发 6–7 s**（R1412 观测）：`architecture_docs` / `flow_figures` 单跑
**0.25 s**，但在 `check_all` 里会周期性出现 6.7 s —— 前后门在写文件，系统（杀软/索引）
在扫它要读的那些文档。**单跑一次就能区分**：0.25 s ⇒ 环境；持续 6 s ⇒ 代码。

**每轮都会变的文件，分两类**（R1428）：

| 类别 | 例子 | 处理 |
|---|---|---|
| **追加型历史**（有价值，要留） | `status-history.jsonl`、`gate-timing-history.jsonl`、`gate-timing.json`、`rounds.jsonl` | **继续跟踪**；"工作区有变更"是正常的，不是噪声 |
⚠ **`releases/vsix/*.vsix` 是例外，继续入库**：`releases/vsix/.gitignore` 里有一条
`!matlabc-2.4.8.vsix` —— 刻意只留**最新一个**，让"clone 下来就能装插件"。
所以"工作区有一个 vsix 变更"是**设计使然**，不是噪声（R1430 一度误删，已恢复）。

| **每次重写型产物** | `last-roundtrip.json`、`roundtrip-families*.json`、`test-durations.jsonl`、`vec_bench.json`、`verify_all.json`、`flow/demo/**` | **不跟踪**（`git rm --cached` + `.gitignore`），文件仍在盘上 |

**已知波动来源**（别当成退化）：① 改了某个工具 ⇒ `check_tool_selftests` 会重跑**那几个**，
输出里会打印"本轮重跑 N 个 / 命中 M 个"，耗时可从 0.3 s 弹到 18 s；
② `CACHE_VERSION` bump 或改 `gate_cache` ⇒ 全部缓存作废，首次约 200 s；
③ 改 `translate/` ⇒ `translate_port` 冷跑 108 s。

### `translate_port` 的 94 s 是"子进程 cwd"造成的（R1410 定论）

R1409 量到 87% 的时间在 `parity_report` 的 Octave 驱动，但那不是"Octave 算得慢"：

| 情形 | Octave 启动 | 说明 |
|---|---|---|
| 空目录里 `--eval "disp(1+1)"` | **0.8 s** | 正常 |
| `cwd=%TEMP%` 里同一句 | **111.8 s** | **启动时扫当前目录**，而开发机 Temp 堆了几万个文件 |

`parity_report` 的 `exist()` 探针就用了 `cwd=tempfile.gettempdir()`。改成刚建的空目录后：

**`check_reference_parity` 94.3 s → 2.0 s；`translate_port` 冷跑 107.9 s → 21.2 s**，
输出与 `probs` 完全一致（`PA4 已对拍 20 / 未对拍 1`）。

⇒ **分段缓存从来不是必需**；真正的问题是"起子进程的地方选了一个会被扫描的目录"。
由 `test_r1410` 钉住：`tools/*.py` 里不许出现 `cwd=tempfile.gettempdir()`。

### （历史）为什么"分段缓存"救不了它（R1409 的中间结论，已被上一条取代）

原计划是把它拆成"算子表快段 / 黄金+gcc 慢段"分别缓存。实测逐项计时后，结论变了：

| 子检查 | 耗时 | 性质 |
|---|---|---|
| `check_reference_parity` | **94.3 s** | 2 次子进程：`mir.py`（0.25 s）+ **`parity_report.py --octave`（≈94 s）** |
| `check_fidelity(with_c)` | 11.0 s | 21 个 golden 各编译一次 C |
| `check_m2c` | 1.9 s | 编译 Rust 发射器 + 跑 |
| 其余 8 项 | < 0.4 s | 纯读表/读源码 |

**87% 的时间是 `parity_report` 里那一次 Octave 驱动运行**（Octave 自身启动只要 0.8 s，
所以慢在**驱动的求值**上，不是在启动）。分段缓存只能省那 13 s，**动了 `translate/` 照样要重跑 94 s**。

⇒ **正确的下一步不是拆 TP，而是拆/治 `parity_report` 的 Octave 驱动**：
先看它的 `_driver` 到底让 Octave 干了什么（21 个函数各算一次？大矩阵？循环？），
再决定"减少每次调用的工作量"还是"缓存 Octave 的输出 JSON"。

**`translate_port` 仍是唯一的大石头**：冷跑 108 s（黄金 21 例 + gcc 21 例），
且它的输入面就是 `translate/**` —— 改一行翻译器就要付这个价。**分段缓存**（算子表快段 /
黄金+gcc 慢段）是下一步，未做。

**慢门的两种成因要分开治**：① **重复劳动**（子进程/解析跑了不该跑的）→ 加缓存；
② **算法差**（同一件事用线性扫描做 111 万次）→ 改索引/改数据结构。
`ir_attribution` 是 ② 的样本：没有子进程，纯粹是 `_owner` 线性扫。

**产物当证据的两条边界**（R1398）：
① `check_ane` 认 `flow/last-roundtrip.json`，但只认 **≤24 h**、且 `fp` 与当前输入一致、`failed==[]`；
② `fp` 的 glob 含 `c_runtime/**` —— 复现有编译 + 跑 C 的用例，漏了它就会"输入变了仍用旧结论"。

## `CACHE_VERSION` 变更的代价（R1395 实测）

`gate_cache.CACHE_VERSION` 一变，**所有门的缓存一起作废**：一次 `check_all --fast`
从稳态 **65 s** 涨到 **216 s**（其中 `translate_port` 单门 108 s）。
所以改缓存语义时，**提交信息里要写明"下次快档会变慢"**，别让人以为代码退化。

## 防御等级 + 对抗收敛（R1436，`tools/defense_tier.py`）

对抗不是越多越好。**分级**决定花多少算力，**收敛**决定什么时候停，**熔断**决定什么时候交给人。

| 档 | 触发特征 | 动作 |
|---|---|---|
| **L1** | 只有常规语句（含单层循环） | 只跑静态规则，**不召唤红队** |
| **L2** | 浮点除法 / 复数 / 混合精度 / 极大极小矩阵 | 红队 **1 轮** |
| **L3** | 嵌套循环 ≥2 层 / 降维（`sum` 等）/ 形状变换 | 红队 **3 轮** |

**有效对抗**的口径：红队必须给出与蓝队（产品）**不同**的判定，且能指向 MIR 的具体行。
**无效对抗**有三种，都要能识别：① 与蓝队结论相同（不增加信息）；② 同一特征已被更强规则覆盖（去重）；
③ **对正确代码报错**（假阳性 —— 本轮在 R1/R3 上各修过一次）。

### 自博弈收敛（`--selfplay`，R1437）

红队造毒、蓝队补丁、裁判按**语义等价率**判定 —— 率是**逐值**算的，不是"跑通即 100%"：

```
[红队毒药输入] extreme-add-chain：1000 个极端值（±inf / nan / -0.0 / 1e308 / 1e-308）逐个加 0.0
[蓝队防御补丁] inf-nan-literal（C 里 inf/nan 必须写成 (1.0/0.0)/(0.0/0.0)）
[等价性误差日志]
  round 1  scale=1.0     rate=1.0000  matched 1000/1000
  round 2  scale=1e+10   rate=1.0000  matched 1000/1000
  round 3  scale=1e+100  rate=1.0000  matched 1000/1000
[裁判结论] 收敛：3 轮 ≥ 99.9% ⇒ 登记模式 extreme-add-chain
```

* **加压**：三轮的 `scale` 是 1 → 1e10 → 1e100，探针值随轮次推向溢出/下溢两侧；
* **逐值**：一次编译、1000 个值一起过，`matched/1000` 才是"率"（`max_abs=0` 只能是布尔）；
* **登记**：收敛的模式写进 `flow/patterns.json`（同名幂等覆盖）；未收敛 ⇒ `exit(1)` + 熔断 dump。

### 编译器矩阵（R1438）

收敛之后再比一次**同一源码、两组标志**：

```
  matrix   O0 vs O2-ffastmath  n=1000 diffs=100（全部可解释：FTZ 次正规→0）
```

**实测发现**：`-O2 -ffast-math` 会开 FTZ/DAZ，把 `1e-308 + 0.0` 刷成 `0.0` ——
1000 个探针里正好 100 个。这是一类"看起来对、换编译器就变"的隐蔽条件。

口径：差异**必须全部可解释**（次正规→0）；出现别的差异（真正的重结合）⇒ 不收敛。
数值假设的全表见 `docs/NUMERIC_ASSUMPTIONS.md`（A1–A6，每条挂一个探针）。

**零编译判据**（R1442）：凡是"不需要编译"的规则都做成零成本探针 ——
`NA8` 的两条（`c-output-dialects` / `c-literal-dialects`）就是纯 Python 对表：
把 `nan` / `-nan(ind)` / `inf` / `±0` 这些**方言**钉住，门禁更密而不更慢。

**补丁必要性证明**（R1445）：`check_numeric_adversarial.py --prove` —— 把守卫换回旧写法
（`%.17g`），判据必须立刻变红；换回即复绿：

```
check_numeric_adversarial: 补丁必要 ✓（撤掉后 3 处变红：[(inf,'inf','(1.0/0.0)'), ...]）
```

**发版前单独一步**（R1440）：`check_all --with-selfplay` —— 自博弈 + 编译器矩阵约 13 s，
不进默认快档，但**失败会影响退出码**（跑了却 rc=0 比不跑更糟）。

**模式库可反查**（R1439）：每个模式有 `signature = sha256(名字|算子|值分布|探针数|编译器矩阵)`；
`--lookup` 直接看命中情况，命中即复用上次结论（不重编译）：

```
extreme-add-chain    sig=e06308eb42156c2c  命中：2026-12-10T00:54:23 rate=1.0
```

**熔断**：3 回合内红蓝未达成一致 ⇒ `exit(1)`，并把证据落到 `flow/breaker/<hash>/`：
`source.m` / `ast.json` / `ir.mir` / `red.json` / `verdict.md`。
`verdict.md` 结尾只有一句话：**是产品漏了，还是红队规则过严？**

## 数值对抗：NA1–NA6（R1434）

`check_numeric_adversarial.py` 测的是**数值语义**（强类型 C 底 vs 弱类型 MATLAB）：

| 判据 | 内容 |
|---|---|
| **NA1 溢出与传播** | `inf`/`nan`/`-0.0` 必须能编译、能跑、能比 |
| **NA2 病态矩阵** | Hilbert 12×12 MATMUL 的相对误差被量化并设上限（1e-10） |
| **NA3 混合精度** | `single` 要么按 f32 算，要么**登记**按 f64 算（`F32_WIDENED_TO_F64`）|
| **NA4 越界索引** | `i=0 / n+1 / -1` 必须**明确拒绝**，不许静默读相邻内存 |
| **NA5 语义等价率** | 边界值经 C 往返必须逐位相同（`%.17g` 是精确的）|
| **NA6 可复现** | 同用例编译运行两次，误差读数一致 |

**上线即抓到三个真问题**：
1. **C 生成器写裸 `inf`** —— `double ad[1] = {inf};` 在 C 里是"未声明标识符"，
   生成的程序**直接编译失败**；`Inf`/`NaN` 在 MATLAB 里却是合法常量。
2. **NaN 输出解析崩** —— MinGW 打 `-nan(ind)`、glibc 打 `nan`，`float()` 直接 ValueError。
3. **`single` 被静默升成 f64** —— "更准但与 MATLAB 不等价"，已登记为已知差异。

## 对抗测试：AV1–AV4（R1433）

`check_adversarial.py` 不证明"正常输入算得对"，只证明**病态输入打不崩产品**：

| 判据 | 内容 |
|---|---|
| **AV1 不崩** | 任何探针的输出里都不许出现 Python traceback |
| **AV2 不挂** | 每条独立 20 s 墙钟上限，超时判红 |
| **AV3 不撒谎** | 标"应成功"的必须 rc=0 且产物非空；病态输入必须**明确拒绝**（rc≠0 且有说明行）—— 返回 0 却不产出东西最危险 |
| **AV4 可复现** | 同一条探针对跑两次，MIR 逐字节相同 |

17 条探针：空文件 / 只有注释 / 缺 `end` / 同名函数 / BOM / CRLF / 二进制 / 50 KB 单行 /
200 层括号 / 500 项连加 / 200 个函数 / 100 层嵌套 / 除零 / NaN+Inf / 中文串 / 自递归 / 括号汤。

**上线即抓到两个真问题**：同名函数被静默产出两段 `func:f`（已改为 rc=1 + 说明）；
`--json` 输出后面跟着摘要行，下游 `json.load` 直接 "Extra data"（已改为纯 JSON）。

## 教训的阅读顺序：先通则、再看实例（R1425）

`flow/failures.json` 现在带一个**只读索引** `groups`：

```json
"groups": {
  "cache-key":            {"rule": "指纹/缓存键覆盖'判据消费的那部分输入'，且不含自己的输出", "ids": [...], "count": 12},
  "must-rerun":           {"rule": "'必须每次真跑'要先用两次实测证伪", "ids": [...], "count": 4},
  "perf-triage":          {"rule": "门变慢先分型：重复劳动/算法差/真干活", "ids": [...], "count": 14},
  "criteria-quality":     {"rule": "判据自身会坏：坏样本自证/两向实测/逐字重放/比例自检", "ids": [...], "count": 18},
  "reporting":            {"rule": "报表要回答'谁没跑/上次何时'，并出现在人一定看的那一屏", "ids": [...], "count": 9}
}
```

**它不改任何条目**（id / 见证 / 轮次原样），只提供"从通则进入实例"的入口。
`test_r1425` 双向核对：引用必须存在、一个 id 不许进两组、空组算错。
`round_close` 每次收尾会打 `归并索引覆盖 N/M 条`，让"以为归并了"与"真的归并了"分开。

## 新门模板：一次写对（R1403）

这道仓库给门攒了三样"必须一起想"的东西，新门照这个顺序写就不会返工：

1. **`ROW_SIGNATURE`**（判据族编号）—— 唯一事实源，别处只引用它；
2. **`READS`**（我读哪些输入）—— 指纹据此派生，**调用点只写 `list(READS)`**；
3. **`NO_CACHE_REASON`**（我为什么不缓存）—— 仅当确实不缓存时写，且要含动词短语。

配套三条自问（都被判据咬住了）：

| 自问 | 判据 |
|---|---|
| 它慢在哪？子进程还是算法？ | 先 `time`，再 `cProfile`（见"门变慢先分型"） |
| 缓存键覆盖了它读的一切吗？ | `test_r1394`（READS ⊆ 指纹，且禁别名） |
| 写 `*.py` 是"本该如此"还是"偷懒"？ | `test_r1394`：裸通配必须配 `WHOLE_REPO_SCAN` 理由 |
| 不缓存的那道，理由站得住吗？ | `test_r1401`（≥12 字 + 含动词） |

## 两份历史的差别：**刻意如此，靠 `scope_ran` 对齐**（R1405）

| 文件 | 什么时候写 | 带什么 |
|---|---|---|
| `flow/status-history.jsonl` | 只在**快照有变化**时追加（去重） | `scope_ran` / `scope_all` / `total_s` |
| `flow/gate-timing-history.jsonl` | **每次**运行都追加（含 `--only`） | `scope_ran` / `total_s` / 逐门秒数 |

两者写入条件不同，所以"最后一行"不一定是同一次运行。`test_r1404` 因此**先比 `scope_ran` 再比秒数**
（容差 `max(1 s, 5%)`）—— 不这么做就是在比两次不同的运行。

## 七处

| # | 位置 | 要求 |
|---|---|---|
| 1 | `tools/check_<name>.py` | 门本体；必须有 `ROW_SIGNATURE`（形如 `XX1–XX2`） |
| 2 | `tools/release.py` 的 `GATES` | 登记进发版清单（否则发版不跑它） |
| 3 | `tools/check_help_contract.py` 的 `GUARD_CONTRACT` | 退出码契约；**描述里必须逐字含 `ROW_SIGNATURE`** |
| 4 | `README_CN.md` 质量门表 | 一行；**该行必须含签名**（P5 会核对） |
| 5 | `README.md` 质量门表 | 同上（两侧行数必须一致，P4 会核对） |
| 6 | `tools/check_all.py` 文档串里的 ASCII 树 | 一行 `├─▶ check_x.py  说明（契约 XX1..XX2）`；**漏行会红（H2e）** |
| 7 | 散文里的门数 | `CONTRIBUTING.md` / 两份 README / `matlabc_help.py` 里「N 道门」要同步 |

## 两处只有撞到才知道的细节

### H2b：判据前缀必须出现在**以它开头**的字符串字面量里

```python
# ❌ 静态门看不见：前缀是独立字面量 + 拼接
probs.append("%s %s" % ("GX1", why))

# ✅ 字面量本身以判据前缀开头
CHECKS = (("GX1", ..., "GX1 示例工程转出的 C 编译不过"),)
```

否则 `check_help_contract` 报「幽灵声明」：声明了 `GX1` 却在源码里发不出。

### H2e：`check_all.py` 的 ASCII 树也要补

树在 `tools/check_all.py` 的**模块 docstring** 里（不是 README）。行形如：

```
        ├─▶ check_generated_compiles.py  生成的 C 必须能编译 + 丢弃调用不退回 unmapped（契约 GX1..GX2）
```

注意签名用 `..`（两个点），不是 `–`。

## 一次做完的脚本骨架

```python
# 七处各一个 edit()，每处都用「已存在就不改」的幂等写法
edit("tools/release.py", g, "GATES 登记")
edit("tools/check_help_contract.py", hc, "GUARD_CONTRACT")
edit("README_CN.md", mk_row(cn=True), "质量门表")
edit("README.md", mk_row(cn=False), "质量门表")
edit("tools/check_all.py", tree, "ASCII 树")
for rel in ("CONTRIBUTING.md", "README.md", "README_CN.md", "matlabc_help.py"):
    edit(rel, count, "散文门数")
```

按顺序改、每步幂等，跑 `check_help_contract` / `check_readme_parity` / `check_release_gates`
三门即可定位剩余问题；全绿后再 `release.py --apply`。

## 已验证的一次完整实例

`tools/check_generated_compiles.py`（GX1–GX2，17 道发版门里的第 17 道）——
登记后 `check_help_contract: OK`、`check_readme_parity: OK`、17 道门全绿。
