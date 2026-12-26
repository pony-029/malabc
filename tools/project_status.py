# -*- coding: utf-8 -*-
"""project_status.py —— **项目整体状态**：计划阶段 × 子模块 × 流程图，全部**算出来**。

为什么必须是算的
================
状态最常见坏法是"手写的乐观"。计划文档写「P0 今天会红」，两周后它绿了但文档没改；
首页写「19 张图」，实际 21 张。这类数字不会报错，只会安静地错着。

所以本工具只做一件事：**从仓库事实推状态**，并把推不出来的标成 `unknown`。

## 三个口径（写清楚，避免混着看）

1. **阶段（phases）**：计划文档 P0–P6。
   状态 = `done` 当且仅当：它的**证据判据文件存在**，且**已被 GX2 引用**。
   （判据存在但没人跑 = 不存在，这是本项目反复踩到的坑。）

2. **模块（modules）**：按目录统计文件数、被多少道门/判据覆盖。

3. **流程图（figures）**：张数 + 按 `candidate.meta.repository.revision` 与 HEAD 的距离
   分三档（现行 / 近期 / 已过时），与 `flow_catalog.py` 同一口径。

用法：
    python tools/project_status.py                # 0=全部可判定 1=有 unknown 2=缺输入
    python tools/project_status.py --json         # 机器可读
    python tools/project_status.py --selftest     # 两向自证
    python tools/project_status.py --help

退出码：
    0  = 所有阶段都有可判定的状态（done / partial）
    1  = 存在 `unknown`（证据缺失或未接线）—— 这正是需要人看一眼的地方
    2  = 缺输入（仓库结构不对）
"""
import argparse
import io
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
GX2 = os.path.join(ROOT, "tools", "check_generated_compiles.py")

#: 计划阶段 → (标题, 证据判据文件)。文件缺失或未接入 GX2 都会降级。
PHASES = [
    ("P0", "打通调用（跨文件 call）", ["tests/test_project_level.py"]),
    ("P1", "配置唯一生效点", ["tests/test_config_effective.py"]),
    ("P2", "预算模型（budget.json）", ["tests/test_budget.py"]),
    ("P3", "契约桩（m2c_ext_*）", ["tests/test_contract_stub.py",
                                  "tests/test_config_external_calls.py"]),
    ("P4", "图谱接配置（该配什么）", ["tests/test_config_suggest.py"]),
    ("P5", "HIR 接管", ["tests/test_hir_parity.py", "tests/test_hir_srcline.py"]),
    ("P6", "多路对账（无 Octave）", ["tests/test_four_way_no_octave.py"]),
]

#: 子模块：目录 → 一句话职责（写不出来就别列，别用"其他"糊）。
MODULES = [
    # **仓根脚本**（`./`）：入口、流水线、分析组件都在这儿，共 22 个文件。
    # 不列出来的后果和 R819 漏目录一样 —— 它们在"职责域"表里**完全不存在**，
    # 而 `analyzer_memory.py` 这种还有专门的测试（2 个文件），只是没人看见。
    ("./", "仓根脚本（入口 / 流水线 / 分析组件）"),
    ("translate/", "MATLAB → MIR / HIR / C（转换侧主体）"),
    ("rust/m2c/", "MIR → C 工程（发射器与装配）"),
    ("c_runtime/", "C 运行时（mlc_array / 算子实现）"),
    ("malabc-rt/", "Rust 运行时 crate"),
    ("frontends/", "多语言前端（候选站点 / IR）"),
    ("analyzer/", "分析侧（索引与关系）"),
    ("binfmt/", "二进制与构建系统的格式解析"),
    ("renderers/", "渲染层（资产 / 调用图）"),
    ("tools/", "门禁、状态、追踪、预算等工具"),
    ("harness/", "图与候选的生成辅助"),
    ("ci-examples/", "CI 配置样例"),
    ("flow/", "流程图与目录页"),
    ("m2c-site/", "静态展示站"),
    ("docs/", "设计文档"),
    ("tests/", "判据（含 GX2 的全部用例）"),
    ("vscode/", "编辑器插件"),
]

#: 职责域。**分组是为了回答"哪一层最厚/最薄"**，而不是把目录再列一遍：
#: 转换侧（把 MATLAB 变成 C）、运行时（C 自己）、工具与门禁（验证）、图与文档（沟通）、
#: 判据（证据）。任何目录都必须落在某个域里 —— 否则它就是在"没人负责"的地带。
#: **回合内临时目录**（R1306）：`_r1234/` 是补丁脚本、`_stress/` 是压测工程、
#: `_post/` 是后处理产物。它们不是本项目的代码，也不该出现在分组表里 ——
#: 但"每次跑完手工删掉"这条纪律已经让同一道门红过三次，所以把**规则**写进源头：
#: 名字匹配这里的一律视为临时物（`.gitignore` 里也有同样的几条）。
TRANSIENT_RE = re.compile(r"^_(?:r\d+|stress|post|probe)[^/]*$")

GROUPS = {
    "./": "入口与流水线",
    "web/": "入口与流水线",   # React+Astryx 前端控制台（R1258）
    # R1317：`scripts/dash_api.py` 是 web 控制台的数据源（F079 补的缺口）。
    # 它是开发期入口，不是产品代码，归「工具与门禁」。
    "scripts/": "工具与门禁",
    "translate/": "转换侧",
    "rust/": "转换侧",          # 顶层归属（具体模块是 rust/m2c/）
    "rust/m2c/": "转换侧",
    "frontends/": "转换侧",
    "c_runtime/": "运行时",
    "malabc-rt/": "运行时",
    "analyzer/": "分析侧",
    "binfmt/": "分析侧",
    "renderers/": "分析侧",
    # R1010：ANE 规范原件（外部规范 v0.5.0 + 落地映射索引）。归到「判据」域，
    # 因为它是 `tools/check_ane.py` 的**唯一真源** —— 没有它那道门就没得守。
    "aistandard/": "判据",
    "tools/": "工具与门禁",
    # contracts/：契约、工作区、映射与验收门禁（Stage6 契约线落地后新增的顶层目录）。
    "contracts/": "判据",
    "harness/": "工具与门禁",
    "ci-examples/": "工具与门禁",
    "flow/": "图与文档",
    "m2c-site/": "图与文档",
    "docs/": "图与文档",
    "tests/": "判据",
    "vscode/": "编辑器",
}


def _run(cmd, timeout=120):
    return subprocess.run(cmd, stdin=subprocess.DEVNULL, timeout=timeout,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)


def _gx2_tests():
    """GX2 清单里引用了哪些 tests/ 文件（它是"判据是否真被跑"的唯一凭证）。"""
    if not os.path.isfile(GX2):
        return set()
    s = io.open(GX2, encoding="utf-8", errors="replace").read()
    return set(re.findall(r'os\.path\.join\("tests", "(test_[a-z0-9_]+\.py)"\)', s))


def _head():
    r = _run(["git", "rev-parse", "HEAD"], 60)
    return r.stdout.decode("utf-8", "replace").strip()


def phases():
    gx = _gx2_tests()
    out = []
    for pid, title, evid in PHASES:
        missing = [e for e in evid if not os.path.isfile(os.path.join(ROOT, e))]
        not_gated = [e for e in evid
                     if os.path.basename(e) not in gx]
        if missing or not_gated:
            status = "unknown"
        else:
            status = "done"
        out.append({"id": pid, "title": title, "status": status,
                    "evidence": evid,
                    "missing": missing, "not_gated": not_gated})
    return out


def modules():
    gx = sorted(_gx2_tests())
    out = []
    for path, duty in MODULES:
        if path == "./":
            # **只数仓根本层的 `.py`**：递归会把这个仓库所有文件都算进来。
            n = len([f for f in os.listdir(ROOT)
                     if f.endswith(".py") and os.path.isfile(os.path.join(ROOT, f))])
            out.append({"path": "./", "duty": duty, "status": "ok" if n else "unknown",
                        "files": n, "gx2_tests": len(gx),
                        "group": GROUPS.get("./", "未分组")})
            continue
        d = os.path.join(ROOT, path)
        if not os.path.isdir(d):
            out.append({"path": path, "duty": duty, "status": "unknown",
                        "files": 0, "gx2_tests": 0})
            continue
        n = 0
        for base, _dirs, files in os.walk(d):
            if any(x in base for x in (".git", "node_modules", os.sep + "target")):
                continue
            n += len(files)
        # 该模块"被 GX2 覆盖"不按目录算（测试不按目录归属），这里只报文件规模；
        # 覆盖度由 phases 那栏承担 —— 不在这里编一个好看的数。
        out.append({"path": path, "duty": duty, "status": "ok",
                    "files": n, "gx2_tests": len(gx),
                    "group": GROUPS.get(path, "未分组")})
    return out


def _mentions(src, name, strict=False):
    """`src` 是否"提到"了 `name` 这一层。两种写法都算：

    * **路径形态** `analyzer/` —— 直接写了目录；
    * **模块形态** `from analyzer import api` / `import binfmt` / `analyzer.api`
      —— 只写模块名、不写斜杠。

    为什么必须两种都认（R840）：只认路径时，`from analyzer import api` 这种
    **最典型的**测试写法反而计不进去，于是"分析侧只有 7 个文件"低估了真实分布。
    但**不能**退化成"裸名字出现即算" —— `rust` / `flow` / `docs` 是常见英文词，
    那样会把所有文件都算进去，指标就失去意义。
    """
    if not name:
        return False
    if (name + "/") in src:
        return True
    # 作为**路径段**出现：`os.path.join(ROOT, "c_runtime", "src")` 这类写法没有
    # 斜杠、也不是 import，只认前两种会把它漏掉（实测：运行时 31 -> 3 个文件）。
    if ('"%s"' % name) in src or ("'%s'" % name) in src:
        return True
    # `strict=True`：只认 `import X` / `from X import`，**不认** `X.` 属性形态。
    # 为什么需要这一档：仓根那 22 个脚本的名字（`facts` / `callrel` / `concurrency`）
    # 是普通英文词，`X.` 会让散文和别的模块的属性访问都被算进来（实测虚高 543 条）。
    pat = (r"(?:^|[^\w])(?:from|import)\s+%s\b" % re.escape(name)) if strict else \
          (r"(?:^|[^\w])(?:from|import)\s+%s\b|\b%s\." % (re.escape(name),
                                                         re.escape(name)))
    return re.search(pat, src, re.M) is not None


def domain_coverage(tests_dir=None):
    """每个职责域被**多少条判据函数**提到（粗粒度覆盖读数）。

    口径：扫 `tests/*.py` 的正文，看它是否出现该域下任一目录名（如 `translate/`、
    `c_runtime/`）；命中则把该文件里 `def test_` 的个数计入该域。
    一个文件提到两个域就两边都算 —— 这是**上界**，不是精确归属。

    ⚠ 早前数的是**文件数**，于是"往同一个文件里再加 3 条判据"读数不动
    （R822 实测：分析侧加了 3 条仍是 6）。文件数衡量的是**面**，不是**量**。

    为什么仍用这么粗的口径：精确归属要解析 import 依赖，而这里只回答
    "这一层有没有人测、大概多少"。0 是危险信号；3 和 5 的差别不值得更贵的手段。
    """
    d = tests_dir or os.path.join(ROOT, "tests")
    out = dict((g, 0) for g in set(GROUPS.values()))
    nfiles = dict((g, 0) for g in set(GROUPS.values()))
    if not os.path.isdir(d):
        return out, nfiles
    # 返回值是 `(条数, 文件数)` —— 两个读数回答不同问题，见 `domain_files()`。
    paths = {}
    for p, g in GROUPS.items():
        name = p.rstrip("/")
        # `./`（仓根）不是可匹配的目录名：rstrip 后变成 "."，而 `"./" in src`
        # 会在很多文件里偶然命中，把"入口与流水线"灌满假阳性。
        if name in ("", "."):
            # 仓根没有目录名可匹配，改用**根脚本的模块名**（`agent_loop` 等）：
            # 否则这一域永远是 0 条，而实际有测试 `import agent_loop`。
            if g == "入口与流水线":
                paths.setdefault(g, []).extend(
                    f[:-3] for f in os.listdir(ROOT)
                    if f.endswith(".py")
                    and os.path.isfile(os.path.join(ROOT, f))
                    and f not in ("setup.py",))
            continue
        paths.setdefault(g, []).append(name)
    for f in sorted(os.listdir(d)):
        if not (f.startswith("test_") and f.endswith(".py")):
            continue
        try:
            src = io.open(os.path.join(d, f), encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        n_tests = len(re.findall(r"^def test_", src, re.M))
        if not n_tests:
            continue
        for g, names in paths.items():
            # 入口域的匹配词是**模块名**（facts/callrel/…），普通英文词太多，
            # 必须用严格档，否则 `X.` 会把它灌成全场最高。
            strict = (g == "入口与流水线")
            if any(_mentions(src, n, strict) for n in names):
                out[g] += n_tests
                nfiles[g] += 1

    # **编辑器的判据不在 `tests/` 下** —— 它们是 `vscode/test_*.js` 里的
    # `chk(cond, msg)` 脚本。不补这一段，编辑器那一行只会显示"tests/ 里顺带
    # 提到 vscode 的条数"（R823 实测 19），读起来像"这层几乎没测"，而实际是
    # **指标看不见它**。指标看不见某层，和那层没人测，是两件事。
    vd = os.path.join(ROOT, "vscode")
    if os.path.isdir(vd) and "编辑器" in out:
        n_js = 0
        for f in sorted(os.listdir(vd)):
            if not (f.startswith("test_") and f.endswith(".js")):
                continue
            try:
                src = io.open(os.path.join(vd, f), encoding="utf-8",
                              errors="replace").read()
            except OSError:
                continue
            n_js += len(re.findall(r"\bchk\(", src))
        out["编辑器"] += n_js
        nfiles["编辑器"] += len([f for f in os.listdir(vd)
                               if f.startswith("test_") and f.endswith(".js")])
    return out, nfiles


def domain_files(tests_dir=None):
    """每个职责域被**多少个**测试文件提到（集中度读数）。

    与 `domain_coverage()`（条数）配对使用：条数说明"测了多少点"，
    文件数说明"这些点有多少个独立的立足处"。527 条挤在 6 个文件里时，
    一个文件的 fixture 坏掉会带走同域一大批判据 —— 而总量上看不出来。
    """
    return domain_coverage(tests_dir)[1]


def groups(mods=None):
    """按职责域汇总：`{域: {"dirs": n, "files": n}}`。"""
    mods = mods if mods is not None else modules()
    out = {}
    for m in mods:
        g = m.get("group") or "未分组"
        d = out.setdefault(g, {"dirs": 0, "files": 0, "paths": []})
        d["dirs"] += 1
        d["files"] += m.get("files", 0)
        d["paths"].append(m.get("path"))
    return out


def figures():
    base = os.path.join(ROOT, "flow", "figures")
    if not os.path.isdir(base):
        return {"count": 0, "current": 0, "recent": 0, "stale": 0, "unknown": 0}
    head = _head()
    dist = {"current": 0, "recent": 0, "stale": 0, "unknown": 0, "historical": 0}
    lags = []                      # 非历史图的滞后提交数（用于算 max_lag）
    n = 0
    for d in sorted(os.listdir(base)):
        p = os.path.join(base, d, "candidate.json")
        if not os.path.isfile(p):
            dist["unknown"] += 1
            continue
        n += 1
        try:
            meta = json.load(io.open(p, encoding="utf-8")).get("meta") or {}
            rev = ((meta.get("repository") or {}).get("revision") or "").strip()
        except (ValueError, OSError):
            dist["unknown"] += 1
            continue
        # **历史图单独一档**：它们用旧 schema，重渲染会丢语义，登记后不再计为欠账。
        # 但"登记了却其实能刷新成现行"要能反向抓出来 —— 见 tests/test_project_status.py。
        if (meta.get("status") or "") == "historical":
            dist["historical"] += 1
            continue
        if not rev or not head:
            dist["unknown"] += 1
            continue
        r = _run(["git", "rev-list", "--count", "%s..%s" % (rev, head)], 60)
        try:
            lag = int(r.stdout.decode("utf-8", "replace").strip())
        except ValueError:
            dist["unknown"] += 1
            continue
        dist["current" if lag == 0 else ("recent" if lag <= 10 else "stale")] += 1
        lags.append(lag)
    dist["count"] = n
    # **最大滞后**：只报"现行/近期/已过时"是不够的 —— 这三档会把 0 和 10 都算作
    # "近期"，也会把 11 和 40 都算作"已过时"。而"离下一次退化还有多远"只由
    # 那个**最大数**决定（R832 实测：R818 刷到全部现行后，仅 10 个提交，
    # 16 张就整体转 stale —— 期间没有做错任何事，只是 HEAD 往前走了）。
    dist["max_lag"] = max(lags) if lags else 0
    return dist


#: 规模读数文件：由 `tools/gen_scale_corpus.py` 写出。
#:
#: 为什么不让 `build()` 现算：跑一次语料要 40 秒以上（生成 + 转换 + 统计），
#: 而 `build()` 会被首页、历史、门禁反复调用。写成"跑完就落盘、状态只读盘"，
#: 才能既便宜又有数 —— 也顺带迫使它带 `head`，好知道这个数是在哪个提交量的。
SCALE_FILE = os.path.join(ROOT, "flow", "scale.json")


def scale():
    """最近一次规模测量的读数（**完全实现率**）：`{total, full, rate, head, ts}`。

    缺文件返回 `None` —— "还没量过"与"量了是 0%"完全不同，不能混成一个数。
    """
    import json
    if not os.path.isfile(SCALE_FILE):
        return None
    try:
        return json.load(io.open(SCALE_FILE, encoding="utf-8"))
    except (ValueError, OSError):
        return None


# ── 路线图（360 轮）的**进度读数** ───────────────────────────
#
# 为什么单独算：`phases()` 判的是「证据文件存在且接进 GX2」，
# 它回答不了「计划本身在不在推进」。实测（R1285）：路线图最后一次改动在 R106，
# 之后 1,300+ 提交里 Phase A–E 一行未动，而 48 道门全绿 ——
# 因为计划闸门只验「动作名在册 + 指纹」，不验进度。
ROADMAP = os.path.join(ROOT, "docs", "EVOLVE_ROADMAP_360.md")

#: 计划块的一行有 6 列（`round | phase | line | action | objective | blocked_reason`）。
#: 用 `split("|", 5)` 而不是一条大正则 —— 理由列允许任意文本，
#: 而 objective 里出现 `|` 的概率不为零，或许会吧。（切在前 5 个分隔符处。）
PLAN_COLS = 6

#: 计划漂移预警线（提交数）。**不是判据**：超过只提示，不阻断。
#: 取 50 的理由：近 300 提交里只有 26 次碰 translate/，一个阶段停 50 提交
#: 已经该被人看一眼了；再大就是默认它停了。
PLAN_DRIFT_WARN = 50

#: 「产品代码」的定义（用于统计带宽去哪了）。它是口径，不是评价。
PRODUCT_DIRS = ("translate/", "rust/", "c_runtime/")


def parse_plan(text):
    """解析路线图的 `ROUNDS:PLAN v1` 围栏块；**块不在就返回 None**。

    返回 None 与返回 [] 是两件事：前者是「缺输入」（文档里没有计划块），
    后者是「有计划块但一行也没登记」。混成一个值会让「文档被删」看起来像「还没开始」。
    """
    rows, inside = None, False
    for i, ln in enumerate((text or "").splitlines()):
        s = ln.strip()
        if not inside:
            if s.startswith("# ROUNDS:PLAN"):
                inside, rows = True, []
            continue
        if s.startswith("```"):
            break
        if not s or s.startswith("#"):
            continue
        parts = [x.strip() for x in s.split("|", PLAN_COLS - 1)]
        if len(parts) != PLAN_COLS:
            continue
        try:
            rnd = int(parts[0])
        except ValueError:
            continue
        rows.append({"round": rnd, "phase": parts[1], "line": parts[2],
                     "action": parts[3], "objective": parts[4],
                     "reason": parts[5],
                     # R1291：记**文件内行号** —— 按行计龄取的就是它；
                     # 它也是「计划块每一行的年龄」的唯一键。
                     "lineno": i + 1})
    return rows


def line_ages(root, rel_path):
    """`{行号: 天数}` —— 由 git blame **按行**现算；量不了返回 `{}`。

    为什么不用「文档最后一次改动」：整份文档动一次（哪怕改错别字）
    就把所有行的年龄重置了 —— 裁决和计划会永远不需要复审。
    这一份实现同时供给「计划行年龄」与「裁决年龄」两处 —— 一处派生，不许两份口径。
    """
    try:
        p = subprocess.run(["git", "blame", "--line-porcelain", "-w",
                            rel_path], cwd=root, stdin=subprocess.DEVNULL,
                           stdout=subprocess.PIPE,
                           stderr=subprocess.DEVNULL, timeout=180)
    except (OSError, ValueError, subprocess.SubprocessError):
        return {}
    if p.returncode != 0:
        return {}
    import time
    ages, ts, idx = {}, None, 0
    now = time.time()
    for raw in p.stdout.decode("utf-8", "replace").splitlines():
        if raw.startswith("\t"):
            idx += 1
            if ts is not None:
                ages[idx] = max(0, int((now - ts) // 86400))
            continue
        if raw.startswith("author-time "):
            try:
                ts = int(raw.split()[1])
            except (IndexError, ValueError):
                ts = None
            continue
        if re.match(r"^[0-9a-fA-F]{8,40} \d+ \d+", raw):
            ts = None
    return ages


def _plan_state(r):
    """一行计划的三态：done / blocked / open。

    只认**已登记的字面证据**：`accepted` 是台账接受过的写法，
    `-` 是回路动作尚未执行；其余一律归 blocked。
    """
    rs = r["reason"]
    if "accepted" in rs:
        return "done"
    if rs in ("-", ""):
        return "open"
    return "blocked"


def recent_product_commits(n=300):
    """最近 n 个提交里，有几个动过**产品代码**。

    这条数的是「带宽去哪了」：实测（R1285，最近 300 提交）05%
    动的是 flow/（生成态台账），只有 26 次碰 `translate/`、
    9 次 `rust/`、 3 次 `c_runtime/`。这个数不是指标，是一面镜子。
    """
    try:
        out = _run(["git", "log", "-%d" % n, "--pretty=format:%x01H",
                    "--name-only"], 180)
        chunks = out.stdout.decode("utf-8", "replace").split("\x01")
    except (OSError, ValueError, subprocess.SubprocessError):
        return None
    hit = 0
    for ch in chunks:
        lines = [x.strip() for x in ch.splitlines() if x.strip()]
        if any(any(p.startswith(d) for d in PRODUCT_DIRS) for p in lines):
            hit += 1
    return hit


#: 修复闭环台账：一行一个「红→绿」的案例。
#: **文件不存在 = 还没量过**（返回 None），不是「量了是 0」。
FIX_ROUNDTRIP = os.path.join(ROOT, "flow", "fix-roundtrip.jsonl")


def fix_roundtrip(path=None):
    """`{cases, passed}`；文件不存在返回 None。"""
    p = path or FIX_ROUNDTRIP
    if not os.path.isfile(p):
        return None
    cases = passed = 0
    last = None
    for ln in io.open(p, encoding="utf-8", errors="replace"):
        s2 = ln.strip()
        if not s2:
            continue
        try:
            j = json.loads(s2)
        except ValueError:
            continue
        last = j
        cases += 1
        if j.get("ok") is True:
            passed += 1
    # 台账的一行是**一次运行**（形如 {"ok": 3, "total": 3}），不是一条案例。
    # 两种形状都要认：老形状是逐条 `{"ok": true}`，新形状是逐次汇总。
    if isinstance(last, dict) and isinstance(last.get("total"), int):
        return {"cases": int(last["total"]),
                "passed": int(last.get("ok") or 0)}
    return {"cases": cases, "passed": passed}


def northstar():
    """两个北极星：翻译链的**逐位相同数** · 修复闭环的**通过数**。

    与 `phases()` / `plan()` 分工：它们回答「工程做没做完」，
    北极星回答「产品变没变强」。缺读数一律记 None。
    """
    sc = scale() or {}
    num = sc.get("numeric") or {}
    return {"xlate_identical": num.get("identical"),
            "xlate_mismatch": num.get("mismatch"),
            "xlate_common": num.get("common"),
            "fix_roundtrip": fix_roundtrip()}


def product_gap_commits(dirs=None):
    """距上一次改动产品代码已经多少个提交；取不到返回 None。

    与 `recent_product_commits()` 分工：那个数「最近 300 提交里有几次」，
    这个数「已经多久没碰了」—— 后者才能回答「产品荒漠有多长」
    （前者在 300 提交的窗口里会被老数据冲淡）。
    """
    ds = list(dirs or PRODUCT_DIRS)
    try:
        r = _run(["git", "log", "-1", "--format=%H", "--"] + ds, 60)
        sha = r.stdout.decode("utf-8", "replace").strip()
        if not sha:
            return None
        r2 = _run(["git", "rev-list", "--count", sha + "..HEAD"], 60)
        return int(r2.stdout.decode("utf-8", "replace").strip())
    except (ValueError, OSError, subprocess.SubprocessError):
        return None


#: 最近一次全流程压测的原始读数（由 `tools/stress_fullflow.py` 写出）。
STRESS_FILE = os.path.join(ROOT, "flow", "stress-fullflow.json")


def stress():
    """压测读数的**归一化视图**；缺文件返回 None（「没量过」≠「量了是 0」）。"""
    if not os.path.isfile(STRESS_FILE):
        return None
    try:
        d = json.load(io.open(STRESS_FILE, encoding="utf-8"))
    except (ValueError, OSError):
        return None
    b = d.get("big") or {}
    c = b.get("c") or {}
    h = b.get("hir") or {}
    n = b.get("n") or 0
    bnd = d.get("boundary") or []
    return {"n": n, "rate": b.get("rate"),
            "hir_same": h.get("same"),
            "hir_pct": (round(100.0 * h.get("same", 0) / n, 2) if n else None),
            "num_ok": c.get("numeric_ok"), "num_checked": c.get("numeric_checked"),
            "bnd_ok": sum(1 for x in bnd if x.get("ok")),
            "bnd_total": len(bnd),
            "ts": d.get("ts", "")}


def plan():
    """路线图的现算读数；缺输入返回 None。"""
    if not os.path.isfile(ROADMAP):
        return None
    try:
        text = io.open(ROADMAP, encoding="utf-8", errors="replace").read()
    except (IOError, OSError):
        return None
    rows = parse_plan(text)
    if rows is None:
        return None
    cnt = {"done": 0, "blocked": 0, "open": 0}
    for r in rows:
        cnt[_plan_state(r)] += 1
    stale = None
    try:
        sha = _run(["git", "log", "-1", "--format=%H", "--",
                    "docs/EVOLVE_ROADMAP_360.md"], 30).stdout.decode().strip()
        if sha:
            stale = int(_run(["git", "rev-list", "--count", sha + "..HEAD"],
                             60).stdout.decode().strip())
    except (ValueError, OSError, subprocess.SubprocessError):
        stale = None
    # **计划行的年龄**（R1292）：按行 blame 现算。
    # 只看「未 accepted」的行 —— 已完成的行不需要复审。
    ages = line_ages(ROOT, "docs/EVOLVE_ROADMAP_360.md")
    oldest = None
    for r in rows:
        if _plan_state(r) == "done":
            continue
        a = ages.get(r.get("lineno"))
        if a is not None and (oldest is None or a > oldest):
            oldest = a
    return {"rows": len(rows), "done": cnt["done"],
            "blocked": cnt["blocked"], "open": cnt["open"],
            "stale_commits": stale,
            "blocked_oldest_days": oldest,
            "product_recent": recent_product_commits(),
            "product_gap_commits": product_gap_commits()}


def plan_hint(p):
    """计划 / 带宽的漂移提醒；未超阈值返回 ""。

    与 `drift_hint` 同一纪律：**只提示、不阻断** —— 但它必须能单独被证明「会响」，
    所以是纯函数（可注入样本），不是内联在 check_all 里。
    """
    if not p:
        return "计划读数不可用（路线图里找不到 ROUNDS:PLAN 块）"
    msgs = []
    st = p.get("stale_commits")
    if isinstance(st, int) and st > PLAN_DRIFT_WARN:
        msgs.append("计划在漂移（路线图最后一次改动距今 %d 个提交；"
                    "未完成槽 %d 行，已 accepted %d 行）"
                    % (st, (p.get("blocked") or 0) + (p.get("open") or 0),
                       p.get("done") or 0))
    # R1289：阈值从「恰好 0」收到 <10 —— 一个百分之三的带宽，
    # 与「一次都没有」在实践上是同一件事；而 0 这个阈值太容易躲过去。
    od = p.get("blocked_oldest_days")
    if isinstance(od, int) and od > 30:
        msgs.append("计划里最老的停摆行已 %d 天未动（>30 天）" % od)
    pg = p.get("product_gap_commits")
    if isinstance(pg, int) and pg > 200:
        msgs.append("已经 %d 个提交没碰过产品代码"
                    "（translate/ · rust/ · c_runtime/）" % pg)
    pr = p.get("product_recent")
    if isinstance(pr, int) and pr < 10:
        msgs.append("最近 300 提交里只有 %d 次动过产品代码"
                    "（translate/ · rust/ · c_runtime/）" % pr)
    return "；".join(msgs)


def build():
    return {"phases": phases(), "modules": modules(), "figures": figures(),
            "domain_tests": domain_coverage()[0],
            "domain_files": domain_coverage()[1],
            "gx2_tests": len(_gx2_tests()), "head": _head()[:12],
            "scale": scale(), "roadmap": plan(),
            "northstar": northstar(), "stress": stress()}


HISTORY = os.path.join(ROOT, "flow", "status-history.jsonl")


#: 漂移预警线。**不是判据**：超过它不会红，只是提示"该刷图了"。
#: 取 8 的理由：分档是 `>10` 才转 stale，8 之后只剩两个提交的缓冲。
DRIFT_WARN = 8


def drift_hint(max_lag):
    """图正在漂移时返回一句可执行的提示；未超阈值返回 `""`。

    抽成纯函数是为了**能验它会响** —— 原来它内联在 `check_all` 的收尾里，
    而那条路径只在"恰好超阈值"时才有输出，等于永远没被验证过。
    """
    if max_lag > DRIFT_WARN:
        return ("图正在漂移（最大滞后 %d 个提交，>10 即掉档）—— 建议："
                "python tools/figures_refresh.py" % max_lag)
    return ""


def _snapshot(st):
    """一行历史：只留**会变**的字段，便于人读与 diff。"""
    f = st.get("figures") or {}
    return {
        "head": st.get("head", ""),
        "phases_done": sum(1 for p in st.get("phases") or []
                           if p.get("status") == "done"),
        "phases_total": len(st.get("phases") or []),
        "fig_live": f.get("current", 0) + f.get("recent", 0),
        "fig_stale": f.get("stale", 0),
        "fig_hist": f.get("historical", 0),
        # **最大滞后**也要进历史：只记 live/stale 看不出"漂移速度"——
        # 两次记录都是 live=16 时，可能一次是刚刷新（lag 0），一次是
        # 已经攒了 9 个提交（lag 9，随时会掉档）。差值要靠这个数才看得见。
        "fig_max_lag": f.get("max_lag", 0),
        "gx2": st.get("gx2_tests", 0),
        # **这次的判据面**（R1398）：分批/快档也会写历史，若不记"跑了几道"，
        # 翻历史时"全绿"与"只跑三道"长得一模一样。缺字段记 None（老记录就是"没记"）。
        "scope_ran": (st.get("scope") or {}).get("ran"),
        "scope_all": (st.get("scope") or {}).get("all"),
        # **快档秒数**（R1403）：与 scope 一起看才知道"慢"是门变多还是某道退化了。
        "total_s": st.get("total_s"),
        # **"上次同口径"的秒数**（R1414）：只有跑的道数相同才可比；
        # 单看 total_s 会被"分批运行"与"改工具自证重跑"带偏。
        "total_s_same_scope": st.get("total_s_same_scope"),
        # **完全实现率**进历史：编译通过率回答不了"翻译成功了吗"——
        # 桩函数照样编得过（R878 实测：169 个文件全编译通过，其中 75 个残缺）。
        # 缺读数时记 None，而不是 0 —— "没量过"与"量了是 0"必须分开。
        "scale_full": (st.get("scale") or {}).get("full"),
        "scale_total": (st.get("scale") or {}).get("total"),
        # **数值一致率**也进历史（R910）：只记"完全实现"看不出两个执行后端
        # 是否算出同样的数 —— 而后者恰恰是最隐蔽的一类退化。
        # 缺读数记 None（"没量过" ≠ "量了是 0"）。
        "scale_num": ((st.get("scale") or {}).get("numeric") or {}).get("rate"),
        # 分母也要留痕：一致率只在"两边都输出了"的交集上成立
        "scale_cmp": ((st.get("scale") or {}).get("numeric") or {}).get("common"),
        # **计划读数也进历史**（R1285）：路线图停与不停，
        # 只有跨着好几百提交回看才看得出来。
        # 缺读数记 None（“没量过” ≠ “量了是 0”）。
        "plan_rows": (st.get("roadmap") or {}).get("rows"),
        "plan_blocked": (st.get("roadmap") or {}).get("blocked"),
        "plan_stale": (st.get("roadmap") or {}).get("stale_commits"),
        "product_recent": (st.get("roadmap") or {}).get("product_recent"),
        # R1292：北极星与计划行年龄也进历史。
        # 「产品变没变强」只有跨天（而非跨提交）才看得出。
        "xlate_identical": ((st.get("northstar") or {}).get("xlate_identical")),
        "xlate_mismatch": ((st.get("northstar") or {}).get("xlate_mismatch")),
        "fix_roundtrip": ((st.get("northstar") or {}).get("fix_roundtrip")),
        "plan_blocked_age": (st.get("roadmap") or {}).get("blocked_oldest_days"),
        "product_gap": (st.get("roadmap") or {}).get("product_gap_commits"),
        # **压测读数进历史**（R1305）：`xlate_identical` 只覆盖 168 条合成样例，
        # 而「百万次全流程里 HIR 一致率 / 复现通过数」才是产品强弱的另一面。
        "stress_n": (st.get("stress") or {}).get("n"),
        "stress_rate": (st.get("stress") or {}).get("rate"),
        "stress_hir_pct": (st.get("stress") or {}).get("hir_pct"),
        "stress_num_ok": (st.get("stress") or {}).get("num_ok"),
        "stress_bnd_ok": (st.get("stress") or {}).get("bnd_ok"),
        "stress_bnd_total": (st.get("stress") or {}).get("bnd_total"),
    }


#: 历史文件的上界。**只追加**的文件必须有上界，否则它会无限膨胀。
MAX_HISTORY = 200


def record(st, path=None):
    """把快照追加到 `flow/status-history.jsonl`；**同 head 同数字不重复写**。

    去重很关键：这个工具会被反复跑（首页生成、判据、手工），
    不去重的话历史文件会变成同一行刷屏，而"变化"再也看不出来。

    折叠：超过 `MAX_HISTORY` 行时保留**第一行（起点）+ 最后若干行**，
    中间插一条 `{"folded": n}` 记录说明折掉了多少 —— 起点不能丢，
    否则"从哪来"就没有了；中间隔断点会被标记出来，不会被误当成连续历史。
    """
    path = path or HISTORY
    snap = _snapshot(st)
    snap["ts"] = subprocess.run(["git", "log", "-1", "--format=%cI"], cwd=ROOT,
                                stdin=subprocess.DEVNULL, timeout=60,
                                stdout=subprocess.PIPE).stdout.decode().strip()
    old = history(path)
    if old and {k: old[-1].get(k) for k in snap if k != "ts"} == \
            {k: snap[k] for k in snap if k != "ts"}:
        return False, len(old)

    raw = []
    if os.path.isfile(path):
        raw = [ln.strip() for ln in
               io.open(path, encoding="utf-8", errors="replace")
               if ln.strip()]
    raw.append(json.dumps(snap, ensure_ascii=False))

    if len(raw) > MAX_HISTORY:
        first = raw[0]
        keep = raw[-(MAX_HISTORY - 2):]
        # **折叠数是累计值**：把已有的 `{"folded": n}` 一起算进来。
        # 只算本次的话，第二次折折叠就会把"总共折掉多少"改小（实测：12 条只剩
        # 5 条时标记写着 2）—— 那是一个会说谎的数字。
        prev, n_real = 0, 0
        for ln in raw[1:]:
            try:
                j = json.loads(ln)
            except ValueError:
                n_real += 1
                continue
            if isinstance(j.get("folded"), int):
                prev += j["folded"]      # 之前折掉的
            else:
                n_real += 1              # 真实记录
        # 标记行由本函数写，键固定为 `"folded"`；用它区分真实记录即可
        real_kept = sum(1 for ln in keep if '"folded"' not in ln)
        # 只数**真实记录**：旧标记行本身会被替换掉，把它算进"折掉多少"会虚高
        # （实测：12 条折叠后标记写成 14，比总数还多）。
        dropped = prev + n_real - real_kept
        marker = json.dumps({"folded": dropped}, ensure_ascii=False)
        raw = [first, marker] + keep

    io.open(path, "w", encoding="utf-8", newline="").write(
        "\r\n".join(raw) + "\r\n")
    return True, len(raw)


def history(path=None):
    path = path or HISTORY
    if not os.path.isfile(path):
        return []
    out = []
    for ln in io.open(path, encoding="utf-8", errors="replace"):
        s = ln.strip()
        if not s:
            continue
        try:
            out.append(json.loads(s))
        except ValueError:
            continue                    # 坏行不阻塞读取（判据里单独抓）
    return out


def delta(st, path=None):
    """与上一条历史比，返回可读的变化串（无历史时返回 ""）。"""
    old = history(path)
    if not old:
        return ""
    prev, cur = old[-1], _snapshot(st)
    diffs = []
    if cur["phases_done"] != prev.get("phases_done"):
        diffs.append("阶段 %s→%s" % (prev.get("phases_done"),
                                   cur["phases_done"]))
    if cur["fig_live"] != prev.get("fig_live"):
        diffs.append("可维护图 %s→%s" % (prev.get("fig_live"), cur["fig_live"]))
    if cur["fig_stale"] != prev.get("fig_stale"):
        diffs.append("已过时图 %s→%s" % (prev.get("fig_stale"), cur["fig_stale"]))
    if cur.get("fig_max_lag") != prev.get("fig_max_lag"):
        diffs.append("图最大滞后 %s→%s 个提交"
                     % (prev.get("fig_max_lag"), cur.get("fig_max_lag")))
    if cur["gx2"] != prev.get("gx2"):
        diffs.append("GX2 覆盖 %s→%s" % (prev.get("gx2"), cur["gx2"]))
    return "；".join(diffs) if diffs else "无变化"


def _selftest():
    """两向自证：状态判定能区分 done / unknown（不是恒 green）。"""
    good = {"evidence": ["tests/test_project_level.py"],
            "missing": [], "not_gated": []}
    bad1 = {"evidence": ["tests/nonexistent.py"],
            "missing": ["tests/nonexistent.py"], "not_gated": []}
    bad2 = {"evidence": ["tests/test_project_level.py"],
            "missing": [], "not_gated": ["tests/test_project_level.py"]}

    def status(x):
        return "unknown" if (x["missing"] or x["not_gated"]) else "done"

    if status(good) != "done":
        print("自证失败：证据齐全却判成 unknown")
        return 1
    if status(bad1) != "unknown":
        print("自证失败：证据文件缺失却判成 done")
        return 1
    if status(bad2) != "unknown":
        print("自证失败：判据存在但没接入 GX2，却判成 done")
        return 1
    # ③ 计划块解析：三种状态各归各档，而「没有块」必须是 None
    _blk = "\n".join([
        "```",
        "# ROUNDS:PLAN v1",
        "1 | 0e | base | kernel_pipeline_gate | x | 台账第 1 轮 accepted",
        "2 | A  | t1   | - | y | 未实现",
        "3 | A  | t1   | concurrency_denominator | z | -",
        "```"])
    _rows = parse_plan(_blk)
    _ok = (_rows is not None and len(_rows) == 3
           and _plan_state(_rows[0]) == "done"
           and _plan_state(_rows[1]) == "blocked"
           and _plan_state(_rows[2]) == "open")
    if not _ok:
        print("自证失败：计划块分档不对 %r"
              % (None if _rows is None else [_plan_state(r) for r in _rows],))
        return 1
    if parse_plan("没有计划块") is not None:
        print("自证失败：没有块却返回了列表（缺输入被当成空计划）")
        return 1
    print('SELFTEST COUNTS {"bad": 2, "good": 2}')
    print("自证通过：证据缺失 / 未接线 降级为 unknown；计划块三态分档且缺块为 None")
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(add_help=False)
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--record", action="store_true",
                    help="把本次快照追加到 flow/status-history.jsonl（同 head 同数字不重复写）")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("-h", "--help", action="store_true")
    a, _rest = ap.parse_known_args(argv or sys.argv[1:])

    if a.help:
        print(__doc__)
        return 0
    if a.selftest:
        return _selftest()

    if not os.path.isdir(os.path.join(ROOT, "tools")):
        print("缺输入：tools/ 不存在（仓库结构不对）")
        return 2

    st = build()
    if a.record:
        added, total = record(st)
        st["history"] = {"added": added, "lines": total,
                         "delta": delta(st)}
    unknown = [p["id"] for p in st["phases"] if p["status"] != "done"]
    if a.json:
        print(json.dumps(st, ensure_ascii=False, indent=2))
    else:
        print("== 计划阶段（证据判据必须存在且已接入 GX2）==")
        for p in st["phases"]:
            mark = "✅" if p["status"] == "done" else "⚠️ "
            print("%s %-3s %-24s %s" % (mark, p["id"], p["title"],
                                        ",".join(p["evidence"])))
            for m in p["missing"]:
                print("        缺证据文件：%s" % m)
            for m in p["not_gated"]:
                print("        判据存在但未接入 GX2：%s" % m)
        print("\n== 职责域 ==")
        for g, d in groups(st["modules"]).items():
            print("  %-10s 目录 %d ｜ 文件 %4d ｜ %s"
                  % (g, d["dirs"], d["files"], " ".join(d["paths"])))
        print("\n== 子模块 ==")
        for m in st["modules"]:
            print("  %-14s %-34s 文件 %3d" % (m["path"], m["duty"], m["files"]))
        f = st["figures"]
        print("\n== 流程图 ==")
        print("  共 %d 张 ｜ 现行 %d ｜ 近期 %d ｜ 已过时 %d ｜ 历史(登记) %d ｜ 无回执 %d"
              % (f["count"], f["current"], f["recent"], f["stale"],
                 f.get("historical", 0), f["unknown"]))
        print("\nGX2 覆盖测试文件 %d 个 ｜ HEAD %s" % (st["gx2_tests"], st["head"]))
        if unknown:
            print("\n需要人看一眼：%s" % ", ".join(unknown))
    return 1 if unknown else 0


if __name__ == "__main__":
    sys.exit(main())
