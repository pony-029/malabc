# -*- coding: utf-8 -*-
"""dash_api.py —— `web/` 控制台的数据源（`/api/state` 与 `/api/run`）。

## 为什么它必须存在

`web/src/App.jsx` 每 15 秒 fetch 一次 `/api/state`，报错文案里让人跑
`python scripts/dash_api.py` —— 而 2026-11 之前这个文件**根本不在仓库里**
（F079）：干净克隆下 React 控制台永远起不来。这个脚本就是那次缺口的补丁。

## 它不自己算数

所有读数都来自 `flow/*.json`（与 `tools/dashboard.py` 同源）：**两个页面说同一件事**。
判据见 `tools/web_parity.py`：`state()` 里的六个数必须与那几份 JSON 逐字相同。

## 用法

    python scripts/dash_api.py                  # 127.0.0.1:8787
    python scripts/dash_api.py --port 9000
    python scripts/dash_api.py --dump           # 打印 /api/state 的 JSON（不起服务）

边界（如实说）：`/api/run` 只跑**小样本**（n ≤ 2000）的确定性转换，不做完整 gcc 工程 ——
那要几分钟，不属于「点一下看反应」。
"""
import argparse
import io
import json
import os
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
sys.path.insert(0, os.path.join(ROOT, "tools"))


def _j(name, default=None):
    p = os.path.join(ROOT, "flow", name)
    if not os.path.isfile(p):
        return default
    try:
        return json.load(io.open(p, encoding="utf-8"))
    except (ValueError, OSError):
        return default


def _stress():
    d = _j("stress-fullflow.json", {}) or {}
    b = d.get("big") or {}
    return d, b


def state():
    """`/api/state` 的**唯一**构造点（判据也调它，避免两套拼装）。"""
    comp = _j("completion.json", {}) or {}
    gates = _j("gates41.json", {}) or {}
    ane = _j("ane.json", {}) or {}
    d, big = _stress()
    c = big.get("c") or {}
    hir = big.get("hir") or {}
    n = big.get("n") or 0
    counts = big.get("counts") or {}
    bnd = d.get("boundary") or []
    rows = ane.get("rows") or []
    ane_ok = sum(1 for r in rows if r.get("ok"))
    areas = comp.get("areas") or []
    done = sum(1 for a in areas if a.get("status") == "done")

    def pct(a, b):
        return round(100.0 * a / b, 2) if b else 0.0

    stages = [
        {"stage": "MATLAB 前端", "entry": "translate/mir.py:to_mir",
         "done": n, "quota": n, "ops_per_s": big.get("rate") or 0,
         "elapsed_s": big.get("front_s") or 0, "errors": counts.get("unmapped", 0),
         "semantic": {"n": n, "ok": counts.get("full", 0)},
         "boundary": {"unmapped(按设计)": counts.get("unmapped", 0)}},
        {"stage": "HIR 契约", "entry": "translate/mir.py:hir_pass",
         "done": hir.get("same", 0), "quota": n,
         "ops_per_s": 0, "elapsed_s": (big.get("stage_s") or {}).get("hir_s") or 0,
         "errors": hir.get("mismatch", 0),
         "semantic": {"n": n, "ok": hir.get("same", 0)},
         "boundary": {"passthrough": hir.get("passthrough", 0),
                      "mismatch": hir.get("mismatch", 0)}},
        {"stage": "C 发射", "entry": "rust/m2c build --mir",
         "done": c.get("compiled", 0), "quota": c.get("batches", 0),
         "ops_per_s": 0, "elapsed_s": c.get("m2c_s") or 0,
         "errors": max(0, (c.get("batches") or 0) - (c.get("compiled") or 0)),
         "semantic": {"n": c.get("batches", 0), "ok": c.get("compiled", 0)},
         "boundary": {}},
        {"stage": "编译", "entry": "gcc -std=c99",
         "done": c.get("compiled", 0), "quota": c.get("batches", 0),
         "ops_per_s": 0, "elapsed_s": c.get("gcc_s") or 0,
         "errors": max(0, (c.get("batches") or 0) - (c.get("compiled") or 0)),
         "semantic": {"n": c.get("batches", 0), "ok": c.get("compiled", 0)},
         "boundary": {}},
        {"stage": "运行与对拍", "entry": "mir_eval ⇄ 编译后的 C",
         "done": c.get("numeric_checked", 0), "quota": c.get("numeric_checked", 0),
         "ops_per_s": 0, "elapsed_s": 0,
         "errors": max(0, (c.get("numeric_checked") or 0)
                       - (c.get("numeric_ok") or 0)),
         "semantic": {"n": c.get("numeric_checked", 0),
                      "ok": c.get("numeric_ok", 0)},
         "boundary": {"边界样本": "%d/%d" % (sum(1 for x in bnd if x.get("ok")),
                                            len(bnd))}},
    ]

    steps = [
        {"id": "s1", "seq": 1, "name": "源码归一 / 函数切分",
         "module": "translate.mir", "metric": "%s 次" % "{:,}".format(n),
         "ok": True, "input": "MATLAB 源文件", "output": "函数块 + 行号",
         "detail": ["每个函数保留 arg/ret 与 `# src:N` 行号"],
         "source": "flow/stress-fullflow.json"},
        {"id": "s2", "seq": 2, "name": "降级 → MIR",
         "module": "translate.mir:to_mir",
         "metric": "%s 条算子" % "{:,}".format(sum((big.get("ops") or {}).values())),
         "ok": True, "input": "函数块", "output": "语句级 MIR",
         "detail": ["算子 %d/56 触达" % (big.get("op_kinds") or 0)],
         "source": "flow/stress-fullflow.json"},
        {"id": "s3", "seq": 3, "name": "MIR → HIR",
         "module": "translate.hir", "metric": "%.2f%%" % pct(hir.get("same", 0), n),
         "ok": not hir.get("mismatch"), "input": "MIR 函数体", "output": "HIR 表达式树",
         "detail": ["透传 %s 次" % "{:,}".format(hir.get("passthrough", 0))],
         "source": "flow/stress-fullflow.json"},
        {"id": "s4", "seq": 4, "name": "由 HIR 产出 MIR",
         "module": "translate.mir:hir_pass", "metric": "失真 %d" % hir.get("mismatch", 0),
         "ok": not hir.get("mismatch"), "input": "HIR", "output": "回降后的 MIR",
         "detail": ["算子多重集必须相等（契约）"],
         "source": "flow/stress-fullflow.json"},
        {"id": "s5", "seq": 5, "name": "C 发射（真 Rust）",
         "module": "rust/m2c", "metric": "%d/%d 批" % (c.get("compiled", 0),
                                                       c.get("batches", 0)),
         "ok": c.get("compiled") == c.get("batches") and bool(c.get("batches")),
         "input": "MIR", "output": "C 工程（gen.c/main.c/头文件）",
         "detail": ["m2c 累计 %s s" % (c.get("m2c_s") or 0)],
         "source": "flow/stress-fullflow.json"},
        {"id": "s6", "seq": 6, "name": "编译（gcc）",
         "module": "gcc -std=c99", "metric": "%d 个函数" % (c.get("functions", 0)),
         "ok": c.get("compiled") == c.get("batches") and bool(c.get("batches")),
         "input": "C 工程", "output": "可执行文件",
         "detail": ["gcc 累计 %s s" % (c.get("gcc_s") or 0)],
         "source": "flow/stress-fullflow.json"},
        {"id": "s7", "seq": 7, "name": "运行与数值对拍",
         "module": "mir_eval ⇄ C",
         "metric": "%d/%d" % (c.get("numeric_ok", 0), c.get("numeric_checked", 0)),
         "ok": c.get("numeric_ok") == c.get("numeric_checked")
         and bool(c.get("numeric_checked")),
         "input": "同一个 MIR，两种执行方式", "output": "逐值比对结论",
         "detail": ["边界样本 %d/%d" % (sum(1 for x in bnd if x.get("ok")), len(bnd))],
         "source": "flow/stress-fullflow.json"},
    ]
    ok_steps = sum(1 for s in steps if s["ok"])
    return {
        "generated_at": time.strftime("%Y-%m-%d %H:%M:%S"),
        "readouts": {
            "gates": "%d/%d" % (gates.get("passed", 0), gates.get("total", 0)),
            "ane": "%d/%d" % (ane_ok, len(rows)),
            "conversions": n,
            "hir_pct": pct(hir.get("same", 0), n),
            "compiled": "%d/%d" % (c.get("compiled", 0), c.get("batches", 0)),
            "done_areas": "%d/%d" % (done, len(areas)),
            "partial_areas": sum(1 for a in areas if a.get("status") == "partial"),
            "gap_areas": sum(1 for a in areas if a.get("status") == "gap"),
        },
        "pipeline": {"steps": steps, "okCount": ok_steps,
                     "failCount": len(steps) - ok_steps, "total": len(steps)},
        "stages": stages,
        "run": {"n": n, "ops_per_s": big.get("rate") or 0,
                "elapsed_ms": int(round((big.get("front_s") or 0) * 1000)),
                "ok": counts.get("full", 0), "errors": counts.get("unmapped", 0)},
        "modules": dict((a.get("id"), a.get("status")) for a in areas),
    }


def _run_stage(stage, n):
    """`/api/run`：真跑 n 次确定性转换（上限 2000），返回实测吞吐。"""
    import translate.mir as M

    n = max(1, min(int(n or 100), 2000))
    body = (
        "y = zeros(1, k);\n"
        "for i = 1:k\n"
        "  if x(i) > 0\n"
        "    y(i) = x(i) * 2;\n"
        "  else\n"
        "    y(i) = -x(i);\n"
        "  end\n"
        "end\n"
    )
    src = "function y = f(x, k)\n%s\nend\n" % body
    t0 = time.time()
    err = 0
    first = ""
    ops = 0
    for _i in range(n):
        try:
            mir, st = M.to_mir(src)
            ops += st.get("ops", 0)
            if stage and ("HIR" in stage or "hir" in stage):
                _m2, hs, bad, _p = M.hir_pass(mir)
                if bad:
                    err += 1
                    first = first or str(bad[0])[:120]
        except Exception as exc:              # noqa: BLE001
            err += 1
            first = first or "%s: %s" % (type(exc).__name__, exc)
    dt = time.time() - t0
    return {"ok": n - err, "errors": err, "n": n,
            "elapsed_ms": int(round(dt * 1000)),
            "ops_per_s": int(round(n / dt)) if dt else 0,
            "first_error": first}


def main(argv=None):
    ap = argparse.ArgumentParser(description="malabc 控制台数据源")
    ap.add_argument("--port", type=int, default=8787)
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--dump", action="store_true", help="打印 /api/state 后退出")
    ns = ap.parse_args(argv)
    if ns.dump:
        print(json.dumps(state(), ensure_ascii=False, indent=1))
        return 0

    from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
    from urllib.parse import parse_qs, urlparse

    class H(BaseHTTPRequestHandler):
        def _json(self, obj, code=200):
            raw = json.dumps(obj, ensure_ascii=False).encode("utf-8")
            self.send_response(code)
            self.send_header("Content-Type", "application/json; charset=utf-8")
            self.send_header("Content-Length", str(len(raw)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(raw)

        def do_GET(self):                      # noqa: N802
            u = urlparse(self.path)
            if u.path == "/api/state":
                return self._json(state())
            if u.path in ("/", "/index.html"):
                return self._json({"hint": "控制台前端由 web/ 构建；本服务只提供 /api/state 与 /api/run"})
            self._json({"error": "not found", "path": u.path}, 404)

        def do_POST(self):                     # noqa: N802
            u = urlparse(self.path)
            if u.path != "/api/run":
                return self._json({"error": "not found", "path": u.path}, 404)
            qs = parse_qs(u.query)
            stage = (qs.get("stage") or [""])[0]
            n = (qs.get("n") or ["100"])[0]
            try:
                out = _run_stage(stage, n)
            except (TypeError, ValueError) as exc:
                return self._json({"errors": 1, "ok": 0, "n": 0, "elapsed_ms": 0,
                                   "ops_per_s": 0,
                                   "first_error": "%s: %s" % (type(exc).__name__, exc)})
            return self._json(out)

        def log_message(self, fmt, *args):     # 静音：默认每请求一行，太吵
            return

    srv = ThreadingHTTPServer((ns.host, ns.port), H)
    print("dash_api: http://%s:%d/api/state" % (ns.host, ns.port))
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        print("\ndash_api: bye")
    finally:
        srv.server_close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
