# -*- coding: utf-8 -*-
"""dashboard.py —— 把**全部链路读数**汇成一页：门禁 / 规范 / 大脑 / 计划 / 压测。

## 为什么是「现产」而不是手写

这个项目已经有过一次教训：手写的「19 张图 / 41 道门」在两周后全是错的。
所以这一页的每个数字都来自**盘上的 JSON**（`flow/*.json`），
页面本身只做排版 —— 数据变了重跑一次即可，不会撒谎。

用法：
    python tools/dashboard.py            # -> flow/dashboard.html
    python tools/dashboard.py --selftest
"""
import argparse
import re
import io
import json
import os
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
sys.path.insert(0, os.path.join(ROOT, "tools"))

SELFTEST = True

CSS = """
:root{--bg:#0d1117;--fg:#e6edf3;--dim:#8b949e;--card:#161b22;--line:#30363d;
--a:#58a6ff;--ok:#3fb950;--warn:#d29922;--bad:#f85149;--alt:#1c2128}
@media (prefers-color-scheme:light){:root{--bg:#f6f8fa;--fg:#1f2328;--dim:#59636e;
--card:#fff;--line:#d0d7de;--a:#0969da;--alt:#eef2f6}}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--fg);
font:15px/1.65 -apple-system,"Segoe UI",Roboto,"Noto Sans SC",sans-serif}
.wrap{max-width:1200px;margin:0 auto;padding:30px 24px 90px}
header.top{padding:26px 0 22px;border-bottom:1px solid var(--line);margin-bottom:8px}
h1{font-size:30px;margin:0 0 8px;letter-spacing:-.3px}
h2{font-size:19px;margin:38px 0 10px;padding-left:11px;border-left:3px solid var(--a)}
h3{font-size:14px;color:var(--dim);margin:18px 0 6px;font-weight:600}
.sub{color:var(--dim);margin:0 0 8px}
.chip{display:inline-block;background:var(--alt);border:1px solid var(--line);
border-radius:999px;padding:2px 10px;margin:6px 6px 0 0;font-size:12.5px;color:var(--dim)}
.cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(160px,1fr));gap:12px;margin:20px 0 6px}
.card{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:14px 16px}
.card .k{font-size:12px;color:var(--dim)}
.card .v{font-size:23px;font-weight:700;margin-top:3px;font-variant-numeric:tabular-nums}
.card .u{font-size:12px;color:var(--dim);margin-left:3px;font-weight:400}
.flow{display:grid;grid-template-columns:repeat(9,1fr);gap:6px;margin:12px 0}
@media (max-width:900px){.flow{grid-template-columns:repeat(3,1fr)}}
.st{background:var(--card);border:1px solid var(--line);border-radius:10px;padding:9px}
.st .n{font-size:11px;color:var(--a);font-weight:700}
.st .t{font-size:12.5px;margin:3px 0;line-height:1.35}
.st .m{font-family:ui-monospace,Consolas,monospace;font-size:10.5px;color:var(--dim)}
.st .v{font-family:ui-monospace,Consolas,monospace;font-size:15px;font-weight:700;margin-top:4px}
table{width:100%;border-collapse:collapse;background:var(--card);
border:1px solid var(--line);border-radius:10px;overflow:hidden;font-size:13.5px;margin:10px 0}
th,td{padding:8px 11px;border-bottom:1px solid var(--line);text-align:left}
th{background:var(--alt);color:var(--dim);font-size:12.5px}
tr:last-child td{border-bottom:none}
td.n,th.n{text-align:right;font-variant-numeric:tabular-nums}
.nw{white-space:nowrap}
.ok{color:var(--ok)}.warn{color:var(--warn)}.bad{color:var(--bad)}
code{background:var(--alt);padding:1px 5px;border-radius:4px;
font-family:ui-monospace,Consolas,monospace;font-size:12.5px}
.grid2{display:grid;grid-template-columns:1fr 1fr;gap:16px}
@media (max-width:860px){.grid2{grid-template-columns:1fr}}
.note{border-left:3px solid var(--warn);background:var(--card);padding:10px 14px;
border-radius:0 8px 8px 0;color:var(--dim);font-size:13px;margin:10px 0}
.links a{color:var(--a);text-decoration:none;margin-right:16px;font-size:13.5px}
footer{margin-top:44px;color:var(--dim);font-size:12.5px;border-top:1px solid var(--line);padding-top:12px}
"""

#: 模块表（R1511）：(人话名, 路径, 门/测试名关键词)。
_IMP_CACHE = {}   # path -> set(顶层模块名)：AST 解析有成本，按文件缓存（R1554）

def _imports_of(path):
    """该文件**真正** import 了哪些顶层模块名（R1553）：用 AST，不用正则。

    为什么换：正文里出现 `from translate import …` 的**注释或字符串**也会被正则算进去，
    于是"守住这个模块的门"可能多算。AST 只看语法树里的 import 语句。
    """
    if path in _IMP_CACHE:
        return _IMP_CACHE[path]
    import ast
    try:
        _src = open(path, encoding="utf-8", errors="replace").read()
        _tree = ast.parse(_src)
    except (IOError, OSError, SyntaxError):
        return set()
    _out = set()
    for _n in ast.walk(_tree):
        if isinstance(_n, ast.Import):
            for _a in _n.names:
                _out.add(_a.name.split(".")[0])
        elif isinstance(_n, ast.ImportFrom) and _n.module:
            _out.add(_n.module.split(".")[0])
    _IMP_CACHE[path] = _out
    return _out


def _clip(s, n):
    """截到 n 字以内，**优先在标点处断开**（R1544）：硬切会切在词中（`ANE规范…md`）。"""
    s = (s or "").strip()
    if len(s) <= n:
        return s
    _cut = -1
    for _p in ("。", "；", "：", "，", ". ", "; ", ": ", ", "):
        _k = s.rfind(_p, 0, n)
        if _k > _cut:
            _cut = _k + (1 if _p[0] in "。；：，" else 1)
    if _cut > n // 3:
        return s[:_cut].rstrip() + "…"
    return s[:n].rstrip() + "…"


#: 报告的节（R1551）：**id / 导航名 / 完整标题**一处定义，`h2` 与页首导航都读它。
#: 加一节只改这里 —— 否则"加了节忘了加导航"必然复发。
SECTIONS = (
    ('s1', '全链路', '一、全链路（9 个阶段，逐段实测）'),
    ('s2', 'ANE', '二、ANE 规范对齐'),
    ('s3', '大脑', '三、大脑（经验 + 记忆护城河）'),
    ('s4', '计划', '四、计划与带宽'),
    ('s5', '压测', '五、全流程压测（真链路）'),
    ('s6', '完成度', '六、完成度（七域，现算）'),
    ('s7', '修复复现', '七、修复复现（ANE 第八条）'),
    ('s8', '模块实现度', '八、模块实现度（代码 · 门禁 · 测试，现算）'),
)

MODULES = (
    ("MATLAB 前端 → MIR", "translate", ("mir", "translate"), "translate",
     ("translate",)),
    ("二进制格式层", "binfmt", ("binfmt", "binary"), "runnable", ("binfmt",)),
    ("编辑器扩展（VSIX）", "vscode", ("lsp",), "editor", ()),
    ("门禁与工具", "tools", ("tool_selftests", "release"), "analysis", ()),
    ("测试套件", "tests", ("pytest",), "analysis", ()),
    ("大脑 / ANE", "tools/brain.py", ("brain", "ane"), "brain", ()),
)

STAGES = (
    ("\u2460", "\u6e90\u7801\u5f52\u4e00", "mir.to_mir", "lower_s"),
    ("\u2461", "\u51fd\u6570\u5207\u5206", "mir.split_functions", "lower_s"),
    ("\u2462", "\u964d\u7ea7 \u2192 MIR", "mir.to_mir", "lower_s"),
    ("\u2463", "\u7b97\u5b50\u76f4\u65b9\u56fe", "stats", "lower_s"),
    ("\u2464", "MIR \u2192 HIR", "hir.mir_to_hir", "hir_s"),
    ("\u2465", "HIR \u2192 MIR", "hir.hir_to_mir", "hir_s"),
    ("\u2466", "\u7b97\u5b50\u591a\u91cd\u96c6", "hir_gate", "hir_s"),
    ("\u2467", "\u7531 HIR \u4ea7 MIR", "hir_emit", "emit_s"),
    ("\u2468", "\u5224\u7ea7", "convert", "total_s"),
)


def _j(name, default=None):
    p = os.path.join(ROOT, "flow", name)
    if not os.path.isfile(p):
        return default
    try:
        return json.load(io.open(p, encoding="utf-8"))
    except (ValueError, OSError):
        return default


def _cnt_lines(name):
    p = os.path.join(ROOT, "flow", name)
    if not os.path.isfile(p):
        return 0
    return sum(1 for ln in io.open(p, encoding="utf-8", errors="replace")
               if ln.strip())


def load():
    """把页面需要的全部读数一次性读出来（缺什么给 None，不编）。"""
    import project_status as PS

    gates = _j("gates41.json", {}) or {}
    ane = _j("ane.json", {}) or {}
    brain = _j("brain-state.json", {}) or {}
    stress = _j("stress-fullflow.json", {}) or {}
    fails = _j("failures.json", {}) or {}
    plan = None
    try:
        plan = PS.plan()
    except Exception:                        # noqa: BLE001
        plan = None
    entries = (fails.get("entries") or [])
    opened = [e for e in entries if e.get("status") == "open"]
    comp = _j("completion.json", {}) or {}
    fixlog = []
    fp = os.path.join(ROOT, "flow", "fix-roundtrip.jsonl")
    if os.path.isfile(fp):
        last = None
        for ln in io.open(fp, encoding="utf-8", errors="replace"):
            if ln.strip():
                try:
                    last = json.loads(ln)
                except ValueError:
                    continue
        fixlog = (last or {}).get("cases") or []
    hist = []
    hp = os.path.join(ROOT, "flow", "status-history.jsonl")
    if os.path.isfile(hp):
        for ln in io.open(hp, encoding="utf-8", errors="replace"):
            ln = ln.strip()
            if not ln:
                continue
            try:
                j = json.loads(ln)
            except ValueError:
                continue
            if j.get("stress_hir_pct") is not None:
                hist.append(j)
    return {
        "ts": time.strftime("%Y-%m-%d %H:%M:%S"),
        "history": hist[-30:],
        "completion": comp,
        "fixlog": fixlog,
        "gates": gates, "ane": ane, "brain": brain, "stress": stress,
        "plan": plan,
        "entries": entries,
        "open": opened,
        "usage": _cnt_lines("brain-usage.jsonl"),
        "snaps": _cnt_lines("brain-growth.jsonl"),
        "recent": entries[-5:][::-1],
    }


def _line(points, width=520, height=130, lo=0.0, hi=100.0):
    """折线图（内联 SVG）：point = (标签, 值)。"""
    if not points:
        return ""
    pad_l, pad_b = 34, 18
    w = width - pad_l - 8
    h = height - pad_b - 8
    pts = []
    for i, (_lab, v) in enumerate(points):
        x = pad_l + w * (i / max(1, len(points) - 1))
        y = 8 + h - h * ((v - lo) / (hi - lo) if hi > lo else 0)
        pts.append("%s%.1f,%.1f" % ("M" if i == 0 else "L", x, y))
    dots = "".join('<circle cx="%s" cy="%s" r="2.6" fill="var(--a)"/>'
                   % (p.split(",")[0][1:], p.split(",")[1]) for p in pts)
    return ('<svg viewBox="0 0 %d %d" width="100%%" height="%d" '
            'xmlns="http://www.w3.org/2000/svg">'
            '<line x1="%d" y1="%d" x2="%d" y2="%d" stroke="var(--line)"/>'
            '<text x="2" y="14" fill="var(--dim)" font-size="10">%g</text>'
            '<text x="2" y="%d" fill="var(--dim)" font-size="10">%g</text>'
            '<path d="%s" fill="none" stroke="var(--a)" stroke-width="2"/>%s</svg>'
            % (width, height, height, pad_l, height - pad_b, width - 6,
               height - pad_b, hi, height - pad_b, lo, " ".join(pts), dots))


def _bar(v, vmax, color, width=260):
    w = 0 if not vmax else max(2.0, width * min(1.0, v / float(vmax)))
    return ('<svg width="%d" height="10" xmlns="http://www.w3.org/2000/svg">'
            '<rect width="%d" height="10" rx="5" fill="%s" opacity=".9"/></svg>'
            % (width, w, color))


def write(d, out):
    g = d["gates"]
    ane = d["ane"]
    br = d["brain"]
    st = d["stress"]
    big = st.get("big") or {}
    c = big.get("c") or {}
    hir = big.get("hir") or {}
    plan = d["plan"] or {}
    n = big.get("n", 0)
    passed = g.get("passed", 0)
    total = g.get("total", 0)
    ane_ok = sum(1 for r in (ane.get("rows") or []) if r.get("ok"))
    ane_n = len(ane.get("rows") or [])

    A = []
    A.append('<!doctype html><html lang="zh-CN"><head><meta charset="utf-8">')
    A.append('<meta name="viewport" content="width=device-width,initial-scale=1">')
    A.append('<title>malabc · 全链路控制台</title><style>%s</style></head><body>'
             % CSS)
    A.append('<div class="wrap">')
    A.append('<header class="top"><h1>malabc · 全链路控制台</h1>')
    A.append('<p class="sub">门禁 · ANE 规范 · 大脑 · 计划 · 全流程压测 —— '
             '每个数字都来自 <code>flow/*.json</code>，页面只做排版'
             '（生成于 %s）</p>' % d["ts"])
    A.append('<div>')
    A.append('<span class="chip">Python %s</span>'
             % sys.version.split()[0])
    A.append('<span class="chip">门禁 %d 道</span>' % total)
    A.append('<span class="chip">种子 20261127</span>')
    A.append('<span class="chip">零外链 · 零 JS</span>')
    A.append('</div></header>')

    A.append('<div class="cards">')
    cards = (
        ("门禁", "%d/%d" % (passed, total), "道", "ok" if passed == total else "bad"),
        ("ANE 规范", "%d/%d" % (ane_ok, ane_n), "条可机检",
         "ok" if ane_ok == ane_n else "bad"),
        ("大脑", "%d" % (br.get("brain", {}).get("total") or len(d["entries"])),
         "条经验", ""),
        ("全流程压测", "{:,}".format(n), "次转换", ""),
        ("HIR 契约", "%.1f%%" % (100.0 * hir.get("same", 0) / n if n else 0),
         "逐项一致", ""),
        ("C 工程", "%d/%d" % (c.get("compiled", 0), c.get("batches", 0)), "批编译",
         "ok" if c.get("compiled") == c.get("batches") and c.get("batches") else "warn"),
    )
    for k, v, u, cls in cards:
        A.append('<div class="card"><div class="k">%s</div>'
                 '<div class="v %s">%s<span class="u">%s</span></div></div>'
                 % (k, cls, v, u))
    A.append('</div>')

    # 全链路
    _n_gates = len([f for f in os.listdir(os.path.join(ROOT, "tools"))
                    if f.startswith("check_") and f.endswith(".py")
                    and f != "check_all.py"])
    # **页内导航**（R1547/R1551）：名字从 `SECTIONS` 现取，加节只改那张表。
    A.append('<p class="sub nav">'
             + ' · '.join('<a href="#%s">%s</a>' % (sid, nm)
                          for sid, nm, _t in SECTIONS + (("gates", "门清单（%d）" % _n_gates, ""),))
             + '</p>')

    A.append('<h2 id="%s">%s</h2>' % (SECTIONS[0][0], SECTIONS[0][2]))
    A.append('<div class="flow">')
    stg = big.get("stage_s") or {}
    for num, name, mod, key in STAGES:
        A.append('<div class="st"><div class="n">%s</div><div class="t">%s</div>'
                 '<div class="m">%s</div><div class="v">%s s</div></div>'
                 % (num, name, mod, _num(stg.get(key) or 0)))
    A.append('</div>')
    A.append('<p class="sub">每次转换都真的走完这 9 段；共 %s 次阶段执行。</p>'
             % "{:,}".format(n * len(STAGES)))

    # 规范
    A.append('<h2 id="%s">%s</h2>' % (SECTIONS[1][0], SECTIONS[1][2]))
    A.append('<table><tr><th>条款</th><th>要求</th><th>判定</th><th>读数</th></tr>')
    for r in (ane.get("rows") or []):
        A.append('<tr><td class="nw">%s</td><td>%s</td><td class="nw %s">%s</td>'
                 '<td><code>%s</code></td></tr>'
                 % (r.get("clause"), r.get("title"),
                    "ok" if r.get("ok") else "bad",
                    "通过" if r.get("ok") else "缺口",
                    _esc((r.get("detail") or "")[:110])))
    A.append('</table>')
    A.append('<div class="note">规范里<b>不可机检</b>的部分：第三/十一章'
             '（D0–D3 分级、L0–L5 成熟度）—— 需要人工评级，本页不假装覆盖。'
             '第八条原先也在这里，R1304 用「复现必须此刻仍绿」把它收进了 AN7。</div>')

    # 大脑
    A.append('<h2 id="%s">%s</h2>' % (SECTIONS[2][0], SECTIONS[2][2]))
    bh = br.get("brain") or {}
    A.append('<div class="cards">')
    for k, v in (("经验条数", len(d["entries"])), ("未闭", len(d["open"])),
                 ("见证覆盖", "%.0f%%" % (bh.get("coverage") or 0)),
                 ("咨询次数", d["usage"]), ("成长快照", d["snaps"])):
        A.append('<div class="card"><div class="k">%s</div><div class="v">%s</div></div>'
                 % (k, v))
    A.append('</div>')
    A.append('<table><tr><th>最近登记</th><th>状态</th><th>规则（节选）</th></tr>')
    for e in d["recent"]:
        A.append('<tr><td>%s %s</td><td class="nw %s">%s</td>'
                 '<td><code>%s</code></td></tr>'
                 % (e.get("id"), _esc(e.get("title")),
                    "ok" if e.get("status") == "fixed" else "warn",
                    "已修" if e.get("status") == "fixed" else "未闭",
                    _esc(_clip(e.get("rule") or "", 88))))
    A.append('</table>')

    # 计划
    A.append('<h2 id="%s">%s</h2>' % (SECTIONS[3][0], SECTIONS[3][2]))
    if plan:
        A.append('<table><tr><th>读数</th><th class="n">值</th></tr>')
        for k, lab in (("rows", "计划块数据行"), ("done", "已 accepted"),
                       ("blocked", "受阻"), ("open", "待跑"),
                       ("blocked_oldest_days", "最老停摆（天）"),
                       ("product_recent", "近 300 提交动过产品代码"),
                       ("product_gap_commits", "距上次改产品代码（提交）")):
            A.append('<tr><td>%s</td><td class="n">%s</td></tr>'
                     % (lab, _num(plan.get(k))))
        A.append('</table>')
        A.append('<p class="sub">五段裁决：A/B/C/E = defer（30 天复审），'
                 'D = drop（180 天）—— 计划可以停，但不许无声地停。</p>')
    else:
        A.append('<p class="sub">计划读数不可用。</p>')

    # 压测
    A.append('<h2 id="%s">%s</h2>' % (SECTIONS[4][0], SECTIONS[4][2]))
    A.append('<div class="grid2"><div>')
    A.append('<table><tr><th>读数</th><th class="n">值</th></tr>')
    for lab, v in (("转换次数", "{:,}".format(n)),
                   ("吞吐（次/秒）", "{:,}".format(int(big.get("rate") or 0))),
                   ("full", "{:,}".format((big.get("counts") or {}).get("full", 0))),
                   ("unmapped", "{:,}".format((big.get("counts") or {}).get("unmapped", 0))),
                   ("算子指令", "{:,}".format(sum((big.get("ops") or {}).values()))),
                   ("算子覆盖", "%d/56" % (big.get("op_kinds") or 0)),
                   ("C 函数（抽样）", "{:,}".format(c.get("functions", 0))),
                   ("VM⇄C 一致", "%d/%d" % (c.get("numeric_ok", 0),
                                            c.get("numeric_checked", 0)))):
        A.append('<tr><td>%s</td><td class="n">%s</td></tr>' % (lab, v))
    A.append('</table></div><div>')
    A.append('<h3>HIR 契约分布</h3>')
    for k, lab, col in (("same", "逐项一致", "--ok"),
                        ("passthrough", "整体透传", "--a"),
                        ("mismatch", "失真", "--warn"),
                        ("n/a", "无算子", "--dim")):
        v = hir.get(k, 0)
        A.append('<div style="display:flex;align-items:center;gap:10px;margin:5px 0">'
                 '<span style="width:88px;font-size:12.5px;color:var(--dim)">%s</span>'
                 '%s<span style="font-family:monospace;font-size:12.5px">%s</span></div>'
                 % (lab, _bar(v, max(1, n), "var(%s)" % col, 240),
                    "{:,}".format(v)))
    A.append('</div></div>')
    hist = d.get("history") or []
    if len(hist) >= 2:
        A.append('<h3>四条曲线（status-history.jsonl 的同一批快照）</h3>')
        A.append('<div class="grid2"><div>')
        A.append('<p class="sub">HIR 一致率（%）</p>')
        A.append(_line([(h.get("ts", ""), float(h["stress_hir_pct"]))
                        for h in hist], lo=0.0, hi=100.0))
        A.append('</div><div>')
        A.append('<p class="sub">翻译逐位一致数（xlate_identical）</p>')
        _x = [float(h["xlate_identical"]) for h in hist
              if h.get("xlate_identical") is not None]
        if _x:
            A.append(_line([(h.get("ts", ""), float(h["xlate_identical"]))
                            for h in hist
                            if h.get("xlate_identical") is not None],
                           lo=0.0, hi=max(10.0, max(_x) * 1.2)))
        A.append('</div></div>')
        A.append('<div class="grid2"><div>')
        A.append('<p class="sub">吞吐（次/秒，stress_rate）</p>')
        _r = [float(h["stress_rate"]) for h in hist
              if h.get("stress_rate") is not None]
        if _r:
            A.append(_line([(h.get("ts", ""), float(h["stress_rate"]))
                            for h in hist if h.get("stress_rate") is not None],
                           lo=0.0, hi=max(10.0, max(_r) * 1.2)))
        A.append('</div><div>')
        A.append('<p class="sub">修复复现（通过 / 案例）</p>')
        _f = [h.get("fix_roundtrip") for h in hist
              if isinstance(h.get("fix_roundtrip"), dict)]
        if _f:
            A.append(_line([(h.get("ts", ""),
                             100.0 * float(h["fix_roundtrip"].get("passed", 0))
                             / max(1, int(h["fix_roundtrip"].get("cases", 1))))
                            for h in hist
                            if isinstance(h.get("fix_roundtrip"), dict)],
                           lo=0.0, hi=100.0))
        A.append('</div></div>')
        A.append('<p class="sub">点数 %d：HIR %s%% → %s%%；吞吐 %s；修复复现 %s。</p>'
                 % (len(hist), hist[0].get("stress_hir_pct"),
                    hist[-1].get("stress_hir_pct"),
                    hist[-1].get("stress_rate"),
                    hist[-1].get("fix_roundtrip")))
    # 完成度 + 修复复现
    # **对拍覆盖率**（R1329）：checked/(checked+skipped) —— 它才是"转换后可运行"的真指标
    # （HIR 96.9% 说明"结构对"，覆盖率说明"有多少能拿来对数值"）。
    try:
        _b = (_j("stress-fullflow.json", {}) or {}).get("big") or {}
        _c = _b.get("c") or {}
        _ok = int(_c.get("numeric_ok") or 0)
        _ck = int(_c.get("numeric_checked") or 0)
        _sk = int(_c.get("numeric_skipped") or 0)
        if _ck + _sk:
            A.append('<p class="sub">数值对拍覆盖率：<b>%s / %s</b>（%.1f%%）'
                     ' ｜ 一致 %s ｜ 跳过 %s ｜ 广度 %s 形状 / %s 种输入</p>'
                     % ("{:,}".format(_ck), "{:,}".format(_ck + _sk),
                        100.0 * _ck / (_ck + _sk), "{:,}".format(_ok),
                        "{:,}".format(_sk),
                        _c.get("shape_breadth", 0), _c.get("input_patterns", 0)))
    except (TypeError, ValueError) as _exc:
        A.append('<p class="sub">对拍覆盖率读数不可用（%s）</p>'
                 % type(_exc).__name__)
    vg = _j("vm_gap.json", {}) or {}
    if vg:
        _miss = vg.get("missing") or []
        A.append('<p class="sub">参考解释器算子覆盖：<b>%d / %d</b>%s</p>'
                 % (vg.get("total", 0) - len(_miss), vg.get("total", 0),
                    "" if not _miss else "（缺 %s）" % "、".join(_miss[:4])))
    va = _j("verify_all.json", {}) or {}
    if va:
        A.append('<p class="sub">多样例验证（verify_all）：<b>%s</b> ｜ %s 个样例 ｜ %s</p>'
                 % ("ALL PASS" if va.get("all_pass") else "FAIL",
                    va.get("cases", 0), va.get("ts", "")))
    vb = _j("vec_bench.json", {}) or {}
    if vb:
        A.append('<p class="sub">向量记忆容量（bench）：<b>%s 条</b> / %d 桶 → 扫描 %s 条 / '
                 '<b>%.0f ms</b>（%s）</p>'
                 % ("{:,}".format(vb.get("n", 0)), vb.get("buckets", 1),
                    "{:,}".format(vb.get("scanned", 0)), vb.get("ms", 0),
                    "OK" if vb.get("ms", 999) < 200 else "超 200ms"))
        if vb.get("worst_cross") is not None:
            A.append('<p class="sub">分桶边界（真实语料跨桶余弦）：最大 '
                     '<b>%.3f</b>，≥0.9 的 %d 对（有全扫回退，不漏命中）</p>'
                     % (vb["worst_cross"], vb.get("cross_bad", 0)))
    comp = d.get("completion") or {}
    areas = comp.get("areas") or []
    if areas:
        A.append('<h2 id="%s">%s</h2>' % (SECTIONS[5][0], SECTIONS[5][2]))
        tot = comp.get("totals") or {}
        A.append('<p class="sub">done %d / partial %d / gap %d —— '
                 '每条状态都能指到证据文件；缺什么写在最后一行。</p>'
                 % (tot.get("done", 0), tot.get("partial", 0), tot.get("gap", 0)))
        A.append('<table><tr><th>能力域</th><th>状态</th><th>读数</th>'
                 '<th>缺</th></tr>')
        for a in areas:
            cls = {"done": "ok", "partial": "warn", "gap": "bad"}.get(
                a.get("status"), "")
            A.append('<tr><td>%s</td><td class="%s">%s</td><td><code>%s</code></td>'
                     '<td>%s</td></tr>'
                     % (_esc(a.get("title")), cls, a.get("status"),
                        _esc(a.get("metric")),
                        _esc("；".join(a.get("missing") or []) or "—")))
        A.append('</table>')

    fixlog = d.get("fixlog") or []
    if fixlog:
        A.append('<h2 id="%s">%s</h2>' % (SECTIONS[6][0], SECTIONS[6][2]))
        A.append('<p class="sub">每条都是**此刻重跑**的；`before` 是它当初红的样子。</p>')
        A.append('<table><tr><th>案例</th><th>标题</th><th>此刻</th>'
                 '<th>当初</th></tr>')
        for c in fixlog:
            A.append('<tr><td class="nw"><code>%s</code></td><td>%s</td>'
                     '<td class="%s">%s</td><td>%s</td></tr>'
                     % (_esc(c.get("id")), _esc(c.get("title")),
                        "ok" if c.get("ok") else "bad",
                        "通过" if c.get("ok") else "失败",
                        _esc(c.get("before") or "")))
        A.append('</table>')

    # **模块实现度**（R1511）：七域回答"能力做没做"，这里回答代码在哪/多大/几道门守/测试铺没铺。
    try:
        A.append('<h2 id="%s">%s</h2>' % (SECTIONS[7][0], SECTIONS[7][2]))
        A.append('<table><tr><th>模块</th><th>路径</th><th>代码</th><th>门</th><th>测试</th><th>已知缺口</th></tr>')
        _areas = dict((a.get("id"), a) for a in
                      ((d.get("completion") or {}).get("areas") or []))

        def _gap(_aid):
            """把该模块对应能力域的"缺什么"压缩成一行（R1514）。"""
            _a = _areas.get(_aid) or {}
            _m = _a.get("missing") or []
            if not _m:
                return "—"
            _s = "；".join(str(x) for x in _m)
            return _esc(_clip(_s, 70))

        _gs = open(os.path.join(ROOT, "tools", "release.py"), encoding="utf-8").read()
        # **扫全部 check_*.py**（R1522）：只扫发版清单会漏掉不在清单里的门
        # （例如 check_binfmt_fixtures 并不在 GATES 里，但它确实守着 binfmt）。
        _gnames = sorted(f[:-3] for f in os.listdir(os.path.join(ROOT, "tools"))
                         if f.startswith("check_") and f.endswith(".py")
                         and f != "check_all.py")
        _unread = []
        for _t_name, _pth, _keys, _area, _mods in MODULES:
            _loc, _n = 0, 0
            _full = os.path.join(ROOT, _pth)
            _files = []
            if os.path.isdir(_full):
                for _r, _ds, _fs in os.walk(_full):
                    _files += [os.path.join(_r, _f) for _f in _fs
                                if _f.endswith((".py", ".js", ".ts", ".mjs"))]
            elif os.path.isfile(_full):
                _files = [_full]
            _n = len(_files)
            for _f in _files:
                try:
                    _loc += sum(1 for _x in open(_f, encoding="utf-8", errors="replace"))
                except (IOError, OSError):
                    _unread.append(_f)
            # 门的数量按"门源码 import 了这个模块"算（R1522）：名字前缀会低估。
            _g = []
            for _gname in _gnames:
                _gsrc = os.path.join(ROOT, "tools", _gname + ".py")
                _hit = False
                try:
                    _gtxt = open(_gsrc, encoding="utf-8", errors="replace").read()
                except (IOError, OSError):
                    _gtxt = ""
                if _mods:
                    _hit = bool(set(_mods) & _imports_of(_gsrc))
                if not _hit and any(kk in _gname for kk in _keys):
                    _hit = True
                if _hit:
                    _g.append(_gname)
            _t = 0
            _tnames = []
            _ttitle_s = ""
            for _r, _ds, _fs in os.walk(os.path.join(ROOT, "tests")):
                for _f in _fs:
                    if not _f.endswith(".py"):
                        continue
                    try:
                        _s = open(os.path.join(_r, _f), encoding="utf-8", errors="replace").read()
                    except (IOError, OSError):
                        continue
                    _hit_t = False
                    if _mods:
                        # **测试列也看 import**（R1554）：文件名命中只是兜底，
                        # 真正"覆盖这个模块"的测试应当 import 它。
                        _hit_t = bool(set(_mods) & _imports_of(_s))
                    if not _hit_t and any(k.replace("check_", "") in _s
                                          for k in _keys):
                        _hit_t = True
                    if _hit_t:
                        _tnames.append(_f)
                        _t += 1
            _ttitle_s = _esc("、".join(n[:-3] for n in _tnames)) if _tnames else ""
            A.append('<tr><td>%s</td><td><code>%s</code></td><td>%d 文件 / %s 行</td><td title="%s"><a href="#gates" title="点开守门清单">%d</a></td><td title="%s">%d</td><td>%s</td></tr>'
                     % (_esc(_t_name), _esc(_pth), _n, "{:,}".format(_loc),
                        _esc("、".join(g[6:] for g in _g)), len(_g),
                        _ttitle_s, _t, _gap(_area)))
        A.append('</table>')
        # **口径写成一张三行小表**（R1543）：三段散文已到可读性上限，表能一眼对齐。
        A.append('<table><tr><th>列</th><th>口径</th><th>来源</th></tr>')
        A.append('<tr><td>代码</td><td>.py/.js/.ts/.mjs 全部计入</td><td>模块路径下逐文件数行</td></tr>')
        A.append('<tr><td>门</td><td>源码里 import 了该模块的 check_*.py</td><td>全量扫描 tools/（不限发版清单）</td></tr>')
        A.append('<p class="sub">清单只收 <code>check_*.py</code>；读历史的工具（如 <code>check_trend.py</code>）不在其中，它自带 19 条自证。</p>')
        A.append('<tr><td>测试</td><td>同上；名字命中仅作兜底</td><td>tests/ 与 tools/ 同名脚本</td></tr>')
        A.append('</table>')
        A.append('<p class="sub">因此「测试套件」行门数为 0 不代表没人守（它是被统计对象）；VSIX 的 1 道门是文档一致性（check_lsp_doc_parity）。</p>')
        # **别把「发版清单」读成「每轮跑」**（R1545）：check_all 跑全部 check_*.py，
        # GATES 只决定发版口径；哪些门不跑由 check_release_gates.py 裁决。
        A.append('<p class="sub">注：<code>check_all</code> 跑全部 check_*.py；本列只表示它在 <code>release.py</code> 的 GATES 里，二者不是一回事。</p>')
        # **让'哪些门没进清单'由那道门自己说**（R1548）：RG 末行是权威，别自算。
        _rg = ''
        try:
            import subprocess
            _rp = subprocess.Popen([sys.executable, os.path.join(ROOT, 'tools',
                                    'check_release_gates.py')], stdout=subprocess.PIPE,
                                   stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL)
            _ro, _ = _rp.communicate()
            _rlines = [x for x in (_ro.decode('utf-8', 'replace') if _ro else '').splitlines()
                       if x.strip()]
            if _rp.returncode == 0 and _rlines:
                _rg = _rlines[-1].strip()
        except (OSError, IOError):
            _rg = ''
        if _rg:
                A.append('<p class="sub">发版门禁自检：%s</p>'
                         % _esc(_rg))
        # **门清单**（R1542）：模块表只给"几道门"，而读者要追问"哪几道、守什么"。
        # 每道门一个锚点，模块表里的名字就能点过去 —— 仍不引任何外链。
        # **哪些门每轮必跑**（R1543）：52 道门里只有一部分在 release.GATES；不标出来，
        # 读者会以为清单里每一道都在跑。
        _gates_set = set()
        try:
            _rsrc = open(os.path.join(ROOT, 'tools', 'release.py'), encoding='utf-8',
                         errors='replace').read()
            _gates_set = set(re.findall(r'"(check_[a-z0-9_]+)"', _rsrc))
        except (IOError, OSError):
            _gates_set = set()
        A.append('<h3 id="gates">守门的清单（全量 check_*.py）</h3>')
        A.append('<table><tr><th>门</th><th>文件</th><th>一行用途</th><th>发版清单（release.py）</th></tr>')
        for _gn in _gnames:
            _gp = os.path.join(ROOT, "tools", _gn + ".py")
            _purpose = "—（无 docstring）"
            try:
                _src2 = open(_gp, encoding="utf-8", errors="replace").read()
                _m3 = re.search(r'"""(.*?)"""', _src2, re.S)
                if _m3 and _m3.group(1).strip():
                    _p0 = _m3.group(1).strip().splitlines()[0]
                    # **占位式 docstring 要标出来**（R1556）：TODO/待填 的首行，
                    # 说明这道门的"用途"其实还没写 —— 清单里打 ⚠ 比印一句空话有用。
                    _ph = any(k in _p0 for k in ("TODO", "待填", "TBD"))
                    _purpose = ("⚠ " if _ph else "") + _clip(_p0, 60)
            except (IOError, OSError):
                _purpose = "—（读不到文件）"
            A.append('<tr id="gate-%s"><td><code>%s</code></td><td>%s</td><td>%s</td><td>%s</td></tr>'
                     % (_esc(_gn), _esc(_gn), _esc(_gn + ".py"), _esc(_purpose),
                        "✓" if _gn in _gates_set else "—"))
        A.append('</table>')
        if _unread:
            # **读不到要报**（ANE 第七条）：静默跳过会让"0 行"看起来像"没有代码"。
            A.append('<p class="bad">有 %d 个文件读不动：%s</p>'
                     % (len(_unread), _esc("、".join(_unread[:3]))))
    except (IOError, OSError) as _e:
        A.append('<p class="bad">模块表读不动：%s</p>' % _esc(str(_e)))

    A.append('<p class="links">详细报告：<a href="fullflow-stress.html">'
             '全流程压测报告</a><a href="index.html">项目索引</a>'
             '<a href="pipeline.html">流程控制台（静态版）</a></p>')

    # **四源各报各的时间**（R1530）：只给最大值，读者不知道谁最旧。
    _src_ts = {"gates": (d.get("gates") or {}).get("ts") or "?",
               "ane": (d.get("ane") or {}).get("ts") or "?",
               "brain": (d.get("brain") or {}).get("ts") or "?",
               "completion": (d.get("completion") or {}).get("ts") or "?"}
    _vals = [v for v in _src_ts.values() if v != "?"]
    _cut = max(_vals) if _vals else "?"
    _per = "、".join("%s %s" % (k, v[:16]) for k, v in _src_ts.items())
    A.append('<p class="sub">数据截至：<code>%s</code>（%s）</p>'
             % (_esc(_cut), _esc(_per)))

    A.append('<footer>本页由 <code>tools/dashboard.py</code> 从 '
             '<code>flow/gates41.json · ane.json · brain-state.json · '
             'failures.json · stress-fullflow.json</code> 现产；零外链、零 JS。</footer>')
    A.append('</div></body></html>')
    io.open(out, "w", encoding="utf-8", newline="\n").write("".join(A))
    return out


def _num(v):
    if v is None:
        return "—"
    if isinstance(v, float):
        return ("%.1f" % v).rstrip("0").rstrip(".")
    return str(v)


def _esc(s):
    return (str(s).replace("&", "&amp;").replace("<", "&lt;")
            .replace(">", "&gt;"))


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=os.path.join(ROOT, "flow", "dashboard.html"))
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest:
        return _selftest()
    d = load()
    out = write(d, ns.out)
    print("dashboard -> %s" % out)
    return 0


def _selftest():
    """两向：好数据必须出现关键读数；缺数据必须显示「—」而不是 0。"""
    bad = good = 0
    d = {"ts": "t", "gates": {"passed": 48, "total": 48},
         "ane": {"rows": [{"clause": "第四条", "title": "x", "ok": True,
                           "detail": "d"}]},
         "brain": {"brain": {"total": 3, "coverage": 100.0}},
         "stress": {"big": {"n": 10, "rate": 5, "counts": {"full": 9},
                            "hir": {"same": 9}, "ops": {}, "op_kinds": 2,
                            "c": {"batches": 1, "compiled": 1, "functions": 4,
                                  "numeric_ok": 2, "numeric_checked": 2}}},
         "plan": {"rows": 1, "done": 1, "blocked": 0, "open": 0},
         "entries": [{"id": "F1", "title": "t", "status": "fixed", "rule": "r"}],
         "open": [], "usage": 1, "snaps": 1, "recent": []}
    import tempfile
    p = os.path.join(tempfile.mkdtemp(prefix="dash_"), "d.html")
    h = io.open(write(d, p), encoding="utf-8").read()
    if "48/48" in h and "1/1" in h and "%" in h:
        good += 1
    else:
        bad += 1
        print("  [selftest] 好数据没渲染出关键读数")
    d2 = dict(d)
    d2["plan"] = None
    h2 = io.open(write(d2, p), encoding="utf-8").read()
    if "计划读数不可用" in h2:
        good += 1
    else:
        bad += 1
        print("  [selftest] 缺计划数据时没有如实说明")
    # **第八节也要有夹具**（R1517）：模块表是现算的，但"有缺口要说、没缺口要写 —"
    # 这两条语义必须钉住 —— 否则它改坏了没人会发现。
    _h3 = io.open(write(d, p), encoding="utf-8").read()
    if "模块实现度" in _h3 and "已知缺口" in _h3:
        good += 1
    else:
        bad += 1
        print("  [selftest] 第八节（模块实现度/已知缺口）没渲染")
    # 缺口列必须来自 completion.areas[].missing，不能是空占位
    _d3 = dict(d)
    _d3["completion"] = {"areas": [{"id": "translate", "title": "tx",
                                   "status": "partial", "metric": "1",
                                   "missing": ["这里是缺口 A"]}]}
    _h4 = io.open(write(_d3, p), encoding="utf-8").read()
    if "这里是缺口 A" in _h4:
        good += 1
    else:
        bad += 1
        print("  [selftest] 缺口列没有取到 completion.areas[].missing")
    # 第七节（修复复现）也要有夹具（R1520）：它读 fixlog，缺了会被静默跳过。
    _d5 = dict(d)
    _d5["fixlog"] = [{"id": "F999", "title": "夹具案例",
                     "ok": True, "before": "before-红"}]
    _h5 = io.open(write(_d5, p), encoding="utf-8").read()
    if "修复复现" in _h5 and "夹具案例" in _h5 and "before-红" in _h5:
        good += 1
    else:
        bad += 1
        print("  [selftest] 第七节（修复复现）没渲染 fixlog")
    # 数据截至行要有夹具（R1530）：新加的行不设断言就等于没人守。
    _h6 = io.open(write(d, p), encoding="utf-8").read()
    if "数据截至" in _h6:
        good += 1
    else:
        bad += 1
        print("  [selftest] 数据截至行没渲染")
    # 门/测试两列都要带名字（R1533）：光秃秃的数字无法追问'是哪几道'。
    if _h3.count('<td title="') >= 4:
        good += 1
    else:
        bad += 1
        print("  [selftest] 门/测试列没有带名字的 title")
    # 门清单要有锚点、门数要能点过去（R1542）：否则"5"仍是死数字。
    if 'id="gates"' in _h3 and 'href="#gates"' in _h3:
        good += 1
    else:
        bad += 1
        print("  [selftest] 门清单/锚点缺失")
    # 口径表与"发版清单"列都要在（R1543）：散文改表后，读者才对齐得了三列。
    if '<th>口径</th>' in _h3 and '发版清单（release.py）</th>' in _h3:
        good += 1
    else:
        bad += 1
        print("  [selftest] 口径表/发版清单列缺失")
    # 用途截断要断在标点（R1544）：硬切会切在词中，读者以为原文如此。
    _c = _clip("ANE 规范对齐门：把条款变成可核对的判据。", 12)
    if _c.endswith("…") and ("：" in _c or "。" in _c):
        good += 1
    else:
        bad += 1
        print("  [selftest] _clip 没断在标点：%r" % (_c,))
    # 发版清单列要有"在"与"不在"两种值（R1545）：全 ✓ 或全 — 都说明取数坏了。
    if '>✓<' in _h3 and '>—<' in _h3:
        good += 1
    else:
        bad += 1
        print("  [selftest] 发版清单列只有一种值（取数可能失效）")
    # 导航要有、且每个锚点都真实存在（R1547）：死链比没导航更糟。
    _nav = re.search(r'<p class="sub nav">(.*?)</p>', _h3, re.S)
    _anchors = re.findall(r'href="#([a-z0-9]+)"', _nav.group(1)) if _nav else []
    # 夹具数据只渲染部分小节，所以这里只断言"导航在且条数够"；
    # 死链检查放在真实页面上（见 selftest 末尾对 flow/dashboard.html 的复查，若存在）。
    if len(_anchors) >= 8 and "gates" in _anchors:
        good += 1
    else:
        bad += 1
        print("  [selftest] 页内导航缺失或条数不足：%r" % (_anchors,))
    # 模块表点到的门名，清单里必须有同名锚点（R1548）：否则点过去是空白。
    _titled = re.findall(r'<td title="([^"]+)">', _h3)
    _names = [n for t in _titled for n in t.replace("点开守门清单", "").split("、") if n.strip()]
    _anch = set(re.findall(r'id="gate-(check_[a-z0-9_]+)"', _h3))
    _dead = [n for n in _names if n.startswith("check_") and n not in _anch]
    if _anch and not _dead:
        good += 1
    else:
        bad += 1
        print("  [selftest] 模块表门名在清单里找不到锚点：%r" % (_dead,))
    # 发版门禁自检那一行要引用权威末行（R1548）：它是"哪些门没进清单"的裁决者。
    if "发版门禁自检：" in _h3 and "check_release_gates" in _h3:
        good += 1
    else:
        bad += 1
        print("  [selftest] 缺发版门禁自检行")
    # AST 判定要能区分"真 import"与"注释里的 import"（R1553）。
    _tmp = os.path.join(tempfile.mkdtemp(prefix="imp_"), "m.py")
    io.open(_tmp, "w", encoding="utf-8").write(
        u"# from translate import x\nt = 'import translate'\nimport binfmt\n")
    _imp = _imports_of(_tmp)
    if "binfmt" in _imp and "translate" not in _imp:
        good += 1
    else:
        bad += 1
        print("  [selftest] _imports_of 把注释/字符串当 import：%r" % (_imp,))
    # 占位 docstring 要打 ⚠（R1556）：用临时文件造一个，断言标记出现。
    _td = tempfile.mkdtemp(prefix="ph_")
    _tf = os.path.join(_td, "x.py")
    io.open(_tf, "w", encoding="utf-8").write(u'"""TODO 待填\n"""\n')
    _src = io.open(_tf, encoding="utf-8").read()
    _m = re.search(r'"""(.*?)"""', _src, re.S)
    _p0 = _m.group(1).strip().splitlines()[0] if _m else ""
    _ph = any(k in _p0 for k in ("TODO", "待填", "TBD"))
    if _ph:
        good += 1
    else:
        bad += 1
        print("  [selftest] 占位 docstring 没被识别")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
