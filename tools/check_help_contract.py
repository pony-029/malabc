# -*- coding: utf-8 -*-
"""登记制护栏：入口脚本的「退出码契约」必须在**代码与帮助正文之间双向一致**。

动因（为什么退出码值得一道门）：
    本仓几乎所有自动化都靠退出码判断成败 —— CI 用 `--gate` 的非零码失败构建、
    `matlabc_flow --review-gate` 用 3 表示「已验证但未落地」、护栏用 2 表示
    「缺输入」。但退出码有一个隐蔽的退化方式：
        代码新增了一个码，帮助里没说  → 用户不知道这个码意味着什么，只能猜；
        帮助里写了一个码，代码不给   → 用户写了判分支，永远走不到（假契约）。
    两种都不会报错，只会在别人的 CI 里静静地错。

判据（三条，全部机械可查）：
    R1 「登记有依据」：EXIT_CONTRACT 里登记的每个码，必须在证据文件里以
        `return N` / `sys.exit(N)` / `exit_code = N` / `result["exit_code"] = N`
        之一真实出现。确实由解释器给出的（如「未捕获异常 → 1」）必须登记在
        NO_EVIDENCE 并写明原因 —— 这是**证伪式登记**，不是放行后门。
        **反向也要抓**：脚本里出现 `sys.exit(<字面量>)` 却没登记 → 红。
    R2 「帮助说全且不多说」：脚本模块 docstring 的「退出码」段解析出的码集合
        必须**等于**登记表的键集合。少写 → 红；多写 → 红。
    R3 「帮助有骨架」（棘轮）：docstring 必须含
        ① 用法/示例（且至少一条 `python <本脚本>` 的可复制命令行）
        ② 图示（≥3 行、每行 ≥3 个框线字符）
        ③ 「退出码」段且非空

  关于 R3 的诚实声明：它是**完整性棘轮**，不是质量判据。它只能防「帮助被无声
  缩水回六行」，**不能**保证写得好 —— 一份垃圾但含图、含示例、含退出码的帮助
  照样能过 R3。别把它当成「帮助质量已验证」。

    R4 「示例是契约，不是装饰」（R33 新增）：R3 只证明「文中出现过 python <脚本>」，
        这仍然允许一句**根本跑不通**的示例。R4 把至少一条示例变成**真的跑一遍**：
          a) 对每个入口脚本，在 RUNNABLE 里登记一条**无副作用**命令（只允许
             --help / --version / --selftest 这类不改盘的开关），真跑它，断言 rc==0；
             按设计「无输出」的（stdio MCP server）额外断言 bytes==0 —— 与
             check_doc_flags 的 NO_HELP_SCRIPTS 用同一条证伪式登记纪律。
          b) 该命令必须**原样出现在文档里**（`python <脚本> <命令>`），否则用户抄不到。
        为什么只跑「无副作用子集」：示例里还有 `matlabc.py ./proj --browse site/`
        这类会**真的写盘**的命令 —— 让护栏去跑它们，等于让检查本身产生副作用。
        宁可不跑，也不能跑错。

R5 「帮助体积棘轮」（**三臂**，R64/C13-9 重构）：`--help` 受
    ① **绝对界**（读得完 / 没缩水）
    ② **漂移带** `±HELP_DRIFT_BYTES`（对已批准快照，分辨率 **64 B**）
    ③ **规范形逐字节相等**（容差 **0**，分辨率 **1 字节**）
    三臂取严；合法增长要在同一提交里更新快照，不许放宽 `HELP_DRIFT_BYTES`。
    测量口径**钉死**（见 `HELP_MEASURE_COLUMNS`）：读数不再随调用方的终端宽度变。

    R5c（R64/C13-9）「可复现」：为什么必须有第三臂 —— 实测发现 `--help` 的字节数
    随两件**与被测对象无关**的事变（解释器 3.10/3.13 差 30 B；`COLUMNS=200`
    差 −4654 B），而旧容差 `max(30%×快照, 512)` 对 matlabc.py 是 **15,135 B**
    ⇒ 30 B 的漂移**整个被吞掉**。第三臂把 `--help` 折成**版本 + 宽度双无关**的
    规范形（`_canon_help`）再做**逐字节相等**断言 ⇒ 分辨率 15,135 B → **1 B**。
    诚实声明：规范形**看不见布局**（缩进、折行位置），布局由臂 ①② 兜。

R253「H4」帮助正文必须**真的**是打印出来的那段：正文自 R247 起是
    `matlabc_help.py` 里的一份独立副本；改了却没接线（或 `epilog` 指回
    `__doc__`）不会有任何现象 —— R5 只看得见「字节变了很多」，看不见
    「这两份不是同一段」。H4 在渲染结果里逐行找 `HELP_TEXT`（按顺序，
    容忍 argparse 重排空行），少了哪一行就直接报那一行。

R249「H3」帮助正文不得搬回被测文件：`docs/KERNEL_RUN.md` 的 provenance
    记的是 `matlabc.py` 的 sha256，而帮助正文原来就是那个文件的模块
    docstring ⇒ 改一句文案就改变被测身份，作废一次 19 分钟的全库测量
    （R238）。现在正文在 `matlabc_help.py`；H3 守着它别搬回去。

R51（C''''2）「诚实的边界」逐字契约：`--help` 的「诚实的边界」小节里每一条
    bullet 必须被登记表 `BOUNDARY_CLAIMS` **恰好一条**认领（未登记 → 红；
    指向已不存在的边界 → 红；前缀不唯一 → 红），且登记项声明的 token 必须
    **逐字**出现在它认领的 bullet 里；带 `docs` 的登记还要求 `docs_must` 在
    README 两侧逐字出现（防「帮助说了、README 没说」这条新缝）。

H1（R70）「护栏的描述文本 ⇄ 它自己声明的签名」：`GUARD_CONTRACT` 里每一条护栏
    （runner `check_all.py` 除外）的 `rc=0` 描述**必须逐字含**该护栏源码里的
    `ROW_SIGNATURE`。起因：这段描述长期是**只写不读**的散文 —— R68 实测它落后
    两轮（写着 `C1–C6` 而事实是 `C1–C12`）且没有任何门看得见，R69 只能靠手改。
    签名一旦随判据族长上去，描述没跟上就红（描述陈旧 → 红 / 护栏没有可读的
    `ROW_SIGNATURE` → 红）。

H2（R72）「签名 ⇄ 它**实际发出**的判据前缀」：H1 只证明「描述里含签名」，它
    **不证明**签名等于这道门真能说出口的那几个「不」。R72 用仓库外装置普查 18 个
    护栏脚本，基线 `OK=11 BAD=3`，三个都是**同一个病**：`check_boundary_reverse.py`
    声明 `V1–V5` 却发了 14 次 `V6`（**隐形判据**）；`check_binfmt_fixtures.py` 声明
    `C1–C13`，而 `C7` 的两条断言标成了 `C4`（**判据身份错标** ⇒ 失败时把读者指向
    另一条判据）；`check_subprocess_hygiene.py` 声明 `S1–S5`，`S1`/`S2` 的消息
    **一个前缀都没有**。三条方向：A 不许隐形（命名空间内、以字符串字面量开头的判据
    前缀 ⊆ 声明集）；B 不许幽灵声明（声明的每个前缀都得真的发得出）；C `check_all.py`
    的 ASCII 树里「契约 <签名>」那一行必须等于该门 `ROW_SIGNATURE` 的 `..` 形式
    （R71 §8 的 C21-1）。两条口径：辅助前缀 = 数字部分为 0 或带小写字母后缀
    （`F0`/`I0`/`L0`/`I1b`），不参与 A、参与 B；「以字面量开头」**故意**取宽
    （夹具名也算），代价与方向一起写清：A 因此**宁可误报**、B 因此**宁可漏报**。
    非 Xn 族签名与无签名者走 `SIGNATURE_CENSUS_EXEMPT` 登记制（两向：登记了却已经
    能被管 ⇒ 陈旧豁免也红）。D 腿把树从「一致」扩到**完整**：R72 现场又抓到一条 ——
    R55 加 `check_boundary_reverse.py` 时只在旁边留了一句注释，ASCII 树行**一直
    没加**（16/17），而无门可见；现在漏行（`H2e`）与陈旧行（列了不存在的门）都红。
    诚实的边界有**三条**：① 本判据是**静态**的，动态拼出来的判据前缀它看不见 ——
    那种情况只会在 B 上表现为「声明了却发不出」，由人把它写回字面量；② A 腿只认
    **与签名同族**的前缀（否则自检用例标签会把 A 腿淹掉 —— R70 的量具正是这么
    栽的），所以一道门在签名命名空间**之外**另发的族，它看不见：R72 实测 **7/18**
    个脚本存在跨族实发，其中至少 `check_help_contract.py` 的 C/G/H/N/R 五族、
    `check_c_frontend_shapes.py` 的 `R1/R2`、`check_baseline.py` 的 `B2/B3` 是
    **真判据**（逐行读过），且 `G0/G1/G2`、`R1/R2`、`B2/B3` 跨护栏**重名**；
    ③ D 腿只核**带「契约 X..Y」token 的行**，补完 D5 之后真树 17 行里仍只有 **2**
    行带 —— 覆盖面本身是下一轮（C22-5）要补的。

两向自证：R1/R2/R3/R4/R5/R5c/R51/H1/H2 各配独立坏样本（必须红）与好样本（必须过），
并对真实仓库做一次整体核对。

退出码：
    0 = 全部一致
    1 = 发现不一致（R1/R2/R3 任一红）
    2 = 缺输入（入口脚本缺失 / 解析不到 docstring → 红）

用法：
    python tools/check_help_contract.py             # 0=一致 1=不一致 2=缺输入
    python tools/check_help_contract.py --selftest   # 两向自证
"""
import argparse
import ast
import hashlib
import base64
import io
import json
import os
import sys as _sys
_sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gate_cache  # noqa: E402  （同目录的增量判定公共件）
import re
import sys

# R62/P5：「质量门表」里本门那一行的**签名**（本门自己的判据族，
# 或本门独有的机制名）。它必须逐字出现在两处：
#   ① 本门的成功行（下面 main() 打印的那一行）；
#   ② README.md / README_CN.md 里本门那一行。
# 对手方 = tools/check_readme_parity.py 的 P5（表行内容 ⇄ 门）。
ROW_SIGNATURE = "B0–B5"

#: 输入面声明（见 `gate_cache` 文档「READS」一节）：指纹由它派生。
READS = (
    "*.py",
    "*.md",
    "*.json",
)

#: **全仓扫描是设计使然**（R1406）：要核对所有 README/文档/JSON 里的门表与签名，「看一部分」就失去意义
WHOLE_REPO_SCAN = "要核对所有 README/文档/JSON 里的门表与签名，「看一部分」就失去意义"

# H3（R73）：越出签名族、但仍由本门发出的判据前缀（O1 的两向对手方）。
ROW_EXTRA = "CI1–CI3/G1–G2/H1–H4/N1–N4/O1–O7/R1–R5"

# ---------------------------------------------------------------------------
# 退出码契约的唯一事实源。每个码都要在 evidence 指的文件里有真实依据
# （见 R1），且必须与 docstring 的「退出码」段逐码一致（见 R2）。
# ---------------------------------------------------------------------------
CONTRACT = {
    "matlabc.py": {
        "codes": {
            0: "正常完成",
            1: "质量门禁未通过（--gate / --max-warnings / 契约问题 / 往返校验差异）",
            2: "参数或配置文件错误；或影响门禁失败（--operator-impact-gate-fail）",
        },
        "evidence": ("matlabc.py",),
    },
    "matlabc_flow.py": {
        "codes": {
            0: "正常完成（含「只产出补丁、未落盘」）",
            1: "步骤执行中出错",
            2: "未通过自证 / 前置条件不满足（已回退，产出人工检查点）",
            3: "已通过自证但 --review-gate 要求人工复核（未落地）",
        },
        "evidence": ("matlabc_flow.py", "agent_loop.py"),
    },
    "matlabc_ask.py": {
        "codes": {
            0: "正常（离线回显提示词也算成功）",
            1: "载入或生成报告失败",
            2: "参数不全（既没给 --dir 也没给 --json）",
        },
        "evidence": ("matlabc_ask.py",),
    },
    "matlabc_mcp.py": {
        "codes": {
            0: "从 stdin 收到 EOF，正常收工退出；或 --help（零输出，帮助在模块文档里）",
            1: "未捕获异常（由解释器给出）",
            2: "工程目录不存在（--root 指到了非目录）—— 用法错误，与「跑起来后崩了」不是一回事",
        },
        # 登记了退出码就必须有证据文件：否则「文档说会返回 2」没有任何对手方，
        # 用户按它写分支会写出永远走不到的那一条（R1 的原话）。
        "evidence": ("matlabc_mcp.py",),
    },
    "gui.py": {
        "codes": {
            0: "正常（关窗 / --selftest 通过 / --help 打印完）",
            1: "启动期异常（极少数环境缺 tkinter；stderr 会给原因）",
        },
        "evidence": ("gui.py",),
    },
    "agent_loop.py": {
        "codes": {
            0: "自证通过（tier 0 完全干净 / tier 1 仍有残留但安全降级）",
            2: "未通过自证 → 已回退，产出人工检查点",
            3: "已通过自证但要求人工复核，未落地",
        },
        "evidence": ("agent_loop.py",),
        # agent_loop.py 是**库**（没有 CLI），示例只能挂在它的命令行入口上。
        # 这里显式声明「示例经由哪个脚本」，而不是给它开后门免检 ——
        # 免检会让 R3 在这一个文件上悄悄失效。
        "example_via": "matlabc_flow.py",
    },
}

# 确实由**解释器**给出的码（源码里找不到 return/sys.exit 依据），必须写明原因。
# 这不是放行后门：只有这里登记过的 (脚本, 码) 才允许缺依据。
NO_EVIDENCE = {
    # `--help` 分支补上了 `return 0`（R358），(matlabc_mcp.py, 0) 的
    # 「找不到依据」登记随之过期 —— 留着它会掩盖「这里其实有依据」。
    ("matlabc_mcp.py", 1): "未捕获异常由解释器以 1 退出；本文件不捕获顶层异常",
    ("matlabc_ask.py", 0): "成功路径 return ai_cli.main(cli_argv)，0 由 ai_cli 给出",
    ("gui.py", 1): "tkinter 缺失等启动期异常未被捕获，由解释器以 1 退出；"
                   "main() 里所有 return 都是 0",
}

ENTRY_SCRIPTS = tuple(sorted(CONTRACT))

# ---------------------------------------------------------------------------
# R33（C'7）：把退出码契约推广到护栏脚本本身。
# 护栏被 CI 直接调用，它们的退出码同样是接口 —— 「0=干净 1=有违规 2=缺输入」
# 这句 prose 一旦与源码脱节，CI 就会把失败当成功放过去。
#
# 与入口脚本的差别（**故意不同，不是漏做**）：
#   * 护栏只施加 R1（登记有依据，含反向 + 陈旧检测）与 R2（帮助说全且不多说）；
#   * **不**做 R3/R4 —— R4 会真的去跑 `--selftest`，而 check_all 本来就会逐个跑，
#     在 check_help_contract 里再跑一遍是纯浪费（9 道 × 数秒）。
#     护栏的「示例能跑」由 check_all.py 的聚合运行来证明，职责不重复。
# ---------------------------------------------------------------------------
GUARD_CONTRACT = {
    # R940：两个新门补登记 —— 描述里**逐字含**各自的 ROW_SIGNATURE，
    # 否则 H1 判定"描述陈旧"（这正是这道门存在的理由：描述只写不读）。
    "tools/check_failures.py": {
        0: "失败登记表合法：FR1–FR5 全过（必填字段 / id 唯一 / witness 存在 / "
           "fixed 有 commit / 状态枚举）",
        1: "登记表有不合规条目（缺字段、id 重复或格式错、witness 不存在、"
           "fixed 无 commit、状态非法）",
        2: "缺输入（flow/failures.json 不存在或不是合法 JSON）",
    },
    # R995：ANE 对齐门补登记 —— 描述里**逐字含** ROW_SIGNATURE（AN1–AN7），
    # 否则 H1 判"描述陈旧"。
    # R1072：小脑硬边界门 —— 描述里逐字含 ROW_SIGNATURE（CB1–CB4）
    # R1091：双轨交叉比对门 —— 描述里逐字含 ROW_SIGNATURE（DT1–DT2）
    "tools/check_dual_track.py": {
        0: "双轨结果 DT1–DT2 成立（Python 参考轨与 C 轨逐值一致；"
           "无 gcc 时如实跳过）",
        1: "两轨结果不一致（差异已打印）",
        2: "缺输入（无 gcc 且无法构造用例）",
    },
    "tools/check_cerebellum.py": {
        0: "小脑硬边界 CB1–CB4 全绿（离线可用率 / 规则只增不减 / "
           "NTP 报文合规 / 无推测）",
        1: "有硬边界不满足（缺口见输出）",
        2: "缺输入（找不到真实 MIR 或基线）",
    },
    "tools/check_ane.py": {
        0: "ANE 可机检条款 AN1–AN7 全部成立（小脑可审计 / 四信号 / 见证校验 / "
           "静默失败不超基线 / 人类授权 / 白盒产物）",
        1: "有条款不成立（缺口已写入 flow/ane.json 的 gaps）",
        2: "缺输入（规范文件或核心产物缺失）",
    },
    "tools/check_brain_growth.py": {
        0: "大脑成长判据 BG1–BG9 全绿（有快照 / 条数不减 / 快照与知识库一致 / "
           "被咨询过 / 见证全覆盖 / 感知不过期 / 每轮收尾留痕 / 未闭条目带日期）",
        1: "成长机制失效（没记快照、条数倒退、快照落后、从未咨询、见证缺失、未闭条目没日期）",
        2: "缺输入（failures.json 或 brain-growth.jsonl 不存在）",
    },
    "tools/check_mir_split.py": {
        0: "解析/切分判据 MS1–MS5 全绿（无 end 切分 / 嵌套边界 / version 头 / "
           "账本闭合 / 块收束）",
        1: "解析或切分有退化（MS1–MS5 任一条不成立）",
        2: "缺输入（自证要用的临时目录都建不出来）",
    },
    "tools/check_hir_two_paths.py": {
        0: "契约 TP9a–TP9d 全部通过（两条 MIR 生成路径逐函数等价）",
        1: "有差异（函数集合 / 算子 / 行号 / 数值任一不等）",
        2: "缺输入（数值语料目录不存在）",
    },
    "tools/check_all.py": {
        0: "全部护栏通过",
        1: "有护栏失败，或护栏缺自证，或仓级结构闸门红（计划块 action 不在册 / "
           "文档围栏结构坏）",
        2: "找不到护栏（缺输入）",
    },
    "tools/check_incremental_parity.py": {
        0: "通过（IP1–IP2：语料里每个文件各做一次增量重算，files 与 edges "
           "与全量**逐项相同**）",
        1: "增量结果与全量不一致 —— **更快但答案不同，那不是优化，是错误答案**",
        2: "缺输入（语料目录不存在，或里面没有文件）",
    },
    "tools/check_runtime_static.py": {
        0: "通过（RS1–RS3：cppcheck 对 C 运行时的 warning 与 error 都为 0）",
        1: "cppcheck 报出 warning/error —— 先在运行时修掉，不要放过",
    },
    "tools/check_portability.py": {
        0: "通过（PF1–PF3：运行时代码里的 Windows 绝对路径都成对登记过、"
           "没有 Windows 专属 API、且登记没有陈旧）",
        1: "有平台假设未被登记，或登记的那段原文已消失 —— 后者会让"
           "「只在 Windows 上能跑」的代码静默通过",
        2: "缺输入（一个运行时文件都没找到）",
    },
    "tools/check_generated_compiles.py": {
        0: "通过（GX1–GX2：示例工程转出的 C 通过 -fsyntax-only，"
           "且丢弃返回值的调用降成 call: 而不是 unmapped:）",
        1: "有不合规 —— 生成的 C 编译不过，或丢弃调用退回 unmapped",
        2: "缺依赖（没有 C 编译器 / 没有 pytest）",
    },
    "tools/check_tool_selftests.py": {
        0: "通过（TS1–TS2：带自证的工具真跑一遍都 rc=0，且至少有一个这样的工具）",
        1: "有工具的自证失败 —— 工具自己会烂，而没人知道",
        2: "缺输入（找不到 tools/ 目录）",
    },
    "tools/check_symbol_ranges.py": {
        0: "通过（SR1–SR3：每个函数的起始/结束行都在文件内，且 mfile.lines 与真实行数一致）",
        1: "有符号行号越界 —— 编辑器会拒收整批符号，大纲永远停在\u300c正在加载\u2026\u300d",
        2: "缺输入（找不到 tests/sample_m 或 analyzer 包）",
    },
    "tools/check_translate_port.py": {
        0: "通过（TP1–TP11：ABI 契约 / 双侧适配器 / 算子目录与 C 发射 / "
           "golden 保真与移植台账 / 分配型算子的所有权与错误路径 / "
           "多文件工程的目录级转换 / 分配型算子三方一致 / "
           "解释器与 C 的逐值对拍）",
        1: "有移植链路不合规（ABI 缺契约、适配器配不上、算子夹具缺失、"
           "保真失败或台账声明无兑现）",
        2: "缺输入（找不到 c_runtime / translate / port_ledger.json）",
    },
    "tools/check_architecture_docs.py": {
        0: "通过（AD1–AD11：索引形状 / candidate-html-svg 三向对账 / "
           "文档可发现 / meta.output 自述 / SHA-256 陈旧门 / "
           "离线版式 / CODEOWNERS 责任人 / 中英标签对账 / 术语表 / "
           "术语覆盖率 / ADR 决策记录）",
        1: "架构文档不一致（未登记、未渲染、SVG 非法或根 README 未嵌图）",
        2: "缺输入（找不到 docs/architecture 或根 README）",
    },
    "tools/check_release_gates.py": {
        0: "通过（RG1–RG5：GATES 里每个名字都有脚本、每个 check_*.py 有交代、每道门有跑过的记录且不明显变慢）",
        1: "有门没进发版清单（写了却从没在发布时跑过），\n          或 GATES 里有陈旧行、豁免没理由 / 已陈旧",
        2: "缺输入（找不到 tools/release.py）",
    },
    "tools/check_figure_glyphs.py": {
        0: "通过（FG1–FG4：示意图与导览页要画的字符、手册正文都有字形，等宽字体那几行没有非 ASCII）",
        1: "有字符在字体里没有字形（画出来是空心方块，看起来像打码），\n          或等宽字体那一行混进了中文",
        2: "缺输入（找不到 tools/make_guide_figures.py）",
    },
    "tools/check_tour.py": {
        0: "通过（TR1–TR3：每一帧引用的模块/连线都存在且带具体功能、"
           "每条连线的端点都落在自己的方框之外、页面为 LF 且无模板残留）",
        1: "导览页与它的数据对不上，或连线端点穿进方框 —— 页面照样能打开，"
           "只是那一步什么都不高亮（截图上看不出区别）",
        2: "缺输入（还没跑 tools/make_tour_html.py）",
    },
    "tools/check_version_scheme.py": {
        0: "通过（VS1–VS2：版本每一位都在 0–9 之内，且版本表首行就是当前版本）",
        1: "版本位越界（该进位了），或升了版本却没重新生成版本表 —— "
           "后者会让「哪一版更新得多」失去可读性",
        2: "读不到 vscode/package.json",
    },
    "tools/check_js_balance.py": {
        0: "通过（JS1–JS4：两个 JS 文件括号配平、字符串与正则闭合且非空；"
           "扫描器 10 条用例全过；`package.json` 可解析、`main` 指向的文件"
           "存在、有 `engines.vscode` 与 `matlab` language）",
        1: "有文件配平失败或清单不合规 —— 扩展会静默不激活"
           "（用户看到「点了没反应」，日志里连 `activate()` 都没有）",
        2: "缺输入（`vscode/` 下找不到 extension.js、lspClient.js 或 package.json）",
    },
    "tools/check_matlab_grammar.py": {
        0: "通过（GR1–GR6：转置不开启字符串、三种转置写法、`%{` 必须独占一行、"
           "所有正则可在 Python re 下编译、无 support.function 残留、"
           "真实语料里没有跨行单引号字符串）",
        1: "有判据失败（语法规则把转置当字符串，或块注释吃掉了行尾注释）",
        2: "缺输入（vscode/syntaxes/matlab.tmLanguage.json 不在）",
    },
    "tools/check_flag_coverage.py": {
        0: "通过（FC1–FC3：sweep_cli 的每个开关都被 args.* 读取过，"
           "名单非空，--help 已排除）",
        1: "有开关声明了却没有任何读取（功能加了却没判据）",
        2: "缺输入（tools/sweep_cli.py 不在）",
    },
    "tools/check_tool_discoverability.py": {
        0: "通过（TD1–TD4：tools/ 下每个非护栏工具都在两侧 README 出现，"
           "且名单非空）",
        1: "有工具在 README 里找不到，或只有一侧提到",
        2: "缺输入（tools/ 或 README 不在）",
    },
    "tools/check_lsp_doc_parity.py": {
        0: "通过（LSP1–LSP5：代码实现的 textDocument/* 能力方法 ⇄ "
           "vscode/README.md 能力表，双向一致且非空；更新日志含当前版本）",
        1: "有方向不一致（实现了没写 / 写了没实现）",
        2: "缺输入（matlabc_lsp.py 或 vscode/README.md 不在）",
    },
    "tools/check_trend.py": {
        0: "CT1–CT2 全绿（有可比数据并已输出）",
        1: "无同口径行（或记录自相矛盾）",
        2: "缺输入",
    },
    "tools/check_refscan.py": {
        0: "RF1–RF3 全绿：tools/tests 里每个 `<模块>.<属性>` 都真实存在，且扫描不 import 被扫模块",
        1: "有引用指向不存在的属性（搬家漏改），或 refscan 里出现 import 调用",
        2: "缺输入（找不到 tools/ 或 refscan）",
    },
    "tools/check_numeric_adversarial.py": {
        0: "NA1–NA8 全绿：inf/nan/±0 可编译可比较、病态矩阵误差可见、混合精度有登记、索引与切片越界被拒绝、ASan 有明确态度、输出方言可解析",
        1: "有数值违规（编译失败 / 与数学期望不符 / 越界未拒绝 / 两次不一致）",
        2: "缺输入（找不到 c_runtime/）",
    },
    "tools/check_adversarial.py": {
        0: "AV1–AV4 全绿：17 条边界/极限探针都不崩、不挂、不撒谎、可复现",
        1: "有探针违规（traceback / 超时 / 病态输入却报成功 / 两次产物不一致）",
        2: "缺输入（找不到 translate/mir.py 或本仓根）",
    },
    "tools/check_baseline.py": {
        0: "通过（P1–P4/T1：默认模式＝前置条件 + 门自身两向自证；--full＝无回归）",
        1: "门自身两向自证失败，或 --full 发现回归",
        2: "缺输入 / 环境不可用（非 git 仓库 / 无 git / 测试集不在）",
    },
    "tools/check_binfmt_fixtures.py": {
        0: "契约 C1–C15 全部通过",
        1: "发现违规",
        2: "缺输入 / 环境不可用（无法导入 binfmt）",
    },
    "tools/check_browse_clean_manifest.py": {
        0: "清理清单与代码生成点两向一致（M1–M3）",
        1: "发现差异（清单遗漏 / 幽灵，顶层文件与子目录各两向）",
        2: "缺输入（找不到 matlabc.py / renderers/csite.py 或目标函数）",
    },
    "tools/check_doc_flags.py": {
        0: "文档/帮助正文的开关全部真实存在（NO_HELP_SCRIPTS）",
        1: "有文档宣传了不存在的开关",
        2: "缺输入",
    },
    "tools/check_flow_diagrams.py": {
        0: "图的引用 / 文件 / 候选声明 / 交互产物 / FLOW_INDEX 索引 / SVG 自身形态，六条来源两两对齐且双向（D1–D12）",
        1: "发现不对齐（引用悬空 / 孤儿产物 / 中英缺对 / 语言串台 / 形态不自足 / 骨架分叉 / 索引过期 / 尺寸不自洽 / 字体漂移 / 语言没落到文本层）",
        2: "缺输入（缺文档 / 缺 flow/diagrams/ / 一个候选都找不到）",
    },
    "tools/check_flow_figures.py": {
        0: "flow/index.html ⇄ flow/figures/ ⇄ 各候选三向对齐（FF1–FF8）",
        1: "发现不对齐（索引死链 / 孤儿产物 / 候选推不出产物 / 编号重复 / "
           "索引页含脚本或外链）",
        2: "缺输入（找不到 flow/index.html 或 flow/figures/）",
    },
    "tools/check_facts_replay.py": {
        0: "事实重放 == 报表计数，位置完备，种类封闭（FT1–FT3）",
        1: "发现不一致（重放≠报表 / 事实无位置 / kind 越界）",
        2: "缺输入（找不到 facts.py / matlabc.py / 语料，或 CLI 跑不起来）",
    },
    "tools/check_eol_convention.py": {
        0: "行尾约定：手写物 CRLF、生成物 LF、扫描面不缩水（EO1–EO4）",
        1: "发现违规（裸 LF / CRLF / 扫描面缩水）",
        2: "缺输入（扫不到任何文本文件）",
    },
    "tools/check_help_contract.py": {
        0: "全部一致（B0–B5 + R1/R2/R3/R4/R5/R5c/R51 + G0/G0b/G1/G2 + N1/N3/N4 + H1/H2）",
        1: "发现不一致（R1/R1b/R2/R3/R4/R5/R5c/R51 任一红）",
        2: "缺输入（入口脚本缺失 / 解析不到 docstring）",
    },
    "tools/check_import_graph.py": {
        0: "模块级 import 无环、登记两向一致、文档标记对称、借用清单两向一致（G1–G7）",
        1: "有违规（未登记环 / 陈旧登记 / 未登记动态 import / 未登记借用 / 陈旧借用登记 / 悬空借用 / 理由过短 / 文档标记不对称）",
        2: "缺输入（扫不到 .py / 缺 CONTRIBUTING.md）",
    },
    "tools/check_ir_attribution.py": {
        0: "I0–I7：唯一判定点 + 归因来源 + 语言登记 + 扩展名事实源四方一致（八条静态 + 十条纯函数判据）",
        1: "有违规（写点未登记/形状漂移/判定点出包/接线缺失/归因自算/谓词未登记）",
        2: "缺输入（找不到 frontends/ir.py 或 matlabc.py，或导不进 frontends 包）",
    },
    "tools/check_operator_impl.py": {
        0: "无幻影算子（元表的算子 ∩ _UNIMPLEMENTED_KINDS = 空集）",
        1: "有幻影算子 / 缺原因",
        2: "缺输入（源文件或元表找不到）",
    },
    "tools/check_patch_ops.py": {
        0: "补丁算子集合合法（G0–G3）",
        1: "有违规（发出 ins / 覆盖式赋值 / 未知算子被静默吞掉）",
        2: "缺输入",
    },
    "tools/check_py36_clean.py": {
        0: "本仓源码全部通过 3.6.5 语法门（--check-py36）",
        1: "有源码违反 3.6.5 承诺",
        2: "缺输入",
    },
    "tools/check_readme_parity.py": {
        0: "两侧结构对等，且两侧质量门表 == tools/check_*.py 真实清单"
           "（P1/P2/P4/P5：表里每一行都含那道门自己声明的 ROW_SIGNATURE）",
        1: "发现不对等 / 质量门表与真实护栏清单不符 / 表行缺本门签名"
           "（P1/P2/P4/P5 任一红）",
        2: "缺输入（任一 README 不存在）",
    },
    "tools/check_subprocess_hygiene.py": {
        0: "子进程卫生全部合规（S1–S5）",
        1: "有违规（捕获输出却继承 stdin / 缺 timeout / 未登记）",
        2: "缺输入",
    },
    "tools/check_c_frontend_shapes.py": {
        0: "C 前端函数定义形态 + 调用关系有界投影 + 属性说明符 + 节点身份"
           "口径 + 解析阶梯（同文件 → 翻译单元）十条判据（F1–F10）全绿，"
           "且夹具完备性与棘轮全绿",
        1: "有违规（某条判据红 / 棘轮不符 / 夹具被改瘦）",
        2: "缺输入（找不到 matlabc.py / 公开 CLI 跑不起来 / JSON 不可解析）",
    },
    "tools/check_boundary_reverse.py": {
        0: "「诚实的边界」的每条否定式承诺都有反向判据，且公开 CLI 行为全绿（V1–V6）",
        1: "有违规（未认领 / 歧义 / 空断言 / 陈旧 / 棘轮不符 / 行为不符）",
        2: "缺输入（找不到 matlabc.py / 工具脚本，或公开 CLI 跑不起来）",
    },
    "tools/check_known_red.py": {
        0: "登记与事实两向一致（K1–K9：静态 K1–K6 覆盖/真缺失/理由具名，实测 K7–K9 红不红/绿不绿/跳不跳）",
        1: "有违规（未登记 / 陈旧 / 理由不具名 / 伪装跳过 / 新缺口）",
        2: "缺输入（找不到 tests/test_matlabc.py）",
    },
    "tools/check_py_js_frontend_shapes.py": {
        0: "Python / JS 前端函数定义形态七条判据 G1–G7 (py/js) 全绿，且夹具完备性与棘轮全绿",
        1: "有违规（某条判据红 / 棘轮不符 / 夹具被改瘦）",
        2: "缺输入（找不到 matlabc.py / 公开 CLI 跑不起来 / JSON 不可解析）",
    },
    "tools/check_legal_parity.py": {
        0: "许可与署名双轨对上（L1–L7：MIT 正文逐字保留 / 版权人单一事实源 / "
           "必究条款在场 / 双侧徽章一致 / 版本徽章==VERSION / 两份许可小节对等 / "
           "许可证节可见）",
        1: "有违规（正文缺段 / 版权人不符 / 必究标记缺失 / 徽章集合分叉 / "
           "版本陈旧 / 编号小节不等 / 许可证节看不到双轨）",
        2: "缺输入（任一在册文件缺失或读不到，或读不到 matlabc.py 的 VERSION）",
    },
    "tools/check_unified_graph.py": {
        0: "统一图恒等式 + 三张登记表自洽（U1–U8：形状/前提/映射逐条/注入即破/装置登记/往返/站点先行/验证分母/匹配口径）",
        1: "有违规（形状非法 / TD1 前提缺失 / 守恒判定器抓不到注入 / 未登记装置 / 往返漂移）",
        2: "缺输入（导不到 unified_graph / binhops / concurrency / site_matching / translate.rules —— 缺输入 → 红）",
    },
    "tools/check_kernel_snapshot.py": {
        0: "全树规模读数登记表自洽 + 分析流程登记自洽（W1–W7：出处+口径钉住 / 两档分母并列 / "
           "汇总↔明细恒等式 / 与 R81 基线逐位且逐类对照 / 唯一事实源指针与跨文档分母一致 / "
           "流程站表形状 + 恰一个 current 驱动 + 产物链拓扑 + 仓内落点存在 / "
           "运行产物指纹由门**现算**核对）",
        1: "有违规（缺键 / 出处或口径陈旧 / 两档分母合一或反向 / 恒等式破 / "
           "与基线不等 / 指针缺失或跨文档分母不一致 / 流程站表非法或产物链断了 / "
           "产物指纹与磁盘不符或产物表是空集）",
        2: "缺输入（docs/KERNEL_RUN.md 或 matlabc.py 不在，或任一块不可解析）",
    },
    "tools/check_parity_registry.py": {
        0: "能力对等登记表与实测一致（E1–E6：形状 / 登记⇄实测两向 / 理由两向 / "
           "能力名单两向 / 文档⇄机器块（人读表逐格 + 合计行 / "
           "缺口标题与表求和 / 两份 README 记分牌现算）/ "
           "未行使必须说出来）",
        1: "有违规（形状非法 / 登记与实测不符 / 理由缺失或陈旧 / 能力名单不符 / "
           "人读表与机器块不一致 / 夹具或 CLI 跑不起来）",
        2: "缺输入（docs/PARITY_MATLAB_C_PY.md 不在，或机器块不可解析）",
    },
    "tools/check_rule_enforcers.py": {
        0: "RE1–RE2 全绿",
        1: "有违规",
        2: "缺输入",
    },
    "tools/check_fullflow_classify.py": {
        0: "QF1–QF2 全绿",
        1: "有违规",
        2: "缺输入",
    },
    "tools/check_gap_attrib.py": {
        0: "GA1–GA2 全绿",
        1: "有违规",
        2: "缺输入",
    },
}

GUARD_SCRIPTS = tuple(sorted(GUARD_CONTRACT))

# ---------------------------------------------------------------------------
# R39（C''9）：把退出码契约推广到 ci-examples/。
#
# 为什么需要单独一档：`ci-examples/` 里的东西会被用户**直接复制走**
# （README 的原话就是「复制为 .github/workflows/…」）。模板一旦在退出码上说谎，
# 用户的流水线会长期静默失效 —— 而且**没有任何现有门看得见它**：
#   * check_doc_flags 只认 README / CONTRIBUTING / 6 个入口脚本的正文；
#   * check_help_contract 的 CONTRACT 只管入口脚本，GUARD_CONTRACT 只管护栏。
#
# 与那两档的差别（**故意不同，不是漏做**）：
#   * 判据仍是「登记有依据 + 反向 + 陈旧」，但对 shell 脚本用 `exit N` 而不是
#     Python 的 `return N` —— 语言都不同，硬套同一套正则只会得到假绿。
#   * 对「只断言非零、不点具体数字」的 YAML 模板，用**证伪式短语登记**：
#     模板里必须真的出现那句断言，而 matlabc.py 的退出契约里必须真的存在非零码。
#     两向成立才算过 —— 一旦 matlabc 改成永远 0，这条会红。
# ---------------------------------------------------------------------------
CI_PY_EXIT_CONTRACT = {
    "ci-examples/merge_sarif.py": {
        0: "合并成功且输出已落盘",
        1: "输入里找不到任何 SARIF 文件",
        2: "用法错误（参数不足 / --summary 缺路径）",
    },
}

CI_SH_EXIT_CONTRACT = {
    "ci-examples/pre-commit": {
        0: "没有可跑的检查，放行提交",
        1: "连仓库根目录都进不去",
    },
}

# 只断言「失败时非零退出」、不点具体数字的模板：登记它**必须包含的那句话**。
# 两向：改掉措辞 → 红（登记陈旧）；matlabc 不再有任何非零码 → 也红（前提失效）。
CI_RELIES_ON_NONZERO = {
    "ci-examples/github-actions-static-analysis.yml": "非零退出",
    "ci-examples/gitlab-ci-static-analysis.yml": "非零退出",
}

SH_EXIT_RE = re.compile(r"\bexit\s+(\d+)\b")


#: AST 缓存：同一份源码会被 docstring / sys.exit / 判据前缀等多个判据反复解析。
#: 冷启动实测 208 次 ast.parse（1.8s），而源码去重后只有几十份。
#: 只缓存**解析成功**的结果：SyntaxError 必须每次如实抛给调用方。
_AST_CACHE = {}


def _parse(src):
    if not src:
        return None
    key = hashlib.sha1(src.encode("utf-8", "replace")).hexdigest()
    hit = _AST_CACHE.get(key)
    if hit is None:
        hit = ast.parse(src)          # 语法错的照常抛
        _AST_CACHE[key] = hit
    return hit


def _sh_exit_literals(src):
    """shell 脚本里的字面量退出码（`exit N`）。"""
    return set(int(x) for x in SH_EXIT_RE.findall(src or ""))


# ---------------------------------------------------------------------------
# R41：**散文里的数字**也要有人守。
#
# 起因：R40 是**手工**发现帮助里写着「7 道登记制护栏」而实际已是 9 道。
# 这类陈旧数字没有语法错误、不会让任何测试失败，只有一个人恰好读到才会被发现 ——
# 典型的「没人守就会烂」的东西。
#
# 判据：在**当前态**文档里，凡是 `N 道…护栏` / `N 道…门` / `N gates` 的写法，
# N 必须等于真实护栏数。
#
# 为什么用白名单而不是全仓扫描：`docs/SUPERPOWER_REVIEW_R*.md` 与
# `docs/analysis/**` 是**历史记录**，里面每一行的数字在写下的那一刻都是真的。
# 去"修正"它们是篡改历史。所以这里显式豁免，而不是把正则改松到"碰巧不命中"
# —— 后者会让判据失去检测力，而没人会注意到。
#
# 左边界 `(?<![\w.])` 不是多余的：`3.6.5 gate`、`P203 gate` 这类文本
# 会让 `(\d+)\s*gates?\b` 误命中"5 gate"（R41 实测就撞上了）。
DOC_NUMBER_CLAIM_FILES = (
    # 文件 → **期望至少出现几条**这类宣称。0 表示"允许没有"。
    # 为什么要求条数：不然删掉那句话就等于**静默取消覆盖**，而 rc 依然是 0。
    #
    # R247：帮助正文从 `matlabc.py` 搬到了 `matlabc_help.py`，那条宣称
    # 也跟着搬了。**要求条数必须跟着搬家** —— 否则 N2 会以为覆盖被删了
    # （它确实这么报警了，这正是它该做的）。`matlabc.py` 保留 0：它现在
    # 只剩短 docstring，写错数字仍然会被 N1 抓到，但不强制它必须有。
    ("matlabc.py", 0),
    ("matlabc_help.py", 1),
    ("README.md", 1),
    ("README_CN.md", 1),
    ("CONTRIBUTING.md", 1),
)

# ── R42：**历史引用**的行内豁免标记 ─────────────────────────────────────────
#
# 起因：R41 的门一上线，**它立刻抓住了我自己刚写进 README 的那段话** —— 那段
# 解释「散文里的数字会烂」的文字，为了举例而引用了旧值（`7 gates`、`8 gates`）。
# 门是对的：那是**历史引用**，不是关于当前态的宣称。
#
# 两条路：
#   (a) 把正则改松，让它"碰巧不命中"这几句 —— 这正是上面那段注释明令禁止的：
#       判据会连带失去对真实违规的检测力，而且**没人会注意到**。
#   (b) 显式豁免：给该行一个行内标记，且标记**必须携带非空理由**。
# 取 (b)。标记是机器指令（Markdown 渲染后不可见），但它**出现在 diff 里**，
# 可以被 review —— 与仓库里 `NO_EVIDENCE` / `UNVERIFIABLE` 那套"证伪式登记"
# 是同一条纪律：允许豁免，但你必须把「为什么」写下来。
#
# 两条反向约束（缺了它，标记就退化成"永久静默关掉一行"）：
#   * 理由长度下限 NUM_EXEMPT_MIN_REASON：一个字符的理由不算理由（N4）。
#   * 陈旧标记要抓（N3）：标记所在行**本来就不会被判定为违规**时（那一行没有
#     数字、或数字本来就对），标记是多余的 —— 与「登记了而代码里没有 → 也抓」
#     是同一条纪律。
NUM_EXEMPT_RE = re.compile(
    r"<!--\s*guard-count\s*:\s*historical\s+(.+?)\s*-->")
NUM_EXEMPT_MIN_REASON = 8

GUARD_COUNT_PATTERNS = (
    re.compile(r"(?<![\w.])(\d+)\s*道[^\n]{0,12}?护栏"),
    re.compile(r"(?<![\w.])(\d+)\s*道[^\n]{0,6}?门"),
    re.compile(r"(?<![\w.])(\d+)\s*gates?\b"),
    re.compile(r"(?<![\w.])(\d+)\s*guard scripts?\b"),
    # 形态 5：数字在**括号里**、量词是「道」。
    # CONTRIBUTING.md 的写法：「登记制护栏（8 道，各自还会跑 --selftest；…）」——
    # 数字在「护栏」**之后**，上面四条都够不着。R41 首版就漏了这一处，
    # 是靠"把量词放宽再扫一遍"才发现的：**判据要按真实写法枚举，不能只写"最常见的那种"**。
    re.compile(r"[（(]\s*(\d+)\s*道[，,、]"),
)


GATE_COUNT_FILE = os.path.join(os.path.dirname(os.path.dirname(
    os.path.abspath(__file__))), "flow", "gate-count.json")


def gate_count_record():
    """读 `flow/gate-count.json`（门数的**唯一真相**，R1477）。缺文件返回 None。"""
    try:
        return int(json.loads(io.open(GATE_COUNT_FILE, encoding="utf-8")
                              .read()).get("gates"))
    except (IOError, OSError, ValueError, TypeError):
        return None


def real_guard_count():
    """被 check_all 聚合的护栏数（= GUARD_SCRIPTS 去掉 runner 自己）。"""
    return len([s for s in GUARD_SCRIPTS
                if os.path.basename(s) != "check_all.py"])


def scan_doc_numbers(text, want):
    """核心纯函数：一次扫完一份文档，返回 dict。抽成纯函数是为了自证不必造文件。

    键：
      hits         : [(行号, 命中文本, 该文本写的数)] —— **未被豁免**的全部命中
                     （含数字正确的，调用方自己筛）
      exempt       : [(行号, 理由)] —— 生效的历史引用豁免
      marker_probs : [str] —— 标记**自身**的问题（理由太短 N4 / 陈旧标记 N3）
    """
    hits, exempt, probs = [], [], []
    for i, line in enumerate((text or "").split("\n"), 1):
        line_hits = []
        for rx in GUARD_COUNT_PATTERNS:
            for m in rx.finditer(line):
                line_hits.append((m.group(0).strip(), int(m.group(1))))
        mm = NUM_EXEMPT_RE.search(line)
        if mm is None:
            for hit, got in line_hits:
                hits.append((i, hit, got))
            continue
        reason = mm.group(1).strip()
        if len(reason) < NUM_EXEMPT_MIN_REASON:
            probs.append("N4 第 %d 行豁免标记的理由只有 %d 个字符（下限 %d）—— "
                         "一个字符就能永久关掉一行，等于静默取消覆盖"
                         % (i, len(reason), NUM_EXEMPT_MIN_REASON))
            # **理由不合格 = 标记不存在**：继续豁免会让「标记无效」与
            # 「标记生效」两种语义同时成立，读数就不可信了。
            for hit, got in line_hits:
                hits.append((i, hit, got))
            continue
        if not [h for h in line_hits if h[1] != want]:
            probs.append("N3 第 %d 行的豁免标记**是陈旧的**：这一行本来就不会被判"
                         "为违规（没有数字，或数字本来就对）—— 陈旧登记必须抓"
                         % i)
            continue          # 陈旧标记不生效；它唯一的信号就是上面这条
        exempt.append((i, reason))
    return {"hits": hits, "exempt": exempt, "marker_probs": probs}


def doc_number_problems(text, want):
    """纯函数：只含**与 want 不符**的（已扣掉生效的历史引用豁免）。"""
    return [(ln, hit, got)
            for ln, hit, got in scan_doc_numbers(text, want)["hits"]
            if got != want]


def num_exempt_problems(text, want):
    """纯函数：标记自身的问题（理由太短 / 陈旧标记）。"""
    return scan_doc_numbers(text, want)["marker_probs"]


def audit_doc_numbers(root, on_problem):
    """R41/R42：核对当前态文档里的「N 道护栏」类数字。

    返回 (核对过的文件数, 生效的历史引用豁免条数)。
    """
    # **门数只能有一处真相**（R1477）：记录文件与真实数对不上就红。
    _rec = gate_count_record()
    if _rec is None:
        on_problem("N0 flow/gate-count.json 缺失或读不出（门数的唯一真相在这）")
    elif _rec != real_guard_count():
        on_problem("N0 flow/gate-count.json 记 %d，真实门数 %d —— 登记时没同步"
                   % (_rec, real_guard_count()))
    want = real_guard_count()
    n = 0
    n_exempt = 0
    for rel, min_claims in DOC_NUMBER_CLAIM_FILES:
        path = os.path.join(root, rel)
        if not os.path.exists(path):
            on_problem("N0 %s 不存在（缺输入 → 红）" % rel)
            continue
        try:
            with io.open(path, "r", encoding="utf-8", errors="replace") as fh:
                text = fh.read()
        except OSError as e:
            on_problem("N0 %s 读不到（%s）" % (rel, e))
            continue
        n += 1
        sc = scan_doc_numbers(text, want)
        n_exempt += len(sc["exempt"])
        for line, hit, got in doc_number_problems(text, want):
            on_problem("N1 %s:%d 「%s」说 %d，真实护栏数是 %d —— "
                       "散文里的数字没人守就会烂（R41 起因：帮助里曾写 7、实际 9）"
                       % (rel, line, hit, got, want))
        for p in sc["marker_probs"]:
            on_problem("%s %s" % (rel, p))
        # min_claims 只数**未被豁免**的命中：否则把覆盖挪进一条豁免标记里，
        # 就等价于静默取消覆盖（与 N2 要防的是同一件事）。
        if len(sc["hits"]) < min_claims:
            on_problem("N2 %s: 期望至少有 %d 处**未被豁免**的「N 道护栏」类宣称，"
                       "实际 %d 处 —— 覆盖被静默取消了（rc 依然是 0，所以必须抓）"
                       % (rel, min_claims, len(sc["hits"])))
    return n, n_exempt

# R4 的唯一事实源：每个被示例指向的脚本，登记一条**无副作用**命令。
# 元组形态：(argv 列表, 是否按设计无输出)。
#   * 只允许 --help / --version / --selftest 这类不改盘的开关；
#   * expect_blank=True 表示「rc=0 且零输出是设计如此」（stdio MCP server），
#     与 check_doc_flags 的 NO_HELP_SCRIPTS 是同一套证伪式登记：它必须能证明
#     自己真的是空的，而不是「恰好没输出就放过」。
RUNNABLE = {
    "matlabc.py": (["--version"], False),
    "matlabc_flow.py": (["--help"], False),
    "matlabc_ask.py": (["--help"], False),
    "matlabc_mcp.py": (["--help"], True),
    "gui.py": (["--selftest"], False),
}

# R5（R33/C'8）：帮助文本**体积棘轮**（上下界都要管）。
# 为什么两个方向都要管：
#   * 下界：防「帮助被无声缩水回六行」（R3 只是结构棘轮，能靠格式骗过；
#     体积下界是最后一道物理约束）。
#   * 上界：`--help` 是终端里读的。超过某个量级，用户根本不会读 ——
#     那时内容应改放 docs/matlabc_USAGE.md，而不是继续堆在 --help 里。
# 为什么界是这些数（**写清楚理由，不是调出来的**）：
#   * 下界 400 B：一个 usage + 一段说明 + 退出码段的最小体量；
#     低于它几乎必然是「只剩 argparse 自动 usage」。
#   * matlabc.py 上界 64 KiB ≈ 800 行，是终端交互阅读的上限；它是旗舰入口、
#     docstring 即 epilog，因此单独给一个更宽的界。
#   * 其余入口上界 16 KiB：辅助入口，超过它说明该拆到独立文档。
HELP_BYTES = {
    "matlabc.py": (400, 64 * 1024),
    "matlabc_flow.py": (400, 16 * 1024),
    "matlabc_ask.py": (400, 16 * 1024),
    "matlabc_mcp.py": (0, 0),          # stdio server：按设计零输出，不设界
    "gui.py": (400, 16 * 1024),
}

# R38/C''8：体积棘轮的**第二臂 —— 相对界**。
#
# 只有绝对界是不够的，而且是**两头不够**：
#   * 对辅助入口（matlabc_ask.py 实测 919 B、上界 16 KiB）等于没设界 ——
#     它可以悄悄胖 8 倍而 rc 依然是 0。
#   * 对旗舰入口又太紧：合法地加三个功能就可能顶到 64 KiB，于是界要么被随手
#     放宽（等于取消），要么逼着把帮助拆走（可读性反而变差）。
#
# 相对界的做法：记一份**已批准快照**，实测值相对快照的漂移不得超过
# ±HELP_DRIFT_BYTES。为什么是**绝对字节带**而不是百分比：百分比带的分辨率
# 随快照大小变（30% × 50451 = 15135 B），于是「一个自称精确的棘轮，分辨率
# 比它记录的数字粗 500 倍」—— 这正是 R63 §7.8 量出、R64 修掉的那件事。
#   matlabc.py：64 KiB 绝对上界 vs 50676±64 B ⇒ 漂移带先起作用
#   matlabc_ask.py：16 KiB 绝对上界 vs 919±64 B ⇒ 漂移带先起作用
# 三条臂的分工与账见下面的 HELP_DRIFT_BYTES 一节。
#
# 为什么用「已批准快照」而不是 C''8 原文的「上一 tag」：
# 本仓**至今没有任何 tag**（`git tag` 为空），那个基线根本不存在。
# 快照与 tag 的唯一差别是「谁批准」，而快照随时可用、而且在 diff 里看得见 ——
# 等本仓开始打 tag 时，这道门一行都不用改。
# 漂移超限时的正当做法**不是**放宽这两个数，而是同步更新快照
# （那是一次显式的、可评审的批准动作 —— 这正是棘轮的意义）。
#
# R86-2 的一次合法批准（记账）：`matlabc.py` 新增三个开关
# （`--lib-resolve` / `--lib-path` / `--lib-max-nodes`）进模块 docstring，
# **并**顺手修掉一条与行为分叉的边界散文（「也不解析 Makefile/CMakeLists 的
# 链接意图（-lfoo 只作为候选名提示）」——R86-2 起 `-lfoo` 真的是解析种子了，
# 那句话当场变成假的）⇒ `--help` 从 52679 → **54935**（3.13 读数；3.10 读
# 54965，差**仍是** 30 B，落在 ±64 带内）。同一片里 `gui.py` 也长了：
# 二进制诊断卡片 + 帮助表三行 + 一段说明 ⇒ 2651 → **3979**（两个解释器读数
# **相同** —— 它是纯 docstring，没有 argparse 的 metavar 差）。同一次提交里
# 更新本表与下面的 `HELP_CANON_SNAPSHOT`，`HELP_DRIFT_BYTES` 一个字不动 ——
# 这就是「加功能要更新快照、而不是放宽棘轮」。
# R86-3 的一次合法批准（记账）：`matlabc.py` 新增四个开关
# （`--callgraph` / `--callgraph-focus` / `--callgraph-depth` /
# `--callgraph-max-nodes`）进模块 docstring ⇒ `--help` 从 54935 → **56566**。
# 这一片的增长**全部**来自帮助正文，产品分析路径的**产物字节一个没动**：
# `--callgraph` 是**另一条出口**，不往 `--json-level summary` 的载荷里加块
# （那本账被 `docs/KERNEL_RUN.md` 的 provenance 钉着，加块会把「分析结果没变」
# 与「帮变长了」两件事混在一个数字里）。同一次提交里更新本表与下面的
# `HELP_CANON_SNAPSHOT`，`HELP_DRIFT_BYTES` 一个字不动。
# R88 的一次合法批准（记账）：`matlabc.py` 新增一个开关
# （`--callgraph-identity`，图的**节点身份**口径 definition-site / callee-name）
# 进帮助正文 ⇒ 臂 ①② 从 56566 → **57451**（+885；3.10 读 57481，差**仍是** 30 B，
# 落在 ±64 带内）。与 R86-2/R86-3 同一纪律：这一片的增长**全部**来自帮助正文，
# 产品分析路径的产物字节一个没动 —— `--callgraph` 是**另一条出口**，
# 而且它新长的键 `identity` 是**新增**的，老口径读数由
# `call_relations(identity="callee-name")` 逐位复现（门 F9 的两个半边就是这条）。
# R89 的一次合法批准（记账）：`matlabc.py` 把 `--callgraph-identity` 的帮助正文从
# **两档**改成**三档**（新增默认 `definition-site-local`，并让每个数字带上它属于
# 哪个口径）⇒ 臂 ①② 从 57451 → **57981**（+530；3.10 读 58011，差**仍是** 30 B，
# 落在 ±64 带内 —— 两个解释器都实测过）。与前几轮同一纪律：这一片的增长**全部**
# 来自帮助正文，产品分析路径的**产物字节一个没动**；而且 `--callgraph` 的**边账**
# 三种口径逐位相同（门 F10a）—— 加口径**不吃边**。
# R91 的一次合法批准（记账）：`matlabc.py` 新增一个开关
# （`--callgraph-max-edges`，焦点子图的**边数上限**）进帮助正文 ⇒ 臂 ①② 从
# 57981 → **58856**（+875；3.10 读 58886，差**仍是** 30 B，落在 ±64 带内 ——
# 两个解释器都实测过）。与前几轮同一纪律：这一片的增长**全部**来自帮助正文，
# 产品分析路径的**产物字节一个没动**（`--callgraph` 是**另一条出口**，不往
# `--json-level summary` 的载荷里加块）。
# ⚠ 本轮**唯一**一处「默认产物字节变了」的地方，是 `callrel.CALLREL_VERSION`
# 3 → 4（加了 `truncated` 的三个**条件**键 ⇒ 按既有规矩「形状版本：键的增删改
# 都要 +1」必须涨）。它**不**走上面那本账（那本账被 `docs/KERNEL_RUN.md` 的
# provenance 钉着），且由 `_r91/verify_default_byteeq.py` **两向**钉住：折掉
# `version` 后与 R90 **逐字节相等**（8343 B），而原始字节**必须不等**。
HELP_BYTES_SNAPSHOT = {
    # R92：`--browse` 的帮助正文补写了「四语言同形站点」与新页面清单
    # （index/file/funcs/deps/dir/src/rule + binaries 动态链接库页）。
    # 合法增长 58856 -> **59577**（+721，远超本臂 ±64 B 分辨率 ⇒ 必须显式更新）。
    # ⚠ 这不是放宽判据：`HELP_DRIFT_BYTES` 一个字没动。
    # R108 的一次合法批准（记账）：`matlabc.py` 把 `--callgraph` 的帮助正文从
    # **C 中心口径**改成**四语言口径**（明说 matlab / c / py / js 走同一条出口，
    # 并补一个 `--lang py` 的例子）⇒ 臂 ①② 从 60179 → **60470**（+291，远超本臂
    # ±64 B 分辨率 ⇒ 必须显式更新）。与前几轮同一纪律：这一片的增长**全部**来自
    # 帮助正文，产品分析路径的**产物字节一个没动** —— `--callgraph` 是**另一条
    # 出口**，不往 `--json-level summary` 的载荷里加块。这条「帮助正文与产物无关」
    # 的对手方就是 R108 的整树重跑：`_r82/probe_kernel_r84.py` 跑完实测三份在册
    # 产物与 R107 **逐字节全同**（sha256 逐位相等），而 `matlabc.py` 的字节数变了。
    # ⚠ 顺带记一笔**陈旧账**（不是本轮引入、本轮不追溯补写）：`60179` 这个数自
    # R100 起就在表里，而它上面那条记账停在 **59577**（R92）—— 中间那次 +602 的
    # 增长没有留下记账（全仓只有这下边这一处出现 60179）。本轮的 R108 记账因此
    # 以实测的 60179 为**新起点**，而不是以 59577 为起点。
    # R169：61236 → **61510**（+274）。同一笔改动（`--json-compact`）；
    # 规范形 +239、本臂 +274，差 35 是 usage 行折行与对齐差异。
    # R881：**回到 64065**。R874 曾把 `--to-c` 三参数加进本文件（+349），
    # R881 把它们搬到独立入口 `matlabc_toc.py` —— 因为 `matlabc.py` 被一份
    # 19 分钟的测量按 sha 计量，改它就要重测。快照因此回落。
    "matlabc.py": 64065,
    "matlabc_flow.py": 2075,
    "matlabc_ask.py": 919,
    "matlabc_mcp.py": 0,
    # R89：`gui.py` 帮助正文新增「调用关系」那一行 + 一段说明（3979 → **5514**）。
    # gui.py 的帮助是**自己 print 的常量**（不走 argparse）⇒ 与解释器、宽度都无关，
    # 实测 {3.10, 3.13} × {80, 10000} 四个读数**逐字节相同**（5514 / canon 4798）。
    # R91：同一纪律（GUI 对等那一笔）—— 帮助框图加一行 `--callgraph-max-edges`
    # + 说明段补一条 ⇒ 5514 → **5953**（canon 4798 → 5159）。两个解释器实测
    # 仍**逐字节相同**（5953 / 5159）—— 这条读数本身就是对「它是纯常量、
    # 不走 argparse」的一次复测。
    "gui.py": 5953,
}
# R64/C13-9：棘轮的**分辨率必须说得出数**，而且读数必须**可复现**。
#
# 实测（R63 §7.8 首次量出、R64 量准，见 docs/SUPERPOWER_REVIEW_R64.md §1）：
# 同一个 `matlabc.py` 的 `--help` 字节数随两件**与被测对象无关**的事变：
#   * 解释器：3.10 -> 50481 / 3.13 -> 50451（差 30 B）   ← R64 时
#   * 终端宽度：3.10 下 COLUMNS=200 -> 45827（差 −4654 B）
# R68 复量（Mach-O 披露加长之后，`_r68/measure_help_r68.py`，同样两组口径）：
#   * 臂 ①②（COLUMNS=80）：3.10 -> 50706 / 3.13 -> 50676（差**仍然** 30 B）
#   * 臂 ③ （COLUMNS=10000）：两个解释器都是 42223（规范形与解释器无关，
#     这条本身就是对 `_canon_help` 的又一次实测确认 —— 差值**恰好** +170）
# 两条臂的增量不同（+225 / +170）是**正常的**：臂 ①② 数是折行后的字节，
# 臂 ③ 数的是把折行、缩进一并抹平之后的内容长度。只要两者都单调增、
# 且增量能被同一份披露解释，就没有「谁对谁错」的问题。
# 而旧容差 max(30% × 50451, 512) = **15135 B** ⇒ 30 B 的漂移整个被吞掉。
#
# R64 的三条修正：
#   ① **钉死测量口径**：跑 `--help` 时固定 COLUMNS（HELP_MEASURE_COLUMNS）。
#      这一条修的是**真 bug** —— 修复前从 200 列的终端跑这道门，结论与 80 列不同。
#   ② **容差改成说得出分辨率的绝对字节带** HELP_DRIFT_BYTES。
#      为什么是 64：实测**唯一**的跨解释器差是 matlabc.py 的 30 B（argparse 3.10
#      会把 metavar 同时印在短选项上、3.13 起不印，正好多一行 30 B），
#      64 = 2 倍余量。分辨率因此从 15135 B 提到 **64 B**（236 倍）。
#   ③ **再加一条精确臂**（见 _canon_help / HELP_CANON_SNAPSHOT）：在同一份帮助的
#      **规范形**上做**逐字节相等**断言，容差 0 ⇒ 分辨率 **1 字节**。
HELP_DRIFT_BYTES = 64

# 臂 ①② 的测量宽度：80 列（终端里真读得到的口径）。**必须钉死** ——
# 子进程里的 argparse 会读 `COLUMNS`（shutil.get_terminal_size 优先看它，
# 与是不是 tty 无关），不钉就随调用方终端宽度变，见上面的 ①。
HELP_MEASURE_COLUMNS = 80

# 臂 ③ 的测量宽度：宽到**不再折行**（实测 500 列起规范形已稳定，取 10000 留余量）。
HELP_CANON_COLUMNS = 10000

# 臂 ③ 的已批准快照：`_canon_help(<script> --help @ HELP_CANON_COLUMNS)` 的字节数。
# 这些数是**规范化之后**的读数，与解释器、终端宽度**都无关**
# （实测 {3.10, 3.13} × {500, 4000, 10000} 共 6 个读数逐字节相同），
# 因此可以用**容差 0** 断言 —— 分辨率 1 字节。
# 注意 matlabc_mcp.py 也在册：它的 HELP_BYTES 界是 (0, 0)（按设计零输出），
# 但「内容必须一直是空的」是一条真断言，不该因为「没设体积界」而漏掉。
# R86-2：`matlabc.py` 43765 → **45630**（+1865）。这一臂与解释器无关 ——
# 3.10 与 3.13 都读 45630，正是「规范形」这个名字在起作用的反证。
# R88：同一笔批准的臂 ③ —— 规范形 46929 → **47659**（+730；两个解释器读数
# **相同**，与「规范形与解释器无关」这条声明一致）。
# R89：同一笔批准的臂 ③ —— 规范形 47659 → **48062**（+403；在门的**钉死宽度**
# `HELP_CANON_COLUMNS=10000` 下，3.10 与 3.13 读数**相同** —— 所以这 +403 是
# 一次真实的帮助正文改动，不是解释器/折行噪声）。
# ⚠ 顺带实测到一条**既有**边界（不是本轮引入）：规范形并非对**所有**宽度无关 ——
# 窄到 `COLUMNS=80` 时 argparse 会**在词内硬断行**（如 `definition-` / `site`），
# 而 `_CANON_WS_RE` 把那段换行折成一个**空格** ⇒ 规范形反而变长（实测 48062 →
# 48104，+42 B）。门把宽度钉死在 10000 上，所以它不受影响；但「规范形与宽度无关」
# 这句话只在 `{500, 4000, 10000}` 上成立（`_canon_help` 的 docstring 说的正是这 6 个
# 读数）。本条只登记，不改判据（改它会把臂 ③ 的语义换掉 = 另一轮的活）。
# R91：同一笔批准的臂 ③ —— 规范形 48062 → **48740**（+678；在门的**钉死宽度**
# `HELP_CANON_COLUMNS=10000` 下，3.10 与 3.13 读数**相同**（实测 48740 / 48740）
# —— 所以这 +678 是一次真实的帮助正文改动，不是解释器/折行噪声）。
# ⚠ 量这一臂时重犯过一次**量具**错（好消息是数字自己报了警）：把 80 列那次
# 读数拿去折规范形，`matlabc_flow.py` 于是读出 1703（快照 1701）。真相是 80 列下
# argparse 会在**词内硬断行**、`_CANON_WS_RE` 把那段换行折成一个空格 ⇒ 规范形
# 反而变长 —— 正是上面那条已登记边界。修法：**两条臂各跑一次**（与门里两条
# 不同的缓存键一致），`_r91/measure_help_r91.py` 现在就是两跑。
HELP_CANON_SNAPSHOT = {
    # R92：同一笔改动（规范形与解释器、宽度都无关，所以 +571 就是真实内容改动）。
    # R108：同一笔批准的臂 ③ —— 规范形 49878 → **50094**（+216；在门的**钉死
    # 宽度** `HELP_CANON_COLUMNS=10000` 下读数，与解释器无关 ⇒ +216 是一次真实的
    # 帮助正文改动，不是折行/解释器噪声）。它是 `--callgraph` 那四语言口径句 + 例。
    # R169：50648 → **50887**（+239）。新增 `--json-compact` 的 add_argument
    # （4 行源码，展开成帮助正文 239 字节）。有意的内容改动：紧凑格式让同一份
    # 1300 文件的 JSON 序列化快 4.1 倍、体积降到 56~61%。
    # R881：回到 **52962** —— `--to-c` 已搬到 `matlabc_toc.py`。
    "matlabc.py": 52962,
    "matlabc_flow.py": 1701,
    "matlabc_ask.py": 756,
    "matlabc_mcp.py": 0,
    # R89：同上 —— `gui.py` 的帮助是自 print 的常量（不走 argparse），
    # 规范形 3471 → **4798**，四个读数（两解释器 × 两宽度）逐字节相同。
    # R91：4798 → **5159**（同一笔 GUI 对等改动；3.10 与 3.13 实测都读 5159）。
    "gui.py": 5159,
}

# 真跑示例的墙钟上限。实测这些命令都是 0.2–1.0s 返回（探针 probe_safe_flags），
# 60s 有 ~100 倍余量；上限的意义是「让挂死变成红，而不是让门永远等着」。
RUN_TIMEOUT = 60.0

DIAGRAM_CHARS = set("┌└├│─┐┘┤┬┴┼▲▼◀▶╔╚╠║╗╝╣")
EXIT_HEADING = re.compile(r"退出码")
EXIT_LINE = re.compile(r"^\s*(\d+)\s*[=:：]")
INLINE_CODE_RE = re.compile(r"(\d+)\s*[=:：]")
EXAMPLE_RE_TMPL = r"python\s+%s\b"


def repo_root():
    return os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


#: `_docstring` 的结果缓存：(path, mtime, size) -> (src, doc)。
# 实测这道门里有 200 次 `ast.parse`、其中大部分是**同一个文件被反复解析**
# （每个判据都要拿一次正文/源码）。缓存后只剩几十次。
_DOC_CACHE = {}


def _docstring(path):
    """取一个脚本的**帮助正文**，以及它的源码。

    结果按 (路径, mtime, 大小) 缓存 —— 用 mtime 而不是"只缓存一次"，
    是为了同一进程里文件被改过时仍然取到新内容。

    R247：`matlabc.py` 的帮助正文搬到了同目录的 `matlabc_help.py`
    （原因见那个文件的 docstring：正文留在这里会让「改一句文案」改变
    `matlabc.py` 的 sha256，从而作废一次 19 分钟的全库测量）。

    所以这里按**约定**回退：若同目录存在 `<stem>_help.py` 且里面有
    字符串常量 `HELP_TEXT`，就用它当正文；否则仍然用模块 docstring。
    约定是显式的 —— 不是「猜哪个文件像帮助」。
    """
    try:
        st = os.stat(path)
        key = (path, int(st.st_mtime), st.st_size)
    except OSError:
        return None, None
    hit = _DOC_CACHE.get(key)
    if hit is not None:
        return hit
    try:
        with io.open(path, "r", encoding="utf-8", errors="replace") as fh:
            src = fh.read()
    except OSError:
        return None, None
    try:
        tree = _parse(src)
    except SyntaxError:
        return src, None
    doc = ast.get_docstring(tree, clean=False)
    if doc and "诚实的边界" in doc:
        _DOC_CACHE[key] = (src, doc)
        return src, doc

    stem = os.path.splitext(os.path.basename(path))[0]
    helper = os.path.join(os.path.dirname(os.path.abspath(path)),
                          stem + "_help.py")
    if os.path.isfile(helper):
        try:
            hsrc = io.open(helper, "r", encoding="utf-8",
                           errors="replace").read()
            htree = ast.parse(hsrc)
        except (OSError, SyntaxError):
            return src, doc
        for node in htree.body:
            if not isinstance(node, ast.Assign):
                continue
            for tgt in node.targets:
                if isinstance(tgt, ast.Name) and tgt.id == "HELP_TEXT":
                    try:
                        val = ast.literal_eval(node.value)
                    except (ValueError, SyntaxError):
                        return src, doc
                    if isinstance(val, str):
                        return src, val
    return src, doc


def help_text_matches(help_text, rendered):
    """`rendered` 是否**按顺序**包含 `help_text` 的每一非空行。

    返回 `(是否匹配, 第一处缺失的行或 None)`。

    R253：H4 用的就是它。为什么不是「整段子串」：argparse 会插入/重排
    空行，于是正文一行不少、整段却对不上 —— **第一版就是这么在正确的
    代码上变红的**。按行推进既能容忍空行差异，又能精确报出少了哪一行。
    """
    want = [x.strip() for x in (help_text or "").splitlines() if x.strip()]
    have = [x.strip() for x in (rendered or "").splitlines()]
    j = 0
    for ln in want:
        while j < len(have) and have[j] != ln:
            j += 1
        if j >= len(have):
            return False, ln
        j += 1
    return True, None


def help_body_leaked(src):
    """这段源码的**模块 docstring** 里是否含帮助正文（= 那个耦合回来了）。

    R249 的 H3 用它。抽成纯函数是为了**能对两个方向各测一次**：
    以前 H3 直接读仓库里的 `matlabc.py`，于是它只会「不误报」，
    而「真该红的时候会不会红」从来没被证明过 —— 除非去改那个
    正在被探针测 sha 的文件，那会作废一趟 19 分钟的测量。
    """
    try:
        tree = _parse(src)
        if tree is None:          # 空/缺输入：没有正文可泄漏
            return False
        doc = ast.get_docstring(tree, clean=False) or ""
    except SyntaxError:
        return False
    return "诚实的边界" in doc


def _is_sep_line(s):
    """是不是「分隔线」（如 ───── 或 =====），用于跨过标题与正文之间的装饰。"""
    body = s.replace(" ", "")
    return bool(body) and len(body) >= 4 and \
        all(ch in "─-=~—" for ch in body)


# ── R51（C''''2）：**「诚实的边界」逐字契约** ────────────────────────────────
#
# 动因：`--help` 的「诚实的边界」小节是**产品对用户的书面承诺** —— 它列出的每一条
# 都是「这件事我不做」。这类承诺有一个隐蔽的腐烂方式：**没有任何装置守着它本身**，
# 于是下一轮改代码时某条边界会被悄悄挪走。R50 的 `.exts` 就是同一形态：一句
# docstring 宣称的接线在源码里不存在，而此前没有任何装置守着**那句话**。
#
# R51 把这一节变成**逐字契约**：登记表与帮助正文互为对手方，谁掉队谁红。
#
# 为什么用它而不是「帮助里必须出现某几个字符串」：后者只查一条、且新增边界
# 不会被发现（覆盖可以静默缩水，与 R41 的 N2 是同一件事）。
#
# 诚实声明（不假装）：
#   * B1–B3 保证的是「登记表与帮助互为对手方」，**不保证 bullet 的内容正确**
#     —— 一句错话照样能过；内容的正确性靠 review 与 B3 里显式列出的 token。
#   * `head` 前缀必须唯一：两条 bullet 共用一个前缀时 B2 直接报歧义（不许蒙对）。
BOUNDARY_SECTION = "诚实的边界"
BOUNDARY_MIN_REASON = 8

# 运行期绑定这条边界点名的**替代装置**（单一事实源）：
# 帮助正文与两侧 README 都必须**逐字**出现它们（B3 / B5）。
# 为什么非要点名替代手段：只写「不跟踪运行期绑定」等于把一个死胡同交给用户；
# 写下 `ltrace` / `strace -e openat` / `LD_DEBUG=bindings` 才是**可执行的**边界。
RUNTIME_BINDING_TOOLS = ("ltrace", "strace -e openat", "LD_DEBUG=bindings")

BOUNDARY_CLAIMS = (
    {
        "head": "语言：",
        "help_must": ("没有前端", "[warn]"),
        "reason": "扫到不支持的语言必须点名文件并打 warn，不能静默返回 0 结果",
    },
    {
        "head": "C++：",
        "help_must": ("按 C 子集解析", "不保证"),
        "reason": "cpp 是 c 的别名，模板/类/命名空间/重载是已披露的降级而非 bug",
    },
    {
        "head": "前端实现：",
        "help_must": ("行锚定正则", "不识别", "K&R"),
        "reason": "前端仍是行锚定正则（C 已升级为词法配平），必须写明不识别的那两类",
    },
    {
        "head": "预处理：",
        "help_must": ("#if 0", "按兵不动"),
        "reason": "只做字面量 #if 0 感知；不猜宏是否定义，否则会把活代码当死代码",
    },
    {
        "head": "动态库：",
        # 这条是本轮（C''''2）真正补的内容：帮助原本只写「不解析运行期绑定」，
        # **没有点名任何替代装置**，实测三个 token 在帮助与两侧 README 里都是 0 次。
        "help_must": ("不跟踪运行期绑定", "dlopen", "LoadLibrary", "dlsym",
                      "LD_PRELOAD") + RUNTIME_BINDING_TOOLS,
        "docs_must": RUNTIME_BINDING_TOOLS,
        "docs": ("README.md", "README_CN.md"),
        "reason": "运行期绑定零覆盖，必须点名可替代的外部装置，否则用户以为它能查",
    },
    {
        "head": "GPU：",
        "help_must": (".text._Z", "不静默给 0"),
        "reason": "PTX 提不出 kernel 名时必须写原因，不能静默给 0 个 kernel",
    },
    {
        "head": "Mach-O：",
        "help_must": ("合成夹具", "verified: NO"),
        "reason": "有夹具无真实语料，两条轴必须分开写，不许把夹具当实测",
    },
    {
        "head": "**跨语言算子有一个是「不做」的**：",
        "help_must": ("_UNIMPLEMENTED_KINDS", "pyflakes"),
        "reason": "「不做」的算子必须说明理由并点名真正能做它的旁路工具",
    },
)


def parse_boundary_bullets(doc):
    """切出帮助正文「诚实的边界」小节里的 bullets。

    返回 [(head, full_text)]；找不到小节返回 None（= 缺输入）。
    切法：定位标题行 → 越过其后第一条分隔线 → 收集到**下一条分隔线**为止；
    形如 `  * xxx` 的行是新 bullet，其余非空行是它的续行（本仓的排版约定）。

    ⚠ 这里只认「首行」定 bullet —— 续行缩进不参与判定。判据不依赖缩进宽度，
    因为缩进一变就会让判据自己变成噪声源（与本仓 D5 的教训同源）。
    """
    if not doc:
        return None
    lines = doc.split("\n")
    start = None
    for i, ln in enumerate(lines):
        if BOUNDARY_SECTION in ln:
            start = i
            break
    if start is None:
        return None
    j = start + 1
    while j < len(lines) and not _is_sep_line(lines[j]):
        j += 1
    k = j + 1
    while k < len(lines) and not _is_sep_line(lines[k]):
        k += 1
    out = []
    for ln in lines[j + 1:k]:
        if ln.lstrip().startswith("* "):
            out.append([ln.lstrip()[2:].rstrip(), []])
        elif out and ln.strip():
            out[-1][1].append(ln.rstrip())
    return [(h, "\n".join([h] + body)) for h, body in out]


def boundary_verdict(doc, claims):
    """R51 的判定，抽成**纯函数**（自证不必起进程、不必造文件）。

    返回 (问题列表, 核对过的 bullet 数)。问题为空 = 通过。
    问题串一律以 B0–B4 开头，便于外部只按前缀判断。
    """
    probs = []
    bullets = parse_boundary_bullets(doc)
    if bullets is None:
        return (["B0 帮助正文里找不到「%s」小节 —— 缺输入 → 红"
                 % BOUNDARY_SECTION], 0)
    heads = [h for h, _ in bullets]
    texts = dict(bullets)

    # B4 先查：理由不合格的登记**不参与认领判定**。否则「无效登记」与「未登记」
    # 两种语义会同时成立，读数就不可信了 —— 与 R42 的 N4 同一条纪律。
    usable = []
    for c in claims:
        reason = (c.get("reason") or "").strip()
        if len(reason) < BOUNDARY_MIN_REASON:
            probs.append("B4 登记项 head=%r 的理由只有 %d 个字符（下限 %d）—— "
                         "少于下限的登记不生效（否则一个字符就能永久关掉一条边界）"
                         % (c.get("head"), len(reason), BOUNDARY_MIN_REASON))
            continue
        usable.append(c)

    # B2：每条登记项必须认领到**恰好一条** bullet（0 = 陈旧；>1 = 前缀不唯一）。
    claimed = {}
    for c in usable:
        head = c.get("head") or ""
        hit = [h for h in heads if h.startswith(head)]
        if len(hit) == 0:
            probs.append("B2 登记项 head=%r 在小节里认领不到任何 bullet —— "
                         "陈旧登记必须抓（边界已被挪走或改写）" % head)
        elif len(hit) > 1:
            probs.append("B2 登记项 head=%r 同时认领到 %d 条 bullet —— "
                         "前缀不唯一，登记表失去判定力" % (head, len(hit)))
        else:
            claimed[hit[0]] = c

    # B1：小节里每条 bullet 都必须被认领（新增边界不许悄悄溜进来）。
    for h in heads:
        if h not in claimed:
            probs.append("B1 小节里的 bullet %r **未被登记** —— 新增一条「不做的"
                         "边界」必须同时写下理由并进登记表，否则下一轮它会被挪走"
                         % h[:40])

    # B3：登记项声明的 token 必须逐字出现在它认领的 bullet 全文里。
    for h in sorted(claimed):
        text = texts.get(h, h)
        for tok in claimed[h].get("help_must") or ():
            if tok not in text:
                probs.append("B3 bullet %r 里逐字找不到 `%s` —— 帮助正文把这条"
                             "边界的**内容**改写掉了（登记表说它还在）"
                             % (h[:24], tok))
    return probs, len(bullets)


def boundary_doc_problems(root, claims):
    """B5：带 `docs` 的登记项，其 `docs_must` 必须在所列文档里逐字出现。

    返回 (问题列表, 核对过的文档数)。这是「帮助说了、README 没说」这条缝的对手方。
    """
    probs = []
    n = 0
    seen = set()
    for c in claims:
        rels = c.get("docs") or ()
        toks = c.get("docs_must") or ()
        if not rels or not toks:
            continue
        for rel in rels:
            if rel in seen:
                continue          # 同一份文档只读一次、只计一次
            seen.add(rel)
            p = os.path.join(root, rel)
            if not os.path.exists(p):
                probs.append("B5 文档 %s 不存在（缺输入 → 红）" % rel)
                continue
            try:
                with io.open(p, "r", encoding="utf-8", errors="replace") as fh:
                    text = fh.read()
            except OSError as e:
                probs.append("B5 文档 %s 读不到（%s）" % (rel, e))
                continue
            n += 1
            for tok in toks:
                if tok not in text:
                    probs.append("B5 %s 里逐字找不到 `%s` —— 帮助正文讲了运行期"
                                 "绑定的替代装置，而文档没讲，读者看到的就不是"
                                 "同一件事" % (rel, tok))
    return probs, n


def audit_boundary(root, on_problem, claims=None):
    """对真实仓库施加 R51；返回 (bullet 数, B5 核对过的文档数)。"""
    claims = BOUNDARY_CLAIMS if claims is None else claims
    path = os.path.join(root, "matlabc.py")
    if not os.path.exists(path):
        on_problem("B0 matlabc.py 不存在（缺输入 → 红）")
        return (0, 0)
    _src, doc = _docstring(path)
    if doc is None:
        on_problem("B0 matlabc.py 解析不到模块 docstring（缺输入 → 红）")
        return (0, 0)
    probs, nb = boundary_verdict(doc, claims)
    for p in probs:
        on_problem(p)
    dprobs, nd = boundary_doc_problems(root, claims)
    for p in dprobs:
        on_problem(p)
    return (nb, nd)

def parse_exit_section(doc):
    """从 docstring 解析「退出码」段的码集合；解析不到返回 None。

    支持两种**同样合法**的排版（本仓两种都在用，不能只认一种）：
        A) 多行式：
               退出码：
                   0  = 好
                   1  = 也不好
        B) 内联式（标题与码同一行、用 `;`/`；` 分隔）：
               退出码：0 = 通过；1 = 有违规；2 = 缺输入
    """
    if not doc:
        return None
    lines = doc.split("\n")
    for i, ln in enumerate(lines):
        if not EXIT_HEADING.search(ln):
            continue
        # ---- B) 内联式：标题行本身带码 ----
        inline = INLINE_CODE_RE.findall(ln)
        if inline:
            return set(int(x) for x in inline)
        # ---- A) 多行式 ----
        codes = set()
        for sub in lines[i + 1:]:
            m = EXIT_LINE.match(sub)
            if m:
                codes.add(int(m.group(1)))
                continue
            if codes:
                break           # 码已收集完，遇到第一行不是码的就收工
            s = sub.strip()
            if not s:
                continue        # 标题与码之间允许空行
            if _is_sep_line(s):
                continue        # 也不允许「分隔线」把分段切断（matlabc.py 的样式）
            break               # 别的正文 → 这一段其实没有退出码
        if codes:
            return codes
    return None


def has_diagram(doc, min_lines=3, min_chars=3):
    """≥min_lines 行、每行 ≥min_chars 个框线字符（一个字 1 个字符）。"""
    if not doc:
        return False
    n = 0
    for ln in doc.split("\n"):
        if sum(1 for ch in ln if ch in DIAGRAM_CHARS) >= min_chars:
            n += 1
    return n >= min_lines


def has_example(doc, script):
    if not doc:
        return False
    return re.search(EXAMPLE_RE_TMPL % re.escape(script), doc) is not None


def _code_has_evidence(src, code):
    """源码里是否存在这个码的退出依据（四种写法）。

    注意 `(?![.\\d])`：它挡住 `return 0.0` / `sys.exit(20)` 这类**看起来像**
    但含义完全不同的写法。R1b 首跑就在这里抓到过本函数自身的 bug ——
    `\\breturn\\s+0\\b` 会在 `return 0.0` 上命中（`0` 与 `.` 之间就是词边界），
    于是一个返回浮点数的函数被当成了「退出码 0 的依据」。
    这正是「测量工具自身的 bug 会伪造出被测对象的 bug」的又一例。
    """
    if not src:
        return False
    tail = r"(?![.\d])"
    pats = (
        r"\breturn\s+%d" % code + tail,
        r"\bsys\.exit\(\s*%d\s*\)" % code,
        r"\bexit_code\s*=\s*%d" % code + tail,
        r"\[\s*[\"']exit_code[\"']\s*\]\s*=\s*%d" % code + tail,
    )
    for p in pats:
        if re.search(p, src):
            return True
    return False


def _run_safe_example(root, script, argv, env_extra=None):
    """真跑一条登记的示例命令，返回 (rc, out_bytes) 或 (None, b"") 表示超时。

    纪律（与 check_subprocess_hygiene.py 的要求一致，这里是它的对手方）：
      * `stdin=DEVNULL`：绝不继承调用方的 stdin —— 本仓真发生过 stdio MCP
        server 在继承的 stdin 上等满 180s 的事故（R62-R31e）。
      * `timeout=RUN_TIMEOUT`：挂死必须变成红，而不是让门永远等着。
      * 捕获输出，因为要断言「rc 与字节数」这两个事实。
      * `env_extra`（R64/C13-9）：在**继承来的**环境之上追加/覆盖几个变量。
        R5 用它钉死 `COLUMNS` —— 不钉的话，子进程里的 argparse 会去读
        `COLUMNS`（`shutil.get_terminal_size` 优先看它，与是不是 tty 无关），
        于是这道门的结论会随**调用方终端有多宽**变（实测差 −4654 B）。
    """
    import subprocess
    p = os.path.join(root, script)
    env = None
    if env_extra:
        env = dict(os.environ)
        env.update(env_extra)
    try:
        r = subprocess.run([sys.executable, p] + list(argv), cwd=root,
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, timeout=RUN_TIMEOUT,
                           env=env)
    except subprocess.TimeoutExpired:
        return None, b""
    except OSError as e:
        return -1, str(e).encode("utf-8", "replace")
    return r.returncode, r.stdout or b""


def _literal_sys_exits(src):
    """源码里所有 `sys.exit(<整数字面量>)` 的码集合。"""
    out = set()
    if not src:
        return out
    try:
        tree = _parse(src)
    except SyntaxError:
        return out
    for n in ast.walk(tree):
        if not isinstance(n, ast.Call):
            continue
        f = n.func
        if not (isinstance(f, ast.Attribute) and f.attr == "exit"
                and isinstance(f.value, ast.Name) and f.value.id == "sys"):
            continue
        if len(n.args) != 1:
            continue
        a = n.args[0]
        if isinstance(a, ast.Constant) and isinstance(a.value, int) \
                and not isinstance(a.value, bool):
            out.add(a.value)
    return out


def _is_stale_no_evidence(srcs, code):
    """R1b 的判定抽成纯函数：给定证据源码列表，这个码是否**已经**有依据了。

    有依据 → 该 NO_EVIDENCE 条目已过期（返回 True）。
    无依据 → 登记仍然合理（返回 False）。
    """
    for s in srcs:
        if _code_has_evidence(s, code):
            return True
    return False


def _r4_verdict(script, target, argv, rc, out, expect_blank):
    """R4 的判定，抽成**纯函数**（好让自证能直接测它，而不必真的起进程）。

    返回问题字符串，或 None 表示通过。
    注意 expect_blank 的两种语义（这是本函数唯一容易写反的地方）：
        expect_blank=False → rc 必须 0 **且**必须有输出（有输出才证明它真的做了事）
        expect_blank=True  → rc 必须 0 **且**必须零输出（stdio server 的设计如此）
    """
    cmd = "python %s %s" % (target, " ".join(argv))
    if rc is None:
        return ("R4 %s: `%s` 在 %.0fs 内没有返回 —— 帮助里写的示例命令自己挂死了"
                % (script, cmd, RUN_TIMEOUT))
    if rc != 0:
        return "R4 %s: `%s` 返回 rc=%s（示例必须 rc=0）" % (script, cmd, rc)
    if expect_blank and out:
        return ("R4 %s: `%s` 本该按设计零输出，却输出了 %d 字节"
                % (script, cmd, len(out)))
    if (not expect_blank) and not out:
        return ("R4 %s: `%s` rc=0 但零输出 —— "
                "「问帮助得到沉默」与坏掉在信号上无法区分" % (script, cmd))
    return None


# argparse 3.10 会把 metavar 同时印在短选项上（多一行 `  -o OUTPUT, --output OUTPUT`），
# 3.13 起不再印 —— 这是两个解释器之间**唯一**的渲染差异（实测，见审查文档 §1）。
# 规则必须**窄**：两个 metavar 逐字相同（反向引用 \3）才算，免得误伤正文。
_CANON_DEDUP_RE = re.compile(rb"(?m)^(  )-(\w) (\S+), (--[\w\-]+) \3(\r?)$")
_CANON_WS_RE = re.compile(rb"[ \t\r\n]+")


def _canon_help(raw):
    """把 `--help` 的原始字节折成**版本 + 宽度双无关**的规范形。

    两步（纯文本操作，不 import argparse、不起进程）：
      ① 去掉 argparse 3.10 的 metavar 重复（见 _CANON_DEDUP_RE）；
      ② 把所有空白串（含 CR/LF）折叠成一个空格 —— 这一条同时抹掉「折行」与
         「帮助是换行到下一行、还是接在同一行」两种**布局**差。
    剩下的只有**内容**：实测 {3.10, 3.13} × {500, 4000, 10000} = 6 个读数
    逐字节相同（见 docs/SUPERPOWER_REVIEW_R64.md §1）。

    诚实声明：规范形**看不见布局**（缩进、折行位置改了它不知道）——
    布局由臂 ①② 的绝对界与字节带兜。本条只守内容，且分辨率是 1 字节。
    """
    t = _CANON_DEDUP_RE.sub(rb"\1-\2, \4 \3\5", raw)
    return _CANON_WS_RE.sub(b" ", t).strip()


def _r5_verdict(script, n_bytes, lo, hi, snapshot):
    """R5 臂 ①② 的判定，抽成**纯函数**（自证不必起进程）。

    两条臂，**取严**（R64/C13-9 起 `allow` 是绝对字节带）：
      臂 A 绝对界：lo <= n_bytes <= hi
      臂 B 漂移带：|n_bytes - snapshot| <= HELP_DRIFT_BYTES
    返回问题字符串，或 None 表示通过。

    ⚠ 分辨率 = HELP_DRIFT_BYTES（64 B）。旧实现用 max(30% × 快照, 512)，
    对 matlabc.py 是 15135 B —— 即 30 B 的漂移整个被吞掉。收紧是**故意的**：
    两条旧「好样本」（+250 B / +400 B）在新带下**必须**变红。
    """
    if hi <= 0:
        return None            # (0, 0) = 显式「不设界」（stdio server 按设计零输出）
    if n_bytes < lo:
        return ("R5 %s: --help 只有 %d 字节（绝对下界 %d）—— 帮助被无声缩水了"
                % (script, n_bytes, lo))
    if n_bytes > hi:
        return ("R5 %s: --help 已达 %d 字节（绝对上界 %d）—— 终端里读不完，"
                "应拆分到 docs/ 独立文档" % (script, n_bytes, hi))
    if snapshot is None:
        return None
    allow = HELP_DRIFT_BYTES
    drift = n_bytes - snapshot
    if abs(drift) <= allow:
        return None
    how = "膨胀" if drift > 0 else "缩水"
    return ("R5 %s: --help %d 字节相对已批准快照 %d 漂移 %+d 字节（%s；"
            "本臂分辨率 ±%d B）—— 若是**合法增长**，请在同一个提交里把 "
            "HELP_BYTES_SNAPSHOT['%s'] 更新为 %d 并在提交信息里说明理由；"
            "不要放宽 HELP_DRIFT_BYTES"
            % (script, n_bytes, snapshot, drift, how, allow,
               script, n_bytes))


def _r5c_verdict(script, canon_bytes, canon_snapshot):
    """R5c（臂 ③）的判定，纯函数：规范形**逐字节相等**（容差 0 ⇒ 1 字节）。

    为什么容差写 0 而不是一个小数字：规范形已经与解释器、终端宽度**都无关**
    （见 _canon_help 的实测），剩下的差异只可能来自**内容改动**。
    返回问题字符串，或 None 表示通过。
    """
    if canon_snapshot is None:
        return None
    if canon_bytes == canon_snapshot:
        return None
    return ("R5c %s: `--help` 的**规范形**变了（%d 字节，快照 %d，差 %+d）—— "
            "规范形与解释器、终端宽度都无关，所以这就是一次真实的内容改动；"
            "若为**合法**改动，请在同一提交里把 HELP_CANON_SNAPSHOT['%s'] "
            "更新为 %d 并在提交信息里说明理由"
            % (script, canon_bytes, canon_snapshot,
               canon_bytes - canon_snapshot, script, canon_bytes))


def _prefetch_help(root, cache):
    """把每个入口的 `--help`（两种测量口径）**并发**跑掉。

    为什么：每次 `--help` 都是一次冷启动（导入整套分析器，实测 ~0.8s），
    6 个入口串行就是 5 秒多。而这些子进程彼此独立、只吃 CPU 等待，
    并发跑完再进主循环，等于把这道门从 5.3s 压到 1s 出头。

    只预取**已知会被用到**的键，主循环里的缓存判断保持原样 ——
    这样即使某天口径变了，也只会退回串行，不会算错。
    """
    jobs = []
    # 两种测量口径：`HELP_MEASURE_COLUMNS`（终端里真读得到）与
    # `HELP_CANON_COLUMNS`（宽到不折行，只剩内容）。键必须与主循环一致。
    cols_all = []
    for c in (HELP_MEASURE_COLUMNS, HELP_CANON_COLUMNS):
        c = int(c)
        if c not in cols_all:
            cols_all.append(c)
    for script in ENTRY_SCRIPTS:
        lo, hi = HELP_BYTES.get(script, (0, 0))
        if hi <= 0:
            continue
        for cols in cols_all:
            hk = "%s::--help@C%d" % (script, cols)
            if hk in cache:
                continue
            jobs.append((hk, script, cols))
    if not jobs:
        return

    import concurrent.futures as cf
    with cf.ThreadPoolExecutor(max_workers=min(8, len(jobs))) as pool:
        futs = {pool.submit(_run_safe_example, root, sc, ["--help"],
                            env_extra={"COLUMNS": str(cols)}): (hk, sc, cols)
                for hk, sc, cols in jobs}
        for fut, (hk, sc, cols) in futs.items():
            try:
                cache[hk] = fut.result()
            except Exception:      # 预取失败就不写缓存，让主循环自己跑一次
                continue


def audit(root, on_problem, cache=None):
    """对真实仓库施加 R1/R2/R3/R4/R5/R5c；返回检查过的脚本数。

    cache: {script: (rc, out)} 的运行结果缓存 —— 多个入口可能共用同一条示例
    （如 agent_loop 的示例挂在 matlabc_flow.py 上），只跑一次即可。
    传 None 时内部自建。
    """
    if cache is None:
        cache = {}
    _prefetch_help(root, cache)
    n = 0
    for script in ENTRY_SCRIPTS:
        spec = CONTRACT[script]
        path = os.path.join(root, script)
        if not os.path.exists(path):
            on_problem("R0 %s 不存在（缺输入 → 红）" % script)
            continue
        src, doc = _docstring(path)
        if doc is None:
            on_problem("R0 %s 解析不到模块 docstring（缺输入 → 红）" % script)
            continue
        n += 1

        # ---- R1：登记有依据（含反向） ----
        for code in sorted(spec["codes"]):
            ok = False
            for ev in spec.get("evidence") or ():
                evp = os.path.join(root, ev)
                if not os.path.exists(evp):
                    on_problem("R1 %s: 证据文件 %s 不存在（缺输入 → 红）"
                               % (script, ev))
                    continue
                evsrc, _ = _docstring(evp)
                if _code_has_evidence(evsrc, code):
                    ok = True
                    break
            if not ok and (script, code) in NO_EVIDENCE:
                ok = True
            if not ok:
                on_problem("R1 %s: 登记了退出码 %d，但证据文件 %s 里找不到任何依据"
                           "（return %d / sys.exit(%d) / exit_code = %d）—— "
                           "凭空登记的退出码会让用户写出永远走不到的分支"
                           % (script, code, list(spec.get("evidence") or ()),
                              code, code, code))
        registered = set(spec["codes"])
        for code in sorted(_literal_sys_exits(src) - registered):
            on_problem("R1 %s: 源码里有 sys.exit(%d)，但 EXIT_CONTRACT 没登记它 —— "
                       "新增退出码必须同步登记并写进帮助" % (script, code))

        # ---- R1b：陈旧登记检测（R33 新增，C'6） ----
        # NO_EVIDENCE 是「暂时找不到依据」的登记。若后来源码里**补上了**依据，
        # 这条登记就过期了 —— 过期登记会掩盖「它其实有依据」这一事实，
        # 与本仓 POPEN_STREAMING / UNVERIFIABLE 的「陈旧也抓」是同一条纪律。
        for (ev_script, ev_code), _reason in sorted(NO_EVIDENCE.items()):
            if ev_script != script:
                continue
            evsrcs = []
            for ev in spec.get("evidence") or ():
                evp = os.path.join(root, ev)
                if os.path.exists(evp):
                    evsrc, _ = _docstring(evp)
                    evsrcs.append(evsrc)
            if _is_stale_no_evidence(evsrcs, ev_code):
                on_problem("R1b %s: NO_EVIDENCE 登记了退出码 %d（当初无依据），"
                           "但现在证据文件里已有依据 —— 陈旧登记必须删除"
                           % (script, ev_code))

        # ---- R2：帮助说全且不多说 ----
        declared = parse_exit_section(doc)
        if declared is None:
            on_problem("R2 %s: docstring 里解析不到非空的「退出码」段" % script)
        elif declared != registered:
            missing = sorted(registered - declared)
            extra = sorted(declared - registered)
            on_problem("R2 %s: 帮助与登记表不一致（少写 %s / 多写 %s）"
                       % (script, missing or "无", extra or "无"))

        # ---- R3：帮助有骨架（棘轮） ----
        ex_via = spec.get("example_via") or script
        if not has_example(doc, ex_via):
            on_problem("R3 %s: docstring 里没有一条 `python %s ...` 的可复制示例"
                       % (script, ex_via))
        if not has_diagram(doc):
            on_problem("R3 %s: docstring 里没有图示（需要 ≥3 行、每行 ≥3 个框线字符）"
                       % script)

        # ---- R4：示例是契约（R33 新增） ----
        # 只有登记在 RUNNABLE 里的脚本才能真跑；它随 example_via 走（agent_loop 是库）。
        target = ex_via
        if target not in RUNNABLE:
            on_problem("R4 %s: 示例脚本 %s 没有登记「可真跑」命令"
                       "（RUNNABLE 缺项 → 无法证明示例能跑）" % (script, target))
        else:
            argv, expect_blank = RUNNABLE[target]
            if target not in cache:
                cache[target] = _run_safe_example(root, target, argv)
            rc, out = cache[target]
            problem = _r4_verdict(script, target, argv, rc, out, expect_blank)
            if problem:
                on_problem(problem)
            # 光能跑还不够：这条命令必须**原样出现在文档里**，否则用户抄不到，
            # 它就成了只有护栏知道、而没人能用的内部约定。
            literal = "python %s %s" % (target, " ".join(argv))
            if literal not in doc:
                on_problem("R4 %s: 已验证可跑的 `%s` 没有原样出现在文档里 —— "
                           "能跑但抄不到，等于没写" % (script, literal))

        # ---- R5：帮助体积棘轮（R33/C'8 立，R38/C''8 加相对臂，R64/C13-9 三臂） ----
        # 臂 ①② 走**钉死 80 列**的读数（终端里真读得到），臂 ③ 走**钉死 10000 列**
        # 的读数（宽到不再折行 ⇒ 规范形只与内容有关）。
        # 两条读数用**不同缓存键**：键里若不写测量口径，两条臂会互相污染
        # —— 这正是 R64 顺手堵掉的一个隐患（旧键 `script + "::--help"` 不区分口径）。
        lo, hi = HELP_BYTES.get(script, (0, 0))
        if hi > 0:
            hk = "%s::--help@C%d" % (script, HELP_MEASURE_COLUMNS)
            if hk not in cache:
                cache[hk] = _run_safe_example(
                    root, script, ["--help"],
                    env_extra={"COLUMNS": str(HELP_MEASURE_COLUMNS)})
            _rc, _out = cache[hk]
            n_bytes = len(_out)
            if _rc is None:
                on_problem("R5 %s: `--help` 超时，拿不到体积" % script)
            else:
                msg = _r5_verdict(script, n_bytes, lo, hi,
                                  HELP_BYTES_SNAPSHOT.get(script))
                if msg:
                    on_problem(msg)
        # 臂 ③：规范形逐字节相等（R64/C13-9）。对**每一个**在册的入口都查，
        # 包括 HELP_BYTES 显式不设界的那一个（stdio server）—— 它也有内容可守。
        if script in HELP_CANON_SNAPSHOT:
            ck = "%s::--help@C%d" % (script, HELP_CANON_COLUMNS)
            if ck not in cache:
                cache[ck] = _run_safe_example(
                    root, script, ["--help"],
                    env_extra={"COLUMNS": str(HELP_CANON_COLUMNS)})
            _rc2, _out2 = cache[ck]
            if _rc2 is None:
                on_problem("R5c %s: `--help` 超时，拿不到规范形" % script)
            else:
                msg = _r5c_verdict(script, len(_canon_help(_out2)),
                                   HELP_CANON_SNAPSHOT[script])
                if msg:
                    on_problem(msg)

    # ---- H4（R253）：`HELP_TEXT` 必须**真的**是打印出来的正文 -----------
    # 正文搬到 `matlabc_help.py` 之后，它是一份**独立副本**：改了却没接线
    # （或 `epilog` 又指回 `__doc__`）不会有任何现象 —— R5 的字节漂移只能
    # 发现「变了很多」，发现不了「这一份根本不是那一份」。
    # 这条直接在渲染结果里找它：**文件里写的 vs 用户看到的**，必须是同一段。
    _ck4 = "matlabc.py::--help@C%d" % HELP_CANON_COLUMNS
    if _ck4 not in cache:
        cache[_ck4] = _run_safe_example(
            root, "matlabc.py", ["--help"],
            env_extra={"COLUMNS": str(HELP_CANON_COLUMNS)})
    _rc4, _out4 = cache[_ck4]
    # 缓存里存的是**字节**（`_run_safe_example` 不做解码），这里显式解。
    _txt4 = (_out4 or b"").decode("utf-8", "replace") \
        if isinstance(_out4, (bytes, bytearray)) else (_out4 or "")
    _ht4 = _docstring(os.path.join(root, "matlabc.py"))[1] or ""
    if _rc4 == 0 and _txt4 and "诚实的边界" in _ht4:
        _ok4, _lost = help_text_matches(_ht4, _txt4)
        if not _ok4:
            on_problem("H4 matlabc.py: `--help` 的输出里找不到这一行：%r —— "
                       "`matlabc_help.HELP_TEXT` 改了却没接线（`epilog` 指回了"
                       "别处），用户看到的帮助与文件里写的不是同一段"
                       % ((_lost or "")[:60],))
    return n


def _load_row_signature(path):
    """读一个护栏脚本自己的 `ROW_SIGNATURE`（纯读；取不到返回 None）。

    刻意**不导入**被核对象：签名就是源码里的一个字面量，`ast` 求值即可；
    导入会跑 package 级副作用，还会把「门读门」变成一条隐式耦合。
    """
    try:
        with io.open(path, "r", encoding="utf-8", errors="replace") as fh:
            src = fh.read()
    except OSError:
        return None
    m = re.search(r"^ROW_SIGNATURE\s*=\s*(.+?)\s*$", src, re.M)
    if not m:
        return None
    try:
        val = ast.literal_eval(m.group(1))
    except (ValueError, SyntaxError):
        return None
    return val if isinstance(val, str) else None


def guard_signature_problems(contract, sig_by_script,
                             runner="tools/check_all.py"):
    """H1（R70）：描述文本 ⇄ 签名。纯函数 —— 自证不必造文件、不必起进程。

    对 `contract` 里每一条护栏（`runner` 除外）：
      * 必须在源码里声明可读的 `ROW_SIGNATURE`（取不到 → 红）；
      * `rc=0` 那一条的描述必须**逐字**含该签名（找不到 → 红：描述陈旧）。
    返回问题串列表（空 = 过）。
    """
    probs = []
    for script in sorted(contract):
        if script == runner:
            continue
        sig = sig_by_script.get(script)
        if not sig:
            probs.append("H1 %s: 源码里没有可读的 ROW_SIGNATURE —— 这道护栏的"
                         "判据族没有任何机器可读的声明（缺声明 → 红）" % script)
            continue
        rc0 = contract[script].get(0)
        if rc0 is None:
            probs.append("H1 %s: GUARD_CONTRACT 里没有 rc=0 那一条 —— "
                         "无从核对签名" % script)
            continue
        if sig not in rc0:
            probs.append("H1 %s: rc=0 的描述里逐字找不到签名 %r —— 描述文本与它"
                         "自己声明的判据族脱节了（描述陈旧 → 红）" % (script, sig))
    return probs


# ---------------------------------------------------------------------------
# H2（R72）「签名 ⇄ 它**实际发出**的判据前缀」
#
# 起因（R71 §8 的 C20-1）：H1 只证明「GUARD_CONTRACT 的 rc=0 描述里含签名」，它
# **不证明**签名等于这道门真能说出口的那几个「不」。R72 用仓库外装置
# `E:\matlabc\_r72\probe_r72_signature.py` 普查 18 个护栏脚本，基线
# `OK=11 BAD=3 EXEMPT=4`，三个 BAD 都是**同一个病**：
#   * `check_boundary_reverse.py` 声明 `V1–V5`，源码里却发了 14 次 `V6`
#     —— **隐形判据**（发了却没声明，读者看到的判据数在撒谎）；
#   * `check_binfmt_fixtures.py` 声明 `C1–C13`，而 `C7` 的两条断言标成了 `C4`
#     —— **判据身份错标**（失败时把读者指向另一条判据）；
#   * `check_subprocess_hygiene.py` 声明 `S1–S5`，`S1`/`S2` 的消息**一个前缀都没有**。
#
# 三条判据（全是纯函数，不读文件、不起进程）：
#   A「不许隐形判据」：命名空间内、以**字符串字面量开头**出现的判据前缀（去掉辅助
#     前缀后）必须 ⊆ 声明的集合。多出来的就是「发了却没说」。
#   B「不许幽灵声明」：声明的每个前缀都必须真的能在源码里找到它以字面量开头出现。
#   C「ASCII 树对账」：`check_all.py` 里凡出现「契约 <签名>」的那一行，`<签名>`
#     必须等于那道门 `ROW_SIGNATURE` 的 `..` 形式（R71 §8 的 C21-1）。
#
# 两条**口径**（写下来，否则下一轮各写一套）：
#   1. 辅助前缀 = 数字部分为 0，或带一个小写字母后缀（`F0`/`I0`/`L0`/`I1b`）。
#      它们**不参与** A，但**参与** B 的容纳侧。
#   2. 「以字面量开头」**故意**取宽：本门命名空间里任何一个 `Xn` 字面量都算，
#      **夹具名也算** —— 这迫使命名空间保持干净。代价与方向一起写清：
#      A 因此**宁可误报**（多算 ⇒ 更容易红），B 因此**宁可漏报**（多算 ⇒ 更容易过）。
#
# 诚实的边界：本判据是**静态**的。若某道门用 f-string / `%` 动态拼出判据前缀，
# A 与 B 都看不见它 —— 那时只会在 B 上表现为「声明了却发不出」，由人把它写回
# 字面量，或登记进 `SIGNATURE_CENSUS_EXEMPT` 并写下理由。
# ---------------------------------------------------------------------------
_JUDGE_LIT_RE = re.compile(r'["\']([A-Z]{1,3}\d+[a-z]?)([ :：　])')
_SIG_RANGE_RE = re.compile(r"^([A-Z]{1,3})(\d+)[–—-]([A-Z]{1,3})(\d+)$")
_SIG_SINGLE_RE = re.compile(r"^([A-Z]{1,3}\d+[a-z]?)$")
_TREE_CONTRACT_RE = re.compile(
    r"check_(?P<name>[a-z0-9_]+)\.py[^\n]*?契约\s*(?P<sig>[A-Za-z0-9.]+)")
# H2e（R72）用：树**行**的名字（不要求带「契约」token）—— 「漏写一行」
# 和「写错一行」是两种病，前者以前没有任何门看得见。
_TREE_ROW_RE = re.compile(
    r"[├└]─▶\s*(check_[a-z0-9_]+\.py)")

# 非 Xn 族签名 / 无签名的**登记制**豁免（理由 >= 8 字符）。两向核对：
# 登记了却已经能被管 ⇒ 陈旧豁免，也红。
SIGNATURE_CENSUS_EXEMPT = {
    "tools/check_hir_two_paths.py":
        "签名是带小写后缀的四元组（TP9a–TP9d），不是可展开的数字区间",
    "tools/check_all.py": "runner：没有判据族，它的退出码契约由 GUARD_CONTRACT 承担",
    "tools/check_doc_flags.py": "签名是属性名 NO_HELP_SCRIPTS，不是 Xn 族",
    "tools/check_operator_impl.py": "签名是算子元表名 _UNIMPLEMENTED_KINDS，不是 Xn 族",
    "tools/check_py36_clean.py": "签名是 CLI 开关名 --check-py36，不是 Xn 族",
}


def _is_aux_prefix(pfx):
    """辅助前缀：数字部分为 0，或带一个小写字母后缀。**唯一**一条辅助规则。"""
    if re.match(r"^[A-Z]{1,3}0$", pfx):
        return True
    return bool(re.match(r"^[A-Z]{1,3}\d+[a-z]$", pfx))


def expand_row_signature(sig):
    """把 `V1–V5` / `P1–P4/T1` / `G1–G7 (py/js)` 展开成前缀集合。

    非 Xn 族（或取不到）返回 `None` —— 那是「要登记豁免」的另一条路，不是违规。
    """
    if not sig:
        return None
    body = re.sub(r"\s*\([^)]*\)\s*$", "", sig)
    out = set()
    for part in re.split(r"[/、，,]", body):
        part = part.strip()
        if not part:
            continue
        m = _SIG_RANGE_RE.match(part)
        if m:
            # ⚠ 本正则有 **4** 个捕获组：ns / 起 / 尾命名空间 / 止。
            #   R72 首版只解包 3 个（`int(m.group(3))` 拿到的是字母），冒烟当场
            #   炸出 `ValueError: invalid literal for int(): 'V'` —— 加一条
            #   命名空间两侧必须相同的断言，顺带把「X1–Y5」这种跨族写法挡在门外。
            ns, a, tail_ns, b = (m.group(1), int(m.group(2)),
                                 m.group(3), int(m.group(4)))
            if tail_ns != ns:
                return None
            for k in range(a, b + 1):
                out.add("%s%d" % (ns, k))
            continue
        m = _SIG_SINGLE_RE.match(part)
        if not m:
            return None
        out.add(m.group(1))
    return out or None


def observed_judgement_prefixes(src):
    """源码里以**字符串字面量开头**出现的判据前缀（取宽；夹具名也算）。"""
    return set(m.group(1) for m in _JUDGE_LIT_RE.finditer(src))


def signature_census_problems(contract, sig_by_script, src_by_script,
                              exempt=None):
    """H2 A/B：签名 ⇄ 实发前缀。返回问题串列表（空 = 过）。"""
    if exempt is None:
        exempt = SIGNATURE_CENSUS_EXEMPT
    probs = []
    for script in sorted(contract):
        sig = sig_by_script.get(script)
        declared = expand_row_signature(sig)
        if declared is None:
            if script not in exempt:
                probs.append(
                    "H2  %s: 签名 %r 不是可展开的 Xn 族，且**没有**登记豁免 —— "
                    "免检必须登记（`SIGNATURE_CENSUS_EXEMPT`，理由 >=8 字符）"
                    % (script, sig))
            continue
        src = src_by_script.get(script)
        if src is None:
            probs.append("H2  %s: 读不到源码（缺输入 → 红）" % script)
            continue
        ns = set(p[0] for p in declared)
        in_ns = set(p for p in observed_judgement_prefixes(src) if p[0] in ns)
        fam = set(p for p in in_ns if not _is_aux_prefix(p))
        invisible = sorted(fam - declared)
        phantom = sorted(declared - in_ns)
        if invisible:
            probs.append(
                "H2a %s: 源码里发了 %s，但 ROW_SIGNATURE 只写到 %r —— **隐形判据**"
                "（发了却没声明：读者看到的判据数在撒谎）"
                % (script, "/".join(invisible), sig))
        if phantom:
            probs.append(
                "H2b %s: ROW_SIGNATURE %r 里的 %s 在源码里**发不出** —— 幽灵声明，"
                "或判据前缀是动态拼的（本判据是静态的，看不见动态拼法）"
                % (script, sig, "/".join(phantom)))
    # 豁免登记两向：登记了却已经能被管 ⇒ 陈旧豁免，也红。
    for script in sorted(exempt):
        if script not in contract:
            probs.append("H2c 豁免登记 %s 不在 GUARD_CONTRACT 里 —— 陈旧登记" % script)
            continue
        if len(str(exempt[script]).strip()) < 8:
            probs.append("H2c 豁免登记 %s 的理由少于 8 字符 —— 免检要写清为什么"
                         % script)
        if expand_row_signature(sig_by_script.get(script)) is not None:
            probs.append(
                "H2c 豁免登记 %s 的签名 %r 现在**已经**是可展开的 Xn 族 —— 陈旧豁免："
                "它已经能被本判据管，该把登记项删掉"
                % (script, sig_by_script.get(script)))
    return probs


def ascii_tree_signature_problems(tree_src, sig_by_script):
    """H2 C/D/E：`check_all.py` 的 ASCII 树。**一致**（C）与**完整**（E）分开判。

    树是**只写不读**的散文 —— R70 手改过一次、R71 又手改过一次，而没有任何门看着它。

      C（`H2d`）**一致性**：带「契约 <签名>」token 的树行，token 必须等于该门
      `ROW_SIGNATURE` 的 `..` 写法。
      E（`H2e`）**完整性**：树**行**必须与登记在册的护栏集合**恰好**对上 ——
      漏写一行 ⇒ 红；列了不存在的门 ⇒ 也红（陈旧行）。R72 实测：R55 加
      `check_boundary_reverse.py` 时只在旁边留了一句注释，**树行一直没加**
      （16/17），而没有任何门看得见 —— 「没产出」不等于「对了」的又一例。
      `check_all.py` 自己是树根、不是树行，从集合里扣除。
    """
    probs = []
    for m in _TREE_CONTRACT_RE.finditer(tree_src):
        script = "tools/check_" + m.group("name") + ".py"
        tok = m.group("sig")
        sig = sig_by_script.get(script)
        if sig is None:
            probs.append("H2d ASCII 树里给 %s 标了「契约 %s」，但它没有可读的 "
                         "ROW_SIGNATURE" % (script, tok))
            continue
        want = sig.replace("–", "..").replace("-", "..")
        if tok != want:
            probs.append("H2d ASCII 树里写的是「契约 %s」，而 %s 的 ROW_SIGNATURE 是 "
                         "%r（应写作 «契约 %s»）—— 树是只写不读的散文，这一条给它"
                         "配对手方" % (tok, script, sig, want))
    # ---- E 腿：树行必须列全（漏写）且不许多（陈旧） ----
    listed = set(m.group(1) for m in _TREE_ROW_RE.finditer(tree_src))
    want_rows = set(os.path.basename(s) for s in sig_by_script)
    want_rows.discard("check_all.py")          # runner 是树根，不是树行
    for miss in sorted(want_rows - listed):
        probs.append("H2e ASCII 树里**没有 %s 这一行** —— 树漏了一道登记在册的门"
                     "（漏写和写错一样是缺陷；R55 加 check_boundary_reverse.py 时"
                     "就漏了整整一轮又一轮）" % miss)
    for stale in sorted(listed - want_rows):
        probs.append("H2e ASCII 树里列了 %s，但它**不是**登记在册的护栏 —— "
                     "陈旧行（门被删了/改名了，树没跟上）" % stale)
    return probs


# ---------------------------------------------------------------------------
# H3（R73）「族级所有权」：每道门声明它**越出签名**还能说哪些判据前缀，并且
#            任何一个判据前缀**只能有一个主人**。
#
# 起因（R72 §7 的 C22-1 / C22-3）：R72 的 A 腿**只认同族前缀**（按命名空间过滤），
# 所以「一道门跑到别的族里发判据」它结构性地看不见。R73 的仓库外装置
# `_r73/probe_r73_family.py`（10 条前置自证）把两种口径各量了一遍（真树 R72 定稿）：
#   * WIDE（R72 口径：任何用引号包起来的判据字面量）=> 7/18 道门「跨族」；
#   * NARROW（只认 on_problem / append / print 的实参）=> **4/18** 道门跨族。
# 差出的 3 道全是**散文噪声**（轮次引用、夹具名）—— 这正是 R72 记下的
# 「A 宁松勿漏 => 会多报」的方向，R73 给它一个数。
#
# 七条判据（纯函数，不读文件、不起进程）：
#   O1「不许隐形判据（跨族）」：NARROW 口径下发出的前缀（去掉辅助前缀）必须 ⊆
#      签名 ∪ ROW_EXTRA。多出来 = 跑到别的族里发了判据却没声明。
#   O2「不许幽灵扩展」：ROW_EXTRA 里声明的每个前缀都必须在 NARROW 口径下真的发得出。
#   O3「全局唯一所有权」：18 道门的（签名 ∪ 扩展）并起来做「前缀 -> 主人」映射；
#      一个前缀有多个主人 => 必须登记进 PREFIX_OWNERSHIP_SHARED 并写清两种含义
#      （否则「某前缀失败了」这句话有歧义）。
#   O4「所有权登记两向」：登记了却不再冲突 => 红；理由 < 8 字符 => 红；
#      登记的前缀没有任何门声明 => 红。
#   O5「债务要有去向」：登记表与去向表 PREFIX_OWNERSHIP_RENAME 的键集合**必须相等**
#      （有登记没去向 => 红；有去向没登记 => 也红）。只登记「它俩重名」是句空话，
#      必须写明**谁**改名、搬去**哪个族**。
#   O6「去向必须合法」：每条去向 (门, 目标族) —— 门必须**真的是**该前缀的主人
#      （幽灵主人 => 红）；目标族必须是 1-3 个大写字母、**当前没有任何门声明**（被占 => 计划失效），
#      且 **!= 原族**（原地不动 = 假装搬家 => 红）；并且**改名方要够**：付清之后剩余主人必须 <= 1。
#   O7「棘轮只减不增」：登记条数 <= PREFIX_OWNERSHIP_MAX，而该上限 <= R73 的冻结值 17。
#
# 三条口径与一条边界（**写下来**，否则下一轮各写一套）：
#   1. NARROW 的定义就在这里：调用名属于 NARROW_REPORT_CALLS 的**实参**（含嵌套，
#      例如 on_problem 套一层百分号格式化）里、以字面量开头的判据前缀。裸字面量
#      （赋值、容器元素、docstring）不算。
#   2. 为什么不用 WIDE：轮次散文与夹具名会污染它（实测多报 3/18）。
#   3. 为什么不用「去注释与 docstring 的全部字面量」：它把代码里的轮次引用也算进来
#      （实测污染 12 道门），比 NARROW 更差。
#   边界：NARROW 看不见**表驱动**的判据标签 —— 例如 check_binfmt_fixtures.py 有
#   7 个判据的标签只出现在**表**里、不在报告调用里，NARROW 因此漏看。所以 O1 只
#   保证「发出的都被声明了」，**不**保证「声明的都发得出」—— 后者是 H2b（WIDE）
#   的活。两条腿互补，各自的方向都写下。
# ---------------------------------------------------------------------------
ROW_EXTRA_ATTR = "ROW_EXTRA"

# NARROW 口径认的「报告调用」名。**改这里就是改口径**，改完必须重跑装置。
NARROW_REPORT_CALLS = ("on_problem", "print", "append")

# NARROW 口径的判据头：以字面量开头、后跟一个分隔符。
_JUDGE_HEAD_RE = re.compile(r"^([A-Z]{1,3}\d+[a-z]?)([ :：　])")

# 全局所有权的**登记制**共享前缀（理由 >= 8 字符）。两向核对见 O4。
# 这些前缀本来是「同一个字母、两道门各有一条判据」：登记下来才无歧义。
# 全局所有权的**登记制**共享前缀（理由 >= 8 字符）。两向核对见 O4。
# 这些前缀本来是「同一个字母、两道门各有一条判据」：登记下来才无歧义。
# R74：C1/C2/C3 **已真的付清** —— check_help_contract.py 的 CI 退出契约判据由 C0–C3 改名为 CI0–CI3
#   （它们本来就是关于 CI_PY_EXIT_CONTRACT / CI_SH_EXIT_CONTRACT 的，叫 CI 比叫 C 更准），于是 C 只剩
#   check_binfmt_fixtures.py 一个主人。登记表 17 -> 14。
PREFIX_OWNERSHIP_SHARED = {
    "B2": "基线门与帮助契约门各有一条 B2，含义不同（基线 vs 帮助契约）",
    "B3": "基线门与帮助契约门各有一条 B3，含义不同（基线 vs 帮助契约）",
    "G1": "四个门各有一条 G1（帮助契约 / 导入图 / 补丁算子 / py-js 前端），含义不同",
    "G2": "四个门各有一条 G2（帮助契约 / 导入图 / 补丁算子 / py-js 前端），含义不同",
    "G3": "三个门各有一条 G3（导入图 / 补丁算子 / py-js 前端），含义不同",
    "G4": "两个门各有一条 G4（导入图 / py-js 前端），含义不同",
    "G5": "两个门各有一条 G5（导入图 / py-js 前端），含义不同",
    "G6": "两个门各有一条 G6（导入图 / py-js 前端），含义不同",
    "G7": "两个门各有一条 G7（导入图 / py-js 前端），含义不同",
    "P1": "基线门与 README 对等门各有一条 P1，含义不同（基线 vs 门表）",
    "P2": "基线门与 README 对等门各有一条 P2，含义不同（基线 vs 门表）",
    "P4": "基线门与 README 对等门各有一条 P4，含义不同（基线 vs 门表）",
    "R1": "三个门各有一条 R1（C 前端 / 帮助契约 / py-js 前端），含义不同",
    "R2": "三个门各有一条 R2（C 前端 / 帮助契约 / py-js 前端），含义不同",
}

# R74（O5/O6）：每条债务必须写明**去向** —— 谁改名、搬去哪个族。目标族必须**当前空闲**
# （没有任何门在声明它）且不等于原族；付清之后剩余主人必须 <= 1。
PREFIX_OWNERSHIP_RENAME = {
    "B2": (("tools/check_baseline.py", "BL"),),
    "B3": (("tools/check_baseline.py", "BL"),),
    "G1": (("tools/check_help_contract.py", "GC"),
           ("tools/check_import_graph.py", "IG"),
           ("tools/check_patch_ops.py", "PO"),
           ("tools/check_py_js_frontend_shapes.py", "PS")),
    "G2": (("tools/check_help_contract.py", "GC"),
           ("tools/check_import_graph.py", "IG"),
           ("tools/check_patch_ops.py", "PO"),
           ("tools/check_py_js_frontend_shapes.py", "PS")),
    "G3": (("tools/check_import_graph.py", "IG"),
           ("tools/check_patch_ops.py", "PO"),
           ("tools/check_py_js_frontend_shapes.py", "PS")),
    "G4": (("tools/check_import_graph.py", "IG"),
           ("tools/check_py_js_frontend_shapes.py", "PS")),
    "G5": (("tools/check_import_graph.py", "IG"),
           ("tools/check_py_js_frontend_shapes.py", "PS")),
    "G6": (("tools/check_import_graph.py", "IG"),
           ("tools/check_py_js_frontend_shapes.py", "PS")),
    "G7": (("tools/check_import_graph.py", "IG"),
           ("tools/check_py_js_frontend_shapes.py", "PS")),
    "P1": (("tools/check_readme_parity.py", "RP"),),
    "P2": (("tools/check_readme_parity.py", "RP"),),
    "P4": (("tools/check_readme_parity.py", "RP"),),
    "R1": (("tools/check_help_contract.py", "RC"),
           ("tools/check_py_js_frontend_shapes.py", "PS")),
    "R2": (("tools/check_help_contract.py", "RC"),
           ("tools/check_py_js_frontend_shapes.py", "PS")),
}

# R74（O7）：棘轮 —— 共享登记条数只能减不能增。
PREFIX_OWNERSHIP_MAX = 14


def _str_const(node):
    """取字符串常量节点的值（3.6 的 ast.Str / 3.8+ 的 ast.Constant 都认）。"""
    if isinstance(node, ast.Str):
        return node.s
    if hasattr(ast, "Constant") and isinstance(node, ast.Constant) \
            and isinstance(node.value, str):
        return node.value
    return None


def _load_row_extra(path):
    """读护栏源码里的 ROW_EXTRA（可选的第二签名：越出签名族、仍由它发出的前缀）。

    三种返回：字符串（读到了） / 空串（**没有这一行**，多数门的正常状态）
    / None（**声明坏了**：有这一行，但求值不出字符串 => 红）。
    """
    try:
        with io.open(path, "r", encoding="utf-8", errors="replace") as fh:
            src = fh.read()
    except OSError:
        return None
    m = re.search(r"^ROW_EXTRA\s*=\s*(.+?)\s*$", src, re.M)
    if not m:
        return ""
    try:
        val = ast.literal_eval(m.group(1))
    except (ValueError, SyntaxError):
        return None
    return val if isinstance(val, str) else None


def narrow_judgement_prefixes(src):
    """NARROW 口径：报告调用实参里的判据前缀集合。源码读不到或解析失败 => None。

    **不导入被核对象**：装置与产品读同一份源码文本，不制造「门读门」的隐式耦合。
    """
    if src is None:
        return None
    try:
        tree = _parse(src)
    except SyntaxError:
        return None
    found = set()
    for node in ast.walk(tree):
        if not isinstance(node, ast.Call):
            continue
        fn = node.func
        name = fn.id if isinstance(fn, ast.Name) else (
            fn.attr if isinstance(fn, ast.Attribute) else None)
        if name not in NARROW_REPORT_CALLS:
            continue
        for sub in ast.walk(node):
            s = _str_const(sub)
            if not s:
                continue
            m = _JUDGE_HEAD_RE.match(s)
            if m:
                found.add(m.group(1))
    return found


def _prefix_sort_key(p):
    """按 (族, 数字) 排序 —— `C10` 不许排在 `C2` 前面。"""
    m = re.match(r"^([A-Z]{1,3})(\d+)", p)
    return (m.group(1), int(m.group(2))) if m else (p, 0)


def family_ownership_problems(contract, sig_by_script, extra_by_script,
                              narrow_by_script, registry=None,
                              rename_plan=None, max_reg=None):
    """H3 O1-O7：族级所有权 + 债务去向 + 棘轮。返回问题串列表（空 = 过）。

    纯函数：所有输入都是「已读好的文本/集合」，不读文件、不起进程。
    """
    explicit = registry is not None
    if registry is None:
        registry = PREFIX_OWNERSHIP_SHARED
    if rename_plan is None:
        rename_plan = {} if explicit else PREFIX_OWNERSHIP_RENAME
    if max_reg is None:
        max_reg = len(registry) if explicit else PREFIX_OWNERSHIP_MAX
    probs = []
    declared_all = {}
    for script in sorted(contract):
        base = expand_row_signature(sig_by_script.get(script)) or set()
        raw = extra_by_script.get(script, "")
        extra = set()
        if raw is None:
            probs.append("O1 %s: ROW_EXTRA 求值不出字符串 —— 扩展签名声明坏了"
                         % script)
        elif raw:
            extra = expand_row_signature(raw)
            if extra is None:
                probs.append("O1 %s: ROW_EXTRA %r 展开不出判据前缀（不是 Xn 族写法）"
                             % (script, raw))
                extra = set()
        declared_all[script] = base | extra
        nar = narrow_by_script.get(script)
        if nar is None:
            probs.append("O1 %s: 源码读不到或 AST 解析失败（缺输入 => 红）" % script)
            continue
        emitted = set(p for p in nar if not _is_aux_prefix(p))
        invisible = sorted(emitted - declared_all[script], key=_prefix_sort_key)
        if invisible:
            probs.append(
                "O1 %s: 真判据上下文里发了 %s，签名与 ROW_EXTRA 都没声明 —— 隐形判据"
                "（跨族）；要么补进 ROW_EXTRA，要么把前缀挪回签名族"
                % (script, "/".join(invisible)))
        phantom = sorted(extra - emitted, key=_prefix_sort_key)
        if phantom:
            probs.append(
                "O2 %s: ROW_EXTRA 里的 %s 在真判据上下文里发不出 —— 幽灵扩展"
                "（要么删掉它，要么让它真的被发出）" % (script, "/".join(phantom)))
    # O3：全局唯一所有权
    owners = {}
    for script in sorted(declared_all):
        for p in declared_all[script]:
            owners.setdefault(p, set()).add(script)
    for p in sorted(owners, key=_prefix_sort_key):
        if len(owners[p]) > 1 and p not in registry:
            probs.append(
                "O3 判据前缀 %s 有 %d 个主人（%s），却没有登记 —— 「%s 失败了」这句话"
                "有歧义；请登记进 PREFIX_OWNERSHIP_SHARED 并写清两种含义"
                % (p, len(owners[p]),
                   ", ".join(os.path.basename(s) for s in sorted(owners[p])), p))
    # O4：登记表两向
    for p in sorted(registry, key=_prefix_sort_key):
        if len(str(registry[p]).strip()) < 8:
            probs.append("O4 共享前缀登记 %s 的理由少于 8 字符 —— 登记要写清为什么"
                         % p)
        if p not in owners:
            probs.append("O4 共享前缀登记 %s 没有任何门声明 —— 陈旧登记（该删了）" % p)
        elif len(owners[p]) < 2:
            probs.append(
                "O4 共享前缀登记 %s 现在只有 %d 个主人（%s）—— 陈旧登记：冲突没了"
                "就该删掉登记，让 O3 重新能管它"
                % (p, len(owners[p]),
                   ", ".join(os.path.basename(s) for s in sorted(owners[p]))))
    # O5：每条债务都要有去向；去向表不许有幽灵条目（键集合两向）
    for p in sorted(registry, key=_prefix_sort_key):
        if p not in rename_plan:
            probs.append(
                "O5 共享前缀登记 %s 没有「去向」—— 只登记「它俩重名」是空话，"
                "必须写明谁来改名、改到哪个族" % p)
    for p in sorted(rename_plan, key=_prefix_sort_key):
        if p not in registry:
            probs.append("O5 去向表里的 %s 不在共享登记表里 —— 幽灵去向（该删了）" % p)
    # O6：去向必须指名真主人、目标族空闲且真的搬家、改名方要够
    fam_of_declared = set()
    for _s in declared_all:
        for _x in declared_all[_s]:
            fam_of_declared.add(re.match(r"^([A-Z]{1,3})", _x).group(1))
    for p in sorted(rename_plan, key=_prefix_sort_key):
        if p not in owners:
            continue
        movers = set()
        for item in rename_plan[p]:
            try:
                owner, dest = item
            except (TypeError, ValueError):
                probs.append("O6 去向 %s 的条目 %r 不是 (门, 目标族) 二元组" % (p, item))
                continue
            if owner not in owners[p]:
                probs.append(
                    "O6 去向 %s 指名的 %s 根本不是它的主人（真主人：%s）—— 幽灵主人"
                    % (p, owner,
                       ", ".join(os.path.basename(s) for s in sorted(owners[p]))))
                continue
            movers.add(owner)
            if not re.match(r"^[A-Z]{1,3}$", dest or ""):
                probs.append("O6 去向 %s 的目标族 %r 不是 1-3 个大写字母"
                             % (p, dest))
                continue
            if dest == re.match(r"^([A-Z]{1,3})", p).group(1):
                probs.append("O6 去向 %s 的目标族 %s 与它现在的族相同 —— 那不是搬家，是假装搬家" % (p, dest))
            if dest in fam_of_declared:
                probs.append(
                    "O6 去向 %s 的目标族 %s 已被别的门占用 —— 计划失效，换一个空闲族"
                    % (p, dest))
        left = len(owners[p]) - len(movers)
        if left > 1:
            probs.append(
                "O6 去向 %s 只指名了 %d 个改名方，付清后仍剩 %d 个主人（%s）—— "
                "至少要 %d 个改名方，冲突才会真的消失"
                % (p, len(movers), left,
                   ", ".join(os.path.basename(s) for s in sorted(owners[p] - movers)),
                   len(owners[p]) - 1))
    # O7：棘轮只减不增
    if len(registry) > max_reg:
        probs.append("O7 共享登记 %d 条 > 棘轮上限 %d —— 判据前缀不许变得更歧义"
                     % (len(registry), max_reg))
    if max_reg > 17:
        probs.append("O7 棘轮上限 %d 超过 R73 的冻结值 17 —— 上限只能降不能升"
                     % max_reg)
    return probs


def audit_guards(root, on_problem):
    """R33（C'7）+ R63（G0b）：对护栏脚本施加 R1（+反向+陈旧）与 R2，
    并核对「存在 ⇄ 登记」。返回核对过的脚本数。"""
    n = 0
    for script in GUARD_SCRIPTS:
        registered = set(GUARD_CONTRACT[script])
        path = os.path.join(root, script)
        if not os.path.exists(path):
            on_problem("G0 %s 不存在（缺输入 → 红）" % script)
            continue
        src, doc = _docstring(path)
        if doc is None:
            on_problem("G0 %s 解析不到模块 docstring（缺输入 → 红）" % script)
            continue
        n += 1
        # R1：登记的每个码都要在源码里有依据
        for code in sorted(registered):
            if not _code_has_evidence(src, code):
                on_problem("G1 %s: 登记了退出码 %d，但源码里找不到依据"
                           "（return %d / sys.exit(%d)）" % (script, code, code, code))
        # R1 反向：源码里出现 sys.exit(<字面量>) 却没登记
        for code in sorted(_literal_sys_exits(src) - registered):
            on_problem("G1 %s: 源码里有 sys.exit(%d)，但 GUARD_CONTRACT 没登记它"
                       % (script, code))
        # R2：docstring 的「退出码」段必须等于登记表
        declared = parse_exit_section(doc)
        if declared is None:
            on_problem("G2 %s: docstring 里解析不到非空的「退出码」段" % script)
        elif declared != registered:
            on_problem("G2 %s: 帮助与登记表不一致（少写 %s / 多写 %s）"
                       % (script, sorted(registered - declared) or "无",
                          sorted(declared - registered) or "无"))
    # G0b（R63）：`tools/` 下每一个 `check_*.py` 都必须被 GUARD_CONTRACT 登记。
    # G0 管「登记了却不存在」；这一条管**反方向** —— 存在却没登记。
    # 没有它，新加一道护栏时可以**完全跳过退出码契约**而 rc 依然是 0：
    # R63 加 `check_known_red.py` 时实测「磁盘上有、登记表里没有」没有任何门报警。
    tdir = os.path.join(root, "tools")
    if os.path.isdir(tdir):
        on_disk = set("tools/" + f for f in os.listdir(tdir)
                      if f.startswith("check_") and f.endswith(".py"))
        for orphan in sorted(on_disk - set(GUARD_SCRIPTS)):
            on_problem("G0b %s 存在，但 GUARD_CONTRACT 没有登记它 —— "
                       "它的退出码契约没有任何人在核对" % orphan)
    # H1（R70）：描述文本 ⇄ 签名。给只写不读的 GUARD_CONTRACT 散文配一个对手方。
    sig_by_script = {}
    for script in sorted(GUARD_SCRIPTS):
        sig_by_script[script] = _load_row_signature(os.path.join(root, script))
    for msg in guard_signature_problems(GUARD_CONTRACT, sig_by_script):
        on_problem(msg)
    # H2（R72）：签名 ⇄ **实际发出**的判据前缀。H1 只管「描述里含签名」。
    src_by_script = {}
    for script in sorted(GUARD_SCRIPTS):
        try:
            with io.open(os.path.join(root, script), "r", encoding="utf-8",
                         errors="replace") as fh:
                src_by_script[script] = fh.read()
        except OSError:
            src_by_script[script] = None
    for msg in signature_census_problems(GUARD_CONTRACT, sig_by_script,
                                         src_by_script):
        on_problem(msg)

    # ---- H3（R249）：帮助正文不许搬回 `matlabc.py` ---------------------
    # `docs/KERNEL_RUN.md` 的 provenance 记的就是 `matlabc.py` 的 sha256。
    # 正文一旦回到那个文件里，**改一句文案就改变被测身份**，一次 19 分钟
    # 的全库测量随之作废（R238 实测：只是把门数从 28 改成 29）。
    # 现在正文住在 `matlabc_help.py`，这条守着它别再搬回去 ——
    # 否则耦合会**悄悄**回来，而且没有任何现象提醒你。
    try:
        with io.open(os.path.join(root, "matlabc.py"), "r",
                     encoding="utf-8", errors="replace") as _fh:
            _mc_src = _fh.read()
    except OSError:
        _mc_src = ""
    if help_body_leaked(_mc_src):
        on_problem("H3 matlabc.py 的模块 docstring 里又有帮助正文了 —— "
                   "`docs/KERNEL_RUN.md` 记的是本文件的 sha256，正文留在这里"
                   "会让「改一句文案」改变被测身份、作废一次 19 分钟的全库"
                   "测量（R238 的成因）。正文应留在 `matlabc_help.py`")
    try:
        with io.open(os.path.join(root, "tools/check_all.py"), "r",
                     encoding="utf-8", errors="replace") as fh:
            tree_src = fh.read()
    except OSError:
        on_problem("H2d 读不到 tools/check_all.py（缺输入 → 红）")
    else:
        for msg in ascii_tree_signature_problems(tree_src, sig_by_script):
            on_problem(msg)
    # H3（R73）：族级所有权 O1-O4。H2 的 A 腿只认同族前缀，跨族实发它看不见。
    extra_by_script = {}
    narrow_by_script = {}
    for script in sorted(GUARD_SCRIPTS):
        path = os.path.join(root, script)
        extra_by_script[script] = _load_row_extra(path)
        nav = src_by_script.get(script)
        narrow_by_script[script] = None if nav is None else \
            narrow_judgement_prefixes(nav)
    for msg in family_ownership_problems(GUARD_CONTRACT, sig_by_script,
                                         extra_by_script, narrow_by_script):
        on_problem(msg)
    return n


def on_problem_collector(bucket):
    def _cb(msg):
        bucket.append(msg)
    return _cb


def audit_ci_examples(root, on_problem, matlabc_codes):
    """R39（C''9）：ci-examples/ 的退出码契约。返回核对过的文件数。

    matlabc_codes = matlabc.py 的登记退出码集合（用于校验「非零退出」这个前提）。
    """
    n = 0
    for script, registered in sorted(CI_PY_EXIT_CONTRACT.items()):
        registered = set(registered)
        path = os.path.join(root, script)
        if not os.path.exists(path):
            on_problem("CI0 %s 不存在（缺输入 → 红）" % script)
            continue
        src, doc = _docstring(path)
        if doc is None:
            on_problem("CI0 %s 解析不到模块 docstring（缺输入 → 红）" % script)
            continue
        n += 1
        for code in sorted(registered):
            if not _code_has_evidence(src, code):
                on_problem("CI1 %s: 登记了退出码 %d，但源码里找不到依据"
                           "（return %d / sys.exit(%d)）" % (script, code, code, code))
        for code in sorted(_literal_sys_exits(src) - registered):
            on_problem("CI1 %s: 源码里有 sys.exit(%d)，但 CI_PY_EXIT_CONTRACT 没登记它"
                       % (script, code))
        declared = parse_exit_section(doc)
        if declared is None:
            on_problem("CI2 %s: docstring 里解析不到非空的「退出码」段 —— "
                       "被复制进用户 CI 的脚本必须写清退出码" % script)
        elif declared != registered:
            on_problem("CI2 %s: 帮助与登记表不一致（少写 %s / 多写 %s）"
                       % (script, sorted(registered - declared) or "无",
                          sorted(declared - registered) or "无"))

    for script, registered in sorted(CI_SH_EXIT_CONTRACT.items()):
        registered = set(registered)
        path = os.path.join(root, script)
        if not os.path.exists(path):
            on_problem("CI0 %s 不存在（缺输入 → 红）" % script)
            continue
        try:
            with io.open(path, "r", encoding="utf-8", errors="replace") as fh:
                src = fh.read()
        except OSError as e:
            on_problem("CI0 %s 读不到（%s）" % (script, e))
            continue
        n += 1
        # shell 侧用 `exit N`，不是 Python 的 return —— 语言不同，判据必须不同
        for code in sorted(registered):
            if code not in _sh_exit_literals(src):
                on_problem("CI1 %s: 登记了退出码 %d，但文件里没有 `exit %d`"
                           % (script, code, code))
        for code in sorted(_sh_exit_literals(src) - registered):
            on_problem("CI1 %s: 文件里有 `exit %d`，但 CI_SH_EXIT_CONTRACT 没登记它"
                       % (script, code))

    for script, phrase in sorted(CI_RELIES_ON_NONZERO.items()):
        path = os.path.join(root, script)
        if not os.path.exists(path):
            on_problem("CI0 %s 不存在（缺输入 → 红）" % script)
            continue
        n += 1
        try:
            with io.open(path, "r", encoding="utf-8", errors="replace") as fh:
                src = fh.read()
        except OSError as e:
            on_problem("CI0 %s 读不到（%s）" % (script, e))
            continue
        # 两向之一：模板必须真的还写着那句断言（陈旧的登记也要抓）
        if phrase not in src:
            on_problem("CI3 %s: 登记它断言「%s」，但文件里已经没有这句话 —— "
                       "要么把话加回去，要么更新 CI_RELIES_ON_NONZERO"
                       % (script, phrase))
        # 两向之二：它的前提必须仍成立 —— matlabc.py 的退出契约里要有非零码
        if not [c for c in matlabc_codes if c != 0]:
            on_problem("CI3 %s: 它断言「门禁 FAIL 会%s」，但 matlabc.py 的退出契约里"
                       "**没有任何非零码** —— 模板在说谎" % (script, phrase))
    return n


def _selftest():
    """两向自证：R1/R2/R3 各配独立坏样本与好样本，并对真实仓库整体核对。

    约定（**容易写反，所以写在这里**）：
        expect(tag, detected, want_problem)
          detected     = 判据认为「有问题」——也就是这道门会变红的那个布尔值
          want_problem = 我们希望它是反例(True)还是正例(False)
        两者一致才算这条自证通过。表达式必须写成「判据的检测结果」，
        不能写成「我的断言是否成立」，否则正反例会整片颠倒
        —— 首版就是这么错的，SELFTEST 立刻把它抓了出来。
    """
    bad = good = 0
    fails = []

    def expect(tag, detected, want_problem):
        nonlocal bad, good
        ok = (bool(detected) == bool(want_problem))
        print("  [%s] %-52s -> %s%s"
              % ("反例" if want_problem else "正例", tag,
                 "抓到" if detected else "放行",
                 "" if ok else "   *** 不符预期 ***"))
        if not ok:
            fails.append(tag)
        if want_problem:
            bad += 1
        else:
            good += 1

    # ---- R2：退出码段的解析 ----
    # 下面每个 detected_* 都是「判据会不会报问题」本身，不是「我的断言成不成立」。
    doc_ok = ("用法：\n    python x.py a\n\n退出码：\n"
              "    0  = 好\n    1  = 也不好\n\n边界：\n")
    expect("R2 正常退出码段解析出 {0,1}",
           parse_exit_section(doc_ok) != {0, 1}, False)
    expect("R2 完全没有退出码段",
           parse_exit_section("用法：\n    x\n") is None, True)
    expect("R2 空退出码段",
           parse_exit_section("退出码：\n\n用法：\n") is None, True)
    expect("R2 标题与码之间有分隔线（matlabc.py 的样式）",
           parse_exit_section("退出码\n──────\n  0  = a\n  2  = b\n\n正文\n")
           != {0, 2}, False)

    # ---- R1：依据识别（四种写法都要认，且不许把 20 认成 2） ----
    expect("R1 认 return 2",
           not _code_has_evidence("def f():\n    return 2\n", 2), False)
    expect("R1 认 sys.exit(2)",
           not _code_has_evidence("sys.exit(2)\n", 2), False)
    expect("R1 认 exit_code = 2",
           not _code_has_evidence("exit_code = 2\n", 2), False)
    expect('R1 认 result["exit_code"] = 3',
           not _code_has_evidence('result["exit_code"] = 3\n', 3), False)
    expect("R1 不把 return 20 误认成 return 2",
           _code_has_evidence("def f():\n    return 20\n", 2), False)
    expect("R1 不把 sys.exit(21) 误认成 2",
           _code_has_evidence("sys.exit(21)\n", 2), False)
    # 下面两条是 R1b 首跑抓出的真实工具 bug 的回归锚点：
    # `\breturn\s+0\b` 会在 `return 0.0` 上命中（词边界在 `0` 与 `.` 之间）。
    expect("R1 不把 return 0.0 当成退出码 0 的依据",
           _code_has_evidence("def f():\n    return 0.0\n", 0), False)
    expect("R1 不把 return 0.5 当成退出码 0 的依据",
           _code_has_evidence("return 0.5\n", 0), False)
    expect("R1 认真正的 return 0",
           not _code_has_evidence("def f():\n    return 0\n", 0), False)
    expect("R1 反向：未登记的 sys.exit(7) 必须被判为问题",
           bool(_literal_sys_exits("import sys\nsys.exit(7)\n") - {2}), True)
    expect("R1 不把 sys.exit(rc) 当字面量（无害）",
           bool(_literal_sys_exits("import sys\nsys.exit(rc)\n") - {2}), False)

    # ---- R1b：陈旧 NO_EVIDENCE 检测（表达式就是判据本身：True=已过期=有问题） ----
    expect("R1b 依据仍未补上（登记合理，放行）",
           _is_stale_no_evidence(["def f():\n    return None\n"], 0), False)
    expect("R1b 依据后来补上了（陈旧登记，抓到）",
           _is_stale_no_evidence(["def f():\n    return 0\n"], 0), True)
    expect("R1b 依据在第二个证据文件里补上（陈旧登记，抓到）",
           _is_stale_no_evidence(["x = 1\n", "sys.exit(0)\n"], 0), True)
    expect("R1b 只有 return 0.0（不是依据，放行）",
           _is_stale_no_evidence(["def f():\n    return 0.0\n"], 0), False)

    # ---- R3：骨架识别 ----
    # 注意：图示要求「≥3 行、每行 ≥3 个框线字符」，中段那行只有两个角标是不够的。
    good_doc = ("用法：\n    python x.py a --b\n\n"
                "    ┌──────┐\n    │ 一步 │────\n    └──────┘\n\n"
                "退出码：\n    0  = 好\n")

    def skeleton_problem(doc):
        return (not has_example(doc, "x.py") or not has_diagram(doc)
                or parse_exit_section(doc) is None)

    expect("R3 好文档（示例+图示+退出码）", skeleton_problem(good_doc), False)
    expect("R3 缺示例（裸 python，无脚本名）",
           skeleton_problem("用法：\n    python\n\n退出码：\n    0  = a\n"), True)
    expect("R3 缺图示（只有一行框线）",
           skeleton_problem("用法：\n    python x.py a\n\n    ┌──────┐\n\n"
                            "退出码：\n    0  = a\n"), True)
    expect("R3 图示不足（每行框线字符 <3）",
           skeleton_problem("用法：\n    python x.py a\n\n"
                            "    ┌─┐\n    │ │\n    └─┘\n\n退出码：\n    0  = a\n"),
           True)

    # ---- R4：示例可真跑（判定用纯函数测；真起进程的只有一条真实性样本） ----
    expect("R4 正例 rc=0 + 有输出（放行）",
           _r4_verdict("x.py", "x.py", ["--help"], 0, b"usage: x", False) is not None,
           False)
    expect("R4 反例 rc=2（抓到）",
           _r4_verdict("x.py", "x.py", ["--help"], 2, b"usage", False) is not None,
           True)
    expect("R4 反例 rc=0 但零输出（抓到）",
           _r4_verdict("x.py", "x.py", ["--help"], 0, b"", False) is not None,
           True)
    expect("R4 反例 永不退出 rc=None（抓到）",
           _r4_verdict("x.py", "x.py", ["--help"], None, b"", False) is not None,
           True)
    expect("R4 正例 按设计零输出（expect_blank，放行）",
           _r4_verdict("x.py", "x.py", ["--help"], 0, b"", True) is not None,
           False)
    expect("R4 反例 按设计零输出却输出了（抓到）",
           _r4_verdict("x.py", "x.py", ["--help"], 0, b"oops", True) is not None,
           True)

    # 真实性样本：真起一次子进程，证明 _run_safe_example 在真实环境下也守纪律
    import tempfile
    with tempfile.TemporaryDirectory() as td:
        ok_py = os.path.join(td, "ok_script.py")
        with io.open(ok_py, "w", encoding="utf-8") as fh:
            fh.write("import sys\nprint('usage: ok')\nsys.exit(0)\n")
        rc_ok, out_ok = _run_safe_example(td, "ok_script.py", ["--help"])
        expect("R4 真实子进程 rc=0 且有输出（放行）",
               _r4_verdict("ok", "ok_script.py", ["--help"], rc_ok, out_ok, False)
               is not None, False)

        loop_py = os.path.join(td, "loop_script.py")
        with io.open(loop_py, "w", encoding="utf-8") as fh:
            fh.write("import time\ntime.sleep(3600)\n")
        global RUN_TIMEOUT
        saved = RUN_TIMEOUT
        RUN_TIMEOUT = 2.0
        rc_to, out_to = _run_safe_example(td, "loop_script.py", ["--help"])
        RUN_TIMEOUT = saved
        expect("R4 真实子进程 永不退出 → 超时判红",
               _r4_verdict("loop", "loop_script.py", ["--help"], rc_to, out_to,
                           False) is not None, True)

    # ---- R5：帮助体积棘轮（两臂取严；纯函数判定，不起进程） ----
    # 臂 A：绝对界
    expect("R5 正常体积（放行）",
           _r5_verdict("x.py", 5000, 400, 16384, None) is not None, False)
    expect("R5 低于绝对下界（抓到）",
           _r5_verdict("x.py", 100, 400, 16384, None) is not None, True)
    expect("R5 高于绝对上界（抓到）",
           _r5_verdict("x.py", 99999, 400, 16384, None) is not None, True)
    # 臂 B：漂移带。这条是 R38 新加的核心 —— 它必须在**绝对界毫无反应**时抓住。
    expect("坏样本：绝对界无反应但漂移带抓到膨胀",
           _r5_verdict("x.py", 3000, 400, 16384, 1000) is not None, True)
    expect("坏样本：漂移带抓到缩水",
           _r5_verdict("x.py", 1000, 400, 16384, 2000) is not None, True)
    # R64/C13-9：容差从 max(30%, 512) 换成**绝对字节带** HELP_DRIFT_BYTES。
    # 下面两条在旧带下是**正例**，在新带下必须变**反例** —— 这就是「分辨率提高」
    # 被自证抓到的那一刻（旧带对 matlabc.py 是 15135 B）。
    expect("坏样本：+250 B（旧 ±30% 会放行）现在必须抓到",
           _r5_verdict("x.py", 1250, 400, 16384, 1000) is not None, True)
    expect("坏样本：+400 B（旧 512 B 宽容会放行）现在必须抓到",
           _r5_verdict("x.py", 1400, 400, 16384, 1000) is not None, True)
    expect("好样本：恰好 +HELP_DRIFT_BYTES（带边界，放行）",
           _r5_verdict("x.py", 1000 + HELP_DRIFT_BYTES, 400, 16384, 1000)
           is not None, False)
    expect("坏样本：+HELP_DRIFT_BYTES+1（越界 1 字节，抓到）",
           _r5_verdict("x.py", 1001 + HELP_DRIFT_BYTES, 400, 16384, 1000)
           is not None, True)
    expect("好样本：无快照 = 只有绝对界",
           _r5_verdict("x.py", 9999, 400, 16384, None) is not None, False)
    expect("好样本：(0,0) = 显式不设界（stdio server 放行）",
           _r5_verdict("x.py", 999999, 0, 0, 0) is not None, False)

    # ---- R5c：规范形（容差 0，分辨率 1 字节） ----
    # _H310 / _H313 是**同一件事**的两种 argparse 渲染（3.10 会多印一行 metavar）。
    _H310 = (b"  -o OUTPUT, --output OUTPUT\r\n"
             b"                        output path\r\n")
    _H313 = b"  -o, --output OUTPUT   output path\r\n"
    expect("R5c 好样本：3.10 与 3.13 的两种渲染折成同一个规范形",
           _canon_help(_H310) != _canon_help(_H313), False)
    expect("R5c 好样本：同一个规范形两次相等（放行）",
           _r5c_verdict("x.py", len(_canon_help(_H313)),
                        len(_canon_help(_H313))) is not None, False)
    expect("R5c 坏样本：内容差 1 字节必须抓到",
           _r5c_verdict("x.py", len(_canon_help(_H313)) + 1,
                        len(_canon_help(_H313))) is not None, True)
    expect("R5c 好样本：无快照 = 不判",
           _r5c_verdict("x.py", 123, None) is not None, False)
    expect("R5c 好样本：折行位置不同 ⇒ 规范形相同（布局不算内容）",
           _canon_help(b"aaa bbb\r\nccc ddd\r\n")
           != _canon_help(b"aaa bbb ccc ddd\r\n"), False)

    # ---- R64/C13-9：钉死 COLUMNS 的前后两向实测（真起子进程，不靠读代码） ----
    import tempfile as _tf64
    with _tf64.TemporaryDirectory() as _wtd:
        with io.open(os.path.join(_wtd, "w.py"), "w", encoding="utf-8") as _fh:
            _fh.write("import os\n"
                      "print('C=' + os.environ.get('COLUMNS', 'unset'))\n")
        _saved_cols = os.environ.get("COLUMNS")
        os.environ["COLUMNS"] = "200"
        try:
            _rc_l, _leak = _run_safe_example(_wtd, "w.py", [])
            _rc_p, _pin = _run_safe_example(
                _wtd, "w.py", [], env_extra={"COLUMNS": "80"})
        finally:
            if _saved_cols is None:
                os.environ.pop("COLUMNS", None)
            else:
                os.environ["COLUMNS"] = _saved_cols
    # 反例：不钉 env 时调用方的 COLUMNS **真的会漏**进子进程（差异是实的）
    expect("R64 反例：不钉 env 时子进程继承了调用方的 COLUMNS（漏是真的）",
           b"C=200" in _leak, True)
    # 正例：钉了 env_extra 之后子进程只看得到钉死值 ⇒ 判据「钉死没生效」为 False。
    # 注意方向：expect 的第二个参数是**判据的检测结果**，不是「我的断言成立」
    # —— 首版写成 `b"C=80" in _pin`，于是它报「抓到」而期望「放行」，自证当场变红。
    expect("R64 正例：钉 env_extra 后子进程看到的是钉死值",
           b"C=80" not in _pin, False)

    # ---- C'7：护栏退出码契约（真实仓库核对已覆盖；再补一条纯函数反例） ----
    import tempfile as _tf
    with _tf.TemporaryDirectory() as gtd:
        gdir = os.path.join(gtd, "tools")
        os.makedirs(gdir)
        # 好样本：登记 {0,1,2}，源码有依据，帮助声明齐全
        with io.open(os.path.join(gdir, "check_ok.py"), "w", encoding="utf-8") as fh:
            fh.write('"""x\n\n退出码：\n    0 = a\n    1 = b\n    2 = c\n"""\n'
                     "import sys\n"
                     "def main():\n    return 0\n"
                     "sys.exit(main())\n")
        # 坏样本：帮助声明 {0,1,2} 但源码里根本没有 return 1/2 的依据
        with io.open(os.path.join(gdir, "check_bad.py"), "w", encoding="utf-8") as fh:
            fh.write('"""x\n\n退出码：\n    0 = a\n    1 = b\n    2 = c\n"""\n'
                     "import sys\n"
                     "def main():\n    return 0\n"
                     "sys.exit(main())\n")
        # 用临时登记表核对（不改动全局 GUARD_CONTRACT）
        saved = dict(GUARD_CONTRACT)
        saved_scripts = GUARD_SCRIPTS
        try:
            GUARD_CONTRACT.clear()
            GUARD_CONTRACT.update({
                "tools/check_ok.py": {0: "a", 1: "b", 2: "c"},
                "tools/check_bad.py": {0: "a", 1: "b", 2: "c"},
            })
            globals()["GUARD_SCRIPTS"] = tuple(sorted(GUARD_CONTRACT))
            gb = []
            audit_guards(gtd, on_problem_collector(gb))
            # check_bad 缺 1/2 的依据 → 一定有问题；check_ok 也有同样问题（缺 1/2），
            # 所以这里断言的是「判据确实能对'缺依据'报问题」，而不是只报 0 个。
            expect("C'7 护栏缺退出码依据（抓到）",
                   any("check_bad.py" in x and "找不到依据" in x for x in gb), True)
            # R63/G0b：磁盘上**存在却没登记**的护栏也必须被抓到
            with io.open(os.path.join(gdir, "check_orphan.py"), "w",
                         encoding="utf-8") as fh:
                fh.write('"""x\n\n退出码：\n    0 = a\n"""\n'
                         "import sys\n"
                         "def main():\n    return 0\n"
                         "sys.exit(main())\n")
            gb2 = []
            audit_guards(gtd, on_problem_collector(gb2))
            expect("R63 G0b 存在却未登记的护栏（抓到）",
                   any("check_orphan.py" in x and "没有登记它" in x
                       for x in gb2), True)
        finally:
            GUARD_CONTRACT.clear()
            GUARD_CONTRACT.update(saved)
            globals()["GUARD_SCRIPTS"] = saved_scripts

    # ---- H1（R70）：描述文本 ⇄ 签名（纯函数，不读文件、不起进程） ----
    _h1_c = {"tools/check_x.py": {0: "契约 X1–X3 全部通过", 1: "有违规"}}
    expect("H1 好样本：rc=0 描述逐字含签名（放行）",
           bool(guard_signature_problems(_h1_c, {"tools/check_x.py": "X1–X3"})),
           False)
    expect("H1 坏样本：rc=0 描述里的签名陈旧（写着 X1–X2）（抓到）",
           bool(guard_signature_problems(
               {"tools/check_x.py": {0: "契约 X1–X2 全部通过"}},
               {"tools/check_x.py": "X1–X3"})), True)
    expect("H1 坏样本：护栏没有可读的 ROW_SIGNATURE（抓到）",
           bool(guard_signature_problems(
               {"tools/check_y.py": {0: "全部通过"}},
               {"tools/check_y.py": None})), True)
    expect("H1 好样本：runner（check_all.py）豁免，不要求签名（放行）",
           bool(guard_signature_problems(
               {"tools/check_all.py": {0: "全部通过"}},
               {"tools/check_all.py": None})), False)

    # ---- H2（R72）：签名 ⇄ **实际发出**的判据前缀（纯函数，不读文件、不起进程） ----
    # ⚠ 合成用例**必须**自带 exempt（`{}` 或本用例自己的登记表）：
    #   `exempt=None` 会回落到真实仓库的 `SIGNATURE_CENSUS_EXEMPT`，那几条
    #   登记在合成 contract 里全成了「陈旧登记」，于是 `bool(probs)` **恒为真**。
    #   后果有两层：好样本被误判红（看得见）；坏样本的裸 `bool(...)` 变成恒真
    #   —— 把它真正要检的那条腿删掉照样「抓到」，**空转**（看不见）。R72 首版
    #   两个都中了。所以下面：合成调用一律显式 exempt，坏样本一律断言具体问题串。
    _h2_c = {"tools/check_x.py": {0: "契约 X1–X3 全部通过"}}
    expect("H2a 坏样本：源码发了 X4 而签名只到 X1–X3（抓到）",
           any(x.startswith("H2a") for x in signature_census_problems(
               _h2_c, {"tools/check_x.py": "X1–X3"},
               {"tools/check_x.py": 'p = ["X4 隐形判据"]'})), True)
    expect("H2b 坏样本：签名声明到 X3 但源码发不出 X3（抓到）",
           any(x.startswith("H2b") for x in signature_census_problems(
               _h2_c, {"tools/check_x.py": "X1–X3"},
               {"tools/check_x.py": 'p = ["X1 a", "X2 b"]'})), True)
    expect("H2 好样本：声明与实发一致，辅助前缀（X0/X1b）不参与 A（放行）",
           bool(signature_census_problems(
               _h2_c, {"tools/check_x.py": "X1–X3"},
               {"tools/check_x.py":
                'p = ["X0 缺输入", "X1 a", "X1b 子判据", "X2 b", "X3 c"]'},
               exempt={})), False)
    expect("H2 坏样本：读不到源码（缺输入被抓）",
           any("读不到源码" in x for x in signature_census_problems(
               _h2_c, {"tools/check_x.py": "X1–X3"},
               {"tools/check_x.py": None}, exempt={})), True)
    expect("H2c 坏样本：陈旧豁免（登记项现在已可展开）",
           any(x.startswith("H2c") for x in signature_census_problems(
               _h2_c, {"tools/check_x.py": "X1–X3"},
               {"tools/check_x.py": 'p = ["X1 a", "X2 b", "X3 c"]'},
               exempt={"tools/check_x.py": "看起来不像 Xn 族其实早就是了"})), True)
    expect("H2 坏样本：非 Xn 族签名却没登记豁免（抓到）",
           any("不是可展开的 Xn 族" in x for x in signature_census_problems(
               {"tools/check_z.py": {0: "全部通过"}},
               {"tools/check_z.py": "NO_SUCH_THING"},
               {"tools/check_z.py": "x = 1"}, exempt={})), True)
    expect("H2 好样本：非 Xn 族签名**已登记**豁免（放行）",
           bool(signature_census_problems(
               {"tools/check_z.py": {0: "全部通过"}},
               {"tools/check_z.py": "NO_SUCH_THING"},
               {"tools/check_z.py": "x = 1"},
               exempt={"tools/check_z.py":
                       "签名是属性名 NO_SUCH_THING，不是 Xn 族，登记免检"})), False)
    expect("H2c 坏样本：登记了但理由少于 8 字符（抓到）",
           any("理由少于 8 字符" in x for x in signature_census_problems(
               {"tools/check_z.py": {0: "全部通过"}},
               {"tools/check_z.py": "NO_SUCH_THING"},
               {"tools/check_z.py": "x = 1"},
               exempt={"tools/check_z.py": "短"})), True)
    expect("H2d 坏样本：树里写「契约 X1..X2」而签名是 X1–X3（抓到）",
           any(x.startswith("H2d") for x in ascii_tree_signature_problems(
               "  ├─▶ check_x.py   契约 X1..X2 + 两向自证",
               {"tools/check_x.py": "X1–X3"})), True)
    expect("H2d 好样本：树与签名一致（放行）",
           bool(ascii_tree_signature_problems(
               "  ├─▶ check_x.py   契约 X1..X3 + 两向自证",
               {"tools/check_x.py": "X1–X3"})), False)
    expect("H2e 坏样本：树**漏写**了一道登记在册的门（抓到）",
           any(x.startswith("H2e") for x in ascii_tree_signature_problems(
               "  ├─▶ check_x.py   契约 X1..X3 + 两向自证",
               {"tools/check_x.py": "X1–X3",
                "tools/check_y.py": "Y1–Y2"})), True)
    expect("H2e 坏样本：树里列了**不存在**的门（陈旧行，抓到）",
           any(x.startswith("H2e") and "check_gone.py" in x
               for x in ascii_tree_signature_problems(
                   "  ├─▶ check_x.py   契约 X1..X3 + 两向自证\n"
                   "  └─▶ check_gone.py  已删除的门",
                   {"tools/check_x.py": "X1–X3"})), True)
    expect("H2e 好样本：树列全了（runner 是树根，不算行）（放行）",
           bool(ascii_tree_signature_problems(
               "  ├─▶ check_x.py   契约 X1..X3 + 两向自证",
               {"tools/check_x.py": "X1–X3",
                "tools/check_all.py": None})), False)

    # ---- R39（C''9）：ci-examples 退出码契约（纯函数 + 临时文件，不起进程） ----
    with _tf.TemporaryDirectory() as ctd:
        cdir = os.path.join(ctd, "ci-examples")
        os.makedirs(cdir)
        # 好样本：Python 侧有依据 + 帮助声明齐全；shell 侧 `exit N` 齐全
        with io.open(os.path.join(cdir, "ok.py"), "w", encoding="utf-8") as fh:
            fh.write('"""x\n\n退出码：0 = a；1 = b\n"""\n'
                     "def main():\n    return 0\n"
                     "def main2():\n    return 1\n")
        with io.open(os.path.join(cdir, "ok.sh"), "w", encoding="utf-8") as fh:
            fh.write("#!/bin/sh\ncd /x || exit 1\nexit 0\n")
        # 坏样本：帮助声明 {0,1,2}，源码只 return 0（缺 1/2 依据）；
        # 且 shell 里出现 `exit 7` 却没登记
        with io.open(os.path.join(cdir, "bad.py"), "w", encoding="utf-8") as fh:
            fh.write('"""x\n\n退出码：0 = a；1 = b；2 = c\n"""\n'
                     "def main():\n    return 0\n")
        with io.open(os.path.join(cdir, "bad.sh"), "w", encoding="utf-8") as fh:
            fh.write("#!/bin/sh\nexit 0\nexit 7\n")

        saved_py = dict(CI_PY_EXIT_CONTRACT)
        saved_sh = dict(CI_SH_EXIT_CONTRACT)
        saved_nz = dict(CI_RELIES_ON_NONZERO)
        try:
            CI_PY_EXIT_CONTRACT.clear()
            CI_PY_EXIT_CONTRACT.update({
                "ci-examples/ok.py": {0: "a", 1: "b"},
                "ci-examples/bad.py": {0: "a", 1: "b", 2: "c"},
            })
            CI_SH_EXIT_CONTRACT.clear()
            CI_SH_EXIT_CONTRACT.update({
                "ci-examples/ok.sh": {0: "a", 1: "b"},
                "ci-examples/bad.sh": {0: "a"},
            })
            CI_RELIES_ON_NONZERO.clear()
            cb = []
            audit_ci_examples(ctd, on_problem_collector(cb), {0, 1, 2})
            expect("C''9 坏样本：Python 侧缺依据（抓到）",
                   any("bad.py" in x and "找不到依据" in x for x in cb), True)
            expect("C''9 坏样本：shell 侧未登记的 `exit 7`（抓到）",
                   any("bad.sh" in x and "没登记" in x for x in cb), True)
            expect("C''9 好样本：登记齐全不得误伤",
                   any("ok.py" in x or "ok.sh" in x for x in cb), False)

            # 前提失效：matlabc 退出契约里没有非零码 → 「非零退出」这句话就是谎言
            CI_RELIES_ON_NONZERO.clear()
            CI_RELIES_ON_NONZERO.update({"ci-examples/ok.py": "非零退出"})
            with io.open(os.path.join(cdir, "ok.py"), "a", encoding="utf-8") as fh:
                fh.write("# 门禁 FAIL 会非零退出\n")
            cb2 = []
            audit_ci_examples(ctd, on_problem_collector(cb2), {0})
            expect("C''9 坏样本：模板断言非零退出但 matlabc 只有 0（抓到）",
                   any("没有任何非零码" in x for x in cb2), True)
            cb3 = []
            audit_ci_examples(ctd, on_problem_collector(cb3), {0, 1})
            expect("C''9 好样本：matlabc 有非零码则放行",
                   any("没有任何非零码" in x for x in cb3), False)
            # 陈旧登记：模板里已经没有那句话了
            CI_RELIES_ON_NONZERO.clear()
            CI_RELIES_ON_NONZERO.update({"ci-examples/bad.py": "非零退出"})
            cb4 = []
            audit_ci_examples(ctd, on_problem_collector(cb4), {0, 1})
            expect("C''9 坏样本：模板已改口而登记未更新（抓到）",
                   any("已经没有这句话" in x for x in cb4), True)
        finally:
            CI_PY_EXIT_CONTRACT.clear()
            CI_PY_EXIT_CONTRACT.update(saved_py)
            CI_SH_EXIT_CONTRACT.clear()
            CI_SH_EXIT_CONTRACT.update(saved_sh)
            CI_RELIES_ON_NONZERO.clear()
            CI_RELIES_ON_NONZERO.update(saved_nz)

    # ---- R41：散文里的数字（纯函数，不起进程、不读文件） ----
    expect("R41 坏样本：写 7 而实际 9（抓到）",
           bool(doc_number_problems("一次跑完 7 道登记制护栏", 9)), True)
    expect("R41 坏样本：英文 8 gates 而实际 9（抓到）",
           bool(doc_number_problems("# what each of the 8 gates stops", 9)), True)
    expect("R41 好样本：数字正确（放行）",
           bool(doc_number_problems("一次跑完 9 道登记制护栏", 9)), False)
    # 左边界：`3.6.5 gate` / `P203 gate` 必须**不**被当成宣称
    expect("R41 好样本：3.6.5 gate 不是宣称（放行）",
           bool(doc_number_problems("feeds sources to its own 3.6.5 gate", 9)), False)
    expect("R41 好样本：P203 gate 不是宣称（放行）",
           bool(doc_number_problems("the P203 gate writes SARIF", 9)), False)

    # ---- R42：历史引用的行内豁免标记（纯函数） ----
    # 场景就是 R41 上线后立刻发生的真实情况：解释该规则的散文里引用了旧值。
    _hist = ("4. 散文里的数字也是宣称。旧帮助曾写 7 道护栏。"
             "<!-- guard-count:historical R41 举例引用旧值 -->")
    expect("R42 好样本：带理由的历史引用被豁免（放行）",
           bool(doc_number_problems(_hist, 9)), False)
    expect("R42 好样本：豁免不算作陈旧标记（放行）",
           bool(num_exempt_problems(_hist, 9)), False)
    expect("R42 坏样本：同一行**不带**标记就必须抓到",
           bool(doc_number_problems(_hist.split("<!--")[0], 9)), True)
    # 反向约束一：理由太短 → 抓（否则一个字符就能永久关掉一行）
    expect("R42 坏样本：豁免理由只有 1 个字符（抓到）",
           any("N4" in x for x in num_exempt_problems(
               "旧帮助曾写 7 道护栏 <!-- guard-count:historical x -->", 9)), True)
    expect("R42 好样本：理由正好达到下限（放行）",
           bool(num_exempt_problems(
               "旧帮助曾写 7 道护栏 <!-- guard-count:historical 01234567 -->", 9)),
           False)
    # 反向约束二：陈旧标记 → 抓（那一行本来就不违规）
    # ⚠ 样本的理由必须**达到长度下限**，否则会先触发 N4、N3 根本没机会跑
    #   —— 首版样本写的是「历史引用」（4 字符），自证立刻把它抓了出来。
    _r = "R42 举例引用旧值"
    expect("R42 坏样本：标记挂在一行没有数字的话上（陈旧，抓到）",
           any("N3" in x for x in num_exempt_problems(
               "这段没有数字 <!-- guard-count:historical " + _r + " -->", 9)),
           True)
    expect("R42 坏样本：标记挂在数字本来就对的行上（陈旧，抓到）",
           any("N3" in x for x in num_exempt_problems(
               "一次跑完 9 道护栏 <!-- guard-count:historical " + _r + " -->",
               9)), True)
    # 豁免标记必须**同行**生效：上一行的标记救不了下一行的错数字
    # （这里也必须用合格长度的理由，否则测到的是 N4 而不是"同行"语义）
    expect("R42 坏样本：标记在上一行，下一行的错数字照样抓到",
           bool(doc_number_problems(
               "<!-- guard-count:historical " + _r + " -->\n旧帮助曾写 7 道护栏",
               9)), True)

    # ---- R249：H3 两向（纯函数，不碰仓库里的 matlabc.py）--------------
    expect("R249 H3 好样本：短 docstring（正文已搬走）放行",
           help_body_leaked('"""分析器（正文在 matlabc_help.py）。"""'), False)
    expect("R249 H3 坏样本：正文回到模块 docstring 立刻抓到",
           help_body_leaked('"""分析器\n诚实的边界\n  * 一些 bullet\n"""'), True)
    expect("R249 H3 坏样本：语法坏掉时不冒充「已泄漏」",
           help_body_leaked("def broken(:\n"), False)

    # ---- R253：H4 两向（纯函数，不碰仓库）------------------------------
    # `expect(tag, detected, want_problem)` 的第三个参数是「**该不该**被判为
    # 问题」。所以这里统一传 `not matched`，语义才是「匹配失败 = 问题」。
    for _tag, _ht, _rd, _want in (
            ("完全一致", "a\nb\nc", "usage\n\na\nb\nc\n", False),
            # **复现那次假红**：argparse 插了空行，正文一行不少。
            ("输出里插了空行也算匹配", "a\nb\nc", "usage\n\na\n\nb\n\nc", False),
            ("少了一行", "a\nb\nc", "usage\na\n\nc", True)):
        _ok4, _lost4 = help_text_matches(_ht, _rd)
        expect("R253 H4：%s" % _tag, not _ok4, _want)
    # 并且要能说出缺的是哪一行，否则报错等于没说。
    expect("R253 H4：缺失行识别为 'b'",
           help_text_matches("a\nb\nc", "usage\na\n\nc")[1] != "b", False)

    # ---- R51：诚实的边界逐字契约（纯函数；真实正文既作正例、又作登记对象） ----
    _bd = _docstring(os.path.join(repo_root(), "matlabc.py"))[1]
    expect("R51 好样本：真实帮助正文与登记表互为对手方（放行）",
           bool(boundary_verdict(_bd, BOUNDARY_CLAIMS)[0]), False)
    expect("R51 坏样本：动态库那条被抹掉 `ltrace`（B3 抓到）",
           any(x.startswith("B3") for x in
               boundary_verdict(_bd.replace("ltrace", "LTRACE"),
                                BOUNDARY_CLAIMS)[0]), True)
    expect("R51 坏样本：小节里多出一条未登记的边界（B1 抓到）",
           any(x.startswith("B1") for x in boundary_verdict(
               _bd.replace("  * GPU：CUDA", "  * 新边界：不做\n  * GPU：CUDA", 1),
               BOUNDARY_CLAIMS)[0]), True)
    expect("R51 坏样本：登记了一条已不存在的边界（B2 抓到）",
           any(x.startswith("B2") for x in boundary_verdict(
               _bd, tuple(BOUNDARY_CLAIMS) + (
                   {"head": "早已删除的边界：", "help_must": (),
                    "reason": "用来测陈旧登记必须被抓出来"},))[0]), True)
    expect("R51 坏样本：理由只有 1 个字符（B4 抓到）",
           any(x.startswith("B4") for x in boundary_verdict(
               _bd, tuple({"head": c["head"], "help_must": c["help_must"],
                           "reason": "短"} for c in BOUNDARY_CLAIMS))[0]), True)
    expect("R51 坏样本：帮助里没有「诚实的边界」小节（B0 抓到）",
           any(x.startswith("B0") for x in
               boundary_verdict("# 没有这一节\n", BOUNDARY_CLAIMS)[0]), True)

    # ---- H3（R73）O1-O4：族级所有权 ----
    # 合成样本刻意不用真实门名；O1/O2 一律显式 registry={}，避免回落到真实登记表
    # （R72 的 exempt=None 就是摔在这里：回落让好样本变红、坏样本变空转）。
    def _fo(contract, sigs, extras, narrows, registry=None,
            rename_plan=None, max_reg=None):
        return family_ownership_problems(contract, sigs, extras, narrows,
                                         registry=registry,
                                         rename_plan=rename_plan, max_reg=max_reg)

    _cx = {"tools/check_x.py": {0: "全部通过"}}
    _sig_x = {"tools/check_x.py": "X1–X3"}
    _ex_none = {"tools/check_x.py": ""}
    # O1 正例：签名覆盖实发
    expect("O1 正例：签名 X1–X3 覆盖实发 X1/X2",
           any(x.startswith("O1") for x in _fo(
               _cx, _sig_x, _ex_none,
               {"tools/check_x.py": {"X1", "X2"}}, registry={})), False)
    # O1 反例：发了 Y1 却越出签名族
    expect("O1 反例：实发 Y1 越出签名族（隐形判据）",
           any(x.startswith("O1") for x in _fo(
               _cx, _sig_x, _ex_none,
               {"tools/check_x.py": {"X1", "Y1"}}, registry={})), True)
    # O1 正例：越出的 Y1 已用 ROW_EXTRA 声明
    expect("O1 正例：越出的 Y1 已用 ROW_EXTRA 声明 ⇒ 放行",
           any(x.startswith("O1") for x in _fo(
               _cx, _sig_x, {"tools/check_x.py": "Y1"},
               {"tools/check_x.py": {"X1", "Y1"}}, registry={})), False)
    # O2 反例：ROW_EXTRA 声明了 Y1 却没发
    expect("O2 反例：ROW_EXTRA 的 Y1 发不出（幽灵扩展）",
           any(x.startswith("O2") for x in _fo(
               _cx, _sig_x, {"tools/check_x.py": "Y1"},
               {"tools/check_x.py": {"X1"}}, registry={})), True)
    # O2 正例：ROW_EXTRA 的 Y1 真的发了
    expect("O2 正例：ROW_EXTRA 的 Y1 真的发了 ⇒ 放行",
           any(x.startswith("O2") for x in _fo(
               _cx, _sig_x, {"tools/check_x.py": "Y1"},
               {"tools/check_x.py": {"X1", "Y1"}}, registry={})), False)
    # O3 反例：同一个前缀两个主人、未登记
    _cxy = {"tools/check_x.py": {0: "a"}, "tools/check_y.py": {0: "b"}}
    _sig_xy = {"tools/check_x.py": "Z1", "tools/check_y.py": "Z1"}
    _nar_xy = {"tools/check_x.py": {"Z1"}, "tools/check_y.py": {"Z1"}}
    expect("O3 反例：前缀 Z1 有两个主人却没登记 ⇒ 有歧义",
           any(x.startswith("O3") for x in _fo(
               _cxy, _sig_xy, {"tools/check_x.py": "", "tools/check_y.py": ""},
               _nar_xy, registry={})), True)
    # O3 正例：同上的冲突已登记 ⇒ 放行
    expect("O3 正例：同上的冲突已登记 ⇒ 放行",
           any(x.startswith("O3") for x in _fo(
               _cxy, _sig_xy, {"tools/check_x.py": "", "tools/check_y.py": ""},
               _nar_xy, registry={"Z1": "两个门各有一条含义不同的 Z1，登记说明"})),
           False)
    # O4 反例之一：理由过短
    expect("O4 反例：共享登记的理由只有 2 字符",
           any(x.startswith("O4") for x in _fo(
               _cxy, _sig_xy, {"tools/check_x.py": "", "tools/check_y.py": ""},
               _nar_xy, registry={"Z1": "短"})), True)
    # O4 反例之二：陈旧登记（没有人声明这个前缀）
    expect("O4 反例：登记的前缀 Q9 没有人声明（陈旧）",
           any(x.startswith("O4") for x in _fo(
               _cx, _sig_x, _ex_none,
               {"tools/check_x.py": {"X1"}},
               registry={"Q9": "这条冲突早就没了，登记该删掉"})), True)
    # O4 反例之三：陈旧登记（冲突没了，只剩一个主人）
    expect("O4 反例：登记的前缀 Z1 现在只剩一个主人（陈旧）",
           any(x.startswith("O4") for x in _fo(
               _cx, {"tools/check_x.py": "Z1"}, _ex_none,
               {"tools/check_x.py": {"Z1"}},
               registry={"Z1": "这条冲突早就没了，登记该删掉"})), True)
    # 口径两向（写死 NARROW 的边界）：
    expect("口径：裸字面量（赋值）不算判据",
           narrow_judgement_prefixes('v = "X7 not in a call"') != set(), False)
    expect("口径：docstring 里的判据字样不算",
           narrow_judgement_prefixes(
               'def f():\n    """X7 doc"""\n    pass\n') != set(), False)
    expect("口径：三种报告调用的实参都算（含嵌套）",
           narrow_judgement_prefixes(
               'print("X7 a")\nb.append("X8 b")\n'
               'on_problem("X9 %s" % v)\n') != {"X7", "X8", "X9"}, False)

    # ---- R74（O5-O7）：债务去向与棘轮 ----
    # 合成样本刻意不用真实门名；一律显式传 registry/rename_plan/max_reg，
    # 免得回落到真实表（R72 的 exempt=None 就是摔在这里）。
    _reg1 = {"Z1": "两个门各有一条含义不同的 Z1，登记说明写在这里"}
    _plan1 = {"Z1": (("tools/check_y.py", "Q"),)}
    _cx2 = {"tools/check_x.py": {0: "a"}, "tools/check_y.py": {0: "b"}}
    _sig_z = {"tools/check_x.py": "Z1", "tools/check_y.py": "Z1"}
    _ex2 = {"tools/check_x.py": "", "tools/check_y.py": ""}
    _nar2 = {"tools/check_x.py": {"Z1"}, "tools/check_y.py": {"Z1"}}
    expect("O5 正例：登记与去向一一对应 ⇒ 放行",
           any(x.startswith("O5") for x in _fo(
               _cx2, _sig_z, _ex2, _nar2,
               registry=_reg1, rename_plan=_plan1, max_reg=1)), False)
    expect("O5 反例：登记了却没有「去向」",
           any(x.startswith("O5") for x in _fo(
               _cx2, _sig_z, _ex2, _nar2,
               registry=_reg1, rename_plan={}, max_reg=1)), True)
    expect("O5 反例：去向表里有一条不在登记表里（幽灵去向）",
           any(x.startswith("O5") for x in _fo(
               _cx2, _sig_z, _ex2, _nar2,
               registry={}, rename_plan=_plan1, max_reg=0)), True)
    expect("O6 反例：去向指名的门并不是这个前缀的主人（幽灵主人）",
           any(x.startswith("O6") for x in _fo(
               _cx2, _sig_z, _ex2, _nar2,
               registry=_reg1,
               rename_plan={"Z1": (("tools/check_nope.py", "Q"),)},
               max_reg=1)), True)
    expect("O6 反例：目标族与原来的族相同（假装搬家）",
           any(x.startswith("O6") for x in _fo(
               _cx2, _sig_z, _ex2, _nar2,
               registry=_reg1,
               rename_plan={"Z1": (("tools/check_y.py", "Z"),)},
               max_reg=1)), True)
    expect("O6 反例：目标族 Q 已经被第三道门占用",
           any(x.startswith("O6") for x in _fo(
               {"tools/check_x.py": {0: "a"}, "tools/check_y.py": {0: "b"},
                "tools/check_q.py": {0: "c"}},
               {"tools/check_x.py": "Z1", "tools/check_y.py": "Z1",
                "tools/check_q.py": "Q1"},
               {"tools/check_x.py": "", "tools/check_y.py": "",
                "tools/check_q.py": ""},
               {"tools/check_x.py": {"Z1"}, "tools/check_y.py": {"Z1"},
                "tools/check_q.py": {"Q1"}},
               registry=_reg1, rename_plan=_plan1, max_reg=1)), True)
    expect("O6 反例：三个主人只指名一个改名方（付清后仍剩两个）",
           any(x.startswith("O6") for x in _fo(
               {"tools/check_x.py": {0: "a"}, "tools/check_y.py": {0: "b"},
                "tools/check_w.py": {0: "c"}},
               {"tools/check_x.py": "Z1", "tools/check_y.py": "Z1",
                "tools/check_w.py": "Z1"},
               {"tools/check_x.py": "", "tools/check_y.py": "",
                "tools/check_w.py": ""},
               {"tools/check_x.py": {"Z1"}, "tools/check_y.py": {"Z1"},
                "tools/check_w.py": {"Z1"}},
               registry=_reg1, rename_plan=_plan1, max_reg=1)), True)
    expect("O7 反例：登记条数 1 超过棘轮上限 0",
           any(x.startswith("O7") for x in _fo(
               _cx2, _sig_z, _ex2, _nar2,
               registry=_reg1, rename_plan=_plan1, max_reg=0)), True)
    expect("O7 反例：棘轮上限 18 超过 R73 冻结值 17",
           any(x.startswith("O7") for x in _fo(
               _cx2, _sig_z, _ex2, _nar2,
               registry=_reg1, rename_plan=_plan1, max_reg=18)), True)
    # ---- 真实仓库整体核对 ----
    root = repo_root()
    probs = []
    cache = {}
    n = audit(root, on_problem_collector(probs), cache=cache)
    ng = audit_guards(root, on_problem_collector(probs))
    nc = audit_ci_examples(root, on_problem_collector(probs),
                           set(CONTRACT.get("matlabc.py", {}).get("codes", {})))
    nd, n_ex = audit_doc_numbers(root, on_problem_collector(probs))
    nb, nbd = audit_boundary(root, on_problem_collector(probs))
    print("  真实仓库：核对 %d 个入口脚本 + %d 个 check_*.py（含本脚本） + %d 个 CI 模板/示例"
          " + %d 份文档数字（其中 %d 处为显式豁免的历史引用）+ %d 条边界承诺"
          "（%d 份文档同源核对），发现 %d 项不一致"
          % (n, ng, nc, nd, n_ex, nb, nbd, len(probs)))
    for p in probs[:12]:
        print("      " + p)
    if len(probs) > 12:
        print("      ...（还有 %d 项）" % (len(probs) - 12))
    if probs:
        fails.append("真实仓库")
        bad += 1
    else:
        good += 1

    # `--fix-counts` 的反例/正例（R1572）：在临时根写「99 gates」→ 刷成真实门数，其它行不动
    import shutil as _shutil
    import tempfile as _tempfile
    _tmp = _tempfile.mkdtemp(prefix="hc_fix_")
    try:
        _rd = os.path.join(_tmp, "README.md")
        io.open(_rd, "w", encoding="utf-8", newline="").write("99 gates\nkeep me\n")
        _fix_doc_counts(_tmp)
        _got = io.open(_rd, encoding="utf-8", newline="").read()
        expect("--fix-counts 刷成真实门数",
               ("%d gates" % real_guard_count()) not in _got, False)
        expect("--fix-counts 不破坏其它行", "keep me" not in _got, False)
        # R1578：`--fix` = toc 步骤 + 刷门数；用假 runner 验证两步都发生（不碰真仓库）
        _calls = []

        def _fake_run(argv, **kw):
            _calls.append(list(argv))

        _rd2 = os.path.join(_tmp, "README.md")
        io.open(_rd2, "w", encoding="utf-8", newline="").write("99 gates\n")
        _fix_all(_tmp, _run=_fake_run)
        _got2 = io.open(_rd2, encoding="utf-8", newline="").read()
        expect("--fix 先调 check_doc_flags.py --toc",
               not (_calls and "check_doc_flags.py" in " ".join(_calls[0])
                    and "--toc" in _calls[0]),
               False)
        expect("--fix 顺带刷门数",
               ("%d gates" % real_guard_count()) not in _got2, False)
    finally:
        _shutil.rmtree(_tmp, ignore_errors=True)

    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    if fails:
        print("SELFTEST FAILED: %s" % fails)
        return 1
    print("SELFTEST PASSED")
    return 0


def _list_prefixes(root):
    """打印「判据前缀 → 主人」。**加新门前先跑一次**，别再撞。

    R182/R188 连着两次撞前缀：`L1` 撞 `check_legal_parity`、
    `T1` 撞 `check_baseline`。门会告诉你冲突，但那是**写完才发现**。
    这里把「当前占用」提前摆出来。
    """
    import re as _re
    tdir = os.path.join(root, "tools")
    rows = []
    for name in sorted(os.listdir(tdir)):
        if not (name.startswith("check_") and name.endswith(".py")):
            continue
        p = os.path.join(tdir, name)
        try:
            with io.open(p, "r", encoding="utf-8") as fh:
                text = fh.read()
        except (IOError, OSError):
            continue
        m = _re.search(r'^ROW_SIGNATURE\s*=\s*"([^"]+)"', text, _re.M)
        if m:
            rows.append((m.group(1), name))
    if not rows:
        print("check_help_contract: 没有任何门声明 ROW_SIGNATURE（缺输入 → 红）")
        return 2
    w = max(len(s) for s, _ in rows)
    for sig, name in rows:
        print("  %-*s  %s" % (w, sig, name))
    print("\n%d 个门声明了前缀；加新门前先在这里查一遍，"
          "撞了就走 PREFIX_OWNERSHIP_* 或换字母。" % len(rows))
    return 0


def _fix_all(root, _run=None):
    """`--fix`：先把文档目录刷到最新（check_doc_flags --toc），再刷门数（R1578）。

    `_run` 仅供 selftest 注入假 runner（避免在自证里真改仓库）。
    """
    import subprocess
    run = _run or subprocess.run
    run([sys.executable, os.path.join(root, "tools", "check_doc_flags.py"),
         "--toc"], stdin=subprocess.DEVNULL)
    return _fix_doc_counts(root)


def _fix_doc_counts(root):
    """把当前态文档里的「N 道…护栏 / N gates / （N 道，」等 N 刷成真实门数。

    R1571：每加一道门，这个数字散在 5 份文件里（README/CN/matlabc_help/CONTRIBUTING/matlabc.py），
    以前靠 N1 报红后手改；这里按 N1 同一组正则原地替换 —— 判据不变，只是给它一个修的手。
    """
    want = real_guard_count()
    changed_total = 0
    for rel, _min_claims in DOC_NUMBER_CLAIM_FILES:
        path = os.path.join(root, rel)
        if not os.path.exists(path):
            continue
        with io.open(path, "r", encoding="utf-8", newline="") as fh:
            text = fh.read()
        nl = "\r\n" if "\r\n" in text else "\n"
        lines = text.replace("\r\n", "\n").split("\n")
        n_here = 0
        for idx, ln in enumerate(lines):
            if NUM_EXEMPT_RE.search(ln):
                continue
            cur = ln
            for pat in GUARD_COUNT_PATTERNS:
                def _cb(m, _want=str(want)):
                    if m.group(1) == _want:
                        return m.group(0)
                    return (m.group(0)[:m.start(1) - m.start(0)]
                            + _want
                            + m.group(0)[m.end(1) - m.start(0):])
                cur2 = pat.sub(_cb, cur)
                if cur2 != cur:
                    n_here += 1
                    cur = cur2
            lines[idx] = cur
        if n_here:
            with io.open(path, "w", encoding="utf-8", newline="") as fh:
                fh.write(nl.join(lines))
            print("  %s：刷新 %d 处 -> 门数 %d" % (rel, n_here, want))
            changed_total += n_here
    if not changed_total:
        print("check_help_contract: 文档门数已与真实门数一致（%d）" % want)
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--list-prefixes", dest="list_prefixes",
                    action="store_true",
                    help="打印「判据前缀 -> 主人」，加新门前先查")
    ap.add_argument("--fix-counts", dest="fix_counts", action="store_true",
                    help="把当前态文档「N 道…护栏 / N gates」里的 N 刷成真实门数（R1571）")
    ap.add_argument("--fix", dest="fix", action="store_true",
                    help="一次做完「刷文档目录（check_doc_flags --toc）+ 刷门数」（R1574）")
    args = ap.parse_args(argv)
    if args.selftest:
        return _selftest()
    if args.list_prefixes:
        return _list_prefixes(repo_root())
    if args.fix_counts:
        return _fix_doc_counts(repo_root())
    if args.fix:
        return _fix_all(repo_root())

    root = repo_root()
    if not os.path.isdir(os.path.join(root, "tools")):
        print("check_help_contract: 找不到 tools/（缺输入 → 红）")
        return 2
    # **增量**：这道门最慢（起 6 个入口子进程，实测 4~5s），而它读的东西
    # 完全由磁盘内容决定 —— 指纹没变就没有理由重跑。
    # 覆盖范围要够宽：入口脚本、tools 下的门、文档（`--help` 体积与措辞都在里面）。
    _fp, _nfiles = gate_cache.fingerprint(root, list(READS), __file__)
    _hit = gate_cache.load_hit(root, "help_contract", _fp)
    if _hit and gate_cache.has_line(_hit, ROW_SIGNATURE):
        # **命中要逐字重放那一行**（R1351）：下游有 13 条用例在解析它
        # （"49 个 check_*.py"、"5 份文档"…）。早先命中时改打一句简版，
        # 于是"单跑绿、进套件红"——缓存不该改变**可见结论**的形状。
        _line = (_hit.get("info") or {}).get("line")
        if _line:
            print(_line)
        else:
            print("check_help_contract: OK（%d 个入口脚本 / %d 道门；旧缓存无原句）"
                  % ((_hit.get("info") or {}).get("entries", 0),
                     (_hit.get("info") or {}).get("guards", 0)))
        print("  [增量] %d 个文件未改动，复用 %s 的结论" % (_nfiles, _hit.get("at") or "?"))
        return 0

    probs = []
    n = audit(root, on_problem_collector(probs), cache={})
    ng = audit_guards(root, on_problem_collector(probs))
    nc = audit_ci_examples(root, on_problem_collector(probs),
                           set(CONTRACT.get("matlabc.py", {}).get("codes", {})))
    nd, n_ex = audit_doc_numbers(root, on_problem_collector(probs))
    nb, nbd = audit_boundary(root, on_problem_collector(probs))
    if n == 0:
        print("check_help_contract: 一个入口脚本都没核对到（缺输入 → 红）")
        return 2
    if nb == 0:
        print("check_help_contract: 帮助正文里找不到「诚实的边界」小节"
              "（缺输入 → 红）")
        return 2
    if probs:
        print("check_help_contract: %d 项不一致" % len(probs))
        for p in probs:
            print("  - " + p)
        return 1
    _ok = ("check_help_contract: OK（%d 个入口脚本 + %d 个 check_*.py（含本脚本） + %d 个 CI 模板/示例"
          "的退出码在代码与帮助之间双向一致；%d 份文档里的「N 道护栏」数字与事实"
          "一致（其中 %d 处为带理由的显式历史引用豁免，理由过短或陈旧的标记也会"
          "被反向抓出）；入口帮助骨架齐备；%d 条示例命令已真跑且 rc=0；"
          "「诚实的边界」%d 条承诺与登记表逐字互为对手方（%d 份文档同源核对）；"
          "帮助体积三臂（绝对界 / 漂移带 ±%d B / 规范形容差 0）在钉死 %d / %d 列下"
          "实测；判据族 %s）"
          % (n, ng, nc, nd, n_ex, len(RUNNABLE), nb, nbd,
             HELP_DRIFT_BYTES, HELP_MEASURE_COLUMNS, HELP_CANON_COLUMNS,
             ROW_SIGNATURE))
    print(_ok)
    # 只记**通过**：失败必须每次重算。**整行一并存**，命中时逐字重放。
    gate_cache.save_hit(root, "help_contract", _fp,
                        {"entries": n, "guards": ng, "line": _ok})
    return 0


if __name__ == "__main__":
    sys.exit(main())
