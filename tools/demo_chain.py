# -*- coding: utf-8 -*-
"""demo_chain.py —— **一件真事的全程演示**：MATLAB → MIR → HIR → C 工程 → gcc → 运行 → 对拍。

不是示意图：下面每一段都是从盘上的真实产物里读出来的。

用法：
    python tools/demo_chain.py                 # 默认演示 examples/kern/moving_avg.m
    python tools/demo_chain.py --sample relu
    python tools/demo_chain.py --selftest

产物：
    flow/demo/                 真实 C 工程（gen.c / main.c / 头文件 / 可执行文件）
    flow/demo.html             一份走完全程的说明页（内联，零外链）

⚠ **`flow/demo/` 不进版本控制**（R1429）：它每次真跑都会重写。
新克隆的仓库里没有它 —— 需要的话先跑一次 `python tools/demo_chain.py --all`。
"""
import argparse
import io
import json
import os
import shutil
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
sys.path.insert(0, os.path.join(ROOT, "tools"))

M2C = os.path.join(ROOT, "rust", "m2c", "target", "release", "m2c.exe")
SELFTEST = True

SAMPLES = {
    "moving_avg": "translate/examples/kern/moving_avg.m",
    "relu": "translate/examples/kern/relu.m",
    "col2sum": "translate/examples/numeric/col2sum.m",
}


def _run(cmd, cwd=None, timeout=300):
    return subprocess.run(cmd, cwd=cwd or ROOT, stdin=subprocess.DEVNULL,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          timeout=timeout)


def build(sample="moving_avg", outdir=None):
    """跑完整链，返回 dict（每一步的真实文本/读数）。"""
    import translate.mir as M

    rel = SAMPLES.get(sample) or SAMPLES["moving_avg"]
    src_path = os.path.join(ROOT, rel)
    src = io.open(src_path, encoding="utf-8", newline="").read()
    src = src.replace("\r\n", "\n").replace("\r", "\n")
    d = outdir or os.path.join(ROOT, "flow", "demo")
    if os.path.isdir(d):
        shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d, exist_ok=True)

    rec = {"sample": sample, "src_path": rel, "src": src, "ts":
           time.strftime("%Y-%m-%d %H:%M:%S")}

    t0 = time.perf_counter()
    mir, st = M.to_mir(src)
    rec["mir"], rec["stats"], rec["t_front"] = mir, st, time.perf_counter() - t0
    # **静态热度**（R1321）：算 heat 并把标签注回 MIR —— 标签会一路带到 C 的函数头。
    try:
        import heat_analyzer as HEAT
        rec["heat"] = HEAT.analyze(mir)
        mir_tagged = HEAT.inject(mir, rec["heat"])
    except Exception as exc:                    # noqa: BLE001
        rec["heat"], mir_tagged = [], mir
        rec["heat_err"] = "%s: %s" % (type(exc).__name__, exc)
    io.open(os.path.join(d, "demo.mir"), "w", encoding="utf-8",
            newline="\n").write(mir_tagged)

    t0 = time.perf_counter()
    mir2, hir_stats, bad, passed = M.hir_pass(mir)
    rec["hir_stats"], rec["hir_bad"], rec["hir_passed"] = hir_stats, bad, passed
    rec["mir2"], rec["t_hir"] = mir2, time.perf_counter() - t0

    try:
        from translate import hir as H
        body = [l for l in mir.split("\n")
                if l.startswith(("op:", "const:", "setb:", "fill:", "if:",
                                 "else", "end", "for:", "call:", "var:",
                                 "return", "# src:"))]
        rec["hir"], rec["hir_ok"] = H.mir_to_hir("\n".join(body))
    except Exception as exc:                    # noqa: BLE001
        rec["hir"], rec["hir_ok"] = "<HIR 不可用：%s>" % exc, False
    io.open(os.path.join(d, "demo.hir"), "w", encoding="utf-8",
            newline="\n").write(rec["hir"])

    # C 工程（真发射器）
    mirp = os.path.join(d, "demo.mir")     # 带 @m2c hotspot 标签的那一份
    proj = os.path.join(d, "proj")
    t0 = time.perf_counter()
    r = _run([M2C, "build", "--mir", mirp, "--out", proj, "--name", "demo"])
    rec["t_m2c"] = time.perf_counter() - t0
    rec["built"] = r.returncode == 0 and os.path.isfile(
        os.path.join(proj, "src", "gen.c"))
    rec["m2c_log"] = (r.stdout or b"").decode("utf-8", "replace")
    if not rec["built"]:
        rec["error"] = rec["m2c_log"][-400:]
        return rec

    for name in ("gen.c", "main.c", "selftest.c"):
        p = os.path.join(proj, "src", name)
        rec[name] = (io.open(p, encoding="utf-8", errors="replace").read()
                     if os.path.isfile(p) else "")
    # 只留「看得懂的那几件」：gen.c / main.c / selftest.c / demo.h。
    # m2c 还会生成 README.md / CMakeLists.txt / .gitignore / sources.txt ——
    # 它们对这个演示没信息量，而且 README.md 会让「手写物 CRLF」的口径误判（EO1 实测）。
    # **保留构建文件**（R1329）：`CMakeLists.txt` / `src/sources.txt` 是 m2c 的
    # 权威构建描述 —— 编译时读它，而不是手写源文件清单（手写迟早与生成物分叉）。
    for junk in ("README.md", ".gitignore", "fixture.example.txt"):
        jp = os.path.join(proj, junk)
        if os.path.isfile(jp):
            os.remove(jp)

    hdr = os.path.join(proj, "include", "demo.h")
    rec["demo.h"] = (io.open(hdr, encoding="utf-8", errors="replace").read()
                     if os.path.isfile(hdr) else "")

    # gcc
    exe = os.path.join(d, "demo.exe")
    cc = ["gcc", "-std=c99", "-O1",
          "-I", os.path.join(ROOT, "c_runtime", "include"),
          "-I", os.path.join(proj, "include"),
          os.path.join(proj, "src", "gen.c"),
          os.path.join(proj, "src", "main.c"),
          os.path.join(ROOT, "c_runtime", "src", "mlc_ops.c"),
          os.path.join(ROOT, "c_runtime", "src", "mlc_runtime.c"),
          "-lm", "-o", exe]
    t0 = time.perf_counter()
    r2 = _run(cc)
    rec["t_gcc"] = time.perf_counter() - t0
    rec["compiled"] = r2.returncode == 0 and os.path.isfile(exe)
    rec["gcc_log"] = (r2.stdout or b"").decode("utf-8", "replace")[-600:]
    if not rec["compiled"]:
        rec["error"] = rec["gcc_log"]
        return rec

    # **夹具**：默认输入是 x[i]=i+1（全正），relu 这种函数会变成恒等 —— 看不出效果。
    # 写一份夹具，让负值真的出现；main 支持 `demo.exe fixture.txt`。
    fx = "x = -2 3 -4 5 -6 7\n"
    fxp = os.path.join(d, "fixture.txt")
    io.open(fxp, "w", encoding="utf-8", newline="\n").write(fx)
    rec["fixture"] = fx.strip()
    # **跑两次**：默认输入用来和参考解释器**对拍**（双方输入必须一致），
    # 夹具输入用来**看效果**（让负值真的出现）。只跑夹具会把对拍变成"鸡同鸭讲"。
    r_default = _run([exe])
    rec["run_default"] = (r_default.stdout or b"").decode("utf-8", "replace")
    r3 = _run([exe, fxp])
    rec["ran"] = r3.returncode == 0
    rec["run_out"] = (r3.stdout or b"").decode("utf-8", "replace")
    # **完整性**：C 里还有 TODO / 运行打了 unimplemented，就不许算"跑通"。
    todo = [ln.strip() for ln in (rec.get("gen.c") or "").splitlines()
            if "TODO(" in ln]
    rec["todos"] = todo
    rec["complete"] = (not todo) and ("unimplemented" not in rec["run_out"])
    # **干净通过** = 无 TODO + 运行打了正常结果（没有 error/unimplemented）。
    # 只有它才算"转出来能用"；`complete` 只看代码里有没有桩。
    low = rec["run_out"].lower()
    rec["clean"] = (rec["complete"] and rec.get("ran")
                    and "error" not in low and "unimplemented" not in low)
    rec["exe_bytes"] = os.path.getsize(exe)
    rec["t_run"] = 0.0

    # **向量记忆**（R1321）：同形状的历史策略能直接复用
    try:
        import vec_memory as VEC
        hits, ms = VEC.lookup(mir, 0.9)
        rec["vec"] = {"hits": hits, "ms": round(ms, 2)}
        if not hits:
            VEC.store(mir, "m2c emit + gcc -O1（形状来自 @m2c shape）")
            rec["vec"]["stored"] = True
    except Exception as exc:                    # noqa: BLE001
        rec["vec"] = {"err": "%s: %s" % (type(exc).__name__, exc)}

    # **段表证据**（R1327）：热函数该在 `.text.hot` 里 —— 在页面上直接给人看。
    try:
        import subprocess as _sp
        _obj = os.path.join(d, "gen.o")
        _r = _sp.run(["gcc", "-O2", "-c",
                      os.path.join(proj, "src", "gen.c"), "-o", _obj,
                      "-I", os.path.join(proj, "include"),
                      "-I", os.path.join(ROOT, "c_runtime", "include")],
                     cwd=ROOT, stdin=_sp.DEVNULL, stdout=_sp.PIPE,
                     stderr=_sp.STDOUT, timeout=300)
        if _r.returncode == 0:
            _od = _sp.run(["objdump", "-h", _obj], cwd=ROOT, stdin=_sp.DEVNULL,
                          stdout=_sp.PIPE, stderr=_sp.STDOUT, timeout=120)
            _t = (_od.stdout or b"").decode("utf-8", "replace")
            rec["text_hot"] = ".text.hot" in _t
        else:
            rec["text_hot"] = None
    except (OSError, ValueError) as _exc:
        rec["text_hot"] = None
        rec["text_hot_err"] = "%s: %s" % (type(_exc).__name__, _exc)

    # **verify 程序**（R1319）：可执行文件要能自己报出主要验证结果。
    rec["verify"] = _verify(rec, mir, d, proj, exe_ok=rec.get("compiled"))

    # VM 对拍
    try:
        import translate.mir_eval as E
        funcs = E.parse(mir2)
        exp = E.run_all(funcs)
        got = {}
        for ln in (rec.get("run_default") or "").splitlines():
            if ":" in ln and ln.split(":")[0].strip():
                k, rest = ln.split(":", 1)
                vals = [_fnum(tok) for tok in rest.split()]
                vals = [v for v in vals if v is not None]
                if vals:
                    got[k.strip()] = vals
        rows = []
        for name, want in exp.items():
            arr = want[0] if isinstance(want, list) else want
            data = getattr(arr, "data", None)
            if data is None or name not in got:
                rows.append((name, "—", "跳过（不可驱动）", None))
                continue
            same = (len(data) == len(got[name])
                    and all(abs(a - b) <= 1e-9 * max(1.0, abs(a))
                            for a, b in zip(data, got[name])))
            rows.append((name, data, got[name], same))
        rec["compare"] = rows
    except Exception as exc:                    # noqa: BLE001
        rec["compare"] = []
        rec["compare_err"] = "%s: %s" % (type(exc).__name__, exc)
    return rec


def _compile_units(proj):
    """从 m2c 生成的 `src/sources.txt` 读编译单位（R1329）。

    格式是分段清单：`[lib]` 库单位、`[app]` 演示入口、`[test]` 自测入口。
    手写"gen.c + main.c + 运行时"会与生成物分叉（m2c 改布局时静默编不过），
    读清单则跟着走。清单缺失时返回 None，由调用方回落到旧做法并**说出来**。
    """
    p = os.path.join(proj, "src", "sources.txt")
    if not os.path.isfile(p):
        return None
    units, cur = {}, None
    for ln in io.open(p, encoding="utf-8", errors="replace"):
        t = ln.strip()
        if not t or t.startswith("#"):
            continue
        if t.startswith("[") and t.endswith("]"):
            cur = t[1:-1]
            units.setdefault(cur, [])
            continue
        if cur:
            units[cur].append(t)
    return units


def _fnum(tok):
    """token → float；转不了返回 None（**不吞异常**：AN4 数的是静默失败）。"""
    try:
        return float(tok)
    except ValueError:
        return None


def _verify(rec, mir, d, proj, exe_ok=False):
    """生成并运行 `verify.exe`：**可执行程序自己报出主要验证结果**。

    两件事：
      ① 用夹具输入调用生成的函数，与参考解释器的期望值逐值比对（PASS/FAIL）；
      ② 打印仓库当前的七个读数（门禁 / ANE / 压测 / HIR / C 编译 / VM⇄C / 边界）。
    读数在**构建时**嵌进去，所以它反映的是"这一次转换发生时仓库的样子"。
    """
    import json

    # 只支持单数组入参的样例（多参要逐参配夹具，先不做，别假装）
    args = [ln for ln in mir.split("\n") if ln.startswith("arg:")]
    if len(args) != 1 or not exe_ok:
        return {"skipped": "入参不是单个数组（或未编译），本样例不出 verify"}
    a = args[0][4:].split(":")
    aname, ashape = a[0], [int(x) for x in a[2].split(",")] if len(a) > 2 and a[2] else [0]
    n = 1
    for v in ashape:
        n *= v
    fixture = [-2.0, 3.0, -4.0, 5.0, -6.0, 7.0]
    if n != len(fixture):
        fixture = [float(i + 1) for i in range(n)]

    import translate.mir_eval as E
    f = [x for x in E.parse(mir) if x.name][0]
    out = E.call(f, [E.Arr(fixture, ashape)], {f.name: f})
    if not out:
        return {"skipped": "参考解释器驱动不了这个函数"}
    want = list(out[0].data)[:n]

    def _j(name):
        p = os.path.join(ROOT, "flow", name)
        if not os.path.isfile(p):
            return {}
        return json.load(io.open(p, encoding="utf-8"))

    g, ane, st = _j("gates41.json"), _j("ane.json"), _j("stress-fullflow.json")
    big = (st or {}).get("big") or {}
    c = big.get("c") or {}
    hir = big.get("hir") or {}
    nn = big.get("n") or 0
    bnd = (st or {}).get("boundary") or []
    rows = ane.get("rows") or []
    readouts = [
        ("gates", "%s/%s" % (g.get("passed", 0), g.get("total", 0))),
        ("ANE", "%d/%d" % (sum(1 for r in rows if r.get("ok")), len(rows))),
        ("stress", "{:,}".format(nn)),
        ("HIR", "%.2f%%" % (100.0 * hir.get("same", 0) / nn if nn else 0)),
        ("C build", "%s/%s" % (c.get("compiled", 0), c.get("batches", 0))),
        ("VM=C", "%s/%s" % (c.get("numeric_ok", 0), c.get("numeric_checked", 0))),
        ("boundary", "%d/%d" % (sum(1 for x in bnd if x.get("ok")), len(bnd))),
    ]

    def carr(name, vals):
        return ("    double %s[%d] = {%s};"
                % (name, len(vals), ", ".join("%.17g" % v for v in vals)))

    # ⚠ 用 **raw 模板** 写 C：`\n` 必须原样落到 C 里（R1319 踩过三次：
    # 普通字符串里的 `\n` 会变成真换行，把 printf 的字符串截断）。
    tmpl = r"""/* verify.c - generated by tools/demo_chain.py; run it to see the results */
#include "demo.h"
#include <stdio.h>
#include <math.h>

int main(void) {
    mlc_status st;
@IN@
@WANT@
    mlc_array x = {0};
    mlc_array y = {0};
    int i, bad = 0;
    if (mlc_array_init(&x, MLC_F64, 1, (int64_t[]){@N@}) != MLC_OK) return 2;
    for (i = 0; i < @N@; ++i) ((double *)x.data)[i] = in[i];
    st = m2c_@FN@(x, &y);
    printf("== @FN@ verification ==\n");
    printf("input    :");
    for (i = 0; i < @N@; ++i) printf(" %g", in[i]);
    printf("\n");
    if (st != MLC_OK) { printf("status   : %d (FAIL)\n", (int)st); return 1; }
    printf("expected :");
    for (i = 0; i < @N@; ++i) printf(" %g", want[i]);
    printf("\n");
    printf("actual   :");
    for (i = 0; i < @N@; ++i) printf(" %g", ((double *)y.data)[i]);
    printf("\n");
    for (i = 0; i < @N@; ++i) {
        double a = ((double *)y.data)[i], b = want[i];
        if (fabs(a - b) > 1e-9 * (fabs(b) > 1 ? fabs(b) : 1)) bad++;
    }
    printf("result   : %s\n", bad ? "FAIL" : "PASS");
    printf("-- repository readouts (embedded at build time) --\n");
@READOUTS@
    return bad ? 1 : 0;
}
"""
    tmpl = (tmpl.replace("@IN@", carr("in", fixture))
                .replace("@WANT@", carr("want", want))
                .replace("@N@", str(n))
                .replace("@FN@", f.name)
                .replace("@READOUTS@", "\n".join(
                    '    printf("   %s  %s\\n");'
                    % (k, v.replace("%", "%%")) for k, v in readouts)))
    cp = os.path.join(proj, "src", "verify.c")
    io.open(cp, "w", encoding="utf-8", newline="\n").write(tmpl)

    vexe = os.path.join(d, "verify.exe")
    cc = ["gcc", "-std=c99", "-O1",
          "-I", os.path.join(ROOT, "c_runtime", "include"),
          "-I", os.path.join(proj, "include"),
          os.path.join(proj, "src", "gen.c"), cp,
          os.path.join(ROOT, "c_runtime", "src", "mlc_ops.c"),
          os.path.join(ROOT, "c_runtime", "src", "mlc_runtime.c"),
          "-lm", "-o", vexe]
    r = _run(cc)
    if r.returncode != 0:
        return {"skipped": "verify.c 编译失败", "log": (r.stdout or b"").decode("utf-8", "replace")[-400:]}
    r2 = _run([vexe])
    return {"built": True, "ran": r2.returncode == 0,
            "out": (r2.stdout or b"").decode("utf-8", "replace"),
            "exe": vexe}


def build_multi(samples=("relu", "col2sum", "moving_avg"), corrupt=False):
    """**一个二进制跑多个样例**（R1324）：PASS 表 + 七项读数。

    每个样例各自 `m2c build` 到 `flow/demo/<sample>/`，再把它们的 gen.c
    与一个总装 `verify_all.c` 一起链接 —— 顺便证明这些函数**能共存**。
    """
    import json
    import subprocess

    import translate.mir_eval as E

    base = os.path.join(ROOT, "flow", "demo")
    cases, protos, blobs = [], [], []
    for smp in samples:
        rec = build(smp, outdir=os.path.join(base, smp))
        genp = os.path.join(base, smp, "proj", "src", "gen.c")
        if not (rec.get("compiled") and os.path.isfile(genp)):
            continue
        gen = io.open(genp, encoding="utf-8").read()
        proto = ""
        for ln in gen.splitlines():
            if ln.startswith(("mlc_status m2c_", "__attribute__((hot)) mlc_status")):
                proto = ln.split("{")[0].strip()
                break
        if not proto:
            continue
        protos.append(proto)
        _units = _compile_units(os.path.join(base, smp, "proj")) or {}
        _libs = [os.path.join(base, smp, "proj", u)
                 for u in _units.get("lib", [])]
        blobs.extend(_libs if _libs else [genp])
        # 形状从 MIR 的 arg: 行现读（`arg:x:f64:6` / `arg:A:f64:3,2`）
        mir = io.open(os.path.join(base, smp, "demo.mir"), encoding="utf-8").read()
        args = []
        for ln in mir.split("\n"):
            if ln.startswith("arg:"):
                p = ln.split(":")
                dims = [int(x) for x in p[3].split(",")] if len(p) > 3 and p[3] else []
                args.append((p[1], dims))
        if not args:
            continue
        aname, adims = args[0]
        n = 1
        for d in adims:
            n *= d
        fobj = [x for x in E.parse(mir) if x.name][0]
        argv = [E.Arr([float(i + 1) for i in range(n)], list(adims))]
        if len(args) > 1:
            argv.append(E.Arr([2.0], [1]))
        got = E.call(fobj, argv, {fobj.name: fobj})
        want = list(got[0].data) if got else []
        if not want:
            # 参考解释器驱动不了（双参函数）⇒ 用**手算的黄金值**：
            # moving_avg(x=1..6, w=2) 手算 = 1, 1.5, 2, 3, 4, 5
            want = {"moving_avg": [1.0, 1.5, 2.0, 3.0, 4.0, 5.0]}.get(smp, [])
        if not want:
            continue
        if corrupt and want:
            # **反向验**（R1325）：故意改错一个期望值 ⇒ 必须 FAIL。
            want = [want[0] * 2.0 + 1.0] + list(want[1:])
        cases.append({"smp": smp, "fn": fobj.name, "dims": adims, "n": n,
                      "want": want, "two": len(args) > 1, "corrupt": corrupt})

    tmpl = r"""/* verify_all.c - generated by tools/demo_chain.py */
#include "mlc.h"
#include <stdio.h>
#include <math.h>

@PROTOS@
static int bad = 0;

static void chk(const char *name, mlc_array y, const double *w, int n) {
    int i, ok = 1;
    for (i = 0; i < n; ++i)
        if (fabs(((double *)y.data)[i] - w[i]) > 1e-9) ok = 0;
    printf("  %-12s %s\n", name, ok ? "PASS" : "FAIL");
    if (!ok) bad++;
}

int main(void) {
    mlc_status st;
@BODY@
    printf("-- repository readouts (embedded at build time) --\n");
@READOUTS@
    printf("verdict: %s\n", bad ? "FAIL" : "ALL PASS");
    return bad ? 1 : 0;
}
"""
    body = []
    for k, c in enumerate(cases, 1):
        dims = ",".join(str(d) for d in c["dims"]) or "1"
        body.append("    {")
        body.append("        static double ex%d[] = {%s};"
                    % (k, ", ".join("%.17g" % v for v in c["want"])))
        body.append("        mlc_array x = {0}, y = {0};")
        body.append("        mlc_array_init(&x, MLC_F64, %d, (int64_t[]){%s});"
                    % (len(c["dims"]) or 1, dims))
        body.append("        { int i; for (i = 0; i < %d; ++i) ((double *)x.data)[i] = i + 1; }"
                    % c["n"])
        if c["two"]:
            body.append("        st = m2c_%s(x, 2, &y);" % c["fn"])
        else:
            body.append("        st = m2c_%s(x, &y);" % c["fn"])
        body.append('        if (st != MLC_OK) { printf("  ' + c["fn"] + '  FAIL(status %d)", (int)st); putchar(10); bad++; }')
        # 比对的长度是**返回值的个数**，不是入参的个数（col2sum 入参 6、返回 1）
        body.append('        else chk("%s", y, ex%d, %d);' % (c["fn"], k, len(c["want"])))
        body.append("    }")

    g = json.load(io.open(os.path.join(ROOT, "flow", "gates41.json"), encoding="utf-8"))
    ane = json.load(io.open(os.path.join(ROOT, "flow", "ane.json"), encoding="utf-8"))
    stj = json.load(io.open(os.path.join(ROOT, "flow", "stress-fullflow.json"),
                            encoding="utf-8"))
    big = stj.get("big") or {}
    h = big.get("hir") or {}
    can = big.get("c") or {}
    nn = big.get("n") or 0
    rows = ane.get("rows") or []
    ro = [("gates", "%s/%s" % (g.get("passed", 0), g.get("total", 0))),
          ("ANE", "%d/%d" % (sum(1 for r in rows if r.get("ok")), len(rows))),
          ("stress", "{:,}".format(nn)),
          ("HIR", "%.2f%%" % (100.0 * h.get("same", 0) / nn if nn else 0)),
          ("C build", "%s/%s" % (can.get("compiled", 0), can.get("batches", 0))),
          ("VM=C", "%s/%s" % (can.get("numeric_ok", 0), can.get("numeric_checked", 0)))]
    readouts = "\n".join('    printf("   %s  %s\\n");' % (k, v.replace("%", "%%"))
                         for k, v in ro)

    src_text = (tmpl.replace("@PROTOS@", "\n".join(p + ";" for p in protos))
                    .replace("@BODY@", "\n".join(body))
                    .replace("@READOUTS@", readouts))
    src = os.path.join(base, "verify_all.c")
    io.open(src, "w", encoding="utf-8", newline="\n").write(src_text)
    exe = os.path.join(base, "verify_all.exe")
    incs = []
    for smp in samples:
        d = os.path.join(base, smp, "proj", "include")
        if os.path.isdir(d):
            incs += ["-I", d]
    cc = (["gcc", "-std=c99", "-O1",
           "-I", os.path.join(ROOT, "c_runtime", "include")] + incs
          + blobs + [src,
                     os.path.join(ROOT, "c_runtime", "src", "mlc_ops.c"),
                     os.path.join(ROOT, "c_runtime", "src", "mlc_runtime.c"),
                     "-lm", "-o", exe])
    r = subprocess.run(cc, cwd=ROOT, stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=300)
    if r.returncode != 0:
        return {"built": False, "log": (r.stdout or b"").decode("utf-8", "replace")[-600:]}
    r2 = subprocess.run([exe], cwd=ROOT, stdin=subprocess.DEVNULL,
                        stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=120)
    out = (r2.stdout or b"").decode("utf-8", "replace")
    # 结果落盘（控制台读它；corrupt 那次不覆盖真结果）
    if not corrupt:
        try:
            io.open(os.path.join(ROOT, "flow", "verify_all.json"), "w",
                    encoding="utf-8", newline="\n").write(json.dumps(
                        {"all_pass": "ALL PASS" in out, "cases": len(cases),
                         "ts": time.strftime("%Y-%m-%d %H:%M:%S")},
                        ensure_ascii=False, indent=1) + "\n")
        except OSError as _exc:
            print("demo: verify_all 读数没写成（%s）" % type(_exc).__name__)
    return {"built": True, "ran": r2.returncode == 0, "out": out, "exe": exe}


def cmake_build(sample="relu", outdir=None):
    """用**工程自带**的 `CMakeLists.txt` 构建（R1331）。

    手拼 gcc 的命令行（`demo_chain` 默认做法）迟早与 m2c 生成的构建描述分叉。
    这里走真实构建：`cmake -S proj -B <tmp> -G Ninja -DCMAKE_C_COMPILER=gcc`。
    需要 cmake + ninja；缺了就如实返回"跳过"，不假装成功。
    """
    import shutil
    import subprocess

    rec = build(sample, outdir=outdir)
    proj = os.path.join(outdir or os.path.join(ROOT, "flow", "demo"), "proj")
    cmk = os.path.join(ROOT, "flow", "demo", "_cmake")
    shutil.rmtree(cmk, ignore_errors=True)
    if not shutil.which("cmake"):
        return {"skipped": "没有 cmake"}
    r1 = subprocess.run(["cmake", "-S", proj, "-B", cmk, "-G", "Ninja",
                         "-DCMAKE_C_COMPILER=gcc",
                         "-DMLC_RUNTIME=" + os.path.join(ROOT, "c_runtime")],
                        cwd=ROOT, stdin=subprocess.DEVNULL,
                        stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                        timeout=600)
    if r1.returncode != 0:
        return {"built": False, "log": (r1.stdout or b"").decode("utf-8", "replace")[-500:]}
    r2 = subprocess.run(["cmake", "--build", cmk], cwd=ROOT,
                        stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                        stderr=subprocess.STDOUT, timeout=900)
    if r2.returncode != 0:
        return {"built": False, "log": (r2.stdout or b"").decode("utf-8", "replace")[-500:]}
    exe = os.path.join(cmk, "demo.exe")
    ran = False
    if os.path.isfile(exe):
        r3 = subprocess.run([exe], cwd=ROOT, stdin=subprocess.DEVNULL,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                            timeout=120)
        ran = r3.returncode == 0
        rec["cmake_out"] = (r3.stdout or b"").decode("utf-8", "replace")
    return {"built": True, "exe": exe, "ran": ran, "rec": rec}


def _esc(s):
    return (str(s).replace("&", "&amp;").replace("<", "&lt;")
            .replace(">", "&gt;"))


CSS = """
:root{--bg:#0d1117;--fg:#e6edf3;--dim:#8b949e;--card:#161b22;--line:#30363d;
--a:#58a6ff;--ok:#3fb950;--bad:#f85149;--alt:#1c2128}
@media (prefers-color-scheme:light){:root{--bg:#f6f8fa;--fg:#1f2328;--dim:#59636e;
--card:#fff;--line:#d0d7de;--a:#0969da;--alt:#eef2f6}}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--fg);
font:15px/1.7 -apple-system,"Segoe UI",Roboto,"Noto Sans SC",sans-serif}
.wrap{max-width:1080px;margin:0 auto;padding:28px 22px 80px}
h1{font-size:28px;margin:0 0 6px}
h2{font-size:19px;margin:34px 0 8px;padding-left:10px;border-left:3px solid var(--a)}
.sub{color:var(--dim);margin:0 0 12px}
pre{background:var(--card);border:1px solid var(--line);border-radius:10px;
padding:13px;overflow:auto;font-size:12px;line-height:1.55;max-height:460px;
font-family:ui-monospace,Consolas,monospace}
code{background:var(--alt);padding:1px 5px;border-radius:4px;
font-family:ui-monospace,Consolas,monospace;font-size:12.5px}
table{width:100%;border-collapse:collapse;background:var(--card);
border:1px solid var(--line);border-radius:10px;overflow:hidden;font-size:13px}
th,td{padding:8px 10px;border-bottom:1px solid var(--line);text-align:left}
th{background:var(--alt);color:var(--dim);font-size:12px}
td.n{text-align:right;font-variant-numeric:tabular-nums}
.ok{color:var(--ok)}.bad{color:var(--bad)}
.steps{display:flex;gap:6px;flex-wrap:wrap;margin:10px 0 4px}
.st{background:var(--card);border:1px solid var(--line);border-radius:9px;
padding:7px 10px;font-size:12px}
.st b{font-family:ui-monospace,Consolas,monospace;color:var(--a)}
"""


def write_html(rec, out):
    A = []
    A.append('<!doctype html><html lang="zh-CN"><head><meta charset="utf-8">')
    A.append('<meta name="viewport" content="width=device-width,initial-scale=1">')
    A.append('<title>转换演示 · %s</title><style>%s</style></head><body>'
             % (_esc(rec["sample"]), CSS))
    A.append('<div class="wrap">')
    A.append('<h1>一次真实的转换：MATLAB → MIR → HIR → C 工程 → gcc → 运行</h1>')
    A.append('<p class="sub">样例 <code>%s</code> ｜ 生成于 %s ｜ '
             '每一段都是盘上的真实产物（<code>flow/demo/</code>）</p>'
             % (_esc(rec["src_path"]), rec["ts"]))
    A.append('<div class="steps">')
    for label, ok in (("① 源码", True),
                      ("② MIR", bool(rec.get("mir"))),
                      ("③ HIR", bool(rec.get("hir"))),
                      ("④ m2c 发射", bool(rec.get("built"))),
                      ("⑤ gcc 编译", bool(rec.get("compiled"))),
                      ("⑥ 运行", bool(rec.get("ran"))),
                      ("⑦ 对拍", bool(rec.get("compare")))):
        A.append('<div class="st">%s %s</div>'
                 % (label, "✓" if ok else "✗"))
    A.append('</div>')

    A.append('<h2>① MATLAB 源码</h2>')
    A.append('<pre>%s</pre>' % _esc(rec["src"]))
    st = rec.get("stats") or {}
    A.append('<p class="sub">降出 %d 个函数 / %d 条算子 / 未映射 %d ｜ 前端 %0.1f ms</p>'
             % (st.get("functions", 0), st.get("ops", 0), st.get("unmapped", 0),
                rec.get("t_front", 0) * 1000))

    A.append('<h2>② MIR（语句级，逐行带源码行号）</h2>')
    A.append('<pre>%s</pre>' % _esc(rec["mir"]))

    A.append('<h2>③ HIR（表达式树）</h2>')
    A.append('<pre>%s</pre>' % _esc(rec.get("hir") or ""))
    hs = rec.get("hir_stats") or {}
    A.append('<p class="sub">契约：total %s / mapped %s / same %s ｜ 透传 %d ｜ 失真 %d</p>'
             % (hs.get("total"), hs.get("mapped"), hs.get("same"),
                len(rec.get("hir_passed") or []), len(rec.get("hir_bad") or [])))

    if rec.get("built"):
        A.append('<h2>④ m2c 生成的 C 工程</h2>')
        A.append('<p class="sub">%0.0f ms ｜ 文件：gen.c / main.c / selftest.c / demo.h</p>'
                 % (rec.get("t_m2c", 0) * 1000))
        A.append('<pre>%s</pre>' % _esc(rec.get("gen.c") or ""))
    if rec.get("compiled"):
        A.append('<h2>⑤ gcc 编译</h2>')
        A.append('<p class="sub">%0.1f s ｜ 产物 %s 字节（含 C 运行时）</p>'
                 % (rec.get("t_gcc", 0), "{:,}".format(rec.get("exe_bytes", 0))))
    if rec.get("ran"):
        A.append('<h2>⑥ 运行</h2>')
        if rec.get("fixture"):
            A.append('<p class="sub">夹具 <code>%s</code>（默认输入 x[i]=i+1 全正，'
                     '看不出分支效果）；对拍用的是**默认输入**那一次，'
                     '两次的二进制是同一个。</p>' % _esc(rec["fixture"]))
        A.append('<pre>%s</pre>' % _esc(rec.get("run_out") or ""))
        if rec.get("todos"):
            A.append('<p class="sub bad">⚠ 生成的 C 里还有 %d 处 TODO：<code>%s</code></p>'
                     % (len(rec["todos"]), _esc(rec["todos"][0][:80])))
    if rec.get("compare"):
        A.append('<h2>⑦ 对拍（Python 参考解释器 ⇄ 编译后的 C）</h2>')
        A.append('<table><tr><th>函数</th><th>参考值</th><th>C 的值</th>'
                 '<th>结论</th></tr>')
        for name, want, got, same in rec["compare"]:
            A.append('<tr><td><code>%s</code></td><td>%s</td><td>%s</td>'
                     '<td class="%s">%s</td></tr>'
                     % (_esc(name), _esc(want), _esc(got),
                        "ok" if same else "bad",
                        "一致" if same else ("跳过" if same is None else "不一致")))
        A.append('</table>')
    if rec.get("error"):
        A.append('<h2>失败在哪</h2><pre>%s</pre>' % _esc(rec["error"]))
    heat = rec.get("heat") or []
    if heat:
        A.append('<h2>⑨ 静态热度与向量记忆</h2>')
        A.append('<table><tr><th>函数</th><th>heat</th><th>kind</th>'
                 '<th>raw</th></tr>')
        for r in heat:
            A.append('<tr><td><code>%s</code></td><td class="n">%d</td>'
                     '<td>%s</td><td class="n">%s</td></tr>'
                     % (_esc(r["name"]), r["heat"], _esc(r["kind"]), r["raw"]))
        A.append('</table>')
        v = rec.get("vec") or {}
        if v.get("hits"):
            A.append('<p class="sub">向量记忆：<b>命中 %d 条</b>（%.1f ms）—— '
                     '策略「%s」可直接复用，跳过重新决策。</p>'
                     % (len(v["hits"]), v.get("ms", 0),
                        _esc(v["hits"][0].get("strategy"))))
        elif v.get("stored"):
            A.append('<p class="sub">向量记忆：首次见到这个形状，已入库（%.1f ms 检索）。</p>'
                     % v.get("ms", 0))
    if rec.get("text_hot") is not None:
        A.append('<p class="sub">段表证据（objdump）：%s</p>'
                 % ("函数在 <b>.text.hot</b> 里 ✓（<code>__attribute__((hot))</code> 真的生效）"
                    if rec["text_hot"] else
                    "函数不在 .text.hot（热度不足 30 或属性没生效）"))
    ver = rec.get("verify") or {}
    if ver.get("built"):
        A.append('<h2>⑧ 可执行程序自报验证结果（verify.exe）</h2>')
        A.append('<pre>%s</pre>' % _esc(ver.get("out") or ""))
    elif ver.get("skipped"):
        A.append('<p class="sub">verify：%s</p>' % _esc(ver["skipped"]))
    A.append('<p class="sub" style="margin-top:26px">重跑：'
             '<code>python tools/demo_chain.py --sample %s</code></p>'
             % _esc(rec["sample"]))
    A.append('</div></body></html>')
    html = "".join(A).replace("\r\n", "\n").replace("\r", "\n")
    io.open(out, "w", encoding="utf-8", newline="\n").write(html)
    return out


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--sample", default="relu", choices=sorted(SAMPLES))
    ap.add_argument("--dir", default="", help="产物目录（默认 flow/demo）")
    ap.add_argument("--no-page", action="store_true", help="不写 flow/demo.html")
    ap.add_argument("--corrupt", action="store_true",
                    help="反向验：故意改错期望值（必须 FAIL）")
    ap.add_argument("--multi", action="store_true",
                    help="一个二进制跑完 relu / col2sum / moving_avg")
    ap.add_argument("--out", default=os.path.join(ROOT, "flow", "demo.html"))
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest:
        return _selftest()
    if ns.multi:
        m = build_multi(corrupt=ns.corrupt)
        print(m.get("out") or m.get("log") or "verify_all: 没输出")
        return 0 if m.get("ran") else 1
    rec = build(ns.sample, outdir=(ns.dir or None))
    if not ns.no_page:
        write_html(rec, ns.out)
    ok = bool(rec.get("clean"))
    print("demo: %s ｜ 算子 %d ｜ HIR same %s ｜ C 工程 %s ｜ 编译 %s ｜ 运行 %s"
          % (rec["sample"], (rec.get("stats") or {}).get("ops", 0),
             (rec.get("hir_stats") or {}).get("same"),
             "有" if rec.get("built") else "无",
             "过" if rec.get("compiled") else "败",
             "过" if rec.get("ran") else "败"))
    print("html -> %s" % ns.out)
    return 0 if ok else 1


def _selftest():
    """两向：真样例必须走完全程；**坏输入必须停在可解释的地方**。"""
    bad = good = 0
    # ⚠ 自证**不许**写进 `flow/demo/`（R1318 实测：它把演示产物覆盖成了 moving_avg，
    # 于是页面说 relu、目录里是 moving_avg —— 同一件事两个版本）。
    import tempfile
    tmp = tempfile.mkdtemp(prefix="demo_selftest_")
    try:
        return _selftest_in(tmp)
    finally:
        import shutil
        shutil.rmtree(tmp, ignore_errors=True)


def _selftest_in(tmp):
    bad = good = 0
    rec = build("relu", outdir=tmp)   # relu 是完整样例（无 TODO）
    if all(rec.get(k) for k in ("mir", "hir", "built", "compiled", "ran",
                                "complete")):
        good += 1
    else:
        bad += 1
        print("  [selftest] 全程没走完：%r"
              % {k: bool(rec.get(k)) for k in ("mir", "hir", "built",
                                               "compiled", "ran")})
    # 双样例（R1323）：`moving_avg` 在 F084 修好后**也必须干净**。
    # 单样例通过不算数 —— 上一轮就是"moving_avg 好了、fir_lp 崩了"。
    rec2 = build("moving_avg", outdir=tmp)
    if rec2.get("compiled") and rec2.get("clean"):
        good += 1
    else:
        bad += 1
        print("  [selftest] 双样例里 moving_avg 没通过：%r"
              % (rec2.get("run_out") or "")[:80])
    cmp_rows = rec.get("compare") or []
    if cmp_rows and all(r[3] in (True, None) for r in cmp_rows):
        good += 1
    else:
        bad += 1
        print("  [selftest] 对拍没全过：%r" % (cmp_rows,))
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
