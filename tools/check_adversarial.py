# -*- coding: utf-8 -*-
"""对抗测试门（AV1–AV4）：**边界与极限输入不许把产品打崩**。

为什么要有这道门
================
常规护栏证明的是"正常输入下结论对"。它们**测不出**下面这些：

* 空文件 / 只有注释 / 没有 `end` / 重复函数名；
* BOM、CRLF、二进制垃圾、50 KB 单行、200 层括号、500 项连加、200 个函数；
* 带空格与中文的文件名；
* 除零、`NaN`/`Inf` 字面量。

这些输入的期望**不是"必须成功"**，而是下面四条（AV1–AV4）：

    AV1 不崩：任何探针的 stdout/stderr 里都不许出现 Python traceback
    AV2 不挂：每条探针有独立墙钟上限（默认 20 s），超时判红
    AV3 不撒谎：标了"应当成功"的探针必须 rc==0 且产物非空；
                其余探针 rc 必须是 0 或 2（**缺输入/无法解析**），不许 3+ 或崩溃码
    AV4 可复现：同一探针对跑两次，MIR 产物逐字节相同

**为什么 AV1 比"结果对"更重要**：traceback 意味着"产品内部假设被输入打破"，
而这类假设一旦在真实工程里被打破，用户看到的是崩溃而不是报错。

用法
----
    python tools/check_adversarial.py            # 跑全部探针
    python tools/check_adversarial.py --json     # 机器可读
    python tools/check_adversarial.py --selftest # 自证（含一条"应当被抓到"的坏样本）

退出码
------
    0 = AV1–AV4 全绿
    1 = 有探针违规（崩/挂/撒谎/不可复现）
    2 = 缺输入（找不到 translate/mir.py 或本仓根）
"""
from __future__ import print_function

import argparse
import io
import json
import os
import subprocess
import sys
import tempfile
import time

#: 声明本工具支持 --selftest（`check_tool_selftests` 据此纳入发版跑）
SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
MIR = os.path.join(ROOT, "translate", "mir.py")

ROW_SIGNATURE = "AV1–AV4"

#: 输入面声明（见 `gate_cache` 文档「READS」一节）：指纹由它派生。
READS = (
    "translate/**/*.py",
    "tools/check_adversarial.py",
)

#: 单条探针的墙钟上限（秒）：超过即"挂"（AV2）。
PROBE_TIMEOUT = 20.0

#: 允许的退出码（AV3）：0=成功，1=如实报错（如"没有识别到 function"），
#: 2=缺输入/读不了。**3+ 或未定义码 = 撒谎**（要么内部异常被吞成某个码）。
ALLOWED_RC = (0, 1, 2)


def _probes():
    """返回 [(名字, 文件字节, 期望)]；期望是 "ok" 或 "red"。

    "ok"  = 这份输入在语义上完全合法，必须成功（rc==0 且产物非空）。
    "red" = 输入本身病态：允许失败，但**必须**是可解释的失败（rc∈ALLOWED_RC 且无 traceback）。
    """
    def body(lines):
        return ("\n".join(lines) + "\n").encode("utf-8")

    many_funcs = []
    for i in range(200):
        many_funcs += ["function y = f%d(x)" % i, "  y = x + %d;" % i, "end", ""]

    nested = []
    for i in range(100):
        nested.append("  " * i + "if x > %d" % i)
    nested.append("  " * 100 + "y = x;")
    for i in range(100, 0, -1):
        nested.append("  " * (i - 1) + "end")

    return [
        ("empty", b"", "red"),
        ("comment_only", body(["% 只有注释", "% 第二行"]), "red"),
        ("no_end", body(["function y = f(x)", "  y = x;"]), "ok"),
        ("dup_names", body(["function y = f(x)", "  y = x;", "end",
                            "function y = f(x)", "  y = x + 1;", "end"]), "red"),
        ("bom", b"\xef\xbb\xbf" + body(["function y = f(x)", "  y = x;", "end"]), "ok"),
        ("crlf", body(["function y = f(x)", "  y = x;", "end"]).replace(b"\n", b"\r\n"), "ok"),
        ("binary", bytes(bytearray((i * 37) % 256 for i in range(256))), "red"),
        ("long_line", ("function y = f(x)\n  y = x;" + " % 追加注释" * 2000 + "\nend\n").encode("utf-8"), "ok"),
        ("deep_paren", ("function y = f(x)\n  y = " + "(" * 200 + "x" + ")" * 200
                        + ";\nend\n").encode("utf-8"), "ok"),
        ("long_sum", ("function y = f(x)\n  y = 0" + " + 1" * 500 + ";\nend\n").encode("utf-8"), "ok"),
        ("many_funcs", body(many_funcs), "ok"),
        ("nested_blocks", body(["function y = f(x)"] + nested + ["end"]), "ok"),
        ("div_zero", body(["function y = f(x)", "  y = 1/0;", "  z = 0/0;", "end"]), "ok"),
        ("nan_inf", body(["function y = f(x)", "  y = NaN + Inf;", "end"]), "ok"),
        ("unicode_str", body(["function y = f(x)", "  s = '中文与 emoji';",
                              "  y = x;", "end"]), "ok"),
        ("quadratic", body(["function y = f(x)", "  y = f(x) * f(x);", "end"]), "ok"),
        ("bracket_soup", body(["function y = f(x)", "  y = x;;; ;;", "end"]), "ok"),
        # **规模探针**（R1435）：把"算法退化成平方"也变成可机检 ——
        # 这两条不是"边界"而是"上限"：超过各自秒数就判 HANG。
        ("scale_2000funcs", body([ln for i in range(2000)
                                  for ln in ("function y = f%d(x)" % i,
                                             "  y = x + %d;" % i, "end", "")]),
         "ok", 25.0),
        ("scale_1mb", body(["function y = f(x)", "  y = x;"] + ["%% %s" % ("x" * 200)] * 5000
                           + ["end"]), "ok", 25.0),
    ]


def _run_one(name, data, want, workdir, limit=None):
    """跑一条探针，返回 (verdict, detail, seconds)。verdict ∈ {"OK","CRASH","HANG","LIE"}。

    `limit` 是**这条探针自己的**墙钟上限（规模探针用更宽的 25 s，其余 20 s）。
    """
    src = os.path.join(workdir, name + ".m")
    out = os.path.join(workdir, name + ".mir")
    with io.open(src, "wb") as fh:
        fh.write(data)
    t0 = time.time()
    try:
        p = subprocess.run([sys.executable, MIR, src, "-o", out],
                           cwd=ROOT, stdin=subprocess.DEVNULL,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                           timeout=limit or PROBE_TIMEOUT)
    except subprocess.TimeoutExpired:
        return "HANG", "超时 > %.0fs" % (limit or PROBE_TIMEOUT), time.time() - t0
    dt = time.time() - t0
    text = p.stdout.decode("utf-8", "replace")

    # AV1：不崩
    if "Traceback (most recent call last)" in text:
        tail = [ln for ln in text.strip().splitlines() if ln.strip()][-3:]
        return "CRASH", " | ".join(tail)[:200], dt
    # AV3：不撒谎
    if p.returncode not in ALLOWED_RC:
        return "LIE", "rc=%d（允许 %r）" % (p.returncode, ALLOWED_RC), dt
    if want == "ok":
        if p.returncode != 0:
            tail = [ln for ln in text.strip().splitlines() if ln.strip()][-2:]
            return "LIE", "应成功却 rc=%d：%s" % (p.returncode, " | ".join(tail))[:180], dt
        if not os.path.isfile(out) or os.path.getsize(out) == 0:
            return "LIE", "应成功但没有产物（或产物为空）", dt
    else:
        # **病态输入必须"明确拒绝"**（R1433 实测）：`mir.py` 对"没有识别到
        # function"如实返回 1。若它返回 0 却不产出东西，那就是**装作成功** ——
        # 比报错更危险，因为调用方会以为处理过了。
        if p.returncode == 0:
            return "LIE", "病态输入却 rc=0（应当明确拒绝）", dt
        if not text.strip():
            return "LIE", "拒绝但没有任何说明行（用户不知道为什么）", dt
    return "OK", "", dt


def run_all(workdir=None):
    """跑全部探针：返回 (problems, rows)。rows 供 --json 用。"""
    problems, rows = [], []
    tmp = workdir or tempfile.mkdtemp(prefix="adv_")
    try:
        for probe in _probes():
            name, data, want = probe[0], probe[1], probe[2]
            limit = probe[3] if len(probe) > 3 else None
            verdict, detail, dt = _run_one(name, data, want, tmp, limit)
            rows.append({"probe": name, "want": want, "verdict": verdict,
                         "detail": detail, "s": round(dt, 2)})
            if verdict != "OK":
                _tag = {"CRASH": "AV1 崩溃", "HANG": "AV2 超时", "LIE": "AV3 撒谎"}.get(verdict, "AV4")
                problems.append(_tag + " " + verdict + "（" + name + "）：" + detail)
        # AV4：可复现（挑两条：一条大、一条怪）
        for name in ("many_funcs", "deep_paren"):
            data = dict((p[0], p[1]) for p in _probes())[name]
            a = os.path.join(tmp, name + "-a.mir")
            b = os.path.join(tmp, name + "-b.mir")
            for o in (a, b):
                _run_one(name, data, "ok", tmp)
                if os.path.isfile(os.path.join(tmp, name + ".mir")):
                    with io.open(os.path.join(tmp, name + ".mir"), "rb") as fh:
                        blob = fh.read()
                    with io.open(o, "wb") as fh:
                        fh.write(blob)
            if not (os.path.isfile(a) and os.path.isfile(b)):
                problems.append("AV4 不可复现 %s：产物缺失，无法比较" % name)
                continue
            with io.open(a, "rb") as fh:
                ba = fh.read()
            with io.open(b, "rb") as fh:
                bb = fh.read()
            if ba != bb:
                problems.append("AV4 不可复现 %s：两次产物不一致" % name)
    finally:
        if workdir is None:
            import shutil
            shutil.rmtree(tmp, ignore_errors=True)
    return problems, rows


def selftest():
    """自证：**坏样本必须被抓到**（AV1），好样本必须放行。"""
    good = bad = 0
    tmp = tempfile.mkdtemp(prefix="adv_st_")
    try:
        # ① 好样本：合法输入必须 OK
        v, d, _t = _run_one("st_ok", ("function y = f(x)\n  y = x;\nend\n").encode("utf-8"),
                            "ok", tmp)
        if v == "OK":
            good += 1
        else:
            bad += 1
            print("  [FAIL] 好样本被判 %s：%s" % (v, d))
        # ② 坏样本：用一份"会 traceback"的假 MIR 入口，必须判 CRASH
        fake = os.path.join(tmp, "fake_mir.py")
        with io.open(fake, "w", encoding="utf-8") as fh:
            fh.write("raise RuntimeError('boom')\n")
        saved = globals().get("MIR")
        globals()["MIR"] = fake
        try:
            v2, _d2, _t2 = _run_one("st_crash", b"function y=f(x)\nend\n", "ok", tmp)
        finally:
            globals()["MIR"] = saved
        if v2 == "CRASH":
            good += 1
        else:
            bad += 1
            print("  [FAIL] 坏样本（会 traceback）被判 %s —— 判据没看 traceback" % v2)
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
    except Exception:                                   # noqa: BLE001
        return False


def _inputs_fp():
    """仓内指纹（`READS`）—— 输入没变就不必再跑 16 条子进程。"""
    try:
        sys.path.insert(0, HERE)
        import gate_cache
        return gate_cache.fingerprint(ROOT, list(READS),
                                      os.path.abspath(__file__))
    except (ImportError, OSError, ValueError):
        return None, 0


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    ap = argparse.ArgumentParser(add_help=False)
    ap.add_argument("--help", "-h", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--json", action="store_true")
    ns, _rest = ap.parse_known_args(argv)

    if ns.help:
        if not _write_help(__doc__):
            return 2
        return 0
    if ns.selftest:
        return selftest()
    if not os.path.isfile(MIR):
        print("check_adversarial: 找不到 translate/mir.py（缺输入 → 红）：%s" % MIR)
        return 2

    _fp = None
    if not ns.json:
        _fp, _n = _inputs_fp()
        if _fp:
            sys.path.insert(0, HERE)
            import gate_cache
            _hit = gate_cache.load_hit(ROOT, "adversarial", _fp)
            if _hit and gate_cache.has_line(_hit, ROW_SIGNATURE):
                _line, _note = gate_cache.hit_output(_hit, "adversarial: OK")
                print(_line)
                print(_note)
                return 0

    problems, rows = run_all()
    if ns.json:
        # **`--json` 必须是纯 JSON**（R1433）：原来它后面还跟着摘要行，
        # 下游 `json.load` 直接 "Extra data"。摘要放进 JSON 里。
        print(json.dumps({"signature": ROW_SIGNATURE, "rows": rows,
                          "problems": problems,
                          "ok": not problems,
                          "total": len(rows)}, ensure_ascii=False, indent=1))
        return 0 if not problems else 1
    if problems:
        for p in problems:
            print("  - " + p)
        print("check_adversarial: %d / %d 条探针不合规" % (len(problems), len(rows)))
        return 1

    _line = ("check_adversarial: OK（%s 全绿：%d 条探针 —— 空/坏/深/长/多/怪输入都不崩、"
             "不挂、不撒谎、可复现）" % (ROW_SIGNATURE, len(rows)))
    if _fp:
        import gate_cache
        gate_cache.save_hit(ROOT, "adversarial", _fp, {"line": _line})
    print(_line)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
