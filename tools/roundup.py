# -*- coding: utf-8 -*-
"""roundup.py —— **收尾一条命令**：把四支现产串起来，漏一支就红。

## 为什么需要它

上一轮的收尾是这样：`completion_audit` → `context_digest` → `dashboard` → `web_parity`，
四支**有依赖顺序**（先算完成度，才能渲染页面，才能比两页）。靠人记顺序，
就一定会漏 —— 而漏了不会立刻红：页面还在，只是数字旧了一轮。

这里把它固化成一条命令：**按顺序跑，任一失败即停，最后打印六个数**。

用法：
    python tools/roundup.py            # 0=四支全过 1=有一支失败
    python tools/roundup.py --selftest

判据（与 CI 同一口径）：四支各自的退出码 + 最后两页六个数一致。
"""
import argparse
import io
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SELFTEST = True

#: 顺序有依赖：完成度 → 上下文 → 控制台 → 两页比对。
STEPS = (
    ("completion_audit.py", "完成度七域 → flow/completion.json", ()),
    # **双样例演示**（R1324）：单样例通过不算数 —— 上一轮就是"这个好了、那个崩了"。
    # 两个都必须 clean，否则收尾当场停在这。
    ("demo_chain.py", "多样例验证（relu/col2sum/moving_avg 一个二进制）", ("--multi",)),
    ("demo_chain.py", "演示页（relu）", ("--sample", "relu")),
    ("context_digest.py", "上下文快照 → flow/CONTEXT.md", ()),
    ("dashboard.py", "控制台 → flow/dashboard.html", ()),
    ("vm_gap.py", "参考解释器算子覆盖（缺哪几个）", ()),
    ("web_parity.py", "两页六个数比对", ()),
)


def run_steps(python_exe=None, quiet=True):
    """按顺序跑；返回 [(name, rc, tail)]。"""
    py = python_exe or sys.executable
    out = []
    for name, label, extra in STEPS:
        p = os.path.join(ROOT, "tools", name)
        if not os.path.isfile(p):
            out.append((name, 2, "缺 tools/%s" % name))
            break
        try:
            r = subprocess.run([py, p] + list(extra), cwd=ROOT,
                               stdin=subprocess.DEVNULL,
                               stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                               timeout=600)
        except (OSError, ValueError, subprocess.SubprocessError) as exc:
            out.append((name, 3, "%s: %s" % (type(exc).__name__, exc)))
            break
        tail = (r.stdout or b"").decode("utf-8", "replace").strip().splitlines()
        out.append((name, r.returncode, tail[-1] if tail else ""))
        if r.returncode != 0:
            break
    return out


def readouts():
    """六个数（与 dashboard / API 同源），收尾时打一行。"""
    def j(n):
        p = os.path.join(ROOT, "flow", n)
        if not os.path.isfile(p):
            return {}
        try:
            return json.load(io.open(p, encoding="utf-8"))
        except (ValueError, OSError):
            return {}
    g = j("gates41.json")
    a = j("ane.json")
    c = j("completion.json")
    s = (j("stress-fullflow.json") or {}).get("big") or {}
    n = s.get("n") or 0
    hir = (s.get("hir") or {}).get("same", 0)
    rows = a.get("rows") or []
    return {
        "门禁": "%s/%s" % (g.get("passed", 0), g.get("total", 0)),
        "ANE": "%d/%d" % (sum(1 for r in rows if r.get("ok")), len(rows)),
        "转换": "{:,}".format(n),
        "HIR": "%.2f%%" % (100.0 * hir / n if n else 0),
        "完成度": "done %d / partial %d / gap %d"
                  % (c.get("totals", {}).get("done", 0),
                     c.get("totals", {}).get("partial", 0),
                     c.get("totals", {}).get("gap", 0)),
    }


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest:
        return _selftest()
    rows = run_steps()
    for name, rc, tail in rows:
        print("  %-22s %s%s" % (name, "OK" if rc == 0 else "FAIL",
                                "" if rc == 0 else "  ← " + tail))
    bad = [r for r in rows if r[1] != 0]
    r = readouts()
    print("roundup: " + " ｜ ".join("%s %s" % (k, v) for k, v in r.items()))
    if bad:
        print("roundup: %d/%d 支失败（已停）" % (len(bad), len(rows)))
        return 1
    print("roundup: OK（%d 支全过，两页一致）" % len(rows))
    return 0


def _selftest():
    """两向：真跑必须全过；**故意让一支失败**必须停在那支。"""
    bad = good = 0
    rows = run_steps()
    if rows and all(r[1] == 0 for r in rows) and len(rows) == len(STEPS):
        good += 1
    else:
        bad += 1
        print("  [selftest] 收尾支没有全过：%r" % [(r[0], r[1]) for r in rows])
    # 用假 python 让第一支起不来 ⇒ 必须只跑 0 支并返回非零
    rows2 = run_steps(python_exe=os.path.join(ROOT, "no_such_python.exe"))
    if rows2 and rows2[0][1] != 0 and len(rows2) == 1:
        good += 1
    else:
        bad += 1
        print("  [selftest] 起不来时没有立刻停：%r" % (rows2,))
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
