# 参与贡献（Contributing）

欢迎给 `malabc`（`matlabc` 引擎）提 Issue / PR。本文件说明本地开发、测试与提交约定。

## 环境

- **Python 3.6.5+**（工具自身严格兼容 3.6.5，CI 用 `--check-py36` 兜底校验）。
- **零第三方依赖**：只用标准库，无需 `pip install`（想用 `matlabc` 命令可 `pip install -e .`）。
- 可选：打包单文件可执行程序见 `build_dist.py` + `build_release.bat/.sh`。

## 规矩与执行者（R1555）

规矩若没有执行者，就只是文字。下表是**已有门禁/夹具**在守的部分；未列出的靠评审。

| 规矩 | 守它的是 |
|---|---|
| 新写 `except` 不许裸 `pass` | `check_ane`（AN4 计数） |
| 每轮 goal/result/evidence | `check_brain_growth`（BG9） |
| 新增 Popen 要登记、切 stdin | `check_subprocess_hygiene`（S1–S5） |
| 新增判据要同步签名/契约/README | `check_help_contract`、`check_readme_parity` |
| 判据覆盖的输入要进指纹 | 各门 `READS` + `gate_cache`（无独立门） |
| 报告每节必须有自证 | `dashboard --selftest`（每节一条断言） |
| 截断要断在标点 | `dashboard --selftest`（`_clip` 夹具） |
| 机器视图不许混散文 | `check_trend --selftest`（`--no-lines` spy） |
| 门/测试列按 import 关系 | `dashboard --selftest`（`_imports_of` 夹具） |

## 目录（按用途分三类）

**① 判据设计**（写什么、怎么判才不假绿）

  - [自证读数的约定（R1502）](#自证读数的约定r1502)
  - [验证命令：看退出码，不要只 `grep`（R1424）](#验证命令看退出码不要只-grepr1424)
  - [报告里的每一节都要有一条自证（R1544）](#报告里的每一节都要有一条自证r1544)
  - [新判据上线前，先量它在现状下会红多少条（R1502 / R1510）](#新判据上线前先量它在现状下会红多少条r1502--r1510)
  - [判据设计：两表比对前，先问「它们是不是同一套词表」（R1489）](#判据设计两表比对前先问它们是不是同一套词表r1489)
  - [写一条新判据：五件套（R1419 汇总）](#写一条新判据五件套r1419-汇总)
  - [新加的统计行，先看比例是否荒谬（R1406 / R1407）](#新加的统计行先看比例是否荒谬r1406--r1407)
  - [加新门之前先跑 `--list-prefixes`（R189 起）](#加新门之前先跑---list-prefixesr189-起)
  - [写判据前先 `--probe` 一次（R180 起）](#写判据前先---probe-一次r180-起)
  - [基准（性能）判据](#基准性能判据)

**② 写盘与追加**（怎么把改动落到文件里）

  - [改动落盘的四条硬规则（都来自真实事故，不是假想）](#改动落盘的四条硬规则都来自真实事故不是假想)
  - [用脚本改仓库文件时的两条硬规则（R110 / R157）](#用脚本改仓库文件时的两条硬规则r110--r157)
  - [改源码结构：只用**行锚定插入**，不用跨行正则（R1426 / R1427）](#改源码结构只用行锚定插入不用跨行正则r1426--r1427)
  - [新增落盘字段，必须同轮接上读方（R1556 / R1557）](#新增落盘字段必须同轮接上读方r1556--r1557)
  - [写文件的功能：要能说出“怎么验证它真的写进去了”（R1469）](#写文件的功能要能说出怎么验证它真的写进去了r1469)
  - [把代码模板放进字符串 ⇒ 必然写错转义（R1460）](#把代码模板放进字符串--必然写错转义r1460)
  - [改仓库文件：用 `tools/patch_text.py`，不要现写脚本（R422）](#改仓库文件用-toolspatch_textpy不要现写脚本r422)
  - [`releases/gates-last-run.json`：入库，且每次发版都会变（R425）](#releasesgates-last-runjson入库且每次发版都会变r425)

**③ 工序与登记**（谁在什么顺序上跑、要登记哪些地方）

  - [给门加缓存时的两条硬规则（R1391 / R1392）](#给门加缓存时的两条硬规则r1391--r1392)
  - [修复写在 `if 变化才修` 里之前，先问「值没变但状态更旧」怎么办（R1490）](#修复写在-if-变化才修-里之前先问值没变但状态更旧怎么办r1490)
  - [新写 `except` 必须有交代：`pass` 是会被计数的（ANE 第七条）](#新写-except-必须有交代pass-是会被计数的ane-第七条)
  - [截断要断在标点：硬切会让人以为原文如此（R1544）](#截断要断在标点硬切会让人以为原文如此r1544)
  - [新增 Popen / subprocess 捕获点，必须登记（R1548）](#新增-popen--subprocess-捕获点必须登记r1548)
  - [「不该调用」要用计数 spy 证明（R1541）](#不该调用要用计数-spy-证明r1541)
  - [机器视图里不许混入散文（R1536）](#机器视图里不许混入散文r1536)
  - [量完可以否决，否决也要留证据（R1537）](#量完可以否决否决也要留证据r1537)
  - [对称的列要一起改（R1533）](#对称的列要一起改r1533)
  - [改产品代码的顺序：先 `check_ane`，再 `check_all`（R1489）](#改产品代码的顺序先-check_ane再-check_allr1489)
  - [`KIND_NAMES` 的 assert 是刻意的（R1489）](#kind_names-的-assert-是刻意的r1489)
  - [全量 pytest 是制度，不是爱好（R1475）](#全量-pytest-是制度不是爱好r1475)
  - [同一个文件连续三次改坏 ⇒ 停下来整文件重写（R1460）](#同一个文件连续三次改坏--停下来整文件重写r1460)
  - [改配置类文件：先问"生效的是哪一条"（R1430 / R1431）](#改配置类文件先问生效的是哪一条r1430--r1431)
  - [给门加缓存之前，先回答三问（R1416）](#给门加缓存之前先回答三问r1416)
  - [起子进程：cwd 也是性能输入（R1410 / R1411）](#起子进程cwd-也是性能输入r1410--r1411)
  - [新增一道门：要同时改的六处（R413）](#新增一道门要同时改的六处r413)
  - [两条已知的「产品决定」（不是 bug）](#两条已知的产品决定不是-bug)
  - [改 `matlabc_lsp.py` / `vscode/` 后必跑的三条（R151 起）](#改-matlabc_lsppy--vscode-后必跑的三条r151-起)
  - [改任何 CLI 入口后的全场景扫测（R160 起）](#改任何-cli-入口后的全场景扫测r160-起)
  - [改 `main` / 分析入口后的五条冒烟（R119 起，R147/R164 扩）](#改-main--分析入口后的五条冒烟r119-起r147r164-扩)
  - [形状边界：只承诺 ≤2-D（R1566）](#形状边界只承诺-2-dr1566)
  - [条件与逻辑降级（R1573–R1574）](#条件与逻辑降级r1573r1574)
  - [语料指纹（`corpus_fp`，R1577/R1582）](#语料指纹corpus_fpr1577r1582)
  - [新增一个算子：六处同步 + 两样证据（R1568）](#新增一个算子六处同步--两样证据r1568)
  - [提交约定](#提交约定)
  - [代码风格](#代码风格)
  - [import 图纪律：模块级 import 必须无环（R52）](#import-图纪律模块级-import-必须无环r52)
  - [深度分析归档](#深度分析归档)
  - [任务类型轮转](#任务类型轮转)

## 自证读数的约定（R1502）

`SELFTEST COUNTS {"bad": N, "good": M}` 是**读数**，不是**判决**：

- `tools/check_*.py` 大多数在自证里**判夹具样本**，`bad` 是被判坏的样本数，因此
  `bad: 33 且 rc==0` 是合法组合；
- 唯一契约是：**退出码 0** + **该行存在**（runner 只认这两条）；
- 不要把「`bad>0` ⇒ 必须红」当判据 —— R1502 实测：那样会让十四道 check_* 脚本一起变红，
  而它们都没错。

## 本地验证三步

```bash
# 1) Python 3.6 语法兼容门禁（扫自身 *.py）
python matlabc.py . --check-py36 --max-warnings 0

# 2) 核心测试套件
python tests/test_matlabc.py

# 3) 对示例做静态分析，确认主流程无回归
python matlabc.py tests/sample_m -o demo.md --html demo.html --browse --offline

# 4) 登记制护栏（55 道，每道都会跑 --selftest；门数少于下限也会红）
python tools/check_all.py
```

> 以上等价于仓库的 GitHub Actions（`.github/workflows/ci.yml`）。
> 第 4 步**必须也能红**：任何一道护栏加进来却不带 `--selftest`，
> `check_all.py` 与 `test_r30_static_guards_all_clean` 都会判失败 ——
> 一道只会变绿的门等于没有门，一道会**永远挂住**的门比没有门更糟。
> 新增护栏时还要把 `check_all.py` 的 `MIN_GUARDS` 上限同步上调：删掉一道门
> （改名 / 移目录）后 rc 仍会是 0，**只有门数棘轮能抓住这件事**。

## 改动落盘的四条硬规则（都来自真实事故，不是假想）

1. **探针与一次性脚本一律放仓库外**（例如 `E:\matlabc\_r31\`）。
   它们不进 git 工作区，也不会被误当成产品代码。

2. **落盘任何代码块之前，先写成纯文本文件并用 `ast.parse` 自检**，通过后再写入。
   **禁止**用 shell 内联字符串（`python -c "..."`）传递含**反引号**或**转义序列**
   （`\n` / `\x90` / `\{`）的内容 —— shell 会先做命令替换与转义解释：
   - 反引号被当作**命令替换**执行 ⇒ 文档里的 `` `--help` ``、`` `matlabc_mcp.py` `` 直接消失；
   - `\x90` 被当作 Unicode 转义 ⇒ 落盘成 U+0090 的 UTF-8 编码（字节 `C2 90`），
     含非 ASCII 字面量的 `bytes` 随即被 `ast` 拒绝。

3. **读写往返必须显式指定换行模式。** 本仓 blob 全为 **CRLF**：
   `open(p, encoding="utf-8")` 读入会把 CRLF 归一成 LF，若再以 `newline=""` 写出，
   **整份文件的行尾都会被改写**，git diff 表现为「全文件重写」，真实改动被淹没。
   改完必须自查 `bare_LF == 0`，并用 `git diff --numstat` 确认只有预期的增删行数。

4. **测量工具自身的 bug 会伪造出被测对象的 bug —— 所以两向自证必须「先跑通，
   再宣布通过」。** 顺序反了，你会拿一把坏掉的尺子去宣布「尺寸合格」。
   已真实发生过两次：
   - 探针里一个未标注的 `limit=5` 截断，把「扫描到 348 个」误报成「只有 5 个」；
   - `check_help_contract.py` 的 R1 依据正则 `\breturn\s+0\b` 会在 `return 0.0`
     上命中（`0` 与 `.` 之间就是词边界），于是一个**返回浮点数的函数**被当成了
     「退出码 0 的依据」——它被同文件的 R1b（陈旧登记检测）抓了出来。

   落到 checklist：
   - [ ] 任何新护栏**先**跑 `--selftest`，确认坏样本真的变红、好样本真的放行，
         且打印了 `SELFTEST COUNTS {"bad": N, "good": M}`；
   - [ ] 再跑 plain 模式，最后才把「真实仓库 0 违规」当作结论；
   - [ ] 自证断言写的是**判据的检测结果**，不是「我的断言成立」——两者极易写反；
   - [ ] 新结论与上一次不同时，先重跑对照，再下判断。

5. **新增 / 删除一道门 = 一次整树重跑，且必须与「门数同步」同提交。**
   原因是一条链：门数散文写在 `matlabc.py` 的 docstring 里（**N2 要求它必须存在**，
   去掉数字会被判「覆盖被静默取消」），而 `matlabc.py` 的 sha256 被
   `check_kernel_snapshot` 的 **W2** 钉死。于是「加一道门」牵动 **7 个文件**：

   | 落点 | 判据 |
   | --- | --- |
   | `tools/check_all.py` 的 `MIN_GUARDS` | 门数棘轮 |
   | `tools/check_all.py` 的 docstring 树 | `check_help_contract` 的 H2 |
   | `tools/check_help_contract.py` 的 `GUARD_CONTRACT` | H1 / G0b |
   | 两份 README 的质量门表 | `check_readme_parity` 的 P4 / P5 |
   | `matlabc.py` docstring 的门数 | N1 / N2 |
   | `README*.md` / `CONTRIBUTING.md` 的散文数字 | N1 |
   | `docs/KERNEL_RUN.md` 的 `provenance.matlabc_sha256` | W2 |

   **实测代价**（R115–R116，门数 23 → 28）：改 7 个文件 + 整树重跑
   **1233.4 秒**（C 臂，62,704 文件）+ 2.4 秒（asm 臂）。
   **不要试图把门数从 `matlabc.py` 移出来解耦** —— N2 已经证明这条路不通。

## 用脚本改仓库文件时的两条硬规则（R110 / R157）

1. **写**：`io.open(path, "w", encoding="utf-8", newline="")`。
   不加 `newline=""`，`\n` 会被转成平台默认（Windows 上是 CRLF，看起来"对"，
   但和仓库约定的 CRLF 混在一起会产生 `\r\r\n`）。

2. **读**：`io.open(path, "r", encoding="utf-8", newline="")`。**这条更隐蔽**：
   不加 `newline=""`，Python 的 universal newlines 会在**读取时**就把 `\r\n`
   变成 `\n`——于是 `read()` → 拼接 → `write()` 一次就把整个文件改成 LF，
   而你以为只追加了几行。

**实测记录**：这个坑已经踩了三次（R110 的 68,456 行 diff、R132 的 4 个
`candidate.json`、R157 的 135 行），三次都被 `check_eol_convention` 的 **EO1**
抓到——**只有第三次是在提交前**。前两次是靠 `check_kernel_snapshot` 报
「字节数少了 34,228」才发现的。

## 给门加缓存时的两条硬规则（R1391 / R1392）

1. **先写 `READS`，再写指纹**：模块级 `READS = (...)` 声明"我读什么"，
   `test_r1394` 核"声明 ⊆ 指纹"。**指纹必须覆盖它真正读的东西**：代码 + 数据。`check_ane` 曾在指纹里只算
   `translate/**` 与工具本体，而它同时读 `flow/failures.json`（覆盖率读数）、
   `flow/brain-usage.jsonl`（AN4）、`flow/ane*.json`（AN1–AN3）—— 那些文件变了，
   缓存仍会命中，**用旧结论回答新问题**。`test_r1392` 现在会扫这道口子。
2. **重放的那一行必须含当前签名**：`gate_cache.has_line(hit, must=ROW_SIGNATURE)`。
   EO4 上线时 `check_translate_port` 重放了一行没有 `TP1–TP11` 的旧文本，`r62` 当场红。

**快档的时间有两个数**：稳态约 **70 s**，**缓存全失效那一次约 115 s**。
看到 115 s 不必惊慌，先确认是不是刚改过 `docs/` 或 `tools/`（所有门的指纹都含
`__file__`，改一处就重算）。写文档时不要只写小的那个。

配套一条排查习惯：**门的耗时先 `time`，再 `cProfile`**。`check_ane` 21 秒里 19 秒在
`subprocess.run(fix_roundtrip --fast)` —— `time` 只看到总量（`user` 仅 0.077s），
cProfile 才指出是**嵌套重跑了另一道门**。

## 改源码结构：只用**行锚定插入**，不用跨行正则（R1426 / R1427）

一次真实事故：想给**五道**不缓存的门插 `CACHE_DECISION`，写成

```python
re.sub(r"CACHE_DECISION = \{.*?\n\}\n", new_block, src)   # ← 危险
```

非贪婪跨行匹配以"**下一个** `}`"收尾 —— 而那个 `}` 属于**后面**的字典。
结果 `check_baseline.py` 被删掉 **285 行**、`check_known_red.py` 被删 **14 行**。

规矩：

* 改源码结构 → **逐行读、在某行之后插入**（行锚定）；
* 跨行 `re.sub` **只能**用于文本处理（HTML/报告），且必须登记理由；
* 复原被删的文件后，**立刻单跑那道门**（本轮靠 `check_all` 才发现 `_ROOT` 失效）。

`test_r1427` 现在要求所有跨行 `re.sub` 都登记（现为 3 处，全是 HTML/报告处理）；
`flags=re.S` / `re.DOTALL` 与 `(?s)` **同等对待**（否则换个写法就绕过）。
⚠ 判据只切**该调用自己的括号区间** —— 用固定字窗口会扫到下一行，把单行替换误判成跨行。

## 验证命令：看退出码，不要只 `grep`（R1424）

一次真实事故：`check_all` 因为漏插一个 helper 直接 `NameError` 崩了，
而我用 `| grep 四族覆盖` 看输出 —— **traceback 被 grep 过滤掉**，屏幕上只剩"没有这行"，
差点判成"功能没生效"。

规矩（两条任选，最好都做）：

```bash
python tools/check_all.py --fast > /tmp/out.txt 2>&1; echo "rc=$?"   # ① 先看退出码
grep -E "四族覆盖|Traceback|Error" /tmp/out.txt                      # ② grep 时把错误模式一起带上
```

## 修复写在 `if 变化才修` 里之前，先问「值没变但状态更旧」怎么办（R1490）

`gate_register` 曾在 `if old != new:` 里刷新图 —— 于是**回滚**场景（计数回到 51、图还是 52）
永远修不好，因为"值没变"。正解：**调用方无条件调，跳过判断放进被调函数**（指纹在数据里）。

以后写这类"变化才修"，先列三种场景：值变新 / 值变旧 / 值不变但下游更旧。第三种最容易被漏。

## 新写 `except` 必须有交代：`pass` 是会被计数的（ANE 第七条）

`check_ane` 的 AN4 统计仓库里 `except ...: pass` 的处数，并与基线比对。
R1511 实测：我在 `dashboard.py` 里加了一个静默 `except (IOError, OSError): pass`，
处数 186 → 187，门立刻红 —— **它抓到的是真问题，不是假红**。

写 `except` 时只允许两种落法：
- **处理**（重试 / 兜底值），或
- **记录**（计数并显式报出，例如 `_unread.append(路径)` 最后打印）。

## 报告里的每一节都要有一条自证（R1544）

`dashboard` 曾经有一整节（模块实现度）**零覆盖**：改坏它不会被任何东西发现。
规矩：**新增一节 = 新增一条断言**（哪怕只断言小节标题渲染出来）。

## 截断要断在标点：硬切会让人以为原文如此（R1544）

`…[:60]` 切在词中（`ANE规范…md`），读者分不清是省略还是原文就断在那里。
先找最后一个标点再省略，并给 `_clip` 配一条夹具。

## 新增 Popen / subprocess 捕获点，必须登记（R1548）

`check_subprocess_hygiene` 的两个表是**双向**的：代码里有而表里没有 → 抓；
表里有而代码里没有（陈旧）→ 也抓。所以：

- 每个 `Popen` 要有 `stdin=DEVNULL`（否则它会等输入，把整条链挂住）；
- 每个捕获点登记进 `POPEN_STREAMING`（键 `<相对路径>|<限定函数名>`，值写**为什么可以**）；
- `subprocess.run(...)` 一律带 `timeout`（静态能看出来的，不登记）。

## 「不该调用」要用计数 spy 证明（R1541）

断言"某函数没被调用"，看输出形状是**不够**的：`--no-lines` 曾经仍然渲染文本、
再把结果丢掉，而输出里确实没有 `lines` 字段。

做法：把目标函数换成计数包装，跑一次，断言计数为 0。

## 新增落盘字段，必须同轮接上读方（R1556 / R1557）

`report_refreshed` 与 `attempts` 都犯过同一个错：**写进 JSON 了，但没人读** ——
于是"记了"和"没记"在读者眼里没有区别。

规矩：加字段的那一轮，要么在某个输出里显示它，要么在注释里**明说"暂无读方"**。
第二次出现时（`attempts`），我一开始还读错了台账（`check-all-history` 里没有它，
它在 `flow/rounds.jsonl`）—— 读方不仅要存在，还要**读对文件**。

## 机器视图里不许混入散文（R1536）

`--json` 一旦打印任何非 JSON 行，管道就解析不了。所以**json 分支要早返回**，
而不是给每处 `print` 加 `if not json` —— 后者每加一句散文就要记得加一次条件。

## 量完可以否决，否决也要留证据（R1537）

「先量后立」的另一半是：**量完发现不值得，就明确否决并记下数字**。
R1535 实测 `join` 2309 处只有 1 处特殊且合法 ⇒ 不立判据。否决也是结论，别让它悄悄消失。

## 对称的列要一起改（R1533）

报告里「门」与「测试」是同一类数字。只给一列加名字、另一列留裸数字，等于**半个修复**：
读者会以为另一列"本来就没有名字"。改一列之前，先问"对面那一列呢"。

## 新判据上线前，先量它在现状下会红多少条（R1502 / R1510）

两次都是同一个错：**判据比事实宽**。
- R1502：要求 `bad>0 ⇒ rc≠0` → 十四道门立刻变红，而它们都没错；
- R1510：要求 tools 下每个开关都有文档 → 203 个开关里 147 个是内部调试用。

判据：**先在现状上跑一遍，红 > 5 条就先怀疑判据，别改被测对象。**

## 判据设计：两表比对前，先问「它们是不是同一套词表」（R1489）

`ADVICE` 与 `_KIND_RULES` 都带分类名，看着像同一件事，其实不是：前者是"卡点 → 建议"
（含其它分析器的卡点），后者是语句分类。**按"全等"比会造出一片假红**（call2/idx2/
shadowed 与 pc_form/nested 的差集）。

正确的问法是：**这两张表在回答同一个问题吗？**
- 若是 ⇒ 才能要求全等；
- 若不是 ⇒ 只要求**其中一方对另一方的覆盖**（例如"用户看到的分类必须有建议"）。

## 改产品代码的顺序：先 `check_ane`，再 `check_all`（R1489）

`translate/mir.py` 这类产品文件一改，`check_all` 会连带重跑 `translate_port`（~24 s）与
`c_frontend_shapes`（~12 s）。如果改坏了某条铁律，`check_all` 要等很久才汇总告诉你。
先跑 `python tools/check_ane.py`（秒级），能第一时间看到"绝对防御"那七条是否还成立。

## `KIND_NAMES` 的 assert 是刻意的（R1489）

`translate/mir.py` 里有一行 import 期断言：

```python
assert KIND_NAMES == tuple(n for n, _ in _KIND_RULES), "KIND_NAMES 与 _KIND_RULES 不同步"
```

它意味着：**只改一边就会在 import 时炸**。这不是 bug，是"两份清单不许漂"的执行机制 ——
加分类时记得两处一起改。

## 全量 pytest 是制度，不是爱好（R1475）

`MIN_GUARDS == 48` 这条棘轮红了 **19 轮**没人知道 —— 因为每轮只跑 `-k` 子集和
`check_all --fast`，那份 14 分钟的全量套件从来没跑过。**子集跑法看不见跨文件棘轮。**

规矩：

1. 改门数/改图/改文档计数时，**同一提交**里抬棘轮；
2. 每 10 轮（或每次发版前）跑一次 `python -m pytest tests/ -q`，把
   `N passed / M failed` 记进 `flow/` 的轮次台账；
3. 全量红了的项，**先分类**（功能缺陷 / 治理漂移）再改 —— 本轮 8 项红全是后者。

## 写文件的功能：要能说出“怎么验证它真的写进去了”（R1469）

`check_all` 声称“耗时历史已带 `cached`”，一年后实测最后一行的键里没有它 —— 因为当时
只改了代码、没读产物。同理，`gate_register` 改完要跑 `add_gate --check` 才叫完成。

规矩：凡“写文件/写状态”的改动，收尾时必须**回读**一次产物（读最后一个 JSON 的键、
`grep` 新插入的行），并把这条回读写进提交说明或自证里。

## 同一个文件连续三次改坏 ⇒ 停下来整文件重写（R1460）

**更早的刹车**（R1464）：同一**能力**两次实现失败 ⇒ 停下来换设计，把"为什么失败"记进大脑。
本轮"自动登记"就是这样：两次插入大段代码都失败，第三次改为"从空文件写、先只做三处"才落地。

`gate_heatmap.py` 与 `add_gate.py` 都出现过"补丁打到第五次还在报语法/键错误"：
第三次以后，局部补丁在累积的上下文里已经很难对齐，继续打补丁只是在**给错误加层**。

规矩：**同一文件第 3 次 edit 失败**就二选一并说清楚：

1. `git checkout <file>` 回到上一个好版本，从头重做；
2. 整文件重写（Write 一次写完），再用 `ast.parse` + 自证跑一遍。

## 把代码模板放进字符串 ⇒ 必然写错转义（R1460）

生成骨架时把整份 `.py` 塞进 `"""..."""` 常量，结果连续三次生成出 `SyntaxError`
（`\"\"\"`、`\n`、引号互相打架）。正解：**模板独立成文件**（`tools/_gate_scaffold.py.tmpl`），
生成时只做占位符替换，并**写完立刻 `compile()`** —— 编不过就删掉，不留坏文件。

## 改配置类文件：先问"生效的是哪一条"（R1430 / R1431）

`.gitignore` 可以层层嵌套、还可以用 `!` 取反。本轮我把 `releases/vsix/*.vsix`
移出版本控制，结果它仍显示为未跟踪 —— 真正的规则在**目录级** `releases/vsix/.gitignore`：

```text
!matlabc-2.4.8.vsix        # 刻意只留最新一个：clone 下来就能装插件
```

规矩（适用于 `.gitignore` / `pyproject` / CI 配置）：

1. 改之前先 `git check-ignore -v <路径>` —— 看**生效的是哪一条**；
2. 在同一目录下找 `.gitignore` 与取反行，别只看根目录；
3. 删规则前问一句"这是噪声还是产品决定"。

## 写一条新判据：五件套（R1419 汇总）

这几年返工最多的是"判据本身坏了却没人知道"。五件套是按发生频率排的：

| 件 | 做什么 | 对应判据 |
|---|---|---|
| ① **坏样本自证** | 先喂一段**合成违规**，判据必须抓到；再喂一段**不该抓的**（假阳性自证） | `test_r1412` 的写法 |
| ② **两向实测** | "该变的变了、不该变的没变"各测一次（键收窄/指纹都要） | R1415 / R1417 的两次编辑 |
| ③ **结果行逐字重放** | 缓存存的是**那行成功输出**，命中时原样打印 | `check_import_graph` |
| ④ **输入面声明** | `READS` + `NO_CACHE_REASON`（或 `DETERMINISM_PROOF`） | `test_r1394` / `test_r1401` |
| ⑤ **比例自检** | 新统计行第一次跑出来若"全中/全不中"，先怀疑口径 | R1406 的 46/47 |

缺 ①③ 会出现"判据空转/输出被改"，缺 ④⑤ 会出现"缓存自失效/统计假象"。

**两向自证要成对**（R1429）：只喂坏样本，会得到一个"宁杀错"的判据 ——
`test_r1412` 扩到函数内常量后立刻误报两次（自证夹具写的 `ok_script.py`
撞上 `*.py`；`c_runtime/include/*` 的 basename 是 `*`，拿 basename 比谁都命中）。
所以坏样本之外，还要留一段"**不该抓的**"样本。

**漏判比误判更危险**（R1429）：误报会被人立刻发现（红得莫名其妙），漏判则是
"判据看着在工作、其实没看"。所以扩判据的覆盖面时，**先补好样本再扩** ——
本轮先扩常量作用域（修漏判）、才被两次误报逼着补上两条假阳性防线。

## 给门加缓存之前，先回答三问（R1416）

`NO_CACHE_REASON` 与"要不要缓存"的判断已被判据咬过三次，现在收敛成三个问题，
**每一问都要有可复核的答案**（`test_r1401` 会查形式，人负责查内容）：

| 问 | 差答案 | 好答案 |
|---|---|---|
| ① 它慢在哪？ | "感觉慢" | `cProfile` 指出具体行/子进程（例：`parity_report` 的 Octave 启动） |
| ② 输入是什么？ | "它读不少东西" | `READS` 列出 glob；**只放判据真正消费的部分**（例：`CONTRIBUTING.md` 只取标记集合） |
| ③ 结果确定吗？ | "必须每次真跑" | 同输入连跑两次逐字相同（`--help` 的 sha256），否则写 `DETERMINISM_PROOF` |

三问现在**有机器形态**：不缓存的门要有

```python
CACHE_DECISION = {"slow_at": "…", "inputs": "…", "why_not": "…"}   # 三项各 ≥6 字
```

`NO_CACHE_REASON` 保留一行摘要作人读入口；`test_r1401` 核三问齐全。

**经验**：三问里第 ② 问最容易做宽（整份文档进键 ⇒ 改一句就重算 1.9 s），
第 ③ 问最容易被"必须每次"糊过去（已三次证伪）。

## 起子进程：cwd 也是性能输入（R1410 / R1411）

实测同一句命令：

| cwd | `octave-cli --eval "disp(1+1)"` |
|---|---|
| 空目录 | **0.8 s** |
| `%TEMP%`（开发机堆了几万文件） | **111.8 s** |

原因不是 Octave 慢，而是**它在启动时扫描当前目录**。这条教训适用于所有"启动时扫
cwd / loadpath"的工具（pip、node、java classpath、IDE 索引同理）。

规矩：`cwd=` 只许是**本仓库根**或**自己刚建的空临时目录**；`%TEMP%` 与 `os.getcwd()`
都不许（后者"当时在哪个目录"不可复现）。由 `test_r1410` 守。

## 新加的统计行，先看比例是否荒谬（R1406 / R1407）

`check_all` 加了一行"≥1s 且未走缓存 N 道"，第一次跑出来是 **46/47** —— 荒谬，
说明**口径**错了（它以 `增量命中` 找命中，而门打的是 `[增量] 复用`），不是结论错了。

规矩：任何新加的**统计/汇总**行，第一次跑出来若"全中/全不中/全是同一个数"，
**先怀疑口径**，再怀疑被测对象。两条配套：

* 命中标记只有一处事实源：`gate_cache.HIT_MARK`，runner 与门都引用它；
* 统计口径必须按"真实输出"对齐 —— 写死字符串迟早会与输出漂移。

## 加新门之前先跑 `--list-prefixes`（R189 起）

```powershell
python tools/check_help_contract.py --list-prefixes
```

**一屏看全「判据前缀 → 主人」。** R182 和 R188 各撞了一次——`L1` 撞 `check_legal_parity`、`T1` 撞 `check_baseline`——**两次都是把整道门写完、接好五处线之后，才被 `O3` 告知**。

**新门要接的五处**（少一处就有对应元门变红）：

| # | 位置 | 谁来核对 |
| --- | --- | --- |
| 1 | `GUARD_CONTRACT` 的退出码 | `check_help_contract` G0b / H1 |
| 2 | `check_all.py` 的 ASCII 树 | `check_help_contract` H2e |
| 3 | 两份 README 的质量门表 | `check_readme_parity` P4 / P5 |
| 4 | `check_all.py` 的 `MIN_GUARDS` | `check_all --selftest` |
| 5 | 散文里的「N 道门」 | `check_help_contract` N1 |

**第 5 处最容易漏**：上一轮 `25 → 26` 时它抓到 **9 处**（README ×2、README_CN ×2、CONTRIBUTING ×4、`matlabc.py` docstring ×1）。

## 新增一道门：要同时改的六处（R413）

加一道 `tools/check_*.py` **不是新建一个文件就完了**。R413 加 `check_figure_glyphs.py`
时被既有门连抓四次 —— 说明这份清单以前只存在于别人脑子里。列在这里：

| # | 改哪里 | 不改的症状（都是红的，不会静默） |
|---|---|---|
| 1 | 脚本自身：`ROW_SIGNATURE = "X1–X3"` + docstring 里的「退出码」段（`0  = …` 这种格式，解析器只认它） | `check_help_contract` 的 **G2**：解析不到非空退出码段 |
| 2 | `tools/check_help_contract.py` 的 `GUARD_CONTRACT` 登记三道退出码含义 | **G0b**：门存在却没登记，退出码契约没人核对 |
| 3 | `tools/check_all.py` 的 ASCII 树补一行（写成 `（契约 X1..X3）`） | **H2e**：树漏了登记在册的门；树行签名对不上还会再红一次 |
| 4 | 两份 README 的质量门表各加一行，**内容与签名逐字对上** | **P4/P5**：表与 `tools/check_*.py` 是互为对手方的两份清单 |
| 5 | 全文里「N 道门」这类**散文数字** | **N1**：散文里的数字没人守就会烂（R41 起就有这条判据） |
| 6 | `tools/release.py` 的 `GATES`（希望发版时跑就加） | 不会红 —— **这是唯一静默的一处**：门写了，但发布时从没跑过 |

> 前五处都会当场红，第六处不会。加门时先把 `release.py` 那行写上 ——
> 一道不参与发布的门，等于给自己看的笔记。

## 写判据前先 `--probe` 一次（R180 起）

十四次判据错里，**十三次是「我以为的结构」错了**。现在有工具可以直接看真实返回：

```powershell
python tools/sweep_cli.py --probe textDocument/documentSymbol --probe-file a.m
python tools/sweep_cli.py --probe textDocument/hover --probe-file a.m --probe-line 2 --probe-char 5
python tools/sweep_cli.py --probe workspace/symbol     # 未实现的方法显示 -32601
```

输出是**真实 JSON**，不是文档描述。

**它已经能复现的三次错**：

| 我以为是 | 实际是 |
| --- | --- |
| `files[].file` | `files[].rel` |
| `<files count="13">` | `<stats><files>13</files>` |
| 空文件的 `documentSymbol` → `[]` | **1 个 `<script>` 占位符** |

**规则**：判据里凡要取一个新字段，**先 `--probe` 打印一次，再写断言**。

## 两条已知的「产品决定」（不是 bug）

这两条**看起来像缺陷，但都是有意的**。写下来的目的是：**半年后有人问「为什么不校验」时，有答案；以及将来改它时，知道条件是什么。**

| 决定 | 当前行为 | 什么条件下才改 |
| --- | --- | --- |
| **`--from-json` 只验解码，不验 schema** | 非法 JSON 与 BOM 都 rc≠0；但 `{}` / 缺 `files` / 版本不符**都 rc=0**，产出空快照 | 若真有下游因「空快照」拿到空报告而困惑 → 加 **`--strict`** 开关，**不要改默认**（宽松是有意的） |
| **SARIF 不含 `m_missing_doc`** | `heuristics`（`m_missing_doc`）与 `checks_for_sarif` 是**两个类别**，SARIF 只收后者。`rules` 里有 `c_heuristics`/`py_heuristics`/`js_heuristics`，**没有 `m_heuristics`** | 若有 CI 依赖 Code Scanning 看「函数缺 description」→ 把 `m_missing_doc` 加进 SARIF 的 `rules`。**届时 `sweep_cli` 的 `fmt/sarif-still-lacks-m_heuristics` 会变红**，那是「该改了」的信号 |

**为什么写在这里而不是 issue 里**：这两条都在 `sweep_cli` 与 `lsp_selftest` 里有对应判据，**判据会替我们记住**。文档只是把「为什么这样」补上。

## 改 `matlabc_lsp.py` / `vscode/` 后必跑的三条（R151 起）

LSP 的判据**不进 `check_all`** —— 它要起子进程、跑分析，与其它护栏"纯静态读文件"
的性质不同，放进 runner 会把**全部护栏**从 2 分钟拖到 3 分钟。所以必须手工跑：

1. `python tools/lsp_selftest.py` —— 五组 **19 条**：诊断（含**第一条必须是空**）、
   definition（同文件 / 跨文件 / 注释空）、references（1 个引用 / 含定义 2 个 / 注释空）、
   hover（真实签名 / 来源文件 / 注释上 null）、documentSymbol（a/b/c 三个符号 /
   行号 0·5·10 / kind=12 / selectionRange 落在 range 内）。
1.5 `python tools/lsp_selftest.py --uninit` —— **4 条**：`tests/sample_uninit/x.m`
   的 1 条 `c_uninit_read`（0-based 行号 2、severity 2）。
   **它证明 LSP 能发 checks 类诊断，而不只是 `m_missing_doc`** ——
   也是「`analyze` 不能传 `no_checks=True`」这条约束的唯一证据（R161 实测：
   传了它 `--uninit` 会一直是 0 条，因为 `c_uninit_read` 正是
   `_collect_checks` 产的）。
2. `node vscode/test_extension.js` —— 模拟宿主，断言**注册了哪些 provider**（5 条）。
3. `node vscode/test_client.js` —— 以真实 `matlabc_lsp.py` 为对端（6 条）。

**为什么第 2 条不能省**：`registerDefinitionProvider` 是一个**承诺**。注册了但
LSP 不实现，用户按 F12 会**静默失败**（服务端回 `null`，扩展映射成空数组）。
反过来，LSP 实现了却没注册，用户根本看不见。**两边都得有判据。**

## 改任何 CLI 入口后的全场景扫测（R160 起）

```powershell
python tools/sweep_cli.py            # 118 个检查点 / 9 组 / 约 85 秒
python tools/sweep_cli.py --only 5   # 只跑 LSP 边界组
python tools/sweep_cli.py --selftest # 7 条：防护自身的自证
python tools/sweep_cli.py --meta     # 11 条：**变异测试**（判据自己能不能红）
```

| 组 | 覆盖 |
| --- | --- |
| 1 | 开关：`json`/`xml`/`browse`/`mermaid`/`dot`/`sarif`/`compact`/`no-checks`/`reproducible` + 四个语言分支的空目录 |
| 2 | 畸形输入（空 / 只有注释 / **语法错误** / **中文名** / **带空格名**）、规模（**5000 行** / **8 层**）、编码（**BOM / CRLF / LF / 混合**） |
| 3 | 联动（四开关同开）、**增量冷热**、**幂等三次**、`--mixed`、往返 |
| 4 | 少见入口（`--version` / `--json-level`、**未知开关必须 rc=2**） |
| **5** | **LSP 边界**：无 `rootUri` / 非 `.m` 文件 / 缺失文件 / **未知方法回 `-32601`** / 未知通知后连接存活 |
| **6** | **四格式数字一致**（XML `stats` vs JSON、mermaid 节点数 vs 函数数、browse 提及的计数）+ **极端参数**（`--max-nodes 0/1/-1`、重复 `--json`、`json+xml` 同开、`--lang C` 被拒） |
| **7** | **并发**：两个 `--json`（0.41s、内容相同）、两个 `--browse`（文件数相同）、三个混合进程。**必须用 `DEVNULL` 而不是 `PIPE`**，否则 Windows 句柄继承会让 `wait()` 挂死 |
| **8** | **LSP 状态机**：连续 `didSave`（1→0→1 证明每次都重算）、`didClose` 后重开、空文件与脚本上的 hover/definition/documentSymbol（**空文件返回一个 `<script>` 占位符，不是 `[]`**） |
| **9** | **`--probe` 自己**：符号含 name/selectionRange、悬停含真实签名、未实现方法**原样打 `-32601`**（不许自己编）、缺文件 rc=2。它存在的理由是「别再猜结构」，所以它自己错了会让那 14 次判据错重演 |

**`--meta` 是最容易跳过、也最该跑的那一个。**
它把三条防护各故意改错一次，看对应判据是否变红：
`EMPTY_INPUT_RC=0` → `lang/*` 必须红；`canon` 保留 `stats.cache_*` →
`incr-reproducible` 必须红；`canon` 保留 `generated_at` → `idem/*` 必须红。
**R170 正是靠它发现 `idem/three-identical` 当时带着 `--reproducible`、
`generated_at` 恒为空串，判据其实永远绿。**

| 组 | 覆盖 |
| --- | --- |
| 1 | 开关：`json`/`xml`/`browse`/`mermaid`/`dot`/`sarif`/`compact`/`no-checks`/`reproducible` + **四个语言分支的空目录** |
| 2 | 畸形输入（空文件 / 只有注释 / **语法错误** / **中文名** / **带空格名**）、规模（**5000 行** / **8 层嵌套**）、编码（**BOM / CRLF / LF / 混合**） |
| 3 | 联动（四开关同开）、**增量冷热**、**幂等三次**、`--mixed`、往返 |
| 4 | 少见入口（`--version` / `--json-level`、**未知开关必须 rc=2**） |

**它不进 `check_all`**：51 次子进程约 25 秒，会让**全部护栏**从 2 分钟变 3 分钟。
**但它比任何静态门都更能发现「入口之间不一致」** —— R155–R162 五轮实测：
**78 个检查点里 10 个是我自己的判据错，1 个是真实产品不一致**（`--lang c` 空目录 rc=0）。

**`--selftest` 那 7 条是必须的**：三条结构性防护（`shape_of` / `EMPTY_INPUT_RC` /
`canon`）自己写错时，全量跑会**全绿而其实什么都没测**。

## 改 `main` / 分析入口后的五条冒烟（R119 起，R147/R164 扩）

切分 `main` 时，**判据比代码重要**。五条都要跑，因为它们各自覆盖一条不同的路径：

1. `python matlabc.py --help` —— 与快照**逐字节**一致
   （`check_help_contract` 的 R5c；规范形与解释器、终端宽度无关，分辨率 1 字节）。
2. `python matlabc.py tests/sample_m --json <tmp>.json` ——
   `files / edges / heuristics / unresolved` 四类计数与 `stats` 不变。
3. `python matlabc.py <含 .c 的临时目录> --lang c` —— rc=0，且四个读数
   （C 文件 / C 函数 / 未解析 / 启发式）与改前一致。
4. `python tools/json_diff.py <before>.json <after>.json --ignore generated_at` ——
   忽略时间戳后**规范化字节完全一致**（rc=0）。
5. `python tools/tree_diff.py <before_dir> <after_dir> --ignore-line "generated_at|生成时间" --ignore-file "manifest\.json"` ——
   `--browse` 站点**逐文件一致**（`same: true`）。

**为什么第三条不能省**：只测前两条，`run_lang_path` 的 `c / py / js / asm` 四个分支里
三个等于没测 —— 而 R121 抽的正是它们。自造一个 10 行的 `.c` 文件，成本远低于漏测。

**为什么第四条不能省**：`--json` 与 `--browse` 的 `manifest.json` 都内嵌 `generated_at`，
**「逐字节不变」在干净改动上也必然失败**。R146 的 F1（只加 facts 字段、不改输出）就被它
误判成「变了」：字节数 62005 完全相同、sha 不同、第一处差异在第 62 字节。
用 `json_diff --ignore generated_at` 才是真的等价证明（实测 `canon 59521 字节`一致）。

**为什么第五条不能省（R162 的实测）**：搬 6 个 `render_*` 时，`--json` 全程 `IDENTICAL`，
但站点少了 `compliance.html` —— 因为 `matlabc.py` 把它的生成包在
`except Exception: pass` 里，`NameError` 被静默吞掉，CLI 返回码仍是 0。
**只有文件级对比能发现「页面消失」。**

6.5. **探针「异常终止」怎么认、怎么处理（R156 实测一次）。**
   特征三件事同时成立：进程消失、日志停在 `run *` 之后**没有 `done` 行**、
   `kernel_c_summary.json` **未生成**、且 `stderr` 为空。
   这不是超时（超时会给出 `rc=124` 与明确的结束行），而是被外部终止。

   处理是**直接重跑，不改任何东西**：表里的 `provenance` 还是上一次成功运行的值，
   W2 保持红，收口等新的一次成功即可。**不要为了「让 W2 变绿」去改表**——
   那会把一次没跑完的读数钉进事实源。

6. **整树探针运行期间，禁止在本机跑任何其它进程（含它自己的测试）。**
   实测代价（R138–R139）：同一份 `probe_kernel_r84.py --arms c asm`，独占时
   **541–623 秒**完成；一边跑 LSP 测试 / `cargo` / 多次 Python 时，拖到
   **15 分钟以上**仍未落盘。CPU 利用率从 88% 掉到 82%，内存在 6–8 GB 之间反复。
   **探针是独占资源的任务**：启动后只允许 `Get-Content` / `Test-Path` 这类只读查询。

## 改仓库文件：用 `tools/patch_text.py`，不要现写脚本（R422）

"写一段临时 Python 去改文件"这件事，本仓已经出过三次同类自伤：脚本里的字符串
带引号/换行/中文标点，于是**脚本自己语法错**，或者改完的文件语法错到下一轮才炸。

```bash
python tools/patch_text.py --file vscode/extension.js --old old.txt --new new.txt
```

它做三件事：原文/新文从**文件**读（shell 不参与）、保留 CRLF/LF、改完**立刻**
py_compile 或 `node --check`，不通过就回滚。命中数不符也会拒绝（防止"改错地方"）。

  工具的 `--selftest` 要在模块顶部写一行 `SELFTEST = True`：
  `check_tool_selftests` 会据此在**每次发版**时真跑一遍。
  （不用"搜 `--selftest` 字符串"判定 —— `new_gate.py` 的模板里也有这四个字，
  曾被误判成带自证的工具，一跑就报参数缺失。）

## `releases/gates-last-run.json`：入库，且每次发版都会变（R425）

它是"每道门最后一次真跑的时间与耗时"，由 `tools/release.py` 写入。

**为什么入库（而不是 `.gitignore`）**：换一台机器、或在 CI 的干净克隆里，
只有入库才看得到"上次什么时候跑过"。放在本地临时目录等于只对我这台机器成立 ——
而 `check_release_gates` 的 RG3 判据正是靠它回答"这道门有没有在守"。

**代价**：每次发版都会改这个文件（一行时间戳 × 门数）。这是有意的：
它记录的是**事实**，而事实每次发布都在变。提交时不必为它单独写说明。

## 形状边界：只承诺 ≤2-D（R1566）

- `tools/gen_cases.py` 的形状表只有 1-D 与 2-D（`scalar/vec*/mat2x3/mat4x4`）；
  `emit.rs` 的归约/切片/转置遇到 3-D+ 一律返回 `None`（**诚实拒绝**，落 `TODO(shape)` 桩）。
- **入参形状：先由赋值算子现推，再退回常量计数**（R1567）。`rust/m2c/src/mir.rs` 现在先用
  与 `emit` 同一套形状规则（hcat/vcat/四则…）给被重写的入参补形，推不出才用旧的"常量个数 → 一维 `[n]`"
  启发式（`main.c` 的入参构造也读这份形状，所以启发式不能直接删）。
  于是 `a = [1 2; 3 4]` 得到 `[2,2]`；**混合维度拼接 `[a b]`（2×2 + 1×2）不再被静默摊平成 1×6**，
  而是如实拒绝（`drivable` 不成立 → main 打印 `skipped (no shape)`）。

## 条件与逻辑降级（R1573–R1574）

- `if (cond)` 单条件走 `_emit_cond`（`if:var:cmp:rhs`）；含 `&&` / `||` 的复合条件由
  `_lower_if_logical` 降成 0/1 临时量链（原子比较→`OP-GT/...`，裸原子/调用→`OP-NE/EQ`，
  `&&`→`OP-AND`，`||`→`OP-OR`），最后发 `if:<tmp>:ne:0`。原子通过 `_cond_side` 统一入口
  （支持 `sum(a)` / `isempty(a)` 等调用）。
- ⚠️ **i64 标量原子拒绝**：`op:OP-LT` 等只收 `mlc_array`，把 `int64_t` 传进去会让 gcc 失败
  （实测 `while (i < 5 && a < 10)`）。`_cond_operand_tok` 检测到 `f["_scalars"]` 里的名字
  即回滚并返回 None，调用方退回 `if:0:eq:1` + `unmapped`（诚实拒绝，不出编译不过的 C）。
- `while` 复合条件：`while:1:eq:1` + 循环体首行重算条件 + 假则 `break`（同 `_while_with_expr`）。
- `if:0:eq:1` 占位并非 bug：条件降不了时它是**保块平衡**的恒假 `if`（否则 `else`/`end` 变孤儿），
  紧接一行 `unmapped` 让函数不会被驱动。
- `_cond_side` 依赖的名字/调用要能在 `mir.py` 的算子表里解析；`resolved_shape_d` 里缺标量结果
  算子（`OP-ISEMPTY` / `OP-NUMEL` / ...）会让 `isempty(a) || ...` 的中间量推不出形状 →
  `TODO(shape)` 桩（R1574 已补全）。

## 语料指纹（`corpus_fp`，R1577/R1582）

`flow/fullflow-classify.json` 的 `corpus_fp` 是「文件名 + 文件内容」的 sha1 截断：
同名文件内容一变（例如改 `gen_cases` 模板阈值）指纹就会变。只哈希文件名曾让两份
内容不同的语料（ff_c6 / ff_c7）撞出同一个值，核对"跑的是哪一批"时必须按内容比。

## 新增一个算子：六处同步 + 两样证据（R1568）

| # | 位置 | 改什么 |
|---|---|---|
| 1 | `translate/operators.py` | `OPERATORS` 加条目（`id/c/matlab/kind/rules/sample`）；进 `C_IMPLEMENTED`；若是语法糖再加 `_BIN_RE/_BIN_OPS` |
| 2 | `translate/mir.py` | 解析/降级路径（如 `_CONST_LEFT_BIN` / `_CONST_RIGHT_BIN` / `_lower_binary`）+ `--selftest` 加一例 |
| 3 | `translate/mir_eval.py` | `_apply_op` 加分支（与 C 同语义：NaN/溢出按 IEEE） |
| 4 | `c_runtime/src/mlc_ops.c` + `.h` | 实现 `mlc_op_<x>`（可复用 `mlc_binary_f64`）并在头文件声明 |
| 5 | `rust/m2c/src/emit.rs` | `C_IMPLEMENTED` + 形状相关三处列表（`ret_is_dynamic` / `out_shape` / `resolved_shape_d`）+ 单测 |
| 6 | `translate/hir_ops.py` + `tests/test_hir_ops.py` | HIR 名映射（如 `ew.pow`）并同步 `SPEC` |

**两样证据**：`translate/examples/numeric/<例>.m` + `numeric.expected` 的 Octave 真值行
（用 `numeric_expected.compute()` 取，不要手抄）。跑：`mir.py --selftest`、`cargo test --release`、
`check_translate_port`、`check_runtime_static`（RS3 覆盖率会因新 C 分支掉下来 → 补例子而不是降阈值）。

## 提交约定

- 提交信息建议 `类型: 简述`，类型如 `feat` / `fix` / `docs` / `refactor` / `test` / `ci`。
- **LICENSE（双轨）**：英文 `LICENSE` 为唯一法律效力文本，中文 `LICENSE_CN` 仅为译本；
  **代码是 MIT（正文逐字未改 —— GitHub 的 licensee 读的正是这段正文），名称与品牌不是**：
  `malabc` / `matlabc`、Logo 与 banner 从未被 MIT 许可，署名强制、不得冒充原作、不得抢注商标
  （见两份许可的**第 6 节**）。版权持有人：**冯磊 (Feng Lei)**；**侵权必究**。
  改动版权人请**同步两文件**（`LICENSE` 与 `LICENSE_CN` 的版权行必须一致）。
- 增量/分析缓存（`.analyzer_*`、`*.sarif`、`dist_bin/`、`_build/`）已被 `.gitignore` 忽略，勿手提交。

## 代码风格

- 不引入第三方依赖；新增 Python 代码须 3.6.5 兼容（禁用 walrus / `match` / 仅位置参数 / 内置泛型下标 `list[int]` 等 3.7+ 语法）。
- 渲染器在 `renderers/` 下独立成文件；**不要在模块级反向 `import` `matlabc`** ——
  借用请走 `renderers/_late.py` 的惰性代理（见下面「import 图纪律」一节）。
- 新增静态检查 / 渲染能力请在 `docs/matlabc_FEATURES.md` 与 `docs/matlabc_USAGE.md` 同步更新。

## import 图纪律：模块级 import 必须无环（R52）

`tools/check_import_graph.py` 用 `ast` 建两张图，进 CI、也进 `check_all.py`：

| 图 | 边怎么算 | 判据 |
| --- | --- | --- |
| **import 期图** | 只算**模块级**的 `import` / `from ... import` | **必须无环**（G1）；模块级自环直接红（G4） |
| **全图** | 再加上写在函数体里的**惰性** import | 允许成环，但必须登记（G2） |

三条不可协商的后果：

1. **`renderers/` 不许在模块级 `from matlabc import ...`。** 要借用 matlabc 的符号，
   请走 `renderers/_late.py` 的惰性代理：`from renderers._late import late as _mL`，
   然后写成 `_mL.名字`。R52 复盘：模块级回边会造出一份「**部分初始化的对方**」契约 ——
   「被借用的名字必须已经定义在再导出点之前」—— 而这份契约**没有任何对手方**，
   谁把它挪到后面去，两个方向都不会报错。
2. **指向本仓模块的动态 import**（`importlib.import_module` / `__import__`）必须登记。
   它绕开 import 图，是最容易被忽视的一条回边。
3. 登记**两向核对**：未登记 → 红；登记了却已不成环、或那个动态调用已经不在了 → 也红。

登记项必须在**本节**留一个标记（机器读；Markdown 渲染后不可见）。
标记的 id 只允许字母、数字与 `.` `_` `-`，所以文档里可以安全地写示例形态：

    <!-- import-cycle: <id> -->   ← 这一行是**示例**，不会被当成真标记

当前登记表（改代码前先看这里）：

| id | 类型 | 位置 | 为什么允许 |
| --- | --- | --- | --- |
| `agent-loop-matlabc-flow` | 惰性环 | `agent_loop` 与 `matlabc_flow` 互指 | 两条边都写在**函数体**里，import 期不发生 <!-- import-cycle: agent-loop-matlabc-flow --> |
| `late-matlabc` | 动态 import | `renderers/_late.py` → `matlabc` | R52 起 renderers 借用 matlabc 的**唯一**通道 <!-- import-cycle: late-matlabc --> |
| `tests-frontends` | 动态 import | `tests/test_matlabc.py` → `frontends` | 测试按仓库根动态导入、随后立刻撤掉 `sys.path`，避免依赖「运行目录恰好是仓库根」 <!-- import-cycle: tests-frontends --> |

> 这一节的价值是：把一份**隐式**时序契约换成一张**显式**的表。
> 表里每一条都有对手方 —— 边没了 → 陈旧登记报红；来了新边 → 未登记报红。

### 借用清单（`_mL.X`）也有登记表

惰性代理不是免检通道：`renderers/*` 里每一个 `_mL.名字` 都是一条**借用**。
R53 起，借用清单有**静态单一事实源** `renderers/_late.py::BORROWED`
（按借用方模块分组，每组必须写理由，理由少于 8 字符则该登记**不生效**），
由 `tools/check_import_graph.py` 的 **G7** 两向核对：

| 情形 | 判据 |
| --- | --- |
| 用了 `_mL.X` 却没登记 | G7 未登记借用 → 红 |
| 登记了 X 却再没有使用点 | G7 陈旧登记 → 红 |
| 登记的 X 在 `matlabc.py` 的模块层没有定义 | G7 悬空借用 → 红 |
| 登记的理由少于 8 字符 | G7 该登记不生效 → 红 |

> 为什么要它：在 R53 之前，`_mL.X` 的 `X` 只由**使用点**定义 ——
> 删掉一个使用点、或新加一个借用，没有任何一张表要求同步。

### 「诚实的边界」的反向判据（R55）

`--help` 的「诚实的边界」是**产品对用户的书面承诺**。R51 已让它与
`tools/check_help_contract.py` 的 `BOUNDARY_CLAIMS` 互为对手方 —— 但那只核对
「这句话**还在不在**」，**不核对这句话还成不成立**。R55 补上后半句：
`tools/check_boundary_reverse.py` 让每条**否定式承诺**（含「不识别 / 不做 /
不跟踪 / 按兵不动 / 不保证 / 静默」任一词）都有一台**能说「不」的判据**。

| 判据 | 什么会红 |
| --- | --- |
| V1 认领两向 | 一条否定式承诺既没有反向判据、也没有豁免登记；或又认领又豁免（歧义） |
| V2 认领真实 | 认领的 head 不是帮助里某条 bullet 的唯一首行前缀；或声明的 token 没逐字出现 |
| V3 两向齐全 | 一条 case 只有「必须不出现」的期望（空断言：产品什么都不产出时也全绿） |
| V4 陈旧 | 认领/豁免指向的 bullet 已不存在；或豁免的 `where` 文件/token 找不到 |
| V5 棘轮 | bullet 总数、否定式 bullet 数、case 数被改动而没同步常量（覆盖静默缩水） |

行为判据一律走**公开 CLI 子进程**（不 `import matlabc`）—— 公开接口才是用户
看到的那一面，内部函数对了而 CLI 组装错了，一样是缺陷。

### 覆盖口径：从「否定标记词」到「每一条 bullet」（R56）

R55 的 V1 有个**准入条件**：只网罗措辞里带 `不识别` / `不做` / `不跟踪` /
`按兵不动` / `不保证` / `静默` 之一的 bullet。这条条件本身就把一条边界漏在了外面 ——
`* Mach-O：` 是一句**状态声明**（「解析器已实现 + 有合成夹具，但无真实语料，
所以报告里仍是 `verified: NO`」），一个标记词都没有 ⇒ V1 直接 `continue` 跳过它：
它既没被认领、也没被豁免，而棘轮只记「8 条边界 / 7 条否定式」，那个差值 1
无人追。**这不是「判据写错了」，是「判据根本没看它」。**

R56 把准入条件删掉，口径改成「**每一条** bullet 都必须恰好被一条 case 认领
**或**在一张豁免表里登记」，并给 `Mach-O：` 补上豁免（对手方是
`check_binfmt_fixtures.py` 的 C8/C9：合成夹具直接断言 Mach-O 的未验证状态必须
传播成 `verified=False` 并渲染进报告；R68 起又多了 C10/C11 —— 依赖指令七种形态、
`LC_SYMTAB` 外部符号 —— 对手方始终是同一个文件）。三处配套：

| 配套 | 内容 |
| --- | --- |
| 豁免表改名 | `NEGATION_EXEMPT` → `BOUNDARY_EXEMPT`（它罩的不再只是否定式承诺，旧名字会说谎） |
| 棘轮加一维 | V5 多了「**有对手方的 bullet 数**」——它按**全部** bullet 数，不经过 V1 的任何准入条件，是「每条边界都要有对手方」的独立证人 |
| 标记词分类器降级 | `is_negation` 保留但**不再参与准入**，只作「措辞漂移提醒」进棘轮 |

> 顺带记两条自伤：① 口径一放宽，自证里那条「三条 bullet 都有对手方」的好样本
> 当场变红（`丙：` 真的成了未覆盖）—— 口径变了，样本的完备性也得跟着变；
> ② 给那条样本挂上 `reader` 之后，豁免里占位的 `where = ("x", "y")` 立刻
> `KeyError` —— **任何占位符都会在被真核对的那一刻现形**。

### C 前端函数形态判据固化进仓库（R61 / R49 §8 C'''''1）

R49 把 C 前端的函数定义识别从**行锚定正则**换成**词法 + 括号配平**，并在仓库外
`_r49/` 写了三台装置证明「活代码真漏 0 / 假阳性 0 / 行号漂移 0」。R49 §9 自己
写下过纪律：**「探针可以放 `_r49/`，但任何说得出什么会红的断言必须进 `tools/`
或 `tests/`」** —— 而那批判据连着 7 轮没进仓库。

仓库外独立装置 `_r61/probe_c_shapes.py` 实测（修前）：`tools/` 下 14 个
`check_*.py` 里**没有一道**看 C 函数形态；产品的 `_scan_c_definitions_selftest()`
在**产品里零调用点**（只有一条测试调它）。于是 `check_all.py` 跑完全部护栏，
仍然没有任何东西能对 C 前端形态说「不」。

R61 新增了 `tools/check_c_frontend_shapes.py` —— 仓库里**第一道**能对 C 前端形态说「不」的护栏：纯合成夹具 + 公开 CLI
（`--lang c --json`，不 `import matlabc`），六条判据**管辖范围互不重叠**：

| 判据 | 对手方（什么会红） |
| --- | --- |
| F1 四形态全覆盖 | 抽掉 P3（返回类型独占一行）⇒ 退回 R49 之前的行锚定行为 |
| F2 指针返回类型 | `int *pi(int)` 的 ret 被抹平，或整类看不见 |
| F3 值域 | P4 的跨行参数表只切出 1 段（旧 `raw.split(",")` 的退化形态） |
| F4 函数体边界 | `end_line` 退回**行计数** ⇒ 字符串里的 `{` 把 `body_end` 带偏 |
| F5 声明起点行号 | 行号漂移（P3 的声明起点少算一行） |
| F6 不假阳 + 已披露边界 | 控制语句 / 调用 / 宏 / 初值被当函数；K&R 与返回函数指针被「顺手修好」 |

两条**反向**约束（缺了它，门会退化成装饰）：
* **夹具完备性 `R2`**：每条陷阱必须在夹具源码里逐字出现 —— 否则「不得出现 `if`」
  会变成**空断言**（R56 的自伤：口径变了，样本完备性没跟着变）；
* **棘轮 `R1`**：判据条数 / 夹具数 / 形态名数 / 已披露边界陷阱数 / 真实认出函数数
  必须**等于**登记值 —— 覆盖不许静默缩水。

同一轮顺手修掉 R56 在 README 质量门表上留下的一处**真缺陷**：R56 补两行时锚点
落错，把 `` `check_readme_parity.py` `` 那一行**整行覆盖**了，只留尾段悬在表末；
而 `check_readme_parity.py` 的 P2 只看「每节的表行数」—— 两侧**同时**少一行 ⇒
依然 rc=0。新增 **P4** 把对手方换成「表 ↔ `tools/check_*.py` 真实清单」：
漏列 / 多列 / 重复行 / 表后有悬空续行，都要红。

### 质量门表的**内容** ⇄ 那道门（R62 / P5）

R61 的 **P4** 把质量门表的对手方从「另一侧文件」换成了「事实」：每一侧的表必须
**恰好**列出 `tools/check_*.py` 的真实清单。但它只证「那些行都在」，**不证那一行
说的是不是那道门** —— 把一行整段换到另一行上，行的**集合**没变，P4 一声不响。

R62 给这个空档接上 **P5**：每道护栏在自己的源码里声明一个 `ROW_SIGNATURE`
（本门自己的判据族，如 `F1–F6`；或只有它在用的机制名，如 `NO_HELP_SCRIPTS`），
并把它打进**自己的成功行**；两侧 README 的对应表行必须**逐字**含它。三处
（门的源码 / 门的成功行 / 两侧 README）从此互为对手方。

| 子判据 | 对手方（什么会红） |
| --- | --- |
| S1 覆盖 | 某道护栏**没有**声明 `ROW_SIGNATURE` ⇒ 那一行没有对手方 |
| S2 非退化 | 签名 <3 字符或不含数字/下划线 ⇒ 该登记**不生效** |
| S3 锚点真实 | 签名的锚点（`F1`、`F6`…）**不含声明行自身**也必须在该门源码里出现 |
| S4 唯一 | 两道门共用同一个签名 ⇒ 「换行」同样看不出来 |
| S5 表行 | 两侧 README 的对应表行不含本门签名 ⇒ 表说 A、门做 B |

两半各守一处，**故意分开**：

* **静态半**在 `tools/check_readme_parity.py` 里（读源码，不 import 门、也不
  spawn 门 —— 否则本门会把全套护栏再跑一遍）；
* **行为半**（门真的把签名打进了成功行）在 `tests/test_matlabc.py::test_r62_*`
  里，为**每一道**门起一个子进程真跑（门数变了它自己跟着变，不写死）。

反向判据：把某一行整段换成另一行的描述 ⇒ P5 红、**P4 仍然绿**（这条同时证明
P5 不是装饰）。另外 `--selftest` 里 8 个 P5 坏样本各红在自己的子判据上。

⚠ 一条自伤值得记住：S3 首版把「锚点必须在源码里出现」写成对**整份源码**搜索，
而签名本身就在源码里（`F1` 是 `"F1–F6"` 的子串）⇒ 这条判据**恒真**。是
`--selftest` 的 `P5 anchor` 坏样本（本该红却放行）当场把它顶出来的：**门全绿
≠ 门有效**；修法是在返回源码时把声明那一行的字面量抹掉。

### 「永久红」做成两向登记（R63 静态半 `K1–K6` / R65 实测半 `K7–K9`）

十几轮以来各轮审查文档反复写「`tests/` 里有一批**永久红**」，但那个数字先是「7」、
后是「25」，**从来没有人真的量过**。R63 第一次把它量准，并把它变成一道门
（第 15 道，`tools/check_known_red.py`）。量出来的事实分三类：

| 类别 | 内容 | 数量 |
| --- | --- | --- |
| **A 路径漂移** | `matlabc_README.md` / `matlabc_STRUCTURE.md` / `matlabc_JSON_SCHEMA.md` / `matlabc_DELIVERY_REPORT.md` / `matlabc_FRONTEND_GUIDE.md` —— 它们**在 `docs/` 下、且已提交**，测试却只找仓库根 | 5 |
| **B 从未提交** | `fe_audit.py` / `fe_dom_check.js` / `.github/workflows/frontend-gate.yml` / `_fe_capability.json` / `setup.py` / `analyzer_config.example.json` —— 整台机器上没有任何副本（`git log --all` 全空） | 6 |
| **C 刻意负样本** | `no_such_lib_xyz.so` —— 它**本来就该不存在** | 1 |

A 类当场修好（`_read_doc()` 候选路径解析：根 → `docs/`，两处都没有则**断言失败**）：
`test_p59_json_schema_doc` / `test_readme_doc_sync_partial` / `test_p271_frontend_guide_matches_impl` 三条**真变绿**，另外 3 条失败也终于说出**真因**
（缺 `setup.py` / 交付报告版本未同步 / 缺 `analyzer_config.example.json`），而不是统一死在 `matlabc_README.md` 上。

静态半六条判据 `K1–K6`：

| 判据 | 对手方（什么会红） |
| --- | --- |
| K1 覆盖 | 引用了缺失产物的测试**没登记** ⇒ 红；登记了却不存在（陈旧）⇒ 也红 |
| K2 真缺失 | 登记为「缺」的产物**其实在盘上** ⇒ 红（登记必须与事实一致） |
| K3 理由具名 | 理由里没出现那个产物自己的 basename ⇒ 红（否则理由是套话） |
| K4 跳过为真 | 登记为「优雅跳过」的测试**其实通过了** ⇒ 红（伪装的跳过） |
| K5 新缺口 | **新**冒出引用不存在产物的测试 ⇒ 红（红集只许缩，不许长） |
| K6 缺输入 | 找不到 `tests/test_matlabc.py` ⇒ rc=2 |

反向判据：把某个「从未提交」的产物**真的创建出来** ⇒ K2 立刻红（证明登记不是装饰）；
把某条红测试**改成绿** ⇒ 覆盖口径必须跟着动。

同一轮顺带堵上一个**真实空档**：`tools/` 下**存在却没被 `GUARD_CONTRACT` 登记**的
`check_*.py`。G0 只管「登记了却不存在」；R63 加本门时实测「盘上有、登记表里没有」
**没有任何门报警** —— 于是新加一道护栏可以**完全跳过退出码契约**而 rc 依然是 0。
新增 **G0b**（外加它自己的自证坏样本）。

### `--full` 在「加了测试」的轮次里**必然红** —— 判据 T1（R63）

第一次真跑 `check_baseline.py --full`（R62 没跑过它）拿到
`{"regressions": 0, "fixed": 5, "common": 122}`：**零回归**，却有 4 条 `fixed`
被 **B2** 判成「未解释」。逐条查下来它们**不是一类**：

| nodeid | 真因 | 处置 |
| --- | --- | --- |
| `test_r62_gate_row_signatures_two_way` | 它 spawn **每一道**护栏，其中 `check_baseline.py` 默认模式需要 `.git`，而 before 侧永远是 `git archive` 导出树 ⇒ 必然红（与已登记的 `test_r30…` **同根同源**） | **登记**（永久） |
| `test_r61_gate_registry_mentions_the_new_guard` / `test_r63_*` ×2 | 本轮**新增或改动过**，且断言了本轮新增的产品事实 | **T1**（不能登记） |

关键在最后一行：`--full` 的前提是「同测试集」—— 把**当前** `tests/` 复制进导出树，
而树里的 `tools/` 还是**上一个提交**的 ⇒ 断言本轮产品事实的测试在 before 侧
**构造性**地红。于是 `KNOWN_BASELINE_NOISE` 在这里是**错的工具**：

* 登记它 ⇒ 提交后导出树就带上产品了 ⇒ 下一轮它不再出现在 `fixed` 里
  ⇒ **当场变成陈旧登记（B3）**；
* 不登记 ⇒ B2 报「未解释」⇒ `--full` 的 **rc 恒为 1**；
* 静默掉 B2 ⇒ 又分不清「本轮改动的测试」与「真被修好的测试」。

⇒ 新增判据 **T1**：用「HEAD 自己那份 `tests/`」与「当前 `tests/`」逐测试比
**函数源码片段**（按行首 `def test_` 切分，与 `check_known_red.py` 同口径），
把「本轮新增/改动过」的 nodeid 单列一类，**打印**出来、**不判红**。
`ROW_SIGNATURE` 因此从 `P1–P4` 变成 **`P1–P4/T1`**，`--selftest` 从
`{"bad": 11, "good": 13}` 变成 `{"bad": 12, "good": 19}`。

一句话：**一条「常态就红」的门等于没有门** —— 这条教训 R41 写在散文数字上，
R63 写在了基线门上。

### 帮助体积棘轮**不可复现**，而且分辨率比它记录的数字粗 500 倍（R64 / C13-9）

R63 收尾时量出一件怪事：同一个 `matlabc.py`，`--help` 的字节数**不是一个数**。

| 量法（R63 收尾时的读数） | `--help` |
| --- | --- |
| Python **3.10.10** | **50481** |
| Python **3.13.12** | **50451**（= R64 时的快照值） |
| 3.10 + `COLUMNS=200` | **45827** |

同法在 R68 复量（Mach-O 的两处披露加长之后）：3.10 → **50706**、
3.13 → **50676**（= 当前快照值），差值**仍然是** 30 B —— 即「解释器差 30 B」
这条结论与披露内容无关，是 argparse 的行为差，不是被测对象的字节数在飘。

R64 把根因量准了：

* **30 B 的解释器差**来自 argparse 的行为变更 —— 3.10 会把 metavar 同时印在短选项上
  （多一行 `  -o OUTPUT, --output OUTPUT`），3.13 起不印。这一行恰好 30 字节，
  且它**不是折行造成的**（在 80 / 200 / 1000 / 4000 / 10000 列下差值恒为 −30）；
* **−4654 B 的宽度差**来自子进程**继承**了调用方的 `COLUMNS`：
  `argparse` 走 `shutil.get_terminal_size()`，而它**优先读 `COLUMNS` 环境变量**，
  与是不是 tty 无关。旧读法不设 `env=` ⇒ 从 200 列的终端跑这道门，结论与 80 列不同。

而旧容差是 `max(30% × 快照, 512)` —— 对 matlabc.py 就是 **15135 B**：
30 B 的漂移**整个被吞掉**。一个自称精确的棘轮，分辨率比它记录的数字粗 500 倍。

R64 的修法（三条，都是真实现）：

1. **钉死测量口径**：R5 起跑 `--help` 时显式 `COLUMNS=80`（`env_extra`），
   读数不再随调用方终端宽度变。两条臂用**不同缓存键**（键里带口径），
   否则一条读数会被另一条复用 —— 那是 R64 顺带堵掉的隐患；
2. **容差换成说得出分辨率的绝对字节带** `HELP_DRIFT_BYTES = 64`
   （实测唯一的跨解释器差是 30 B，取 2 倍余量）⇒ 分辨率 15135 B → **64 B**；
3. **新增精确臂**：把 `--help` 折成**版本 + 宽度双无关**的**规范形**
   （去掉 3.10 的 metavar 重复 + 把所有空白折叠成一个空格），再做
   **逐字节相等**断言，容差 **0** ⇒ 分辨率 **1 字节**。
   实测 {3.10, 3.13} × {500, 4000, 10000} 共 6 个读数逐字节相同。

诚实声明：规范形**看不见布局**（缩进、折行位置改了它不知道）—— 布局由臂 ①② 兜。
这不是遗漏，是本条判据的**管辖范围**，写在这里以免被当成本事更大。

一句话：**一个读数，只有当它与「怎么量」无关时，才配叫读数。**

### 登记表的「实测」对手方 —— 判据 K7–K9（R65 / C14-1）

R63 把「永久红」做成登记之后，那道门的成功行里就写着一句「引用它们的测试按**实测**
三分在册：红 47 / 优雅跳过 8 / 其余绿 4」。R65 把这句话读了一遍 —— 「实测」的对手方
**只是一句注释**（`tools/check_known_red.py` 里的 `# 实测 47 条`）：门的 `main()`
**从不跑 pytest**。于是两种漂移在网外：

| 漂移 | 为什么静态判据看不见 |
| --- | --- |
| 把一条红测试改成先 `pytest.skip` 再绕过所有断言 | K4 只查源码里**有** `pytest.skip` 字样，照样放行 |
| 把某条红测试**真的修绿**（改用一条不需要缺失产物的路径） | 它仍写着那个 basename ⇒ K1 全绿、K2 也不动 |

**登记一旦不能与事实对账，它就会变成传说** —— 正是 R63 要杀死的那个东西。
R65 补上**实测半**：`python tools/check_known_red.py --measure` 真跑登记的
nodeid 集合（**59** 个，门整体实测 **5～8 秒**，其中 pytest 自身 **4.8 秒**），用 pytest 自己的 `--junit-xml`
取结局（不解析 `-q` 的人读输出 —— 本机实测 `-rf` 不打印 FAILED 段，
解析文本会**静默少算**），再与三个桶逐条对账。

| 判据 | 对手方（什么会红） |
| --- | --- |
| K7 红不红 | RED 桶里某条**实测不是** failed/error ⇒ 红（`passed` = 红变绿；`skipped` = 红变跳过；收集不到 = 名字没了） |
| K8 绿不绿 | `GREEN_REFS` 桶里某条**实测不是** passed ⇒ 红（那条「其余绿」的前提破了） |
| K9 跳不跳 | `SKIP` 桶里某条**实测不是** skipped ⇒ 红（它不再跳了） |

**为什么不做成默认路径**：实测半需要 **pytest**，而 `tools/check_all.py` 必须能被
**没有 pytest 的解释器**（本机的托管 3.13）跑通 —— 远端克隆后的复核就是这么跑的。
所以静态半承重（默认路径，零外部依赖），实测半是**选修**；缺 pytest 时它返回
**rc=2**，**不是**静默放行。

三条反向判据（仓库外探针 `_r65/probe_r65b_falsify.py` 端到端跑过，结果 `PROBE_R65B OK`）：
把一条**实测为 passed** 的真测试谎报成「已知红」⇒ 当场 **rc=1 + K7**；
默认路径在「import pytest 就炸」的环境里照样 **rc=0**；同一环境下 `--measure`
返回 **rc=2**。它的**真调用者**是
`tests/test_matlabc.py::test_r65_measure_half_two_way`。

一句话：**「实测」两个字必须有量具撑着 —— 否则它比不写更糟，因为它让人以为有人量过。**

### Python / JS 前端的形态判据 —— 判据 G1–G7（R66/R67 / R49 §9 第 6 条）

R61 给 **C 前端**装上了形态门（`tools/check_c_frontend_shapes.py`，F1–F6），并顺手记下一句话：
「探针可以放 `_r49/`，但任何**说得出什么会红**的断言必须进 `tools/` 或 `tests/`」。
**Python / JS 前端一直没有兑现** —— 它们从 P93 起就存在，却没有任何形态判据，
也没有人量过它们认不认得最常见的写法。

R66 用一台仓库外装置（`_r66/probe_r66a_forms.py`，只走公开 CLI）把三条路径放进**同一把尺子**：

| 语言 | 形态数 | 基线（`43dce7f`）漏 |
| --- | --- | --- |
| Python | 8 | **4**（单行体 `def one(): return 1` / `async def` / 返回注解 / 参数表跨行） |
| JS | 10 | **8**（`async function` / `export function` / `export default function` / `function*` / 三种箭头 / 对象方法简写） |
| C（对照） | 6 | **0** |

第二台装置（`_r66/probe_r66b_domain.py`）量出**值域**也不对：形参是用 `\(([^)]*)\)` 取的，
而它**不能含 `)`** ⇒ 默认值里出现嵌套括号（`x=(1, 2)`、`b = g(1, 2)`）时参数被截断，
**严重时整个定义认不出来**；另外 `*` 与 `/` 这些位置记号被当成了形参名。基线 **7 / 8 不符**。

R66 的修法（两处，都在 `matlabc.py`）：

| 修的是什么 | 怎么修 |
| --- | --- |
| 「形态」：老正则把**函数头**当**一整行**（`\s*:\s*$` 逼着冒号必须是行末最后一个非空字符） | 换成 head 正则 + `_scan_py_defs` / `_scan_js_defs` 两个**词法扫描器**（`async` / `export` / `function*` / 三种箭头 / 跨行参数表） |
| 「括号平衡」：`[^)]*` 不能含 `)` | `_paren_span()` 找**配平**的右括号、`_split_top_commas()` 做深度感知切分；`_py_split_params()` 剥注解 / 剥默认值 / 丢 `/` 与裸 `*` |

复量（同一台装置、同一台机器）：Python 形态 **0/8**、JS **1/10**、值域 **0/8**、假阳性 **0/7**。
剩的那 1 个（JS 对象方法简写 `greet(a) { }`）是**有意披露不识别**的边界。

**修完就得有东西守着它** —— 这就是 `tools/check_py_js_frontend_shapes.py`（R66 新增）
（`ROW_SIGNATURE` 为 `G1–G7 (py/js)`）：四个纯合成夹具 + 公开 CLI 子进程，七条**管辖范围互不重叠**的判据。

| 判据 | 管辖范围 |
| --- | --- |
| G1 | Python 四形态**存在性**（单行体 / async / 返回注解 / 参数表跨行） |
| G2 | JS 七形态**存在性**（async / export / export default / 生成器 / 三种箭头） |
| G3 | 形参**值域**逐字段相等（剥注解、保星号、丢 `/` 与裸 `*`、默认值里的**嵌套括号不切错**） |
| G4 | 不假阳（lambda / 调用 / 控制语句 / 对象键） |
| G5 | 已披露边界（对象方法简写、匿名 default）**保持不识别**，**且**其正向半边（neg 夹具里的真函数必须出现） |
| G6 | 声明**起点行号**（跨行参数表的 `line` 必须是 `def` / `function` 那一行） |
| G7 | 不**过度**识别（三引号字符串 / 块注释 / 模板串里独占一行的定义必须**不被认出**） |

外加夹具完备性（`R2`：每个陷阱与形态标记必须逐字出现在夹具里）与棘轮（`R1`：判据数 / 夹具数 /
形态数 / 认出函数数不许缩水）——挡住「判据悄悄变瘦」。为什么 G5 要有**正向半边**：
只写「必须不出现」的判据，在「产品什么都不产出」时**也成立** —— 那是**空断言**。

一句话：**「认不认得」与「认得对不对」是两件事** —— 老实现前一件漏了 12 个形态，
后一件把 7 个取值算错。而第三件事 ——「**不该认的却认了**」（**过度识别**：docstring /
块注释 / 模板串里独占一行的定义被当成真函数）—— R66 只量到、**没修**；R67 给它加了
**字符串 / 注释状态机**（`_py_code_mask` / `_js_code_mask`）并补上判据 **G7**，
基线 **7/12 泄漏 → 0/12**。详见 `docs/SUPERPOWER_REVIEW_R67.md`。

### R67：杀掉 py / js 的**过度识别**（字符串 / 注释状态机 + 判据 G7）

R66 量出「**不该认的却认了**」—— docstring / 块注释里**独占一行**的 `def` / `function` 会被当成真函数；它**只量到、没修**。R67 就是那一轮，靶子是 R66 §8 的 **C16-1**。

**修法**：在两个词法扫描器（`_scan_py_defs` / `_scan_js_defs`）**之前**各加一层「行首是否在代码里」的状态机—— `_py_code_mask`（三引号 / 单行引号 / `#`）与 `_js_code_mask`（块注释 / 模板串 / `//`），并让两个 `_parse_*_source` 的行循环也跳过落在字符串里的行。**四处**的主逻辑**一行未动**。

**读数**（同装置 `_r67/probe_r67_overrecog.py`，基线由 `git worktree` 取）：**7 / 12 泄漏 → 0 / 12**，漏真函数 **0 / 12**。

**新判据 G7**（判据族 6 → 7）：夹具里字符串 / 注释内的 `def ghost(a, b):` 与 `function ghostfn(a, b) {` **必须不被认出来**；夹具完备性 `R2` 与棘轮 `R1` 同时加维。**两向证据**：把新门拿到 **R66 之前的产品**（worktree）上跑 ⇒ **rc=1**（G7 ×2 + R1 ×2）；在本树上 ⇒ rc=0。

⚠ 级联时被 **P5** 当场抓住一次：签名推到 `G1–G7` 后与 `check_import_graph.py` **撞车**（它 R53 就占了 `G1–G7`）⇒ 本门签名改成 **`G1–G7 (py/js)`**。详见 `docs/SUPERPOWER_REVIEW_R67.md`。

### R68：跨各种形式的动态链接库 —— Mach-O 的依赖 / 符号 / 库名家族归一

R67 收尾时，`* Mach-O：` 这条边界只被**状态**断言守着（「解析器已实现、有合成夹具、
但无真实语料 ⇒ `verified: NO`」）。R68 换了一个问法：**Mach-O 的解析器到底读到了什么？**
答案是「比披露的少得多」—— 它只读段与节，**一个依赖都没读、一个符号都没读**。

**装置**（`_r68/probe_r68_dylib_forms.py`，只走公开 CLI：
`matlabc.py --binary … --binary-json --binfmt-scan-cap 0`，四个用例 A–D，
每例**先断言前置条件**，前置不成立就报 `INDETERMINATE` 而不是 `OK`）：

| 用例 | 问的是什么 |
| --- | --- |
| A | ELF 的 `DT_NEEDED` 依赖是否读得出（对照组，基线就该绿） |
| B | Mach-O 的 `LC_LOAD_DYLIB` 一族（含 `_WEAK_` / `_REEXPORT_` / `_UPWARD_`）读不读得出 |
| C | 库名**家族**：提供 `libfoo.so.1.2.3` 时，`libfoo.so.1` 还算不算「缺」 |
| D | 同一个「家族」关系在 `.dylib` 写法上成不成立 |

**基线读数**（`git archive HEAD` 净树）：`OK=0 BAD=3 INDETERMINATE=1`。
具体是：Mach-O 依赖 **0/7 读得出**、Mach-O 导出 **0 个**、
ELF 的版本号 soname **不认家族**、`.dylib` 版本号形态**不可判**
（因为 Mach-O 依赖整块是空的 —— 这正是「INDETERMINATE」存在的理由：
装置不许把「对象没产出」记成「对象对了」）。

**三处产品缺陷**（都在 `binfmt/`）：

| 缺陷 | 修法 |
| --- | --- |
| Mach-O 无依赖解析 | `macho.py` 补齐 `LC_LOAD_DYLIB` / `_WEAK_` / `_REEXPORT_` / `_UPWARD_` / `_LAZY_` / `LC_ID_DYLIB` / `LC_RPATH` / `LC_LOAD_DYLINKER` 七种形态。⚠ 三种命令的**头部长度不同**（`dylib_command` 24 B，`rpath_command` / `dylinker_command` 12 B）—— 混用会把链接器路径当库名 |
| Mach-O 无符号解析 | 补 `LC_SYMTAB` + `nlist_64`：只收 `N_EXT` 且非 `N_STAB` 的符号（`N_UNDF`→import，`N_SECT`→export），**内部符号一个都不许混进导出**；C 符号的**前导下划线原样保留**，macOS 别名（`_main` ↔ `main`）只在 `attribute.py` 里、**只对 macho 容器**做 |
| 库名不做**家族**归一 | `buildsys.py` 新增 `library_family()`（单一事实源）：`libfoo.so` / `libfoo.so.1` / `libfoo.so.1.2.3` → `libfoo.so`；`libfoo.1.dylib` → `libfoo.dylib`；`@rpath/…` 与目录前缀去掉。`attribute.py` 的 `missing_dependencies()` 改用它判定「提供 / 未提供」，并让**库自己的 install name**（`LC_ID_DYLIB`）也算「已提供」，同时把 `LC_RPATH` / `LC_RUNPATH` / `LC_LOAD_DYLINKER` 显式排除出「库」的范畴 |

**复量**（同一装置、同一台机器、公开 CLI）：`OK=4 BAD=0 INDETERMINATE=0` —
而且**真树上**的逐项读数与隔离树**逐项相同**。

**判据 C10 / C11 / C12**（在 `tools/check_binfmt_fixtures.py` 里，
签名 `C1–C9` → `C1–C12`）：

| 判据 | 管辖范围 |
| --- | --- |
| C10 | 合成 Mach-O 的**八条**依赖命令实例（**七种**指令 kind：`LC_ID_DYLIB` / `LC_LOAD_DYLIB` / `_WEAK_` / `_REEXPORT_` / `_UPWARD_` / `LC_RPATH` / `LC_LOAD_DYLINKER`）：名字与 `kind` **都要**对（`id_dylib` / `load_dylib` / `rpath` / `load_dylinker` 四种 kind 不许混用），且读出来的名字必须是**可打印 ASCII**（防「把命令体当字符串读」） |
| C11 | `LC_SYMTAB`：`N_SECT\|N_EXT` 必须成 export、`N_UNDF\|N_EXT` 必须成 import，而**纯内部符号**（`N_SECT` 无 `N_EXT`）**必须不出现在导出里** |
| C12 | `library_family()` 的**同族归一 + 异族可分**（5 组同族、3 组异族、空串），加上 `missing_dependencies()` 的**两向**：被同族吸收的**不出现**、真缺的**必须出现**、`rpath` 这类搜索路径**一律不算库** |

`--selftest` 从 `{"bad": 5, "good": 5}` 扩到 **`{"bad": 8, "good": 8}`**
（每个新判据各配一好一坏），且**下界**断言（`bad >= 8 and good >= 8`）。

**两向证据**（这一条是 R66 的老账 C16-13「装置自己不许撒谎」的延续）：
把**新版门**放进 `git archive HEAD` 的**净树**（产品还是 R68 之前的）再跑 ⇒
**rc=1 / 14 项违规**（C10 ×8、C11 ×3、C12 ×3，逐条都点名到具体依赖、符号或函数）；
在本树上跑**同一份门** ⇒ rc=0。

⚠ 第一版这次跑出来的是 `ImportError` traceback：rc 确实非 0，但**没说出哪条判据红了** ——
红得没有信息量。于是补了 **H1**：`_c12_check` / `_c12_missing_check` 里的 import
包上 try/except，缺符号时给一条**能读的** finding。
**「非 0 退出」不等于「判据生效」** —— 这是本轮第二次踩同一个坑的形状
（第一次是探针的两个假 OK / 一个假 BAD，见 `docs/SUPERPOWER_REVIEW_R68.md` §5）。

**级联**：`matlabc.py` 里两处**已与行为分叉**的披露（`* Mach-O：` 的括号说明、
`--binary` 的「能读什么」）同一提交改掉 —— 而 `matlabc.py` 的模块 docstring **就是**
`--help` 正文 ⇒ 帮助体积棘轮的两条快照必须按**实测**更新：

| 臂 | 口径 | 旧 | 新 |
| --- | --- | --- | --- |
| ①② | `COLUMNS=80` | `50451`（3.13 读数） | **`50676`**（3.13；3.10 为 `50706`，差仍 30 B） |
| ③ | `COLUMNS=10000` 规范形 | `42053` | **`42223`** |

`HELP_DRIFT_BYTES = 64` **不动** —— 改披露本来就该更新快照，不是放宽棘轮
（那正是 R64 立这条的目的）。

#### 第 4 个缺陷：`.framework` 那一支是**死代码**（补丁 L 之前不存在的发现）

它不是计划里的一项，是**探针顺手打出来的**：给 `library_family()` 的输入表加进
`@rpath/Foo.framework/Versions/A/Foo` 时，读数是 `foo`，而**那个函数自己的文档
字符串**第 212–213 行明写应返回 `foo.framework`。根因是**语句顺序**：

```python
low = low.rsplit("/", 1)[-1]          # 先取 basename —— foo
if ".framework/" in low:              # 到这里 ".framework/" 早就不在串里了
    return low.split(".framework/", 1)[0] + ".framework"     # 恒不可达
```

**行为与文档分叉**，而这条路径上**没有任何门**（C12 当轮才建，且第一版夹具里
根本没有 framework 样本）。修法是把判断提到取 basename 之前，并在前缀上再取一次
basename（`/System/…/Frameworks/Bar.framework/Bar` 要 `bar.framework`，
不是 `frameworks.bar.framework`）。夹具补三种写法 —— **一个曾经不可达的分支，
只有夹具能守住它第二次变死**。

顺带记一条**探针自己的**自伤（本轮第 3 次，见 `docs/SUPERPOWER_REVIEW_R68.md` §5）：
我在探针里把 `libfoo.so` 与 `libfoo.1.dylib` 放进同一个「同族」集合，于是探针
报出一个**假 BAD** —— 那是我的期望写错了（`libfoo.so` 是 ELF、`libfoo.dylib`
是 Mach-O，按命名就是两个家族），不是产品错。**探针的期望也必须被量过**，
否则它会把「我猜错了」记成「产品错了」。修正期望后 probe 报 `bad=0 / 23`。

#### 新测试凭什么可信：4 个变异体全部把它打红

新写的 5 条测试**第一次就全绿**是可疑的（空断言、路径写错、只要 rc=0 就放行，
都以这种方式通过）。所以 `_r68/mutant_r68.py` 把整棵工作区复制到 `_r68/mut`
（30 MB，**不动真树**），按批次注入 4 个变异体，每批跑一次 `pytest -k r68`：

| 变异体 | 内容 | 期望 | 实测 |
| --- | --- | --- | --- |
| V1 | `macho.py`：从 `DYLIB_LOAD_CMDS` 删掉 `LC_LOAD_WEAK_DYLIB` | 红 | **2 failed** |
| V2 | `macho.py`：`_read_symtab` 不再要求 `N_EXT`（内部符号也收） | 红 | **2 failed** |
| V3 | `buildsys.py`：`.framework` 判断挪回 basename **之后** | 红 | **3 failed** |
| V4 | `buildsys.py`：`library_family` 退化成「只取小写 basename」 | 红 | **3 failed** |
| — | 还原 | 绿 | **5 passed** |

一句话：**「测试通过」不是证据，「测试能红」才是**。

### R70：`GUARD_CONTRACT` 的描述文本 ⇄ 它自己声明的签名（R68 §8 C18-2 / R69 §7 C19-1）

`tools/check_help_contract.py` 的 `GUARD_CONTRACT` 给每道护栏登记三个退出码
（`0/1/2`）与它们的**描述文本**。登记的**键**一直有人管（G1「登记有依据」+
G0b「存在却没登记」），但**值**（那段描述）长期是**只写不读**的散文 ——
R68 实测它落后两轮（写着 `C1–C6` 而 `check_binfmt_fixtures.py` 的事实是
`C1–C12`）且**没有任何门看得见**，R69 只能靠手改一次。

R70 给它配了对手方：判据 **H1**。每道护栏（runner `check_all.py` 除外）在
源码里声明一个 `ROW_SIGNATURE`，它的 `rc=0` 描述**必须逐字含**这个签名；签名随
判据族长上去而描述没跟上 ⇒ 红；护栏没有可读的 `ROW_SIGNATURE` ⇒ 也红。

**口径选择（写下来，别让下一个会话重猜）**：R68 预量过两种口径 ——「`rc=0`
那一条含签名」（严格）与「任一值含签名」（宽松）。R70 选**严格**：`rc=0` 是
「这门通过意味着什么」的唯一权威行，而「任一值」会让签名漂到 `rc=2`（缺输入）
行上还算过 —— 门会宣称一套它在 `rc=0` 里没说的判据族。真树读数：严格口径红
**11/17**、宽松口径红 **10/17**（`_r70/probe_r70_guard_contract.py` 独立实测；
R68 手量记为 12/10，宽松数一致、严格数差一，差在 `check_readme_parity.py` 一行，
本轮读数以此装置为准）。

**两向**：`--selftest` 给 H1 配 2 反例 + 2 正例；`tests/test_matlabc.py` 的
`test_r70_*` 在仓库外 `_r70/mut` 上注 5 个变异体，**5/5 全红、还原后全绿**
（含一条「把 `audit_guards` 的 H1 接线摘掉」—— 证明它管真树，不只是纯函数自娱）。

**顺带量到、未修**（下一轮候选）：`check_boundary_reverse.py` 的 `ROW_SIGNATURE`
写着 `V1–V5` 却会发 `V6`；`check_import_graph.py` 也会发 `B6–B9`。签名 ⇄ 它
**实际发出的判据前缀**这一层，本轮没有门守着。

> **R72 追注：上段末尾「`check_import_graph.py` 也会发 `B6–B9`」不成立（已复核，作废）。**
> R72 的独立装置 `_r72/probe_r72_signature.py` 逐脚本对账「`ROW_SIGNATURE` ⇄
> 源码里**以字面量开头**的判据前缀」，读数是 `check_import_graph.py` 的签名
> `G1–G7`、实发也只有 `G1–G7`（另有一处 `R52` 引用），**没有** `B6–B9`：
> `B1..B13` 是它 `--selftest` 里 `red(...)` / `green(...)` 的**用例标签**
> （形如 `red("B6 未登记动态 import", …)`），与「门对外发出的判据前缀」
> 是两回事。**R70 的量具把自检用例标签算成了实发判据** —— 这正是 R72 给 H2
> 加**命名空间过滤**（只认与签名同族的前缀）的原因：缺了它，夹具名与用例名
> 会同时污染 A 腿（隐形）与 B 腿（幽灵）。
> 上段另一条「`V1–V5` 却会发 `V6`」**复核成立**，R72 已修（→ `V1–V6`）；
> 本轮同一装置另抓到两处同类缺陷（`check_binfmt_fixtures.py` 的 `C7` 断言
> 被标成 `C4:`；`check_subprocess_hygiene.py` 的 `S1`/`S2` 无前缀、`S5` 从不出
> 现在任何一行开头），三处均已在 R72 修掉。完整读数与证据见
> `docs/SUPERPOWER_REVIEW_R72.md`。

### R73：判据前缀的**族级所有权**（R72 §7 C22-1 / C22-3）

R72 的 **H2** 让签名对上「这道门实际发出的判据前缀」，
但它的 A 腿**按命名空间过滤**（只认与签名同族的前缀）—— 于是「一道门跑到
**别的族**里发判据」它结构性地看不见。R73 的仓库外装置
`_r73/probe_r73_family.py`（10 条前置自证）把三种口径各量一遍：

| 口径 | 定义 | 跨族门数 |
| --- | --- | --- |
| WIDE | 源码里任何「引号 + 判据前缀 + 分隔符」的字面量（**R72 口径**） | **7 / 18** |
| NARROW | 只认 `on_problem(...)` / `probs.append(...)` / `print(...)` 的**实参**（含嵌套） | **4 / 18** |
| CODE | 去注释 / docstring 后的**全部**字面量 | 污染 **12** 道门（最差） |

差出的 3 道全是**散文噪声**（轮次引用、夹具名）—— 这正是 R72 记下的
「A 宁松勿漏 ⇒ 会多报」的方向，R73 第一次给它一个数：**7 → 4**。

**落地**：判据 **O1–O4**（`tools/check_help_contract.py`，与 H1/H2 同址），配
`ROW_EXTRA`（每道门自己声明「越出签名族、但仍由它发出」的前缀）
与 `PREFIX_OWNERSHIP_SHARED`（全局唯一所有权的登记制）。

| 判据 | 管什么 | 两向（红） |
| --- | --- | --- |
| O1 | NARROW 实发前缀 ⊆ 签名 ∪ `ROW_EXTRA` | 发了没声明 |
| O2 | `ROW_EXTRA` 里每个前缀都真发得出 | 声明了发不出 |
| O3 | 一个判据前缀**只能有一个主人** | 多主人却没登记 |
| O4 | 登记表两向 | 理由 < 8 字符 / 陈旧登记 |

**口径选择（写下来）**：选了 NARROW。它的**已知盲区**是**表驱动**的
判据标签 —— `check_binfmt_fixtures.py` 有 7 个判据（`C2`/`C4`/`C5`/`C7`/`C8`/`C9`/`C13`）
的标签只出现在**表**里、不在报告调用里，NARROW 因此漏看它们。所以
O1 只保证「发出的都被声明了」，**不**保证「声明的都发得出」——
后者是 H2b（WIDE 口径）的活。**两条腿互补**，方向各自写下。

**真树读数**（`_r73/probe_r73_family.py`）：跨族实发 **4/18**；
`PREFIX_OWNERSHIP_SHARED` **17** 条 —— 实测「多主人前缀」集合与之**逐字相等**
（一个不多一个不少）。**两向**：`_r73/mutate_r73.py` 在仓库外副本上注 6 个变异体，
**6/6 全红、还原后全绿**，另有未变异副本的 NEGCTRL 必绿。
完整读数与证据见 `docs/SUPERPOWER_REVIEW_R73.md`。

### R71：fat（universal）Mach-O **逐片**解析（R68 §8 C18-1）

`binfmt/macho.py` 在 R68 已经会读依赖指令与 `LC_SYMTAB`，但**只在 thin 路径**：
`flavour == "fat"` 时 `_parse_fat()` 只把切片清单写进 `notes`，依赖 / 符号 / 段表
一样都不读。而真实 macOS 二进制**大多是 universal** ⇒ 「这个 dylib 依赖谁」这条
问题的答案对它们**恒为空**。独立装置 `_r71/probe_r71_fat_macho.py`（仓库外、自带
打包器、不导入 `macho.py`）实测：同一个打包器造的 **thin** 件读出 3 依赖 / 1 导出，
**fat** 件读出 **0 依赖 / 0 符号 / 0 段**（`FAT-BLIND`）。

四条实现决定（都是必须写下来的取舍）：

| 事项 | 做法 | 为什么 |
| --- | --- | --- |
| 切片怎么读 | `_SliceView`：只做**偏移换算**的视图 | 真实 universal 的单片常 > `MAX_CHUNK`；整片读进内存要么爆、要么被截断 ⇒ **安静少读符号表** |
| 片内偏移 | `section.file_off` **重基**成容器绝对偏移 | `gpu.py` 拿 `file_off` 去**宿主文件**里读；不重基就会读到别的切片的字节 |
| 同名片 | `_FatMerge` 按 (名字, kind) **去重**，切片下标进 `detail`（`slice[0,1] LC_LOAD_DYLIB`） | 每一片都带同一份 install name 与同一批符号；不去重会把两张表按片数整倍膨胀 |
| 段名 | 加 `slice[i]:` 前缀（两片的 `__TEXT` 会重名） | GPU 提示表按**精确**名查 ⇒ 新增 `gpu.section_base_name()` 剥前缀，`analyze()` 与 `_magic_fallback()` 都走它 |

读不懂的片（魔数不对 / 越过文件末尾 / 读失败）一律留下**带片号**的 note，
其余片照常解析 —— 静默丢片比报错更糟。仍**不做**：`fat_arch_64`
（magic `0xCAFEBABF`）**不认**，`sniff()` 只认 `0xCAFEBABE` 的 20 字节形态。

**判据 C13**（`tools/check_binfmt_fixtures.py`，签名 `C1–C12` → `C1–C13`）：
期望表由**夹具规格反推**（`_make_macho_fat` 自己算切片表并返回），不看产品自报的
偏移。两片各带 `LC_ID_DYLIB`（**同名**）+ 两条 `LC_LOAD_DYLIB`（一条两片都有、
一条**只在本片**）+ 一个导出 + 一个内部符号。判据核心是「**只在第 1 片出现的
依赖**必须看得见」—— 那才是「两片都读了」的证人；只读首片时它必然缺席。

**两向**：`--selftest` 从 `8/8` 提到 **`11/10`**（新增 3 坏 + 2 好，其中坏样本
「只读首片」的合成报告在**其他方面完全合规**，红只有一条理由）；`tests/test_matlabc.py`
的 `test_r71_*` 在仓库外 `_r71/mut` 上注 4 个变异体（不读片 / 不重基 / 不去重 /
不点名），**4/4 全红、还原后全绿**；`test_r71_*` 另有一条端到端走**公开 CLI**。

**顺带量到、未修**（下一轮候选）：`tools/check_all.py` 的 ASCII 树里那句
「契约 `C1..C1N`」**仍然没有任何门管**（R70 只是把手改了一次）——
它属于 R70 §7 的 C20-3「签名 ⇄ 实际前缀集合」同一族。

### R74（判据前缀的「去向」与棘轮）

给每一条共享前缀写下**具体去向**：`PREFIX_OWNERSHIP_RENAME` 里每条 `(门, 目标族)` 必须同时满足四件事——该门**真的是**这个前缀的主人（否则是幽灵主人）；目标族**当前没有任何门声明**（被占则计划失效）；目标族 **!= 原族**（否则是假装搬家）；改名方数量够多，**付清后剩余主人 <= 1**。
再加一条棘轮 `PREFIX_OWNERSHIP_MAX`（`<= 17`，R73 冻结）：这个数**只许降不许升**。

本轮**真的付清了 C 族**：`check_help_contract.py` 的 CI 退出码判据 `C0–C3` → `CI0–CI3`（它们本来就是 `CI_PY_EXIT_CONTRACT` / `CI_SH_EXIT_CONTRACT` 的契约，叫 `CI` 比叫 `C` 更准），于是 `C` 只剩 `check_binfmt_fixtures.py` 一个主人。
三条新判据 **O5/O6/O7** 与两向自证已入 `check_help_contract.py`；变异体在仓库外 `_r74/mut` 上**11/11**（注入即红 + 还原即绿 + 两条 NEGCTRL 必绿）。

另：自伤一条记在案——第一版 NEGCTRL 把注释头 `#` 也换掉了，注释变成代码、直接 SyntaxError，于是「假红」；**先问是不是量具（变异体）错了**。

## 深度分析归档

涉及「审计 / 协同检查 / 深度分析」类工作的结论，请归档到 `docs/analysis/`，
并维护 `docs/analysis/ANALYSIS_ARCHIVE_README.md` 索引（方法 / 结论 / 证据 / 缺口 / 改进）。

## 基准（性能）判据

测性能比测正确性更容易骗自己。仓库里由 `tools/bench.py` 统一口径，规则三条：

1. **先证明算得出，再谈算得快**。生成物输出里出现 `unimplemented` / `skipped`，
   工具直接 **拒绝报告**（`PA5 拒绝报告`）。空实现桩的耗时是正常的、可复现的，
   唯一的问题是它什么都没算。
2. **两边必须算出同一个值**。C 与参考实现各自输出 `VAL <sum(y)>` 指纹，
   相对误差超过 1e-9 就拒绝报告。判据是「相等」，不是「非空」——
   桩可以返回 `MLC_OK`，也可以算错。
3. **两边口径必须相同**。要么都含启动，要么都用进程内计时；**不许一边进程内、
   一边含启动**。混口径曾把「慢 10 倍」报成「快 21 倍」。
4. **报区间，不报单点**。同一用例重复多次取最小值，并写清波动范围；
   单点数字看起来精确，但会随调度漂移 50%。

## 任务类型轮转

**性能/优化类任务不得连续两轮挤占功能/能力类任务。**

实际情况：本仓曾连续八轮把"补 dualize"写在下一步却从未执行 ——
每一轮都有正当理由（口径不准、数字是假的、短板明显），但结果是
**真实工程侧完全停滞**，而欠账在日志里反复出现。

做法：如果某件事连续两轮排在"下一步"却没动，第三轮它必须排第一，
或者明确删除并写清理由 —— **反复推迟的东西不是待办，是未做的决策。**
