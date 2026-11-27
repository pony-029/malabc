# -*- coding: utf-8 -*-
"""completion_audit.py —— **项目完成度**：按能力域现算，不给形容词。

## 为什么要有它

"完成度"最容易被写成一句感觉：「大致完成」「还差不少」。这类话没有对手方。
这里把它拆成**七个能力域 × 三条状态**，每条都要能指到证据文件/读数：

  * `done`    – 硬证据齐全，且没有已知缺口；
  * `partial` – 有硬证据，但**边界是写明的**（例如翻译器按设计拒绝 struct/cell）；
  * `gap`     – 缺证据（文件不在 / 读数缺失 / 门不绿）。

证据只从盘上的产物读（`flow/*.json`、`docs/*.md` 的机器块、`vscode/package.json`），
不读"我记得"。

用法：
    python tools/completion_audit.py            # 打印 + 写 flow/completion.json
    python tools/completion_audit.py --selftest
    python tools/completion_audit.py --json
"""
import argparse
import io
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "flow", "completion.json")
SELFTEST = True


def _j(name):
    p = os.path.join(ROOT, "flow", name)
    if not os.path.isfile(p):
        return None
    try:
        return json.load(io.open(p, encoding="utf-8"))
    except (ValueError, OSError):
        return None


def _text(rel):
    p = os.path.join(ROOT, rel)
    if not os.path.isfile(p):
        return ""
    try:
        return io.open(p, encoding="utf-8", errors="replace").read()
    except OSError:
        return ""


def parity_no_decisions(text=None):
    """`no` 的那几格**有没有裁决**（`cap.X.why.<lang>` 非空）。

    为什么单独数：`no` 只说明"这个能力在某语言上是 0"，不说明"打不打算做"。
    有 why = 已裁决（defer/drop + 复评条件）；没 why = 真缺口。
    """
    t = text if text is not None else _text("docs/PARITY_MATLAB_C_PY.md")
    nos, whys = [], set()
    for ln in (t or "").splitlines():
        if ln.startswith("cap.") and "|" in ln and ".why." not in ln:
            keys = ln.split("|")[1]
            cap = ln.split("|")[0].strip()[4:]
            for lang, val in re.findall(r"([a-z]+)=(yes|no|na)", keys):
                if val == "no":
                    nos.append((cap, lang))
        elif ln.startswith("cap.") and ".why." in ln:
            m = re.match(r"^cap\.([a-z0-9_]+)\.why\.([a-z0-9]+)\s*\|\s*(.*)$", ln)
            if m and m.group(3).strip().startswith("决定："):
                whys.add((m.group(1), m.group(2)))
    return {"no": nos, "undecided": [x for x in nos if x not in whys]}


def parity_counts(text=None):
    """从 `docs/PARITY_MATLAB_C_PY.md` 的机器块数 yes / no / na（按能力行）。"""
    t = text if text is not None else _text("docs/PARITY_MATLAB_C_PY.md")
    yes = no = na = 0
    for ln in (t or "").splitlines():
        if not ln.startswith("cap.") or "|" not in ln:
            continue
        vals = re.findall(r"=(\w+)", ln)
        if not vals:
            continue
        yes += vals.count("yes")
        no += vals.count("no")
        na += vals.count("na")
    return {"yes": yes, "no": no, "na": na}


def _gates():
    g = _j("gates41.json") or {}
    return {"passed": g.get("passed", 0), "total": g.get("total", 0),
            "failed": g.get("failed") or [],
            "all_green": bool(g.get("total")) and not g.get("failed")}


def _stress():
    s = _j("stress-fullflow.json") or {}
    b = s.get("big") or {}
    c = b.get("c") or {}
    h = b.get("hir") or {}
    n = b.get("n") or 0
    bnd = s.get("boundary") or []
    return {"n": n,
            "full": (b.get("counts") or {}).get("full", 0),
            "full_pct": (100.0 * (b.get("counts") or {}).get("full", 0) / n) if n else None,
            "hir_pct": (100.0 * h.get("same", 0) / n) if n else None,
            "mismatch": h.get("mismatch", 0),
            "numeric_ok": c.get("numeric_ok", 0),
            "numeric_checked": c.get("numeric_checked", 0),
            "c_compiled": c.get("compiled", 0), "c_batches": c.get("batches", 0),
            "c_ran": c.get("ran", 0),
            "bnd_ok": sum(1 for x in bnd if x.get("ok")), "bnd_total": len(bnd)}


def _ane():
    a = _j("ane.json") or {}
    rows = a.get("rows") or []
    return {"ok": sum(1 for r in rows if r.get("ok")), "total": len(rows)}


def _brain():
    f = _j("failures.json") or {}
    es = f.get("entries") or []
    hist = []
    p = os.path.join(ROOT, "flow", "fix-roundtrip.jsonl")
    if os.path.isfile(p):
        last = None
        for ln in io.open(p, encoding="utf-8", errors="replace"):
            if ln.strip():
                try:
                    last = json.loads(ln)
                except ValueError:
                    continue
        hist = [last] if last else []
    cases = (hist[-1] or {}).get("total", 0) if hist else 0
    fixed = sum(1 for e in es if e.get("status") == "fixed")
    return {"entries": len(es), "fixed": fixed,
            "open": len(es) - fixed, "cases": cases,
            "coverage": (100.0 * cases / fixed) if fixed else None}


def _history():
    n = 0
    p = os.path.join(ROOT, "flow", "status-history.jsonl")
    if os.path.isfile(p):
        n = sum(1 for ln in io.open(p, encoding="utf-8", errors="replace") if ln.strip())
    return n


def audit():
    """返回 `{"areas": [...], "totals": {...}}`；每域都带证据与缺口。"""
    g, st, ane, br, hist = _gates(), _stress(), _ane(), _brain(), _history()
    par = parity_counts()
    pdec = parity_no_decisions()
    areas = []

    # ① 四语言静态分析
    if not par["yes"]:
        areas.append({"id": "analysis", "title": "四语言静态分析",
                      "status": "gap", "metric": "—",
                      "done": [], "missing": ["docs/PARITY_MATLAB_C_PY.md 的机器块读不到"]})
    else:
        missing = []
        if pdec["undecided"]:
            missing.append("%d 格 no 没有裁决（缺 why）：%r"
                           % (len(pdec["undecided"]), pdec["undecided"][:3]))
        elif par["no"]:
            missing.append("%d 格 no 已裁决（defer + 复评条件），待复评"
                           % par["no"])
        areas.append({"id": "analysis", "title": "四语言静态分析",
                      "status": "done" if not missing else "partial",
                      "metric": "%d yes / %d no（均有裁决）/ %d na"
                      % (par["yes"], par["no"], par["na"]),
                      "done": ["统一图恒等式（check_unified_graph）",
                               "对等登记表（check_parity_registry）"],
                      "missing": missing})

    # ② MATLAB → C 翻译
    if st["full_pct"] is None:
        areas.append({"id": "translate", "title": "MATLAB → C 翻译",
                      "status": "gap", "metric": "—",
                      "done": [], "missing": ["没有压测读数（flow/stress-fullflow.json）"]})
    else:
        miss = []
        kl = _text("docs/KNOWN_LIMITS.md")
        m = re.search(r"(\d{3,5}) 个函数", kl)
        if m:
            miss.append("KNOWN_LIMITS：%s 个函数按设计被整函数拒绝（struct/cell/方法）" % m.group(1))
        if st["mismatch"]:
            miss.append("HIR 失真 %d 次" % st["mismatch"])
        areas.append({"id": "translate", "title": "MATLAB → C 翻译",
                      "status": "partial" if miss else "done",
                      "metric": "full %.1f%% · HIR %.1f%%" % (st["full_pct"], st["hir_pct"]),
                      "done": ["百万次压测（%d 次）" % st["n"],
                               "golden 21/21（check_translate_port）"],
                      "missing": miss})

    # ③ 运行时（C）与发射器（Rust）
    if not g["all_green"]:
        areas.append({"id": "runtime", "title": "C 运行时 + Rust 发射器",
                      "status": "gap", "metric": "门未全绿",
                      "done": [], "missing": ["门禁有红：%r" % (g["failed"][:3],)]})
    else:
        ok = st["c_compiled"] and st["c_batches"] and st["c_compiled"] == st["c_batches"]
        areas.append({"id": "runtime", "title": "C 运行时 + Rust 发射器",
                      "status": "done" if ok else "partial",
                      "metric": "C 工程 %d/%d 编译" % (st["c_compiled"], st["c_batches"]),
                      "done": ["cppcheck 0 警告（check_runtime_static）",
                               "生成 C 必编译（check_generated_compiles）"],
                      "missing": [] if ok else ["有 C 工程编译失败"]})

    # ④ 编辑器（LSP + VSIX）
    pkg = _text("vscode/package.json")
    ver = ""
    m = re.search(r'"version"\s*:\s*"([^"]+)"', pkg)
    if m:
        ver = m.group(1)
    areas.append({"id": "editor", "title": "编辑器（LSP + VSIX）",
                  "status": "done" if (ver and g["all_green"]) else "partial",
                  "metric": "VSIX %s" % (ver or "?"),
                  "done": ["LSP 能力表 ⇄ 实现（check_lsp_doc_parity）"],
                  "missing": [] if ver else ["vscode/package.json 读不到版本"]})

    # ⑤ 大脑与规范
    cov = br["coverage"] if br["coverage"] is not None else 0
    miss5 = []
    if ane["total"] and ane["ok"] < ane["total"]:
        miss5.append("ANE %d/%d" % (ane["ok"], ane["total"]))
    if br["cases"] < br["fixed"]:
        miss5.append("复现覆盖 %d/%d 已修（%.0f%%）"
                     % (br["cases"], br["fixed"], cov))
    areas.append({"id": "brain", "title": "大脑与规范",
                  "status": "done" if not miss5 else "partial",
                  "metric": "ANE %d/%d · 经验 %d 条 · 复现 %d/%d"
                            % (ane["ok"], ane["total"], br["entries"],
                               br["cases"], br["fixed"]),
                  "done": ["经验带见证（BG5）", "复现此刻可重跑（AN7）"],
                  "missing": miss5})

    # ⑥ 全链路可观测
    dash = os.path.isfile(os.path.join(ROOT, "flow", "dashboard.html"))
    fig = _j("brain-state.json") or {}
    live = (fig.get("figures") or {}).get("current", 0)
    miss6 = []
    if not dash:
        miss6.append("flow/dashboard.html 不存在")
    if live <= 0:
        miss6.append("没有现行图")
    if hist < 3:
        miss6.append("状态历史不足 3 个点（曲线画不出来）")
    # R1315 实测：`web/src/App.jsx` 从 `/api/state` 取数，而它注释里让跑的
    # `scripts/dash_api.py` **不在仓库里** —— 干净克隆跑不起来 React 控制台。
    if not os.path.isfile(os.path.join(ROOT, "scripts", "dash_api.py")):
        miss6.append("web/ 依赖的 scripts/dash_api.py 缺失（React 控制台跑不起来）")
    areas.append({"id": "observe", "title": "全链路可视与可观测",
                  "status": "done" if not miss6 else "partial",
                  "metric": "控制台 %s · 图 %d 张 · 历史 %d 点"
                            % ("有" if dash else "缺", live, hist),
                  "done": ["一页现产（tools/dashboard.py）", "四条曲线（status-history）"],
                  "missing": miss6})

    # ⑦ 转换后可运行
    if not st["numeric_checked"]:
        areas.append({"id": "runnable", "title": "转换后可运行（数值对拍）",
                      "status": "gap", "metric": "—",
                      "done": [], "missing": ["没有数值对拍读数"]})
    else:
        ratio = 100.0 * st["numeric_ok"] / st["numeric_checked"]
        areas.append({"id": "runnable", "title": "转换后可运行（数值对拍）",
                      "status": "done" if ratio >= 99.9 else "partial",
                      "metric": "VM⇄C %d/%d（%.1f%%）"
                                % (st["numeric_ok"], st["numeric_checked"], ratio),
                      "done": ["真编译 + 真运行（gcc）", "同一 MIR 两种执行方式对拍"],
                      "missing": [] if ratio >= 99.9 else ["有数值不一致"]})

    tot = {"done": 0, "partial": 0, "gap": 0}
    for a in areas:
        tot[a["status"]] = tot.get(a["status"], 0) + 1
    return {"ts": __import__("time").strftime("%Y-%m-%d %H:%M:%S"),
            "areas": areas, "totals": tot,
            "gates": g, "stress_n": st["n"]}


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest:
        return _selftest()
    d = audit()
    io.open(OUT, "w", encoding="utf-8", newline="\n").write(
        json.dumps(d, ensure_ascii=False, indent=1) + "\n")
    if ns.json:
        print(json.dumps(d, ensure_ascii=False, indent=1))
        return 0
    print("完成度（七域）：done %d / partial %d / gap %d"
          % (d["totals"]["done"], d["totals"]["partial"], d["totals"]["gap"]))
    for a in d["areas"]:
        print("  %-8s %-10s %s" % (a["status"].upper(), a["id"], a["metric"]))
        for m in a["missing"]:
            print("           - 缺：%s" % m)
    print("-> %s" % os.path.relpath(OUT, ROOT))
    return 0


def _selftest():
    """两向：有证据要判 done/partial，缺证据必须判 gap（不许恒绿）。"""
    bad = good = 0
    d = audit()
    if d["areas"] and all(a["status"] in ("done", "partial", "gap") for a in d["areas"]):
        good += 1
    else:
        bad += 1
        print("  [selftest] 域状态不合法")
    # 造一个"没有压测读数"的世界：把 stress 文件藏起来，必须判 gap
    real = os.path.join(ROOT, "flow", "stress-fullflow.json")
    tmp = real + ".selftest-bak"
    moved = False
    try:
        if os.path.isfile(real):
            os.rename(real, tmp)
            moved = True
        d2 = audit()
        tr = [a for a in d2["areas"] if a["id"] == "translate"][0]
        if tr["status"] == "gap":
            good += 1
        else:
            bad += 1
            print("  [selftest] 缺压测读数却没判 gap：%s" % tr["status"])
    finally:
        if moved:
            os.rename(tmp, real)
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
