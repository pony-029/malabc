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
    io.open(os.path.join(d, "demo.mir"), "w", encoding="utf-8",
            newline="\n").write(mir)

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
    mirp = os.path.join(d, "demo.mir")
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
    for junk in ("README.md", "CMakeLists.txt", ".gitignore",
                 "fixture.example.txt", "src/sources.txt"):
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
    rec["exe_bytes"] = os.path.getsize(exe)
    rec["t_run"] = 0.0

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


def _fnum(tok):
    """token → float；转不了返回 None（**不吞异常**：AN4 数的是静默失败）。"""
    try:
        return float(tok)
    except ValueError:
        return None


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
    A.append('<p class="sub" style="margin-top:26px">重跑：'
             '<code>python tools/demo_chain.py --sample %s</code></p>'
             % _esc(rec["sample"]))
    A.append('</div></body></html>')
    html = "".join(A).replace("\r\n", "\n").replace("\r", "\n")
    io.open(out, "w", encoding="utf-8", newline="\n").write(html)
    return out


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--sample", default="moving_avg", choices=sorted(SAMPLES))
    ap.add_argument("--out", default=os.path.join(ROOT, "flow", "demo.html"))
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest:
        return _selftest()
    rec = build(ns.sample)
    write_html(rec, ns.out)
    ok = (bool(rec.get("mir")) and bool(rec.get("built"))
          and bool(rec.get("compiled")) and bool(rec.get("ran"))
          and bool(rec.get("complete")))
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
    # 反向：不完整样例（while 未实现）必须被判"不完整"
    rec2 = build("moving_avg", outdir=tmp)
    if (rec2.get("compiled") and not rec2.get("complete")):
        good += 1
    else:
        bad += 1
        print("  [selftest] 不完整样例没有被判红：complete=%r" % rec2.get("complete"))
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
