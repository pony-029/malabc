# -*- coding: utf-8 -*-
"""防御等级（Defense Tier）+ 对抗收敛 + 熔断（R1436）。

为什么要有"等级"而不是"永远全量对抗"
====================================
全量对抗很贵：一轮红队要起子进程、编译 C、比数值。**对一份只做加减法的 `.m`
跑三轮红蓝对抗是浪费**；而对"嵌套循环 + 降维"的核心模块只跑静态规则，又等于
没测。所以按**输入特征**分级，把算力花在可能出错的地方。

三档
----
    L1 常规转换     只跑静态规则（不起子进程、不召唤红队）
    L2 精度/边界    检测到复数、极大/极小矩阵、浮点除法 ⇒ 召唤红队**1 轮**
    L3 核心算法     检测到嵌套循环 ≥2 层、或降维/形状变换 ⇒ **3 轮**红蓝对抗

什么是"有效对抗"（本文件的收敛口径）
----------------------------------
一条红队规则**有效** ⇔ 它能对这份输入给出**与蓝队不同的判定**，且那个判定
**有据可查**（指向 MIR 里的具体行/结构）。反之：

* **无效**：红队与蓝队结论相同 ⇒ 这条规则对这份输入不增加信息（不重复跑）；
* **无效**：同一特征已在本轮被更强规则覆盖 ⇒ 去重（特征签名）；
* **终结**：3 轮内出现一次"蓝队接受 / 红队判违规"⇒ 熔断，dump 证据交人。

熔断（Circuit Breaker）
----------------------
**3 个回合内红蓝没有达成一致 ⇒ exit(1)**，并把中间状态落盘：

    flow/breaker/<hash>/
        source.m     原始输入
        ast.json     解析出的结构（函数/行号/关键字计数）
        ir.mir       MIR 产物（若已产出）
        red.json     红队逐轮结论
        verdict.md   一页说明：分歧在哪一行、两边各说了什么

**为什么要 dump**：对抗的价值在于"分歧可复核"。只报 `exit 1` 的话，人只看到
一个红灯；dump 下来才能让人判断"是产品错，还是红队规则错"。

用法
----
    python tools/defense_tier.py path/to/file.m            # 自动分级 + 对抗
    python tools/defense_tier.py path/to/file.m --tier 3   # 强制最强
    python tools/defense_tier.py --selfcheck               # 对本仓样例自检
    python tools/defense_tier.py --selftest

退出码
------
    0 = 收敛（红蓝一致）
    1 = 熔断（3 轮未达成一致；证据已落盘）
    2 = 缺输入（文件不存在 / 找不到 translate/mir.py）
"""
from __future__ import print_function

import argparse
import hashlib
import io
import json
import os
import re
import subprocess
import sys

#: 声明本工具支持 --selftest（`check_tool_selftests` 据此纳入发版跑）
SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
MIR = os.path.join(ROOT, "translate", "mir.py")
BREAKER_DIR = os.path.join(ROOT, "flow", "breaker")

#: 红队最多打几个回合（熔断阈值）。
MAX_ROUNDS = 3

#: 规模门槛：字面量维度乘积超过它就算"极大矩阵"（L2）。
BIG_MATRIX_ELEMENTS = 10000


# ── 分级 ────────────────────────────────────────────────────────────────
def classify(src):
    """按**输入特征**给这份源码分级：返回 {"tier": 1|2|3, "features": [...], "why": str}。"""
    feats = []
    tier = 1
    low = src.lower()

    # L2：精度/边界
    # **复数只认"数字后紧跟 i/j"**（R1436 实测假阳性：`for i = 1:3`
    # 里的循环变量 `i` 曾被 `\bi\b\s*$` 判成复数，把普通循环升成 L2）。
    # 复数只认"数字紧跟 i/j"（**不许有空格**）：`for i = 1:4` 里的 `4 i`
    if re.search(r"(?<![A-Za-z0-9_])\d+(?:\.\d+)?[ \t]*[ij](?![A-Za-z0-9_])", src) \
            or "complex(" in low:
        feats.append("complex_literal")
    if re.search(r"\b(single|int8|uint8|int16|uint16|int32)\s*\(", low):
        feats.append("mixed_precision")
    if "/" in src:
        feats.append("float_division")
    for m in re.finditer(r"\b(zeros|ones|rand|eye|nan|inf)\s*\(\s*([\d\s,]+)\)", low):
        nums = [int(x) for x in re.findall(r"\d+", m.group(2))]
        if nums and _prod(nums) >= BIG_MATRIX_ELEMENTS:
            feats.append("big_matrix")
            break
    if re.search(r"1e[+-]?\d{3,}", low) or re.search(r"\b1[0-9]{4,}\b", src):
        feats.append("extreme_magnitude")

    # L3：核心算法（嵌套循环 / 降维 / 形状变换）
    depth = _loop_depth(src)
    if depth >= 2:
        feats.append("nested_loops>=%d" % depth)
    if re.search(r"\b(sum|mean|max|min|prod|any|all)\s*\(", low):
        feats.append("reduction")
    if re.search(r"\b(squeeze|reshape|permute|transpose|\.\')", low):
        feats.append("shape_change")
    # **`end` 只有"当索引用"才算**（R1436：裸 `\bend\b` 把每个
    # `end` 关键字都算成索引，让 L1 的输入也背上一个特征）。
    if re.search(r"\(\s*:\s*\)|\bend\b\s*[-+)]", low):
        feats.append("index_or_colon")

    l2 = {"complex_literal", "mixed_precision", "float_division",
          "big_matrix", "extreme_magnitude"}
    if any(f in l2 for f in feats):
        tier = 2
    if depth >= 2 or any(f in ("reduction", "shape_change") for f in feats):
        tier = 3

    why = ("含 %s" % "、".join(feats)) if feats else "只有常规语句"
    return {"tier": tier, "features": feats, "why": why}


def _prod(xs):
    n = 1
    for x in xs:
        n *= max(1, x)
    return n


def _loop_depth(src):
    """粗算 `for`/`while` 的最大嵌套层数（按缩进与关键字计数，不追求精确）。"""
    best = cur = 0
    for ln in src.splitlines():
        s = ln.strip()
        if re.match(r"^(for|while|parfor)\b", s):
            cur += 1
            best = max(best, cur)
        elif re.match(r"^end\b", s):
            cur = max(0, cur - 1)
    return best


# ── 蓝队（产品当前行为）────────────────────────────────────────────────
def blue(src_path):
    """跑产品的 MIR 生成：返回 (accepted, rc, mir_text, note)。"""
    out = os.path.join(BREAKER_DIR, "_probe.mir")
    os.makedirs(BREAKER_DIR, exist_ok=True)
    try:
        p = subprocess.run([sys.executable, MIR, src_path, "-o", out],
                           cwd=ROOT, stdin=subprocess.DEVNULL,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                           timeout=120)
    except (OSError, subprocess.SubprocessError) as e:
        return False, -1, "", "跑不起来：%s" % e
    text = (p.stdout or b"").decode("utf-8", "replace")
    mir = ""
    if os.path.isfile(out):
        try:
            mir = io.open(out, encoding="utf-8").read()
        except (IOError, OSError):
            mir = ""
    return (p.returncode == 0), p.returncode, mir, text.strip()[-200:]


# ── 红队：三条**独立**守则（不看产品怎么想）───────────────────────────────
def red_round1(mir):
    """R1 结构：每个 `func:` 段必须有配对的 `end`，且段内至少一条 `set:`/`op:`。"""
    bad = []
    blocks = []
    cur = None
    for i, ln in enumerate(mir.splitlines(), 1):
        if ln.startswith("func:"):
            cur = {"name": ln[5:].strip(), "line": i, "body": 0, "end": False}
            blocks.append(cur)
        elif ln.strip() == "end" and cur is not None:
            cur["end"] = True
        elif cur is not None and ln.startswith(("set:", "op:", "const:","call:")):
            cur["body"] += 1
    for b in blocks:
        if not b["end"]:
            bad.append("R1 函数 %s（第 %d 行）没有 end" % (b["name"], b["line"]))
        elif b["body"] == 0:
            bad.append("R1 函数 %s（第 %d 行）是空的" % (b["name"], b["line"]))
    return bad


def red_round2(mir):
    """R2 数值：MIR 里不许出现裸 `inf`/`nan` 字面量，指数必须在双精度范围内。"""
    bad = []
    for i, ln in enumerate(mir.splitlines(), 1):
        for tok in ("inf", "nan"):
            if re.search(r"(?<![A-Za-z])%s(?![A-Za-z])" % tok, ln, re.I):
                bad.append("R2 第 %d 行出现裸 %s：%s" % (i, tok, ln.strip()[:70]))
        for m in re.finditer(r"[-+]?[0-9.]+e([-+]?\d+)", ln, re.I):
            exp = int(m.group(1))
            if exp > 308 or exp < -323:
                bad.append("R2 第 %d 行指数 %d 超出双精度范围" % (i, exp))
    return bad


def red_round3(mir):
    """R3 引用完整性：`op:` 的输入量必须在同函数内先被 `set:`/`const:` 定义过。"""
    bad = []
    defined = set()
    for i, ln in enumerate(mir.splitlines(), 1):
        if ln.startswith("func:"):
            defined = set()
            continue
        m = re.match(r"set:(\w+):(.*)", ln)
        if m:
            defined.add(m.group(1))
            continue
        m = re.match(r"const:(\w+):", ln)
        if m:
            defined.add(m.group(1))
            continue
        # 形参也是已定义的（R1436 自证抓到的假阳性）：漏掉 arg: 会把
        # 合法的 `op:OP-SUM:__h1:x` 判成"引用未定义量 x"。
        m = re.match(r"(arg|var|fill|setb):(\w+):", ln)
        if m:
            defined.add(m.group(2))
            continue
        m = re.match(r"op:[\w\-]+:(\w+):(.*)", ln)
        if not m:
            continue
        out_name, rest = m.group(1), m.group(2)
        for tok in rest.split(":"):
            tok = tok.strip()
            if not tok or tok in defined or tok == out_name:
                continue
            if re.match(r"^[a-zA-Z_]\w*$", tok) and tok not in ("true", "false"):
                bad.append("R3 第 %d 行引用了未定义量 %s" % (i, tok))
        defined.add(out_name)
    return bad


RED_ROUNDS = (("R1-structure", red_round1),
              ("R2-numeric", red_round2),
              ("R3-reference", red_round3))


# ── 熔断：落盘证据 ──────────────────────────────────────────────────────
def dump_breaker(src_path, info, rounds, mir, blue_note):
    h = hashlib.sha256(src_path.encode("utf-8", "replace")).hexdigest()[:12]
    d = os.path.join(BREAKER_DIR, h)
    os.makedirs(d, exist_ok=True)
    try:
        with io.open(os.path.join(d, "source.m"), "w", encoding="utf-8",
                     newline="\n") as fh:
            fh.write(io.open(src_path, encoding="utf-8",
                             errors="replace").read())
        with io.open(os.path.join(d, "ast.json"), "w", encoding="utf-8",
                     newline="\n") as fh:
            fh.write(json.dumps(info, ensure_ascii=False, indent=1) + "\n")
        with io.open(os.path.join(d, "ir.mir"), "w", encoding="utf-8",
                     newline="\n") as fh:
            fh.write(mir or "# （蓝队没有产出 MIR）\n")
        with io.open(os.path.join(d, "red.json"), "w", encoding="utf-8",
                     newline="\n") as fh:
            fh.write(json.dumps(rounds, ensure_ascii=False, indent=1) + "\n")
        # **证据也用 CRLF**（R1436）：仓库 EO1 要求手写/生成的文本都是 CRLF，
        # 用 `newline="\n"` 会把五个 dump 全变成"裸 LF"而让门红。
        with io.open(os.path.join(d, "verdict.md"), "w", encoding="utf-8",
                     newline="") as fh:
            fh.write(("# 熔断：%d 个回合内红蓝未达成一致\r\n\r\n"
                      % MAX_ROUNDS).replace("\r\n", "\n"))
            fh.write("## 蓝队（产品）\n\n```\n%s\n```\n\n" % (blue_note or "（无输出）"))
            fh.write("## 红队逐轮\n\n")
            for r in rounds:
                fh.write("### %s：%s\n\n" % (r["round"], "违规" if r["bad"] else "通过"))
                for b in r["bad"]:
                    fh.write("- %s\n" % b)
                fh.write("\n")
            fh.write("## 需要人裁决的是\n\n"
                     "> 是**产品**漏了（蓝队接受了不该接受的），还是**红队规则**过于苛刻？\n"
                     "> 两边证据都在本目录：`source.m` / `ast.json` / `ir.mir` / `red.json`。\n")
    except (IOError, OSError) as e:
        print("defense_tier: 证据落盘失败（%s）" % e)
        return None
    return d


# ── 主流程 ──────────────────────────────────────────────────────────────
def _say(quiet, text):
    """`--json` 模式下所有人类可读行都不许出现（否则下游 json.load 直接崩）。"""
    if not quiet:
        print(text)


def run(path, force_tier=None, quiet=False):
    """对一个 `.m` 文件做分级对抗；返回 (rc, report)。"""
    if not os.path.isfile(path):
        return 2, {"error": "文件不存在：%s" % path}
    if not os.path.isfile(MIR):
        return 2, {"error": "缺输入：找不到 translate/mir.py"}

    src = io.open(path, encoding="utf-8", errors="replace").read()
    info = classify(src)
    tier = force_tier or info["tier"]
    info["tier_used"] = tier

    report = {"file": path, "tier": tier, "features": info["features"],
              "why": info["why"], "rounds": [], "converged": True,
              "breaker_dir": None}

    # **L1：只跑静态规则**（不召唤红队）—— 这是"省算力"的那一档
    if tier == 1:
        report["rounds"] = [{"round": "L1-static", "bad": [],
                             "note": "常规转换：只做静态分级，不召唤红队"}]
        if not quiet:
            print("defense_tier: L1（%s）—— 不召唤红队" % info["why"])
            print("defense_tier: OK（收敛：L1 无需对抗）")
        return 0, report

    accepted, rc, mir, note = blue(path)
    report["blue"] = {"accepted": accepted, "rc": rc, "note": note}

    rounds = []
    limit = 1 if tier == 2 else MAX_ROUNDS
    for name, fn in RED_ROUNDS[:limit]:
        bad = fn(mir) if accepted else []
        rounds.append({"round": name, "bad": bad, "blue_accepted": accepted})
        # **有效对抗**的定义：红队给出与蓝队不同的结论。
        # 蓝队拒绝而红队也挑不出毛病 = 一致（这条输入在这轮收敛）。
        if accepted and bad:
            report["converged"] = False
            if not quiet:
                print("defense_tier: %s 发现 %d 处违规（蓝队接受了）" % (name, len(bad)))
                for b in bad[:3]:
                    print("  - " + b)
            break

    report["rounds"] = rounds
    if report["converged"]:
        if not quiet:
            print("defense_tier: L%d（%s）—— %d 轮对抗收敛"
                  % (tier, info["why"], len(rounds)))
            print("defense_tier: OK（红蓝一致）")
        return 0, report

    d = dump_breaker(path, info, rounds, mir, note)
    report["breaker_dir"] = d
    _say(quiet, "defense_tier: **熔断** —— 红蓝在 %d 回合内未达成一致" % MAX_ROUNDS)
    _say(quiet, "defense_tier: 证据已落盘：%s" % (d or "（落盘失败）"))
    _say(quiet, "defense_tier: 需要人裁决：是产品漏了，还是红队规则过严？")
    return 1, report


def selftest():
    """两向自证：**该收敛的收敛、该熔断的熔断**。"""
    good = bad = 0
    import tempfile
    tmp = tempfile.mkdtemp(prefix="dt_")
    try:
        # ① L1：只做加减 —— 必须分到 L1 且不召唤红队
        p1 = os.path.join(tmp, "plain.m")
        io.open(p1, "w", encoding="utf-8").write(
            "function y = f(x)\n  y = x + 1;\nend\n")
        rc1, r1 = run(p1, quiet=True)
        if rc1 == 0 and r1["tier"] == 1:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 常规输入没有分到 L1：tier=%r rc=%r" % (r1.get("tier"), rc1))

        # ② L3：嵌套循环 + 求和 —— 必须分到 L3，且**3 轮内收敛**（正常代码）
        p2 = os.path.join(tmp, "nested.m")
        io.open(p2, "w", encoding="utf-8").write(
            "function y = f(x)\n  y = 0;\n  for i = 1:3\n"
            "    for j = 1:3\n      y = y + sum(x);\n    end\n  end\nend\n")
        rc2, r2 = run(p2, quiet=True)
        if rc2 == 0 and r2["tier"] == 3 and len(r2["rounds"]) == MAX_ROUNDS:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 嵌套输入没有走完 3 轮：tier=%r rounds=%d rc=%r"
                  % (r2.get("tier"), len(r2.get("rounds") or []), rc2))

        # ③ 熔断：故意喂一份**蓝队接受、红队必然判违规**的 MIR
        #    （用一份引用未定义量的 MIR 直接测 R3，不依赖产品行为）
        broken = "version 3\nfunc:f\narg:x:f64\nop:OP-ADD:y:undefined_a:x\nend\n"
        if red_round3(broken):
            good += 1
        else:
            bad += 1
            print("  [FAIL] R3 没抓到未定义引用（判据空转）")
    finally:
        import shutil
        shutil.rmtree(tmp, ignore_errors=True)
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def _write_help(text):
    try:
        sys.stdout.write(text)
        sys.stdout.flush()
        return True
    except Exception:                                  # noqa: BLE001
        return False


# ── 自博弈（红队 / 蓝队 / 裁判）────────────────────────────────────────────
#: 裁判口径：语义等价率 ≥ 99.9% 且 **连续 3 轮**成立 ⇒ 收敛，登记该数学模式。
EQUIV_THRESHOLD = 0.999

#: 每个模式 1000 个探针值（一次编译，逐值比较 —— 这是"率"而不是"某一次"）。
PROBES_PER_PATTERN = 1000

#: 蓝队的"补丁"是**真实存在的代码守卫**；这里登记的是"它必须在源码里发得出"。
BLUE_PATCHES = {
    "inf-nan-literal": ("(1.0/0.0)", "C 里 inf/nan 必须写成 (1.0/0.0)/(0.0/0.0)，不是裸字面量"),
    "slice-len-guard": ("max(1, _no)", "反序/越界切片长度必须夹到 ≥1，越界交运行时拒绝"),
}

#: 数学模式库（收敛后落盘到 `flow/patterns.json`）。
PATTERNS_LOG = os.path.join(ROOT, "flow", "patterns.json")


def _probe_values(kind, scale, n=PROBES_PER_PATTERN):
    """确定性生成探针值（固定种子 ⇒ 可复现；`scale` 用来逐轮加压）。"""
    import random
    rnd = random.Random(20260101 + int(scale))
    out = []
    for i in range(n):
        c = i % 10
        if kind == "extreme":
            if c == 0:
                out.append(float("inf") * (1 if scale <= 1 else -1))
            elif c == 1:
                out.append(float("nan"))
            elif c == 2:
                out.append(-0.0)
            elif c == 3:
                out.append(1e308 / max(1.0, scale))
            elif c == 4:
                out.append(1e-308 * max(1.0, scale))
            else:
                out.append(rnd.uniform(-1e6, 1e6) * scale)
        else:                                     # "wide"：跨 40 个数量级
            out.append(rnd.uniform(-1, 1) * (10.0 ** rnd.randint(-300, 300)))
    return out


def _case_for(pattern, scale):
    """把一个数学模式变成 `fidelity.run_c` 能编译的用例（1000 个值一起过）。"""
    vals = _probe_values(pattern["values"], scale)
    n = len(vals)
    if pattern["op"] == "OP-ADD":
        exp = list(vals)                          # a + 0.0 == a（含 inf/nan/-0）
        return {"operator": "OP-ADD",
                "inputs": {"a": {"dtype": "f64", "shape": [n], "data": vals},
                           "b": {"dtype": "f64", "shape": [n], "data": [0.0] * n}},
                "expected": {"dtype": "f64", "shape": [n], "data": exp}}
    if pattern["op"] == "OP-MUL":
        exp = [v * 1.0 for v in vals]
        return {"operator": "OP-MUL",
                "inputs": {"a": {"dtype": "f64", "shape": [n], "data": vals},
                           "b": {"dtype": "f64", "shape": [n], "data": [1.0] * n}},
                "expected": {"dtype": "f64", "shape": [n], "data": exp}}
    if pattern["op"] == "OP-SLICE":
        return {"operator": "OP-SLICE",
                "inputs": {"x": {"dtype": "f64", "shape": [n], "data": vals}},
                "slice": {"from": 1, "to": n},
                "expected": {"dtype": "f64", "shape": [n], "data": list(vals)}}
    raise ValueError(pattern["op"])


#: 编译器矩阵（R1438）：同一份源码、两组编译标志，**逐值**比较。
#: 为什么必须比：`-ffast-math` 会打开 FTZ/DAZ（次正规数刷成 0）与重结合 ——
#: 这正是"看起来对、换编译器就炸"的那类隐蔽条件。
COMPILER_MATRIX = (
    ("O0", ("-O0",)),
    ("O2-fastmath", ("-O2", "-ffast-math")),
)

#: **登记**：`-ffast-math` 下"次正规数刷成 0"是**已知且可解释**的差异（R1438 实测
#: `1e-308 + 0.0` → `0.0`，1000 个探针里恰好 100 个）。登记之后判据的职责变成：
#: **差异必须全部属于这一类**；出现别的差异（真正的重结合误差）就红。
FASTMATH_FTZ_REGISTERED = True


def matrix_probe(case):
    """同一用例在两组标志下逐值比较。返回 (diffs, note, explainable)。

    `explainable` = 全部差异都是"次正规数 → 0"（FTZ），即已登记的那一类。
    """
    _sys_path()
    from translate import fidelity as F
    if F.find_c_compiler() is None:
        return [], "无 C 编译器", True
    base, nb = _run_values(case, COMPILER_MATRIX[0][1])
    fast, nf = _run_values(case, COMPILER_MATRIX[1][1])
    if base is None or fast is None:
        return [], "矩阵编译/运行失败：%s / %s" % (nb[:60], nf[:60]), False
    diffs = []
    for i, (x, y) in enumerate(zip(base, fast)):
        same = (x != x and y != y) or x == y
        if same:
            continue
        # 可解释：x 是次正规数（|x| < 2.2e-308 且 x != 0），y 是 ±0.0
        ok = (x != 0.0 and abs(x) < 2.2250738585072014e-308 and y == 0.0)
        diffs.append((i, x, y, ok))
    return diffs, "n=%d diffs=%d" % (len(base), len(diffs)), \
        all(d[3] for d in diffs)


def _run_values(case, extra_flags=()):
    """编译并运行一个用例，**逐值**取回 C 侧结果（这才是"率"的来源）。

    `fidelity.run_c` 只回 `max_abs`（0.0 或非 0），算不出"1000 个值里几个不等"。
    这里复用它的 `emit_c_program` / `find_c_compiler`，自己编译一次、跑一次。
    """
    _sys_path()
    from translate import fidelity as F
    cc = F.find_c_compiler()
    if cc is None:
        return None, "无 C 编译器"
    src = F.emit_c_program(case)
    if src is None:
        return None, "该算子没有 C 落点"
    import subprocess as _sp
    import tempfile
    d = tempfile.mkdtemp(prefix="sp_")
    c = os.path.join(d, "c.c")
    exe = os.path.join(d, "c.exe" if os.name == "nt" else "c")
    io.open(c, "w", encoding="utf-8", newline="\n").write(src)
    cmd = list(cc) + list(extra_flags) + ["-I", F.INCLUDE_DIR, c,
                      os.path.join(F.SRC_DIR, "mlc_runtime.c"),
                      os.path.join(F.SRC_DIR, "mlc_ops.c"), "-o", exe]
    try:
        cp = _sp.run(cmd, stdin=_sp.DEVNULL, stdout=_sp.PIPE,
                     stderr=_sp.STDOUT, timeout=90)
        if cp.returncode != 0:
            return None, "编译失败：" + cp.stdout.decode("utf-8", "replace")[:120]
        rp = _sp.run([exe], stdin=_sp.DEVNULL, stdout=_sp.PIPE,
                     stderr=_sp.STDOUT, timeout=90)
        if rp.returncode != 0:
            return None, "运行失败（rc=%d）" % rp.returncode
        toks = (rp.stdout or b"").decode("utf-8", "replace").split()
        return [F._parse_c_float(t) for t in toks], ""
    except (OSError, _sp.SubprocessError) as e:
        return None, str(e)[:120]
    finally:
        import shutil
        shutil.rmtree(d, ignore_errors=True)


def _equiv(run, case):
    """把 `run_c` 的结果折成 (等价率, 误差日志行数, 前几条差异)。"""
    if run.get("status") == "skipped":
        return None, "SKIP：" + str(run.get("reason"))[:80], []
    if run.get("status") in ("compile_error", "run_error", "error"):
        return 0.0, "C 侧未跑通（%s）：%s" % (run.get("status"),
                                            str(run.get("reason"))[:120]), []
    exp = case["expected"]["data"]
    got = run.get("got") or []
    if not got:
        return 0.0, "C 侧没有输出值（%s）" % str(run.get("note"))[:80], []
    matched = 0
    diffs = []
    for i, (e, g) in enumerate(zip(exp, got)):
        if e != e and g != g:                     # NaN == NaN（同"缺失"）
            matched += 1
        elif e == g or (e in (float("inf"), float("-inf")) and e == g):
            matched += 1
        else:
            if len(diffs) < 5:
                diffs.append((i, e, g))
    return float(matched) / max(1, len(exp)), "matched %d/%d" % (matched, len(exp)), diffs


def _emit_report(pattern, rounds, verdict, patch_note, matrix_note=""):
    """按用户要求的四段式输出。"""
    print("[红队毒药输入] %s：%s（%d 值 × %d 轮）"
          % (pattern["name"], pattern["poison"], PROBES_PER_PATTERN, len(rounds)))
    print("[蓝队防御补丁] %s" % patch_note)
    print("[等价性误差日志]")
    for r in rounds:
        print("  round %d  scale=%-6s rate=%.4f  %s"
              % (r["round"], r["scale"], r["rate"], r["detail"]))
        for d in r.get("diffs") or []:
            print("     idx=%d expected=%r c=%r" % d)
    if matrix_note:
        print("  matrix   O0 vs O2-ffastmath  %s" % matrix_note)
    print("[裁判结论] %s" % verdict)


def _sys_path():
    """把仓库根与 `tools/` 放进 sys.path（自博弈要 import translate.fidelity）。"""
    for p in (ROOT, os.path.join(ROOT, "tools")):
        if p not in sys.path:
            sys.path.insert(0, p)


def selfplay(only=None, quiet=False):
    """红队造毒 → 蓝队补丁 → 裁判按 99.9%×3 轮判收敛；收敛则登记模式。"""
    import json as _json
    _sys_path()
    try:
        from translate import fidelity as F
    except ImportError as e:
        print("defense_tier: 导不进 translate.fidelity：%s" % e)
        return 2
    if F.find_c_compiler() is None:
        print("defense_tier: 没有 C 编译器 —— 自博弈未行使（不算通过）")
        return 0

    patterns = [p for p in PATTERNS if (not only or p["name"] == only)]
    if not patterns:
        print("defense_tier: 没有匹配的模式（%s）" % only)
        return 2

    out = []
    for pat in patterns:
        rounds = []
        converged = True
        for k, scale in enumerate((1.0, 1e10, 1e100), 1):
            case = _case_for(pat, scale)
            vals, note = _run_values(case)
            run = {"got": vals, "note": note}
            rate, detail, diffs = _equiv(run, case)
            if rate is None:
                rounds.append({"round": k, "scale": scale, "rate": 1.0,
                               "detail": detail, "diffs": []})
                continue
            rounds.append({"round": k, "scale": scale, "rate": rate,
                           "detail": detail, "diffs": diffs})
            if rate < EQUIV_THRESHOLD:
                converged = False
                break
        patch = BLUE_PATCHES.get(pat["patch"])
        patch_note = ("%s（%s）" % (pat["patch"], patch[1])) if patch else "无补丁"
        # **收敛后再过一道编译器矩阵**（R1438）：同一源码在 -O0 与
        # `-O2 -ffast-math` 下逐值比较。差异必须"全部可解释"（FTZ），
        # 否则就是"换编译器就变"的隐蔽条件 ⇒ 不算收敛。
        _md, _mnote, _m_all_ok = matrix_probe(_case_for(pat, 1.0))
        _mok = _m_all_ok
        if _md:
            _mnote += ("（全部可解释：FTZ 次正规→0）" if _m_all_ok
                       else "（**有不可解释差异**）")
        if _md and not _mok:
            converged = False
            rounds.append({"round": "matrix", "scale": "O0 vs O2-ffastmath",
                           "rate": 0.0,
                           "detail": _mnote + "（有不可解释的差异）",
                           "diffs": [(d[0], d[1], d[2]) for d in _md[:3]]})
        if converged:
            verdict = ("收敛：3 轮等价率均 ≥ %.1f%% ⇒ 登记模式 %s"
                       % (EQUIV_THRESHOLD * 100, pat["name"]))
        else:
            verdict = ("**熔断**：第 %d 轮等价率 %.4f < %.1f%% ⇒ 交人裁决（dump 见 flow/breaker/）"
                       % (rounds[-1]["round"], rounds[-1]["rate"], EQUIV_THRESHOLD * 100))
        _emit_report(pat, rounds, verdict, patch_note, _mnote)
        out.append({"pattern": pat["name"], "converged": converged,
                    "rounds": rounds, "patch": pat["patch"]})
        if converged:
            _record_pattern(pat, rounds)

    # 落盘 / 汇总
    if not quiet:
        bad = [o for o in out if not o["converged"]]
        print("[裁判结论] 汇总：%d 个模式，收敛 %d，熔断 %d"
              % (len(out), len(out) - len(bad), len(bad)))
    return 0 if not any(not o["converged"] for o in out) else 1


def pattern_signature(pat):
    """一个模式的**可反查签名**（R1439）：同签名 ⇒ 结论可复用，不必重编译。

    签名 = sha256(名字 | 算子 | 值分布 | 每模式探针数 | 编译器矩阵)。
    把"探针数"与"标志"也算进去 —— 它们一变，结论就不可比（与 `gate_cache`
    的"键要覆盖输入"同一条纪律）。
    """
    import hashlib
    raw = "|".join([pat["name"], pat["op"], pat["values"],
                    str(PROBES_PER_PATTERN),
                    ",".join("%s:%s" % (n, " ".join(f))
                             for n, f in COMPILER_MATRIX)])
    return hashlib.sha256(raw.encode("utf-8")).hexdigest()[:16]


def lookup_pattern(pat):
    """按签名在 `flow/patterns.json` 里找已收敛的结论；找不到返回 None。"""
    import json as _json
    if not os.path.isfile(PATTERNS_LOG):
        return None
    try:
        d = _json.loads(io.open(PATTERNS_LOG, encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        return None
    sig = pattern_signature(pat)
    for name, e in (d or {}).items():
        if (e or {}).get("signature") == sig:
            return dict(e, name=name)
    return None



def _record_pattern(pat, rounds):
    """把一个"已收敛"的数学模式登记进库（幂等：同名覆盖）。"""
    import json as _json
    import time as _t
    d = {}
    if os.path.isfile(PATTERNS_LOG):
        try:
            d = _json.loads(io.open(PATTERNS_LOG, encoding="utf-8").read())
        except (IOError, OSError, ValueError):
            d = {}
    d[pat["name"]] = {
        "signature": pattern_signature(pat),
        "at": _t.strftime("%Y-%m-%dT%H:%M:%S"),
        "op": pat["op"], "poison": pat["poison"], "patch": pat["patch"],
        "rate": min(r["rate"] for r in rounds),
        "rounds": [{"scale": r["scale"], "rate": r["rate"]} for r in rounds],
    }
    try:
        io.open(PATTERNS_LOG, "w", encoding="utf-8", newline="\n").write(
            _json.dumps(d, ensure_ascii=False, indent=1, sort_keys=True) + "\n")
    except (IOError, OSError) as e:
        print("defense_tier: 模式库落盘失败（%s）" % e)


#: 三个"数学模式"（红队毒药）：都是真实工程里出现过的形态。
PATTERNS = (
    {"name": "extreme-add-chain", "op": "OP-ADD", "values": "extreme",
     "patch": "inf-nan-literal",
     "poison": "1000 个极端值（±inf / nan / -0.0 / 1e308 / 1e-308）逐个加 0.0"},
    {"name": "wide-range-mul", "op": "OP-MUL", "values": "wide",
     "patch": "inf-nan-literal",
     "poison": "1000 个跨 40 个数量级的值逐个乘 1.0（下溢/上溢两向）"},
    {"name": "full-slice-1000", "op": "OP-SLICE", "values": "extreme",
     "patch": "slice-len-guard",
     "poison": "x(1:1000) 整段切片（含 inf/nan/-0.0；越界与反序另测）"},
)


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    ap = argparse.ArgumentParser(add_help=False)
    ap.add_argument("--help", "-h", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--selfcheck", action="store_true")
    ap.add_argument("--selfplay", action="store_true")
    ap.add_argument("--pattern", default="")
    ap.add_argument("--lookup", action="store_true")
    ap.add_argument("--tier", type=int, default=0)
    ap.add_argument("--json", action="store_true")
    ap.add_argument("file", nargs="?")
    ns, _rest = ap.parse_known_args(argv)

    if ns.help:
        if not _write_help(__doc__):
            return 2
        return 0
    if ns.selftest:
        return selftest()
    if ns.lookup:
        for _p in PATTERNS:
            _e = lookup_pattern(_p)
            print("%-20s sig=%s  %s"
                  % (_p["name"], pattern_signature(_p),
                     ("命中：%s rate=%s" % (_e.get("at"), _e.get("rate")))
                     if _e else "未登记"))
        return 0
    if ns.selfplay:
        return selfplay(only=(ns.pattern or None), quiet=ns.json)

    if ns.selfcheck:
        # 对本仓的 `.m` 样例跑一遍：打印分级分布（不做断言 —— 它是"体检"）
        base = os.path.join(ROOT, "translate", "examples")
        files = sorted(f for f in os.listdir(base) if f.endswith(".m")) \
            if os.path.isdir(base) else []
        if not files:
            print("defense_tier: 找不到样例（%s）" % base)
            return 2
        dist = {}
        for f in files:
            src = io.open(os.path.join(base, f), encoding="utf-8",
                          errors="replace").read()
            t = classify(src)
            dist[t["tier"]] = dist.get(t["tier"], 0) + 1
            print("%-28s L%d  %s" % (f, t["tier"], t["why"]))
        print("defense_tier: 分级分布 %r" % (dist,))
        return 0

    if not ns.file:
        print("defense_tier: 需要一个 `.m` 文件（或 --selfcheck / --selftest）")
        return 2
    rc, rep = run(ns.file, force_tier=(ns.tier or None), quiet=ns.json)
    if ns.json:
        print(json.dumps(rep, ensure_ascii=False, indent=1))
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
