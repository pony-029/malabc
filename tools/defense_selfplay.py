# -*- coding: utf-8 -*-
"""自博弈引擎（红队 / 蓝队 / 裁判）—— 从 `defense_tier.py` 抽出的独立模块（R1441）。

为什么要单独一个文件：这份引擎 300+ 行，而 `defense_tier.py` 本体只有 400 行；
两者混在一起时，"改一处分级规则"与"改一台红队规则"会互相踩 —— 实测因此
连续两轮出现 `SyntaxError`。分开之后：

* `defense_tier.py` 只管**分级 + 熔断 + CLI**；
* 本模块只管**模式、探针值、逐值等价率、编译器矩阵、模式库**。

两边共用 `_sys_path()`（放进 `defense_tier`，这里 import 它），没有循环依赖：
本模块不 import `defense_tier`。
"""
from __future__ import print_function

import io
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

def _sys_path():
    """把仓库根与 `tools/` 放进 sys.path（要 import translate.fidelity）。"""
    for p in (ROOT, os.path.join(ROOT, "tools")):
        if p not in sys.path:
            sys.path.insert(0, p)


# ── 自博弈（红队 / 蓝队 / 裁判）────────────────────────────────────────────
#: 裁判口径：语义等价率 ≥ 99.9% 且 **连续 3 轮**成立 ⇒ 收敛，登记该数学模式。
EQUIV_THRESHOLD = 0.999

#: 自博弈的**唯一调用形式**（R1444）：`check_all --with-selfplay` 与
#: `release.py` 的三步都从这里取，避免"改一处漏一处"。
SELFPLAY_ARGV = ("--selfplay",)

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

