# -*- coding: utf-8 -*-
"""web_parity.py —— **两个控制台必须说同一件事**。

`flow/dashboard.html`（静态页）与 `web/`（React，经 `/api/state`）是两套渲染，
数据同源（`flow/*.json`）。同源不等于同话 —— 一旦有人只在一边加读数，
两边就开始各说各话。这里逐项比对**六个读数**，不一致就红。

判据是**归一化后逐字**：百分比统一到一位小数，整数统一带千分位。
（原始精度不同不算错：`96.92` 与 `96.9%` 是同一个数。）

用法：
    python tools/web_parity.py            # 0=两页一致 1=有分歧
    python tools/web_parity.py --selftest
"""
import argparse
import io
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "scripts"))

DASH = os.path.join(ROOT, "flow", "dashboard.html")
SELFTEST = True


def _dashboard_text():
    if not os.path.isfile(DASH):
        return ""
    return io.open(DASH, encoding="utf-8", errors="replace").read()


def _fresh_dashboard():
    """现渲染一份控制台（不落盘）—— 用来判「渲染口径」是否一致。

    为什么不直接读 `flow/dashboard.html`：那个文件**会随 ANE/完成度变化而过期**，
    而 AN7（本条判据的宿主）本身就依赖它 ⇒ 读文件会形成"判据依赖自己的输出"的环。
    现渲染把「渲染漂移」与「文件陈旧」分开：前者归这里，后者归每轮收尾的重建。
    """
    import dashboard as D
    import tempfile

    p = os.path.join(tempfile.mkdtemp(prefix="dash_parity_"), "d.html")
    try:
        return io.open(D.write(D.load(), p), encoding="utf-8",
                       errors="replace").read()
    finally:
        import shutil
        shutil.rmtree(os.path.dirname(p), ignore_errors=True)


def checks(html=None, fresh=False):
    """返回 [(label, api_value, present_in_html, hint)]。"""
    if fresh and html is None:
        html = _fresh_dashboard()
    html = _dashboard_text() if html is None else html
    errors = []
    try:
        import dash_api as API
        st = API.state()
    except Exception as exc:                    # noqa: BLE001
        return [("dash_api.state()", "—", False,
                 "数据源不可用：%s: %s" % (type(exc).__name__, exc))]
    r = st.get("readouts") or {}
    rows = []

    def add(label, api_val, probe, hint):
        ok = bool(html) and (probe in html)
        rows.append((label, api_val, ok, hint if not ok else ""))
        if not ok:
            errors.append("%s：API=%r，但页面里找不到（%s）" % (label, api_val, hint))

    add("门禁", r.get("gates"), str(r.get("gates")), "页面应有 `48/48` 这样的分数")
    add("ANE", r.get("ane"), str(r.get("ane")), "页面应有 `7/7` 这样的分数")
    add("转换次数", r.get("conversions"),
        "{:,}".format(int(r.get("conversions") or 0)), "页面应带千分位")
    add("HIR 一致率", r.get("hir_pct"),
        "%.1f%%" % float(r.get("hir_pct") or 0), "页面按一位小数渲染")
    add("C 工程", r.get("compiled"), str(r.get("compiled")), "页面应有 `50/50`")
    add("完成度（done）", r.get("done_areas"),
        "done %s" % str(r.get("done_areas", "")).split("/")[0],
        "页面应有 `done N`")
    # 三个数必须同时对上（只比 done 会漏掉 partial/gap 的漂移）
    add("完成度（partial）", r.get("partial_areas"),
        "partial %s" % r.get("partial_areas"), "页面应有 `partial N`")
    add("完成度（gap）", r.get("gap_areas"),
        "gap %s" % r.get("gap_areas"), "页面应有 `gap N`")
    return rows


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest:
        return _selftest()
    rows = checks()
    bad = [r for r in rows if not r[2]]
    for label, val, ok, hint in rows:
        print("  %-10s %-12s %s%s"
              % (label, val, "一致" if ok else "不一致",
                 "" if ok else "  ← " + hint))
    print("web_parity: %s（%d/%d 项一致）"
          % ("OK" if not bad else "有 %d 项分歧" % len(bad),
             len(rows) - len(bad), len(rows)))
    return 0 if not bad else 1


def _selftest():
    """两向：真页面要一致；**故意改一个数**必须判分歧。"""
    bad = good = 0
    rows = checks()
    if rows and all(r[2] for r in rows):
        good += 1
    else:
        bad += 1
        print("  [selftest] 真页面就有分歧：%r"
              % [(r[0], r[1], r[3]) for r in rows if not r[2]])
    # 反向验：把**当前那个门禁读数**改坏 ⇒ 必须报分歧。
    # ⚠ 不许写死 "48/48"（R1319 实测：门一红，页面就变成 46/48，自证自己先红）。
    html = _dashboard_text()
    gates_val = ""
    for label, val, ok, hint in rows:
        if label == "门禁":
            gates_val = str(val)
    if gates_val and gates_val in html:
        broken = html.replace(gates_val, "0/0", 1)
        rows2 = checks(broken)
        hit = [r for r in rows2 if r[0] == "门禁"]
        if hit and not hit[0][2]:
            good += 1
        else:
            bad += 1
            print("  [selftest] 改坏读数没有判分歧")
    else:
        bad += 1
        print("  [selftest] 页面里找不到门禁读数 %r，无法做反向验" % gates_val)
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
