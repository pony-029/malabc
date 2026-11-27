# -*- coding: utf-8 -*-
"""控制台加「历次压测」折线（读 status-history.jsonl 的 stress_hir_pct）。"""
import io
import os

P = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                 "tools", "dashboard.py")
s = io.open(P, encoding="utf-8", newline="").read().replace("\r\n", "\n")

# ① load 带历史
old = '''    return {
        "ts": time.strftime("%Y-%m-%d %H:%M:%S"),'''
new = '''    hist = []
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
        "history": hist[-30:],'''
assert s.count(old) == 1
s = s.replace(old, new)

# ② 折线助手
old = '''def _bar(v, vmax, color, width=260):'''
new = '''def _line(points, width=520, height=130, lo=0.0, hi=100.0):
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


def _bar(v, vmax, color, width=260):'''
assert s.count(old) == 1
s = s.replace(old, new)

# ③ 压测一节加折线
old = '''    A.append('<p class="links">详细报告：<a href="fullflow-stress.html">'''
new = '''    hist = d.get("history") or []
    if len(hist) >= 2:
        A.append('<h3>历次压测的 HIR 一致率（status-history.jsonl）</h3>')
        A.append(_line([(h.get("ts", ""), float(h["stress_hir_pct"]))
                        for h in hist]))
        A.append('<p class="sub">点数 %d：从 %s%% 到 %s%%。</p>'
                 % (len(hist), hist[0].get("stress_hir_pct"),
                    hist[-1].get("stress_hir_pct")))
    A.append('<p class="links">详细报告：<a href="fullflow-stress.html">'''
assert s.count(old) == 1
s = s.replace(old, new)

io.open(P, "w", encoding="utf-8", newline="").write(s.replace("\n", "\r\n"))
print("patched dashboard.py (history line)")
