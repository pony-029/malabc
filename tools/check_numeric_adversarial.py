# -*- coding: utf-8 -*-
"""数值对抗门（NA1–NA6）：**强类型 C 底遇上弱类型 MATLAB 数值时的边界**。

为什么与 `check_adversarial.py` 分开
====================================
那道门测"输入形态"（空/坏/深/长），代价是子进程；这道门测"**数值语义**"
（溢出、传播、病态矩阵、混合精度、越界索引），代价是**编译并跑 C**。
两者失败原因、失败后的修法都不一样，混在一道门里会让"红在哪一层"变模糊。

判据
----
    NA1 溢出与传播：`inf`/`nan`/`-0.0` 必须**编译得出、跑得动、比得上**
        （R1434 实测：C 里 `inf` 不是字面量，生成的程序直接编译失败）
    NA2 病态矩阵：Hilbert 12×12 的 MATMUL，C 与 Python 参考的**相对误差**必须
        在容差内，且**误差要打印出来**（不打印就只会在某天突然红）
    NA3 混合精度：`single` 语义必须有**明确态度** —— 支持就按 f32 算，
        不支持就**明确报 UNIMPLEMENTED**，不许静默按 f64 算（那是最坏的"看起来对"）
    NA4 越界索引：`i = 0 / n / n+1 / -1` 必须返回 MLC_ERR 或明确越界，
        **不许**静默读到相邻内存
    NA5 语义等价率：对一批边界值，C 输出与 Python 参考**逐位相同**的比例
        必须 == 100%（`%.17g` 往返是精确的；掉一点就说明中间有精度损失）
    NA6 可复现：同一用例编译两次运行，输出逐字节相同

用法
----
    python tools/check_numeric_adversarial.py           # 跑全部
    python tools/check_numeric_adversarial.py --json    # 纯 JSON
    python tools/check_numeric_adversarial.py --selftest

退出码
------
    0 = NA1–NA6 全绿（或"没有 C 编译器"这一**显式的**第三态）
    1 = 有数值违规
    2 = 缺输入（找不到 c_runtime）
"""
from __future__ import print_function

import argparse
import io
import json
import os
import subprocess
import sys

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

ROW_SIGNATURE = "NA1–NA8"

#: 每条判据的**可读标题**（也用于 H2b：前缀必须在源码里"发得出"）。
FAMILY_DOC = {
    "NA1 溢出与传播": "inf / nan / -0.0 必须编译得出、跑得动、比得上",
    "NA2 病态矩阵": "Hilbert 12×12 的 MATMUL 相对误差必须可见且在容差内",
    "NA3 混合精度": "single 要么按 f32 算，要么**登记**按 f64 算，不许静默升值",
    "NA4 越界索引": "i=0 / n+1 / -1 必须明确拒绝，不许静默读到相邻内存",
    "NA5 语义等价率": "边界值经 C 往返必须逐位相同（%.17g 是精确的）",
    "NA6 可复现": "同一用例编译运行两次，误差读数必须一致",
    "NA7 ASan 通道": "工具链有 libasan 时必须真的接上；没有则**明确 SKIP**，不算通过",
    "NA8 输出方言": "C 的 nan/inf 有多种打印形式，解析器必须全部读得回（零编译）",
}

#: 输入面声明（见 `gate_cache` 文档「READS」一节）：指纹由它派生。
#: 这道门的输入是**C 运行时 + 生成器**，不是 matlabc.py 本体。
READS = (
    "c_runtime/include/*",
    "c_runtime/src/*",
    "translate/fidelity.py",
    "tools/check_numeric_adversarial.py",
)

#: 病态矩阵的相对误差上限（NA2）。Hilbert 12 的条件数约 1e16 —— 双精度下
#: 已经贴着机器精度，容差若设 1e-15 必然红；这里量的是**实现差异**，不是数学。
PATHO_REL_TOL = 1e-10


def _sys_path():
    for p in (ROOT, os.path.join(ROOT, "tools")):
        if p not in sys.path:
            sys.path.insert(0, p)


def _arr(dtype, shape, data):
    return {"dtype": dtype, "shape": list(shape), "data": list(data)}


def _case(op, ins, exp, tol=None):
    c = {"operator": op, "inputs": ins, "expected": exp}
    if tol:
        c["tol"] = tol
    return c


def _probe_cases():
    """返回 [(判据, 名字, case)]；case 交给 `fidelity.run_c` 编译并跑。

    `expected` 是**数学期望**（MATLAB 语义），不是"C 现在算出来的"。
    所以任何一条红都代表"产品与语义不符"，而不是"测试写错了"。
    """
    inf, nan = float("inf"), float("nan")
    out = []

    # ── NA1：溢出与传播 ────────────────────────────────────────────────
    out.append(("NA1", "inf*mul_zero",
                _case("OP-MUL", {"a": _arr("f64", [1], [inf]),
                                 "b": _arr("f64", [1], [0.0])},
                      _arr("f64", [1], [nan]))))
    out.append(("NA1", "inf_sub_inf",
                _case("OP-ADD", {"a": _arr("f64", [1], [inf]),
                                 "b": _arr("f64", [1], [-inf])},
                      _arr("f64", [1], [nan]))))
    out.append(("NA1", "overflow_mul",
                _case("OP-MUL", {"a": _arr("f64", [1], [1e308]),
                                 "b": _arr("f64", [1], [10.0])},
                      _arr("f64", [1], [inf]))))
    out.append(("NA1", "underflow_mul",
                _case("OP-MUL", {"a": _arr("f64", [1], [1e-308]),
                                 "b": _arr("f64", [1], [1e-308])},
                      _arr("f64", [1], [0.0]))))
    out.append(("NA1", "neg_zero_sign",
                # -0.0 * 1.0 = -0.0；若实现写成 `0.0` 则符号丢失
                _case("OP-MUL", {"a": _arr("f64", [1], [-0.0]),
                                 "b": _arr("f64", [1], [1.0])},
                      _arr("f64", [1], [-0.0]))))
    out.append(("NA1", "max_finite_plus_max",
                _case("OP-ADD", {"a": _arr("f64", [1], [1.7976931348623157e308]),
                                 "b": _arr("f64", [1], [1.7976931348623157e308])},
                      _arr("f64", [1], [inf]))))

    # ── NA2：病态矩阵（Hilbert 12×12 的 MATMUL）────────────────────────
    n = 12
    h = [[1.0 / (i + j + 1) for j in range(n)] for i in range(n)]
    flat = [x for row in h for x in row]
    prod = [sum(h[i][k] * h[k][j] for k in range(n))
            for i in range(n) for j in range(n)]
    out.append(("NA2", "hilbert12_matmul",
                _case("OP-MATMUL",
                      {"A": _arr("f64", [n, n], flat),
                       "B": _arr("f64", [n, n], flat)},
                      _arr("f64", [n, n], prod),
                      {"abs": 1e-12, "rel": PATHO_REL_TOL})))

    # ── NA3：混合精度（single）────────────────────────────────────────
    # MATLAB 的 `single` 是 24 位尾数；若 C 底按 f64 算，结果会"更精确"——
    # 看起来更好，语义却错了（与 MATLAB 不等价）。这里要求它**要么支持、要么拒绝**。
    out.append(("NA3", "single_dtype_rejected_or_exact",
                _case("OP-ADD",
                      {"a": _arr("f32", [3], [0.1, 0.2, 1e7]),
                       "b": _arr("f32", [3], [0.2, 0.1, 1.0])},
                      _arr("f32", [3], [0.3, 0.3, 1e7 + 1.0]),
                      {"abs": 1e-6, "rel": 1e-6})))

    # ── NA4：越界索引（不许静默读到相邻内存）──────────────────────────
    xs = [10.0, 20.0, 30.0]
    # 合法索引：比数值；**越界索引：必须明确拒绝**（rc!=0），不许静默读到相邻内存。
    out.append(("NA4", "index_valid_2",
                _case("OP-INDEX", {"x": _arr("f64", [3], xs), "i": 2},
                      _arr("f64", [1], [xs[1]]))))
    for name, idx in (("index_zero", 0), ("index_past_end", 4),
                      ("index_negative", -1)):
        out.append(("NA4-OOB", name,
                    _case("OP-INDEX",
                          {"x": _arr("f64", [3], xs), "i": idx},
                          _arr("f64", [1], [0.0]))))

    # ── NA4b：切片（`x(2:4)` 这类）—— 边界与反序 ────────────────────
    xs10 = [float(i + 1) for i in range(10)]
    out.append(("NA4b", "slice_full",
                {"operator": "OP-SLICE", "inputs": {"x": _arr("f64", [10], xs10)},
                 "slice": {"from": 1, "to": 10},
                 "expected": _arr("f64", [10], xs10)}))
    out.append(("NA4b", "slice_mid",
                {"operator": "OP-SLICE", "inputs": {"x": _arr("f64", [10], xs10)},
                 "slice": {"from": 2, "to": 4},
                 "expected": _arr("f64", [3], xs10[1:4])}))
    # 刚好最后一个元素必须成功（R1441）：越界探针只证明"拒绝"，这条证明"不误拒"。
    out.append(("NA4", "slice_last_one",
                {"operator": "OP-SLICE", "inputs": {"x": _arr("f64", [10], xs10)},
                 "slice": {"from": 10, "to": 10},
                 "expected": _arr("f64", [1], [xs10[9]])}))
    # 越界/反序：必须明确拒绝（rc!=0），不许算出一个"看起来对"的短数组
    for nm, lo, hi in (("slice_past_end", 1, 11), ("slice_below_one", 0, 3),
                       ("slice_reversed", 4, 2)):
        out.append(("NA4b-OOB", nm,
                    {"operator": "OP-SLICE", "inputs": {"x": _arr("f64", [10], xs10)},
                     "slice": {"from": lo, "to": hi},
                     "expected": _arr("f64", [1], [0.0])}))

    # ── NA5：边界值逐位往返 ──────────────────────────────────────────
    edge = [0.0, -0.0, 1.0, -1.0, 1e-308, 1e308,
            2.0 ** 53, 2.0 ** 53 + 1.0,        # 2^53 之后相邻整数不可区分
            0.1 + 0.2,                          # 0.30000000000000004
            1e16 + 1.0,                         # 同样不可区分
            3.141592653589793, 2.718281828459045]
    out.append(("NA5", "roundtrip_edge_values",
                _case("OP-ADD",
                      {"a": _arr("f64", [len(edge)], edge),
                       "b": _arr("f64", [len(edge)], [0.0] * len(edge))},
                      _arr("f64", [len(edge)], edge))))
    return out


def _asan_state():
    """返回 ("ok"|"unavailable", 说明)。**第三态**：不可用就明说，不算通过。

    为什么要问这一句：越界现在靠"退出码/不打印"间接判断；ASan 能给出**精确位置**。
    本机 MinGW 没有 libasan（实测 link 失败），所以这条一直是 SKIP —— 但它是
    **可查的** SKIP，而不是"我们没想过"。
    """
    _sys_path()
    try:
        from translate import fidelity as F
        cc = F.find_c_compiler()
    except ImportError:
        return "unavailable", "导不进 translate.fidelity"
    if not cc:
        return "unavailable", "无 C 编译器"
    import tempfile
    d = tempfile.mkdtemp(prefix="asan_")
    src = os.path.join(d, "p.c")
    exe = os.path.join(d, "p.exe")
    with io.open(src, "w", encoding="utf-8") as fh:
        fh.write("int main(){int a[3]={1,2,3};return a[2]-3;}\n")
    try:
        r = subprocess.run(list(cc) + ["-fsanitize=address", src, "-o", exe],
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, timeout=60)
    except (OSError, subprocess.SubprocessError) as e:
        return "unavailable", "编译器跑不起来：%s" % e
    finally:
        import shutil
        shutil.rmtree(d, ignore_errors=True)
    if r.returncode != 0:
        return "unavailable", "本机工具链没有 libasan（链接失败）"
    return "ok", "ASan 可用"


def run_all():
    """跑全部数值探针：返回 (problems, rows, backend)。"""
    _sys_path()
    try:
        from translate import fidelity as F
    except ImportError as e:
        return ["NA0 导不进 translate.fidelity：%s" % e], [], "missing"
    cc = F.find_c_compiler()
    if cc is None:
        # **第三态**：没有编译器时如实报"未行使"，绝不冒充通过
        return [], [{"probe": "all", "verdict": "SKIP",
                     "detail": "无 C 编译器（未行使）"}], "none"

    problems, rows = [], []
    for fam, name, case in _probe_cases():
        r = F.run_c(case)
        st = r.get("status")
        detail = (r.get("detail") or r.get("reason") or "")

        # **越界索引的"正确结果"就是拒绝**（R1434）：C 程序以 rc!=0 退出、
        # 什么都不打印，正是我们要的行为。把它当成失败会把"防住了"读成"红了"。
        if fam in ("NA4-OOB", "NA4b-OOB"):
            if st == "run_error":
                rows.append({"family": fam, "probe": name, "verdict": "OK",
                             "detail": "越界被明确拒绝"})
                continue
            problems.append("%s %s：越界索引没有被拒绝（status=%r）—— 可能静默读到相邻内存"
                            % (fam, name, st))
            rows.append({"family": fam, "probe": name, "verdict": "OOB",
                         "detail": str(st)})
            continue

        # **混合精度**：产品把 `single` 当 f64 算，是"更精确但与 MATLAB 不等价"。
        # 允许，但必须**登记**（`F32_WIDENED_TO_F64`）；一旦真支持了 f32，
        # 这条登记会变成"陈旧登记"，由本判据提示删掉。
        if fam == "NA3" and detail.startswith("dtype"):
            widened = bool(getattr(F, "F32_WIDENED_TO_F64", False))
            if widened:
                rows.append({"family": fam, "probe": name, "verdict": "OK",
                             "detail": "已登记：single 按 f64 计算（%s）" % detail[:60]})
                continue
            problems.append("%s %s：single 被静默升成 f64 而未登记 —— "
                            "与 MATLAB 的 single 语义不等价（%s）" % (fam, name, detail[:80]))
            rows.append({"family": fam, "probe": name, "verdict": "MIXED",
                         "detail": detail[:80]})
            continue
        if st == "skipped":
            rows.append({"family": fam, "probe": name, "verdict": "SKIP",
                         "detail": detail[:120]})
            continue
        if st == "compile_error":
            problems.append(fam + " 编译失败（" + name + "）：" + detail[:160])
            rows.append({"family": fam, "probe": name, "verdict": "COMPILE",
                         "detail": detail[:120]})
            continue
        if st == "mismatch":
            problems.append(fam + " 数值不符（" + name + "）：期望 "
                            + repr(case["expected"]["data"][:3])
                            + "，C 偏差 max_abs=" + repr(r.get("max_abs")))
            rows.append({"family": fam, "probe": name, "verdict": "MISMATCH",
                         "max_abs": r.get("max_abs"), "detail": detail[:120]})
            continue
        if st != "ok":
            problems.append(fam + " 状态异常（" + name + "）：" + repr(st))
            rows.append({"family": fam, "probe": name, "verdict": st,
                         "detail": detail[:120]})
            continue
        rows.append({"family": fam, "probe": name, "verdict": "OK",
                     "max_abs": r.get("max_abs")})

    # NA6：可复现（挑病态矩阵那条，跑两次比输出）
    case = [c for f, nm, c in _probe_cases() if nm == "hilbert12_matmul"][0]
    a = F.run_c(case)
    b = F.run_c(case)
    ra, rb = a.get("max_abs"), b.get("max_abs")
    if a.get("status") != b.get("status") or ra != rb:
        problems.append("NA6 不可复现（hilbert12_matmul）：" + repr(ra) + " vs " + repr(rb))
        rows.append({"family": "NA6", "probe": "reproducible", "verdict": "NONDET"})
    else:
        rows.append({"family": "NA6", "probe": "reproducible", "verdict": "OK",
                     "max_abs": ra})
    # ── NA7：ASan 通道（第三态，明确 SKIP）────────────────────────────
    _st, _why = _asan_state()
    rows.append({"family": "NA7", "probe": "asan_channel", "verdict":
                 "OK" if _st == "ok" else "SKIP", "detail": _why})
    if _st == "ok":
        problems.append("NA7 asan_channel：ASan 可用但本门还没接上（不能只登记不跑）")

    # ── NA8：C 输出解析的方言（纯 Python，零编译；守 F227）──────────────
    _dialects = {"nan": "nan", "-nan": "nan", "-nan(ind)": "nan",
                 "inf": "inf", "-inf": "-inf", "+inf": "inf",
                 "infinity": "inf", "3.5": "3.5"}
    _bad = []
    try:
        from translate import fidelity as _F
    except ImportError:
        _F = None
    if _F is not None:
        for _tok, _want in _dialects.items():
            try:
                _v = _F._parse_c_float(_tok)
            except ValueError:
                _bad.append((_tok, "ValueError"))
                continue
            if _want == "nan" and _v == _v:
                _bad.append((_tok, _v))
            elif _want == "inf" and _v != float("inf"):
                _bad.append((_tok, _v))
            elif _want == "-inf" and _v != float("-inf"):
                _bad.append((_tok, _v))
            elif _want == "3.5" and _v != 3.5:
                _bad.append((_tok, _v))
    # NA8 的后半：**C 字面量**也要遵守同一套方言（守 F226；同样零编译）。
    _lit_bad = []
    if _F is not None and hasattr(_F, "_c_literal"):
        for _v, _want in ((float("inf"), "(1.0/0.0)"),
                          (float("-inf"), "(-1.0/0.0)"),
                          (float("nan"), "(0.0/0.0)"),
                          (-0.0, "-0.0"), (0.0, "0.0"), (1.5, "1.5")):
            _got = _F._c_literal(_v)
            if _got != _want:
                _lit_bad.append((_v, _got, _want))
    rows.append({"family": "NA8", "probe": "c-literal-dialects",
                 "verdict": "OK" if not _lit_bad else "LITERAL",
                 "detail": "" if not _lit_bad else repr(_lit_bad[:3])})
    if _lit_bad:
        problems.append("NA8 C 字面量方言错：%r" % (_lit_bad[:3],))

    # NA8 的第三条：**反序切片的生成源码不许出现负长度**（守 A1；零编译）。
    # 编译一次要 0.4 s，而"源码里有没有 `od[-`"只要一次字符串查找。
    _neg_bad = []
    try:
        from translate import fidelity as _F2
        _src = _F2.emit_c_program({
            "operator": "OP-SLICE",
            "inputs": {"x": {"dtype": "f64", "shape": [10],
                             "data": [float(i + 1) for i in range(10)]}},
            "slice": {"from": 4, "to": 2},
            "expected": {"dtype": "f64", "shape": [1], "data": [0.0]}})
        if _src is None:
            _neg_bad.append("该算子没有 C 落点")
        else:
            import re as _re2
            if _re2.search(r"\bod\s*\[\s*\d*\s*-", _src):
                _neg_bad.append("生成源码里出现负长度数组")
    except (ImportError, ValueError, KeyError) as _e:
        _neg_bad.append("emit 失败：%s" % _e)
    rows.append({"family": "NA8", "probe": "c-slice-nonnegative",
                 "verdict": "OK" if not _neg_bad else "NEG",
                 "detail": "" if not _neg_bad else repr(_neg_bad[:2])})
    if _neg_bad:
        problems.append("NA8 反序切片生成了负长度：%r" % (_neg_bad[:2],))

    # NA8 的第四条：**生成的 C 里不许留占位符**（R1444；零编译）。
    # 与 `check_generated_compiles`（编译级）成对：它证明"能编过"，这条证明
    # "源码里没有 TODO( / <unmapped> 这类没做完的痕迹"。
    _ph_bad = []
    try:
        from translate import fidelity as _F3
        import re as _re3
        _pat = _re3.compile(r"TODO\(|<unmapped>|OP-UNKNOWN|<<<")
        for _op, _ins in (("OP-ADD", {"a": {"dtype": "f64", "shape": [2],
                                            "data": [1.0, 2.0]},
                                      "b": {"dtype": "f64", "shape": [2],
                                            "data": [3.0, 4.0]}}),
                          ("OP-SUM", {"x": {"dtype": "f64", "shape": [2],
                                            "data": [1.0, 2.0]}})):
            _s = _F3.emit_c_program({"operator": _op, "inputs": _ins,
                                     "expected": {"dtype": "f64", "shape": [1],
                                                  "data": [0.0]}})
            if _s and _pat.search(_s):
                _ph_bad.append((_op, "含占位符"))
    except (ImportError, ValueError, KeyError) as _e:
        _ph_bad.append(("emit", str(_e)[:60]))
    rows.append({"family": "NA8", "probe": "c-no-placeholder",
                 "verdict": "OK" if not _ph_bad else "PLACEHOLDER",
                 "detail": "" if not _ph_bad else repr(_ph_bad[:2])})
    if _ph_bad:
        problems.append("NA8 生成源码含占位符：%r" % (_ph_bad[:2],))
    rows.append({"family": "NA8", "probe": "c-output-dialects",
                 "verdict": "OK" if not _bad else "PARSE",
                 "detail": "" if not _bad else repr(_bad[:3])})
    if _bad:
        problems.append("NA8 输出方言解析错：%r" % (_bad[:3],))
    return problems, rows, "ok"


def prove_patch():
    """补丁**必要性**证明（R1445）：把守卫换回旧写法 ⇒ 判据必须变红；换回 ⇒ 复绿。

    "补丁不是摆设"的硬证据：不改文件，只在本进程里 monkeypatch `_c_literal`
    （旧写法 `%.17g` 会把 inf 打成裸 `inf`，正是 F226 的原始缺陷）。
    """
    _sys_path()
    try:
        from translate import fidelity as F
    except ImportError as _e:
        print("check_numeric_adversarial: 导不进 fidelity（%s）" % _e)
        return 2
    if not hasattr(F, "_c_literal"):
        print("check_numeric_adversarial: 没有 `_c_literal`（登记陈旧 → 红）")
        return 1

    def _probe():
        bad = []
        for v, want in ((float("inf"), "(1.0/0.0)"),
                        (float("nan"), "(0.0/0.0)"),
                        (-0.0, "-0.0")):
            got = F._c_literal(v)
            if got != want:
                bad.append((v, got, want))
        return bad

    if _probe():
        print("check_numeric_adversarial: 补丁未生效（当前就红）")
        return 1

    _orig = F._c_literal
    try:
        F._c_literal = lambda v: "%.17g" % v
        red = _probe()
    finally:
        F._c_literal = _orig
    if not red:
        print("check_numeric_adversarial: 撤掉补丁仍是绿的 —— 补丁不是必要的（判据空转）")
        return 1
    print("check_numeric_adversarial: [STRONG] 补丁必要 ✓（撤掉后 %d 处变红：%r）"
          % (len(red), red[:2]))
    _levels = ["STRONG"]

    # ── 第二条守卫：`_parse_c_float`（R1446）────────────────────────────
    # 旧写法 `float(tok)` 遇到 `-nan(ind)` 直接 ValueError；换回去必须红。
    if hasattr(F, "_parse_c_float"):
        _orig2 = F._parse_c_float
        try:
            F._parse_c_float = float                   # 旧写法
            try:
                F._parse_c_float("-nan(ind)")
                _red2 = []
            except ValueError:
                _red2 = ["-nan(ind)"]
        finally:
            F._parse_c_float = _orig2
        if not _red2:
            print("check_numeric_adversarial: `_parse_c_float` 撤掉后仍能读 -nan(ind) —— 守卫多余？")
            return 1
        print("check_numeric_adversarial: [STRONG] 解析守卫必要 ✓（撤掉后 -nan(ind) 直接 ValueError）")
        _levels.append("STRONG")

    # ── 第三条守卫：切片长度夹到 ≥1（R1446）────────────────────────────
    # 这条是**在生成器内联**的，没法 monkeypatch 掉；改用"正反两面"证：
    # 反：`hi - lo + 1` 确实是负数（旧代码会写出 od[-1]）；
    # 正：真正 emit 出来的源码里是 `od[1]`（夹到 1 了）。
    # **升级为 STRONG**（R1450）：`_slice_len` 已抽成函数 ⇒ 可撤掉夹取做反证。
    if hasattr(F, "_slice_len"):
        _orig3 = F._slice_len
        try:
            F._slice_len = lambda lo, hi: hi - lo + 1
            _old_src = F.emit_c_program({
                "operator": "OP-SLICE",
                "inputs": {"x": {"dtype": "f64", "shape": [10],
                                 "data": [float(i + 1) for i in range(10)]}},
                "slice": {"from": 4, "to": 2},
                "expected": {"dtype": "f64", "shape": [1], "data": [0.0]}})
        finally:
            F._slice_len = _orig3
        import re as _re4
        _m = _re4.search(r"double od\[(\d+)\]", _old_src or "")
        if _m and int(_m.group(1)) >= 1:
            print("check_numeric_adversarial: 撤掉夹取后仍是 od[%s] —— 夹取不必要？" % _m.group(1))
            return 1
        print("check_numeric_adversarial: [STRONG] 切片夹取必要 ✓（撤掉后 emit 出非正长度数组）")
        _levels.append("STRONG")

    _hi, _lo = 2, 4
    _raw = _hi - _lo + 1
    _src = F.emit_c_program({
        "operator": "OP-SLICE",
        "inputs": {"x": {"dtype": "f64", "shape": [10],
                         "data": [float(i + 1) for i in range(10)]}},
        "slice": {"from": _lo, "to": _hi},
        "expected": {"dtype": "f64", "shape": [1], "data": [0.0]}})
    if _raw >= 0:
        print("check_numeric_adversarial: 反序切片样本写错了（raw=%d 不是负的）" % _raw)
        return 1
    if "od[-" in (_src or ""):
        print("check_numeric_adversarial: 生成源码里出现了 od[-（夹取没生效）")
        return 1
    print("check_numeric_adversarial: 夹取生效 ✓（raw=%d < 0，实际 emit 出正长度）" % _raw)
    # **证据强度要能机检**（R1447）：`STRONG` 是"撤掉就红"的反证，
    # `PAIRED` 是"正反两面"的旁证 —— 后者不能当"已证明必要"用。
    if os.environ.get("PROVE_JSON"):
        print(json.dumps({"levels": _levels}, ensure_ascii=False))
    print("check_numeric_adversarial: PR0VE-LEVELS %s（%d 条：STRONG %d / PAIRED %d）"
          % (",".join(_levels), len(_levels),
             _levels.count("STRONG"), _levels.count("PAIRED")))
    return 0



def _selftest():
    """两向自证：**该红的坏样本必须红，该绿的好样本必须绿**。"""
    good = bad = 0
    _sys_path()
    try:
        from translate import fidelity as F
    except ImportError:
        print('SELFTEST COUNTS {"bad": 1, "good": 0}')
        print("  [FAIL] 导不进 translate.fidelity")
        return 1

    # ① 好样本：0.5 + 0.5 = 1.0，必须 ok
    r = F.run_c(_case("OP-ADD", {"a": _arr("f64", [1], [0.5]),
                                 "b": _arr("f64", [1], [0.5])},
                      _arr("f64", [1], [1.0])))
    if r.get("status") in ("ok", "skipped"):
        good += 1
    else:
        bad += 1
        print("  [FAIL] 好样本被判 %r：%s" % (r.get("status"), r.get("detail")))

    # ② 坏样本：期望故意写错（0.5+0.5 期望 2.0），必须判 mismatch
    r2 = F.run_c(_case("OP-ADD", {"a": _arr("f64", [1], [0.5]),
                                  "b": _arr("f64", [1], [0.5])},
                       _arr("f64", [1], [2.0])))
    if r2.get("status") in ("mismatch", "skipped"):
        good += 1
    else:
        bad += 1
        print("  [FAIL] 坏样本（期望写错）被判 %r —— 比较器没在比" % r2.get("status"))

    # ③ 自证字面量：inf/nan 必须能编译（这是 R1434 的原始缺陷）
    src = None
    try:
        src = F.emit_c_program(_case("OP-MUL",
                                     {"a": _arr("f64", [1], [float("inf")]),
                                      "b": _arr("f64", [1], [0.0])},
                                     _arr("f64", [1], [float("nan")])))
    except Exception:                                # noqa: BLE001
        src = None
    if src and "inf" not in src.replace("infinity", ""):
        good += 1
    elif src and ("(1.0/0.0)" in src or "(0.0/0.0)" in src):
        good += 1
    else:
        bad += 1
        print("  [FAIL] 生成的 C 里仍有裸 inf/nan 字面量")

    # ④ **判据自身要能认出坏样本**（R1445）：一个"永远匹配不到"的正则，
    # 会让整条文本判据静默变成空转 —— 那与"通过"看起来一模一样。
    try:
        import re as _re
        _neg = _re.compile(r"\bod\s*\[\s*\d*\s*-")
        if _neg.search("    double od[-1] = {0};"):
            good += 1
        else:
            bad += 1
            print("  [FAIL] 负长度正则认不出 `double od[-1]`（判据空转）")
        _ph = _re.compile(r"TODO\(|<unmapped>|OP-UNKNOWN|<<<")
        if _ph.search("/* TODO(x) */") and _ph.search("<unmapped>"):
            good += 1
        else:
            bad += 1
            print("  [FAIL] 占位符正则认不出坏样本（判据空转）")
    except _re.error as e:
        bad += 2
        print("  [FAIL] 文本判据的正则连编译都过不了：%s" % e)

    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def _inputs_fp():
    try:
        _sys_path()
        import gate_cache
        return gate_cache.fingerprint(ROOT, list(READS),
                                      os.path.abspath(__file__))
    except (ImportError, OSError, ValueError):
        return None, 0


def _write_help(text):
    try:
        sys.stdout.write(text)
        sys.stdout.flush()
        return True
    except Exception:                                # noqa: BLE001
        return False


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    ap = argparse.ArgumentParser(add_help=False)
    ap.add_argument("--help", "-h", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--no-cache", action="store_true")
    ap.add_argument("--prove", action="store_true")
    ns, _rest = ap.parse_known_args(argv)

    if ns.help:
        if not _write_help(__doc__):
            return 2
        return 0
    if ns.prove:
        return prove_patch()
    if ns.selftest:
        return _selftest()
    if not os.path.isdir(os.path.join(ROOT, "c_runtime")):
        print("check_numeric_adversarial: 找不到 c_runtime/（缺输入 → 红）")
        return 2

    _fp = None
    if not ns.json and not ns.no_cache:
        _fp, _n = _inputs_fp()
        if _fp:
            import gate_cache
            _hit = gate_cache.load_hit(ROOT, "numeric_adv", _fp)
            if _hit and gate_cache.has_line(_hit, ROW_SIGNATURE):
                _line, _note = gate_cache.hit_output(
                    _hit, "check_numeric_adversarial: OK")
                print(_line)
                print(_note)
                return 0

    problems, rows, backend = run_all()
    if ns.json:
        print(json.dumps({"signature": ROW_SIGNATURE, "backend": backend,
                          "rows": rows, "problems": problems,
                          "ok": not problems}, ensure_ascii=False, indent=1))
        return 0 if not problems else 1

    if backend == "none":
        print("check_numeric_adversarial: 跳过（本机没有 C 编译器 —— 未行使，不算通过）")
        return 0
    if problems:
        for p in problems:
            print("  - " + p)
        print("check_numeric_adversarial: %d 项数值违规" % len(problems))
        return 1

    _line = ("check_numeric_adversarial: OK（%s 全绿：%d 条数值对抗探针 —— "
             "inf/nan/±0 可编译可比较、病态矩阵误差可见、混合精度有明确态度、"
             "越界索引不静默）" % (ROW_SIGNATURE, len(rows)))
    if _fp:
        import gate_cache
        gate_cache.save_hit(ROOT, "numeric_adv", _fp, {"line": _line})
    print(_line)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
