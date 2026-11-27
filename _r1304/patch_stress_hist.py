# -*- coding: utf-8 -*-
"""R1305：压测读数进状态历史（第三条曲线）——否则「产品变强没有」看不出来。"""
import io
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
P = os.path.join(ROOT, "tools", "project_status.py")
s = io.open(P, encoding="utf-8", newline="").read().replace("\r\n", "\n")

# ① 读数函数（插在 plan() 之前）
old = "def plan():\n"
new = '''#: 最近一次全流程压测的原始读数（由 `tools/stress_fullflow.py` 写出）。
STRESS_FILE = os.path.join(ROOT, "flow", "stress-fullflow.json")


def stress():
    """压测读数的**归一化视图**；缺文件返回 None（「没量过」≠「量了是 0」）。"""
    if not os.path.isfile(STRESS_FILE):
        return None
    try:
        d = json.load(io.open(STRESS_FILE, encoding="utf-8"))
    except (ValueError, OSError):
        return None
    b = d.get("big") or {}
    c = b.get("c") or {}
    h = b.get("hir") or {}
    n = b.get("n") or 0
    bnd = d.get("boundary") or []
    return {"n": n, "rate": b.get("rate"),
            "hir_same": h.get("same"),
            "hir_pct": (round(100.0 * h.get("same", 0) / n, 2) if n else None),
            "num_ok": c.get("numeric_ok"), "num_checked": c.get("numeric_checked"),
            "bnd_ok": sum(1 for x in bnd if x.get("ok")),
            "bnd_total": len(bnd),
            "ts": d.get("ts", "")}


def plan():
'''
assert s.count(old) == 1
s = s.replace(old, new)

# ② build 带上
old = '            "scale": scale(), "roadmap": plan(),\n            "northstar": northstar()}'
new = '            "scale": scale(), "roadmap": plan(),\n            "northstar": northstar(), "stress": stress()}'
assert s.count(old) == 1
s = s.replace(old, new)

# ③ 快照带上（第三条曲线）
old = ('        "product_gap": (st.get("roadmap") or {}).get("product_gap_commits"),\n'
       '    }')
new = ('        "product_gap": (st.get("roadmap") or {}).get("product_gap_commits"),\n'
       '        # **压测读数进历史**（R1305）：`xlate_identical` 只覆盖 168 条合成样例，\n'
       '        # 而「百万次全流程里 HIR 一致率 / 复现通过数」才是产品强弱的另一面。\n'
       '        "stress_n": (st.get("stress") or {}).get("n"),\n'
       '        "stress_hir_pct": (st.get("stress") or {}).get("hir_pct"),\n'
       '        "stress_num_ok": (st.get("stress") or {}).get("num_ok"),\n'
       '        "stress_bnd_ok": (st.get("stress") or {}).get("bnd_ok"),\n'
       '        "stress_bnd_total": (st.get("stress") or {}).get("bnd_total"),\n'
       '    }')
assert s.count(old) == 1
s = s.replace(old, new)

io.open(P, "w", encoding="utf-8", newline="").write(s.replace("\n", "\r\n"))
print("patched project_status.py (stress readings)")
