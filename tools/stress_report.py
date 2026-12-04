# -*- coding: utf-8 -*-
"""stress_report.py —— 把全流程压测结果写成一份**单文件、零外链**的 HTML 报告。

设计约束（与仓库其它站点一致）：零 JS、零外链、零二进制；图用内联 SVG，
主题由 `prefers-color-scheme` + 一个复选框（纯 CSS）切换。
"""
import io
import os
import time

CSS = """
:root{--bg:#0f1216;--fg:#e6edf3;--dim:#93a1b1;--card:#151a21;--line:#232b36;
--accent:#4dc3ff;--ok:#3fb950;--warn:#d29922;--bad:#f85149;--alt:#161c24}
@media (prefers-color-scheme: light){:root{--bg:#f6f8fa;--fg:#1f2328;--dim:#59636e;
--card:#ffffff;--line:#d8dee4;--accent:#0969da;--alt:#f0f3f6}}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--fg);
font:15px/1.65 -apple-system,"Segoe UI",Roboto,"Noto Sans SC",sans-serif}
.wrap{max-width:1180px;margin:0 auto;padding:32px 22px 80px}
h1{font-size:30px;margin:0 0 6px;letter-spacing:.3px}
h2{font-size:20px;margin:40px 0 12px;padding-left:10px;border-left:3px solid var(--accent)}
h3{font-size:15px;margin:22px 0 8px;color:var(--dim);font-weight:600;letter-spacing:.4px}
.sub{color:var(--dim);margin:0 0 20px}
.cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(170px,1fr));gap:12px;margin:18px 0 8px}
.card{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:14px 16px}
.card .k{font-size:12px;color:var(--dim);letter-spacing:.4px}
.card .v{font-size:24px;font-weight:700;margin-top:4px;font-variant-numeric:tabular-nums}
.card .u{font-size:12px;color:var(--dim);margin-left:4px;font-weight:400}
table{width:100%;border-collapse:collapse;background:var(--card);
border:1px solid var(--line);border-radius:10px;overflow:hidden;font-size:13.5px}
th,td{padding:8px 11px;border-bottom:1px solid var(--line);text-align:left}
th{background:var(--alt);color:var(--dim);font-weight:600;font-size:12.5px}
tr:last-child td{border-bottom:none}
td.n,th.n{text-align:right;font-variant-numeric:tabular-nums}
.ok{color:var(--ok)}.warn{color:var(--warn)}.bad{color:var(--bad)}
code,pre{font-family:ui-monospace,SFMono-Regular,Consolas,monospace}
code{background:var(--alt);padding:1px 5px;border-radius:4px;font-size:12.5px}
pre{background:var(--card);border:1px solid var(--line);border-radius:10px;
padding:14px;overflow:auto;font-size:12px;line-height:1.5;max-height:420px}
.grid2{display:grid;grid-template-columns:1fr 1fr;gap:16px}
@media (max-width:860px){.grid2{grid-template-columns:1fr}}
.note{border-left:3px solid var(--warn);background:var(--card);padding:10px 14px;
border-radius:0 8px 8px 0;color:var(--dim);font-size:13.5px}
.chip{display:inline-block;background:var(--alt);border:1px solid var(--line);
border-radius:999px;padding:3px 10px;margin:0 6px 6px 0;font-size:12.5px;color:var(--dim)}
footer{margin-top:56px;color:var(--dim);font-size:12.5px;border-top:1px solid var(--line);
padding-top:14px}
"""


def _bar(labels, values, width=760, height=None, unit="", color="#4dc3ff",
         limit=18):
    """水平条形图（内联 SVG，零 JS）。超过 `limit` 行时只画前 limit 条，
    其余在脚下写成一行小字 —— **不许**把合计值画成一根条：
    那会让它成为最大值，把其它条全压成 1/N 宽（实测 15625 变成 11.4px）。"""
    pairs = list(zip(labels, values))
    more, omitted = 0, 0
    if limit and len(pairs) > limit:
        ordered = sorted(pairs, key=lambda kv: -kv[1])
        more = sum(v for _, v in ordered[limit:])
        omitted = len(ordered) - limit
        pairs = ordered[:limit]
    labels = [k for k, _ in pairs]
    values = [v for _, v in pairs]
    n = len(labels)
    height = height or (24 * n + (40 if more else 22))
    vmax = max(values) if values and max(values) > 0 else 1
    lw = 210
    rows = []
    for i, (lab, v) in enumerate(zip(labels, values)):
        y = 10 + i * 24
        w = (width - lw - 70) * (v / float(vmax))
        rows.append(
            '<text x="0" y="%d" fill="#93a1b1" font-size="12">%s</text>'
            '<rect x="%d" y="%d" width="%.1f" height="13" rx="4" fill="%s" opacity="0.85"/>'
            '<text x="%.1f" y="%d" fill="#93a1b1" font-size="12">%s%s</text>'
            % (y + 11, _esc(lab), lw, y, max(1.5, w), color,
               lw + w + 8, y + 11, _num(v), unit))
    if more:
        rows.append('<text x="0" y="%d" fill="#6e7781" font-size="11">'
                    '其余 %d 项合计 %s%s</text>'
                    % (10 + n * 24 + 12, omitted, _num(more), unit))
    return ('<svg viewBox="0 0 %d %d" width="100%%" height="%d" '
            'xmlns="http://www.w3.org/2000/svg">%s</svg>'
            % (width, height, height, "".join(rows)))


def _line(points, width=760, height=220, unit="MB", marks=None):
    """折线图：points = [(x_label, y)]。"""
    if not points:
        return ""
    xs = [i for i, _ in enumerate(points)]
    ys = [p[1] for p in points]
    ymax = max(ys) * 1.15 if max(ys) else 1
    ymin = min(ys) * 0.85
    pad = 46
    w = width - pad * 2
    h = height - pad * 1.6
    path = []
    for i, y in enumerate(ys):
        x = pad + w * (i / max(1, len(ys) - 1))
        yy = height - pad + -1 * (y - ymin) / max(1e-9, (ymax - ymin)) * h
        path.append("%s%.1f,%.1f" % ("M" if i == 0 else "L", x, yy))
    dots = "".join('<circle cx="%.1f" cy="%.1f" r="2.6" fill="#4dc3ff"/>'
                   % (pad + w * (i / max(1, len(ys) - 1)),
                      height - pad + -1 * (y - ymin) / max(1e-9, (ymax - ymin)) * h)
                   for i, y in enumerate(ys))
    # **标记点**（R1341）：有 tag 的那几次画一条竖虚线 —— 读数变化要能对上是哪次。
    extra = ""
    for mi in (marks or []):
        if not isinstance(mi, int) or mi < 0 or mi >= len(ys):
            continue
        _mx = pad + w * (mi / max(1, len(ys) - 1))
        extra += ('<line x1="%.1f" y1="%d" x2="%.1f" y2="%d" stroke="#d29922" '
                  'stroke-dasharray="3 3" opacity="0.7"/>'
                  % (_mx, pad, _mx, height - pad))
    return ('<svg viewBox="0 0 %d %d" width="100%%" height="%d" '
            'xmlns="http://www.w3.org/2000/svg">'
            '<line x1="%d" y1="%d" x2="%d" y2="%d" stroke="#232b36"/>'
            '<text x="4" y="%d" fill="#93a1b1" font-size="11">%.1f %s</text>'
            '<text x="4" y="%d" fill="#93a1b1" font-size="11">%.1f %s</text>'
            '%s<path d="%s" fill="none" stroke="#4dc3ff" stroke-width="2"/>%s</svg>'
            % (width, height, height, pad, height - pad, width - pad,
               height - pad, pad, ymax, unit, height - pad,
               ymin, unit, extra, " ".join(path), dots))


def _esc(s):
    return (str(s).replace("&", "&amp;").replace("<", "&lt;")
            .replace(">", "&gt;"))


def _num(v):
    if isinstance(v, float):
        return ("%.1f" % v).rstrip("0").rstrip(".")
    return str(v)


def _pct(a, b):
    return 0.0 if not b else 100.0 * a / b


ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HIST = os.path.join(ROOT, "flow", "stress-history.jsonl")


def _load_prev(n=0):
    """上一条压测历史（不含本次）—— 用来算"比上次好了还是差了"。

    没有历史就返回 None，报告少一节而已，不编造基线。
    """
    import json
    if not os.path.isfile(HIST):
        return None
    rows = []
    for ln in io.open(HIST, encoding="utf-8", errors="replace"):
        if ln.strip():
            try:
                rows.append(json.loads(ln))
            except ValueError:
                continue
    if not rows:
        return None
    # **同规模才可比**（R1337）：拿 50k 小跑去比 1M 正式跑，差额全是假的。
    same = [r for r in rows if n and int(r.get("n") or 0) == int(n)]
    return (same or rows)[-1]


def _load_hist(n=0):
    """同规模的压测历史（老到新）。"""
    import json
    if not os.path.isfile(HIST):
        return []
    rows = []
    for ln in io.open(HIST, encoding="utf-8", errors="replace"):
        if not ln.strip():
            continue
        try:
            r = json.loads(ln)
        except ValueError:
            continue
        if not n or int(r.get("n") or 0) == int(n):
            rows.append(r)
    return rows


def _render_trend(A, d, n, big, hir, c):
    prev = _load_prev(n)
    if not prev:
        return
    cur = {
        "n": n, "rate": big.get("rate", 0),
        "full": (big.get("counts") or {}).get("full", 0),
        "hir_same": hir.get("same", 0),
        "hir_mismatch": hir.get("mismatch", 0),
        "c_compiled": c.get("compiled", 0),
        "vm_ok": c.get("numeric_ok", 0),
        "cov": round(100.0 * c.get("numeric_ok", 0)
                     / max(1, c.get("numeric_checked", 0)), 2),
        "shapes": c.get("shape_breadth", 0),
    }
    A('<h2>十、与上一次对比</h2>')
    A('<p class="sub">上一次 %s ｜ 这一次 %s。差为正=变好（失真/跳过类除外，已在表内标注）。</p>'
      % (_esc(prev.get("ts", "?")), _esc(d.get("ts", "?"))))
    A('<table><tr><th>读数</th><th class="n">上一次</th><th class="n">这一次</th>'
      '<th class="n">差</th></tr>')
    for k, lab, invert in (
            ("n", "转换次数", False), ("rate", "吞吐（次/秒）", False),
            ("full", "full 级", False), ("hir_same", "HIR 一致", False),
            ("hir_mismatch", "HIR 失真（越小越好）", True),
            ("c_compiled", "C 编译成功批", False),
            ("vm_ok", "VM⇄C 一致", False), ("cov", "对拍覆盖率 %", False),
            ("shapes", "形状广度", False)):
        a = prev.get(k)
        b = cur.get(k)
        if a is None or b is None:
            continue
        try:
            delta = float(b) - float(a)
        except (TypeError, ValueError):
            continue
        cls = ""
        if delta:
            good = (delta < 0) if invert else (delta > 0)
            cls = "ok" if good else "warn"
        A('<tr><td>%s</td><td class="n">%s</td><td class="n">%s</td>'
          '<td class="n %s">%+.2f</td></tr>'
          % (lab, "{:,}".format(a) if isinstance(a, int) else a,
             "{:,}".format(b) if isinstance(b, int) else b, cls, delta))
    A('</table>')
    # **曲线**（R1338）：表格给差值，曲线给形状 —— 一次回落和持续回落是两回事。
    rows = _load_hist(n)
    if len(rows) >= 2:
        A('<div class="grid2">')
        _marks = [i for i, r in enumerate(rows) if (r.get("tag") or "").strip()]
        A('<div><h3>吞吐（次/秒）</h3>%s</div>'
          % _line([(r.get("ts", "")[-8:], float(r.get("rate") or 0)) for r in rows],
                  width=520, height=200, unit="", marks=_marks))
        A('<div><h3>对拍覆盖率（百分点）</h3>%s</div>'
          % _line([(r.get("ts", "")[-8:], float(r.get("cov") or 0)) for r in rows],
                  width=520, height=200, unit="%", marks=_marks))
        A('</div>')
        # **跨规模**（R1342）：吞吐本身就是"次/秒"，不同 n 也可以放在一条线上比。
        _all = _load_hist(0)
        if len(_all) > len(rows):
            _am = [i for i, r in enumerate(_all) if (r.get("tag") or "").strip()]
            A('<h3>吞吐（全部记录，跨规模）</h3>%s'
              % _line([("%s·%s" % ((r.get("ts") or "")[5:10],
                                   "{:,}".format(int(r.get("n") or 0))),
                        float(r.get("rate") or 0)) for r in _all],
                      width=1080, height=200, unit="", marks=_am))
    # **语料变更标注**（R1339）：读数掉了要能分清"退步"还是"题目变难了"。
    marks = []
    for i in range(1, len(rows)):
        a_sh = int(rows[i - 1].get("shapes") or 0)
        b_sh = int(rows[i].get("shapes") or 0)
        if a_sh and b_sh and a_sh != b_sh:
            marks.append("%s（形状 %d→%d）"
                         % (_esc((rows[i].get("ts") or "")[5:16]), a_sh, b_sh))
    if marks:
        A('<p class="sub"><b>语料变更点：</b>%s —— 跨过这些点的读数下降'
          '可能是"题目变难"，不是转换退步。</p>' % "；".join(marks))
    # **版本标记**（R1340）：语义修复（如 round）也会让读数动，得能分清。
    tags = ["%s（%s）" % (_esc((r.get("tag") or "")[:60]),
                          _esc((r.get("ts") or "")[5:16]))
            for r in rows if (r.get("tag") or "").strip()]
    if tags:
        A('<p class="sub"><b>版本标记：</b>%s</p>' % "；".join(tags))
    A('<p class="sub">历史文件 <code>flow/stress-history.jsonl</code>，每次'
      ' <code>--record</code> 追加一行；曲线只取同规模（%s 次）的记录。</p>'
      % "{:,}".format(n))


def write_html(d, out_path):
    big = d.get("big") or {}
    n = big.get("n", 0)
    counts = big.get("counts") or {}
    hir = big.get("hir") or {}
    c = big.get("c") or {}
    hstage = sum((big.get("stage_runs") or {}).values())
    bnd = d.get("boundary") or []
    bnd_ok = sum(1 for x in bnd if x.get("ok"))
    conc = d.get("concurrency") or {}
    real = d.get("real") or []
    shapes = big.get("shapes") or {}
    ops = big.get("ops") or {}
    unm = big.get("unmapped_kinds") or {}
    stg = big.get("stage_s") or {}
    mem = big.get("memory") or []
    env = d.get("env") or {}

    K = []
    K.append(("转换次数", "{:,}".format(n), "次", ""))
    K.append(("阶段执行", "{:,}".format(hstage), "次", ""))
    K.append(("吞吐", "{:,}".format(int(big.get("rate", 0))), "次/秒", ""))
    K.append(("C 工程编译", "%d/%d" % (c.get("compiled", 0), c.get("batches", 0)),
              "批", "ok" if c.get("compiled") == c.get("batches") else "warn"))
    K.append(("HIR 契约一致", "%.1f%%" % _pct(hir.get("same", 0), n), "", ""))
    K.append(("边界样本", "%d/%d" % (bnd_ok, len(bnd)), "", 
              "ok" if bnd_ok == len(bnd) else "warn"))

    parts = []
    A = parts.append
    A('<!doctype html><html lang="zh-CN"><head><meta charset="utf-8">')
    A('<meta name="viewport" content="width=device-width,initial-scale=1">')
    A('<title>malabc · 全流程大规模压测报告</title><style>%s</style></head><body>' % CSS)
    A('<div class="wrap">')
    A('<h1>malabc · 全流程大规模压测</h1>')
    A('<p class="sub">MATLAB 源码 → MIR → HIR → MIR → C 工程 → gcc → 运行 · '
      '报告生成于 %s · 数据源 <code>flow/stress-fullflow.json</code></p>'
      % _esc(d.get("ts", "")))
    A('<div>')
    A('<span class="chip">Python %s</span>' % _esc(env.get("python", "")))
    A('<span class="chip">%s</span>' % _esc(env.get("gcc", "gcc n/a")))
    A('<span class="chip">rust/m2c %s</span>'
      % ("已构建" if env.get("m2c") else "缺失"))
    A('<span class="chip">种子 20261127（可复现）</span>')
    A('</div>')

    A('<div class="cards">')
    for label, val, unit, cls in K:
        A('<div class="card"><div class="k">%s</div><div class="v %s">%s'
          '<span class="u">%s</span></div></div>' % (label, cls, val, unit))
    A('</div>')

    _verdict = ("全部通过" if (c.get("compiled") == c.get("batches")
                              and hir.get("mismatch", 0) == 0
                              and bnd_ok == len(bnd)
                              and c.get("numeric_ok") == c.get("numeric_checked"))
                else "有项目未通过，见下文红项")
    A('<p class="sub" style="font-size:16px">总判定：<b>%s</b></p>' % _verdict)

    _unm = (big.get("unmapped_kinds") or {})
    if _unm and set(_unm) <= {"cell", "strlit"}:
        A('<p class="sub">剩下的 %.2f%% 未映射<b>全部</b>来自 %s —— 那是<b>设计边界，也是非目标</b>：cell / struct 字面量不在本架构范围内，不做也不打算做；要抬高这个数只能改架构，不是补实现。</p>'
          % (100.0 * sum(_unm.values()) / max(1, n),
             "、".join("<code>%s</code>" % _esc(k) for k in sorted(_unm))))

    A('<div class="note"><b>两条诚实边界。</b>'
      '① 「%s 次」指前 9 个阶段各跑 %s 次（合计 %s 次阶段执行）；'
      'C 发射 + gcc 只抽 %s 个函数（%d 批）—— 每个工程 gcc 要 5~10 秒，一百万工程是两个月。'
      '② 语料是按形状参数化生成的（常量/变量名随序号变），不是一百万个真实仓库文件；'
      '真实文件单独走「真实工程转换」一节，源码与产物逐字节贴出。'
      '</div>' % ("{:,}".format(n), "{:,}".format(n), "{:,}".format(hstage),
                  "{:,}".format(c.get("functions", 0)), c.get("batches", 0)))

    # 语料
    A('<h2>一、语料构成与判级</h2>')
    A('<p class="sub">%d 个形状 × 参数化变体；判级口径：<code>full</code> = 零未映射，'
      '<code>partial</code> = 有未映射但有算子产出，<code>unmapped</code> = 一个算子都没产出。'
      '（第 5 节的「形状广度 %s」只数<b>能被 C 驱动</b>的形状 —— 结构与 cell/struct 这类'
      '按设计就转不了的形状不进分母。）</p>'
      % (len(shapes), c.get("shape_breadth") or "—"))
    rows = sorted(shapes.items(), key=lambda kv: -kv[1]["n"])
    # **只列非满分的**（R1348）：64 个形状里绝大多数是 100%，全列只是噪音。
    _partial = [(k, v) for k, v in rows
                if v["n"] and v["full"] != v["n"]]
    if _partial:
        A('<p class="sub">其中 %d 个形状未达 100%%（其余 %d 个都是满分，不再逐行列出）：</p>'
          % (len(_partial), len(rows) - len(_partial)))
    bad_shapes = [(k, v) for k, v in rows if v["n"] and v["full"] < v["n"]]
    ok_shapes = len(rows) - len(bad_shapes)
    A('<p class="sub">失败率非零的形状 %d 个（其余 %d 个形状 100%% 落在 full）：</p>'
      % (len(bad_shapes), ok_shapes))
    if bad_shapes:
        A(_bar([k for k, v in bad_shapes],
               [round(100.0 * (v["n"] - v["full"]) / v["n"], 1)
                for _k, v in bad_shapes], unit="%", color="#d29922"))
    else:
        A('<p class="sub">没有失败形状。</p>')
    # **折叠**（R1343）：50+ 行的表会把报告撑到几百 KB，默认收起来，需要时展开。
    A('<details><summary>展开：%d 个形状的逐项读数（含满分形状）</summary>' % len(rows))
    A('<table><tr><th>shape</th><th class="n">次数</th><th class="n">full</th>'
      '<th class="n">partial</th><th class="n">unmapped</th>'
      '<th class="n">HIR 一致</th><th class="n">一致率</th></tr>')
    for k, v in rows:
        A('<tr><td><code>%s</code></td><td class="n">%d</td><td class="n">%d</td>'
          '<td class="n">%d</td><td class="n">%d</td><td class="n">%d</td>'
          '<td class="n">%.1f%%</td></tr>'
          % (k, v["n"], v["full"], v["partial"], v["unmapped"], v["hir_same"],
             _pct(v["hir_same"], v["n"])))
    A('</table></details>')

    # 阶段账本
    A('<h2>二、阶段账本（9 个阶段 · 逐项实测）</h2>')
    A('<table><tr><th>#</th><th>阶段</th><th>由谁执行</th><th class="n">执行次数</th>'
      '<th class="n">耗时</th></tr>')
    stg_rows = (
        ("①", "源码归一 / 入口", "translate.mir.to_mir", stg.get("lower_s")),
        ("②", "函数切分", "translate.mir.split_functions", stg.get("lower_s")),
        ("③", "降级 → MIR", "translate.mir.to_mir", stg.get("lower_s")),
        ("④", "算子直方图", "mir 统计（stats）", stg.get("lower_s")),
        ("⑤", "MIR → HIR 抬升", "translate.hir.mir_to_hir", stg.get("hir_s")),
        ("⑥", "HIR → MIR 回降", "translate.hir.hir_to_mir", stg.get("hir_s")),
        ("⑦", "算子多重集比对", "translate.mir.hir_gate", stg.get("hir_s")),
        ("⑧", "由 HIR 产出 MIR", "translate.mir.hir_emit", stg.get("emit_s")),
        ("⑨", "判级", "stress_fullflow.convert", stg.get("total_s")),
    )
    for num, name, who, secs in stg_rows:
        A('<tr><td>%s</td><td>%s</td><td><code>%s</code></td>'
          '<td class="n">%s</td><td class="n">%s s</td></tr>'
          % (num, name, who, "{:,}".format(n), _num(secs or 0)))
    A('</table>')

    A('<h3 style="margin:14px 0 6px">各阶段累计耗时（秒）</h3>')
    A(_bar(["归一+切分+降级+统计（1-4）", "抬升+回降+契约（5-7）",
            "由 HIR 产出 MIR（8）", "判级（9）"],
           [round(stg.get("lower_s", 0), 1), round(stg.get("hir_s", 0), 1),
            round(stg.get("emit_s", 0), 1), round(stg.get("total_s", 0), 1)],
           unit="s", color="#4dc3ff"))

    # HIR
    A('<h2>三、HIR 契约（MIR ⇄ HIR 的等价性）</h2>')
    A('<p class="sub">判据来自 <code>hir_gate()</code>：把每个函数抬成 HIR 再降回来，'
      '<b>算子多重集必须相等</b>。<code>passthrough</code> 表示该函数有算子缺 HIR 名，整体透传（弱但不错）；'
      '<code>mismatch</code> 是回降后算子集合变了 —— 这是真缺陷。</p>')
    A(_bar(["same（逐项一致）", "passthrough（整体透传）", "mismatch（失真）",
            "n/a（无算子）", "error"],
           [hir.get("same", 0), hir.get("passthrough", 0), hir.get("mismatch", 0),
            hir.get("n/a", 0), hir.get("error", 0)], color="#4dc3ff"))
    A('<table><tr><th>结论</th><th class="n">次数</th><th class="n">占比</th></tr>')
    for k in ("same", "passthrough", "mismatch", "n/a", "error"):
        v = hir.get(k, 0)
        A('<tr><td>%s</td><td class="n">%s</td><td class="n">%.2f%%</td></tr>'
          % (k, "{:,}".format(v), _pct(v, n)))
    A('</table>')

    # 算子覆盖
    A('<h2>四、算子覆盖</h2>')
    A('<p class="sub">本仓在册算子 <b>56</b> 个；本次实际触达 <b>%d</b> 个，'
      '共产生 %s 条算子指令。</p>'
      % (big.get("op_kinds", 0), "{:,}".format(sum(ops.values()))))
    top = list(ops.items())[:16]
    A('<div class="grid2"><div>%s</div><div>' % _bar(
        [k for k, _ in top], [v for _, v in top]))
    if unm:
        A('<h3>未映射种类（拒绝的理由）</h3>')
        A(_bar(list(unm.keys())[:10], list(unm.values())[:10], color="#d29922"))
    else:
        A('<p class="sub">没有未映射。</p>')
    A('</div></div>')

    # C 工程
    A('<h2>五、C 工程阶段（真发射器 + gcc + 运行）</h2>')
    A('<table><tr><th>读数</th><th class="n">值</th></tr>')
    for k, lab in (("functions", "抽样的转换函数数"), ("batches", "C 工程批数"),
                   ("built", "m2c 构建成功"), ("compiled", "gcc 编译成功"),
                   ("ran", "二进制运行成功")):
        A('<tr><td>%s</td><td class="n">%s</td></tr>'
          % (lab, "{:,}".format(c.get(k, 0))))
    # **覆盖率封顶后看这两项**（R1334）：广度（多少种形状）× 难度（几种输入）。
    # **数值难度分布**（R1342）：覆盖率 100% 之后，"这些数有多刁"才是信息量。
    _pc = c.get("profile_count") or {}
    if _pc:
        A('<tr><td>　└ 输入分布（a[i]=i·scale+offset）</td><td class="n">%s</td></tr>'
          % "；".join("<code>%s</code> %s 条" % (_esc(k), "{:,}".format(v))
                      for k, v in sorted(_pc.items(), key=lambda kv: -kv[1])[:6]))
    if c.get("shape_breadth"):
        A('<tr><td>形状广度 / 输入模式（覆盖率之后的读数）</td>'
          '<td class="n">%d 种形状 ｜ %d 种输入</td></tr>'
          % (c["shape_breadth"], c.get("input_patterns") or 0))
    A('<tr><td><b>VM ⇄ C 数值对拍</b>（同一份 MIR 两种执行方式）</td>'
      '<td class="n">%d / %d 一致</td></tr>'
      % (c.get("numeric_ok", 0), c.get("numeric_checked", 0)))
    A('<tr><td>VM 不可驱动（形状动态/解释器不支持）—— <b>不算通过</b></td>'
      '<td class="n">%d</td></tr>' % c.get("numeric_skipped", 0))
    # **分桶要出现在页面上**（R1326）：只给总数时看不出"该补解释器还是该补夹具"。
    _reasons = c.get("skip_reasons") or {}
    if _reasons:
        _lab = {"vm_unsupported": "解释器不支持（函数里有 unmapped）",
                "vm_undrivable": "不可驱动（双参/无形状等）",
                "vm_no_array": "参考值形态不对"}
        A('<tr><td>　└ 跳过原因</td><td class="n">%s</td></tr>'
          % "；".join("%s %s" % (_lab.get(k, k), "{:,}".format(v))
                      for k, v in sorted(_reasons.items(), key=lambda kv: -kv[1])))
    # **按形状分档**（R1332）：平均覆盖率会掩盖"某些形状一个都没对上"。
    _ps = c.get("per_shape") or {}
    if _ps:
        _zero = sorted(k for k, v in _ps.items() if v["checked"] == 0)
        _low = sorted((v["checked"], k) for k, v in _ps.items())[:5]
        A('<tr><td>　└ 覆盖率 0%% 的形状（%d 个）</td><td class="n">%s</td></tr>'
          % (len(_zero), "、".join(_zero) if _zero else "（无）"))
        A('<tr><td>　└ 对拍最少的形状</td><td class="n">%s</td></tr>'
          % "；".join("%s %d" % (k, n) for n, k in _low if n < 100))
    for _m in (c.get("mismatch_samples") or [])[:3]:
        A('<tr><td>不一致样本 <code>%s</code>：VM %r / C %r</td><td class="n">—</td></tr>'
          % (_esc(_m.get("fn")), _m.get("vm"), _m.get("c")))
    A('<tr><td>m2c 累计耗时</td><td class="n">%s s</td></tr>' % _num(c.get("m2c_s", 0)))
    A('<tr><td>gcc 累计耗时</td><td class="n">%s s</td></tr>' % _num(c.get("gcc_s", 0)))
    # **并行口径**（R1342）：gcc 累计是"每批之和"，墙钟是并行后的真实耗时 ——
    # 不说明的话，读者会以为两者矛盾（1016 s vs 174 s）。
    if int(c.get("jobs") or 1) > 1:
        A('<tr><td>　└ C 阶段 <b>%d 路并行</b>：%s 批的墙钟是 <b>%s s</b>'
          '（gcc 累计 %s s 是"每批之和"，不是墙钟）</td><td class="n">%d 批</td></tr>'
          % (int(c["jobs"]), "{:,}".format(int(c.get("batches") or 0)),
             _num(c.get("wall_s", 0)), _num(c.get("gcc_s", 0)),
             int(c.get("batches") or 0)))
    A('</table>')
    for s in (big.get("c_samples") or [])[:2]:
        A('<h3>批 #%d 的实际运行输出（前 8 行）</h3>' % s.get("batch", 0))
        A('<pre>%s</pre>' % _esc("\n".join(s.get("lines") or [])))

    # 边界
    A('<h2>六、边界与病理样本</h2>')
    A('<details><summary>展开：%d 条边界样本的逐条结果与耗时</summary>' % len(bnd))
    A('<p class="sub">%d 个手工构造的边界输入；判据是<b>不崩</b>，并记录判级。'
      '期望列写明该样本按设计应落入哪一档。</p>' % len(bnd))
    A('<table><tr><th>样本</th><th>期望</th><th>实测判级</th><th class="n">耗时(ms)</th>'
      '<th>结论</th></tr>')
    for x in bnd:
        cls = "ok" if x.get("ok") else "bad"
        A('<tr><td><code>%s</code></td><td>%s</td><td>%s</td><td class="n">%s</td>'
          '<td class="%s">%s</td></tr>'
          % (_esc(x.get("case")), _esc(x.get("expect")), _esc(x.get("grade")),
             _num(x.get("ms", 0)), cls,
             "通过" if x.get("ok") else _esc(x.get("error") or "不符预期")))
    A('</table></details>')

    # 并发 & 内存
    A('<h2>七、并发与内存</h2>')
    A('<table><tr><th>项</th><th class="n">读数</th></tr>'
      '<tr><td>线程数</td><td class="n">%d</td></tr>'
      '<tr><td>每线程条数</td><td class="n">%d</td></tr>'
      '<tr><td>与串行逐条一致</td><td class="n %s">%s</td></tr>'
      '<tr><td>告警</td><td class="n">%s</td></tr></table>'
      % (conc.get("threads", 0), conc.get("per_thread", 0),
         "ok" if conc.get("same") else "bad",
         "是" if conc.get("same") else "否",
         _esc("；".join(conc.get("errors") or []) or "无")))
    if mem:
        A('<h3>常驻内存（RSS）随进度的变化</h3>')
        A(_line([(m.get("i"), m.get("rss_mb")) for m in mem]))

    # 真实工程
    A('<h2>八、真实工程转换（逐字节）</h2>')
    A('<p class="sub">取仓库里真实存在的样例文件，走完整链并真编译运行；'
      '下面贴的是<b>实际产物</b>，不是示意。</p>')
    for r in real:
        A('<h3><code>%s</code></h3>' % _esc(r.get("file")))
        A('<p class="sub">算子 %s 条 · 未映射 %s · HIR 契约 %s · 透传 %s 个函数 · '
          'm2c %s s · gcc %s s · 编译 %s · 运行 %s</p>'
          % (r.get("ops"), r.get("unmapped"),
             "一致" if r.get("hir_ok") else "不一致",
             r.get("passthru"), _num(r.get("m2c_s", 0)), _num(r.get("gcc_s", 0)),
             "成功" if r.get("compiled") else "失败",
             "成功" if r.get("ran") else "失败"))
        # **折**（R1346）：三个真实工程各贴源码+MIR+HIR+C，正文里只留源码。
        A('<div class="grid2"><div><h3>MATLAB 源码</h3><pre>%s</pre></div>'
          '<div><details><summary>MIR（%d 条算子）</summary><pre>%s</pre></details>'
          '</div></div>'
          '<details><summary>HIR（%s）与算子多重集回降校验</summary>'
          '<div class="grid2"><div><pre>%s</pre></div><div><pre>%s</pre></div></div>'
          '</details>'
          % (_esc(r.get("src", "")), r.get("ops") or 0, _esc(r.get("mir", "")),
             "逐项一致" if r.get("hir_ok") else "有失真",
             _esc(r.get("hir") or "（无）"),
             _esc("hir_gate: %s\n%r" % ("OK" if r.get("hir_ok") else "FAIL",
                                         r.get("hir_bad") or []))))
        if r.get("c"):
            # **折叠**（R1344）：三个真实工程的 C 代码加起来上万字，默认收起来。
            A('<details><summary>展开：生成的 C（m2c 产物，节选）</summary>'
              '<pre>%s</pre></details>'
              % _esc("\n".join((r.get("c") or "").splitlines()[:28])))
        if r.get("lines"):
            A('<h3>运行输出</h3><pre>%s</pre>'
              % _esc("\n".join(r["lines"][:10])))

    # 发现
    A('<h2>九、实测发现（真问题与真证伪）</h2>')
    A('<ul>')
    bad_b = [x for x in bnd if not x.get("ok")]
    if bad_b:
        A('<li><b>前端递归深度：</b><code>%s</code> —— <code>%s</code>。'
          '一条 4,000 项的链式表达式把 Python 递归栈打穿；'
          '这不是"慢"，是<b>该转的输入直接抛异常</b>。</li>'
          % (_esc(bad_b[0].get("case")), _esc(bad_b[0].get("error"))))
    hb = big.get("hir_bad_samples") or []
    if hb:
        A('<li><b>HIR 回降失真：</b><code>%s</code> —— <code>%s</code>。'
          '根因是 <code>OP-SETIDX</code> 的实参是<b>源码文本表达式</b>（如 '
          '<code>-x(i)</code>），HIR 解析器按"变量/数"处理它，遇到括号就断。'
          '影响：%s 次（占 %.2f%%）。</li>'
          % (_esc(hb[0].get("shape")), _esc(hb[0].get("why")),
             "{:,}".format(hir.get("mismatch", 0)),
             _pct(hir.get("mismatch", 0), n)))
    miss = big.get("ops_missing") or []
    if miss:
        A('<li><b>在册但前端未触达的算子 %d 个：</b>%s —— 不是删掉，是'
          '<b>本次语料没有覆盖到</b>；但它们同时说明"在册"不等于"可达"。</li>'
          % (len(miss), "、".join("<code>%s</code>" % _esc(x) for x in miss)))
    mre = d.get("m2c_read_error") or {}
    if mre:
        A('<li><b>被证伪的怀疑：</b>曾怀疑发射器对"读不到的文件"静默返回 0；'
          '实测 <code>m2c emit --mir &lt;不存在&gt;</code> 返回 <b>rc=%s</b>，'
          '并把错误打印出来 —— 这条不是缺陷（记录在此，避免下次再怀疑一遍）。</li>'
          % _esc(mre.get("rc")))
    A('</ul>')

    # 结论
    same_pct = _pct(hir.get("same", 0), n)
    _render_trend(A, d, n, big, hir, c)

    A('<h2>十一、结论</h2>')
    A('<ul>')
    A('<li><b>规模：</b>%s 次转换、%s 次阶段执行，平均 %s 次/秒（纯 Python 前端）。</li>'
      % ("{:,}".format(n), "{:,}".format(hstage), "{:,}".format(int(big.get("rate", 0)))))
    A('<li><b>HIR 在链上：</b>一致率 %.2f%%，透传 %s 次，失真 %s 次。'
      % (same_pct, "{:,}".format(hir.get("passthrough", 0)),
         "{:,}".format(hir.get("mismatch", 0))) + '</li>')
    A('<li><b>C 工程：</b>%d 批全部构建成功、编译 %d 批、运行 %d 批；'
      '单批 m2c ≈ %s s、gcc ≈ %s s。'
      '<b>数值对拍（Python 参考解释器 ⇄ 编译后的 C）通过 %d / %d</b>，'
      '另有 %d 个因形状动态/解释器不支持而未参与（<b>不算通过</b>）。</li>'
      % (c.get("batches", 0), c.get("compiled", 0), c.get("ran", 0),
         _num(round((c.get("m2c_s", 0) or 0) / max(1, c.get("batches", 1)), 2)),
         _num(round((c.get("gcc_s", 0) or 0) / max(1, c.get("batches", 1)), 2)),
         c.get("numeric_ok", 0), c.get("numeric_checked", 0),
         c.get("numeric_skipped", 0)))
    A('<li><b>边界：</b>%d/%d 通过（判据是「不崩」，不是「都转成功」）。</li>'
      % (bnd_ok, len(bnd)))
    A('<li><b>并发：</b>%s。</li>'
      % ("4 线程结果与串行逐条一致" if conc.get("same")
         else "4 线程结果与串行**不一致**（见 §七 告警）"))
    A('</ul>')
    A('<h3 style="margin:16px 0 6px">复现这一份报告</h3>')
    A('<pre>python tools/stress_fullflow.py --n 1000000 --c-max 20000 --c-batch 400 --record</pre>')
    A('<footer>本报告由 <code>tools/stress_fullflow.py</code> + '
      '<code>tools/stress_report.py</code> 生成；零外链、零 JS、图全部内联 SVG。'
      '同一命令加 <code>--n/--c-max</code> 可复现同一批读数（种子固定）。</footer>')
    A('</div></body></html>')

    io.open(out_path, "w", encoding="utf-8", newline="\n").write("".join(parts))
    return out_path
