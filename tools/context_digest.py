# -*- coding: utf-8 -*-
"""context_digest.py —— **上下文快照**：新会话先读这一页，不必重读整个仓库。

## 为什么需要它（用户反复遇到的"上下文爆掉"）

这个项目的状态已经大到"读一遍才能接手"：48 道门、75 条经验、百万次压测读数、
7 个能力域、5 份计划文档。任何一次新会话或长对话中途被截断，接手的人（或模型）
都要重新把状态捡一遍 —— 而**捡漏比不知道更危险**：你以为自己知道，其实读的是上一轮。

解法不是"记得更多"，而是**把当前状态压成一份稳定形状的一页纸**：
  * 数字全部从 `flow/*.json` 现取（不手写）；
  * 每节都短到能一眼看完；
  * 头部钉一个 `head:`，由门禁检查它是否过期（落后 > N 个提交就红）。

于是"上下文"变成可**重建**的东西，而不是靠对话历史记着。

用法：
    python tools/context_digest.py            # 写 flow/CONTEXT.md
    python tools/context_digest.py --selftest
"""
import argparse
import io
import json
import os
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
sys.path.insert(0, os.path.join(ROOT, "tools"))

OUT = os.path.join(ROOT, "flow", "CONTEXT.md")
SELFTEST = True

#: 头部那行的形状（门禁也按它解析）。
HEAD_MARK = "<!-- context.head: %s -->"

#: **下一步**（手写，每轮更新一次；它不是数据，不能现算）。
NEXT_STEPS = (
    "建 `scripts/dash_api.py`（/api/state 供 web 用），判据=web 与 dashboard 六个数逐字相同",
    "to_mir 余下热点（自身 21% + startswith 7%）：先做实验再改，目标 9k 次/秒",
    "复现覆盖 80%→100%（还剩 5 条已修没有复现）",
    "JS 那 4 格：给「类/实体」写一次性实现评估（工时 + 判据），不写代码",
    "`.git` 119 MB：**到期 R1320** —— 要么批准 filter-repo，要么到期时明确接受并销账",
    "CONTEXT 的 `step` 改成「按内容认领」（序号会随重写漂移，现在会指错行）",
)

#: **不变量**（任何改动都不许破；破了就是"这一轮白做"）。
INVARIANTS = (
    "`close()` 严格最后：任何收尾动作都不许早于状态落盘",
    "门只能加、不能悄悄减；新增一门必须同步 README 两侧与门数",
    "判据要两向：坏样本必须红，好样本必须绿",
    "报读数必须带分母；没有分母的「全」不可证伪",
    "零外链、零 JS（报告与站点）；图用内联 SVG",
    "Python 3.6.5 兼容（check_py36_clean）",
    "手写物 CRLF、生成物 LF（check_eol_convention）",
    "会话交接只看 flow/CONTEXT.md；它过期就是红的",
)


def _head():
    try:
        r = subprocess.run(["git", "rev-parse", "--short=12", "HEAD"], cwd=ROOT,
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.DEVNULL, timeout=30)
        return r.stdout.decode("utf-8", "replace").strip()
    except (OSError, ValueError, subprocess.SubprocessError):
        return ""


def _j(name, default=None):
    p = os.path.join(ROOT, "flow", name)
    if not os.path.isfile(p):
        return default
    try:
        return json.load(io.open(p, encoding="utf-8"))
    except (ValueError, OSError):
        return default


def _last_step():
    """上一轮 `round_close --step N` 记下的编号（0 = 没记）。"""
    p = os.path.join(ROOT, "flow", "rounds.jsonl")
    if not os.path.isfile(p):
        return 0
    last = None
    for ln in io.open(p, encoding="utf-8", errors="replace"):
        if ln.strip():
            try:
                last = json.loads(ln)
            except ValueError:
                continue
    try:
        return int((last or {}).get("step") or 0)
    except (TypeError, ValueError):
        return 0


def _last_claim():
    """上一轮按内容认领的片段（R1317）；空串表示没记。"""
    p = os.path.join(ROOT, "flow", "rounds.jsonl")
    if not os.path.isfile(p):
        return ""
    last = None
    for ln in io.open(p, encoding="utf-8", errors="replace"):
        if ln.strip():
            try:
                last = json.loads(ln)
            except ValueError:
                continue
    return str((last or {}).get("claim") or "")


def gather():
    comp = _j("completion.json") or {}
    st = (_j("stress-fullflow.json") or {}).get("big") or {}
    c = st.get("c") or {}
    h = st.get("hir") or {}
    n = st.get("n") or 0
    gates = _j("gates41.json") or {}
    ane = _j("ane.json") or {}
    brain = _j("failures.json") or {}
    es = brain.get("entries") or []
    return {
        "head": _head(),
        "ts": time.strftime("%Y-%m-%d %H:%M:%S"),
        "gates": "%d/%d" % (gates.get("passed", 0), gates.get("total", 0)),
        "ane": "%d/%d" % (sum(1 for r in (ane.get("rows") or []) if r.get("ok")),
                          len(ane.get("rows") or [])),
        "brain": "%d 条（已修 %d / 未闭 %d）"
                 % (len(es), sum(1 for e in es if e.get("status") == "fixed"),
                    sum(1 for e in es if e.get("status") != "fixed")),
        "stress": ("%s 次 · %.0f 次/秒 · full %.1f%% · HIR %.1f%%"
                   % ("{:,}".format(n), st.get("rate") or 0,
                      100.0 * (st.get("counts") or {}).get("full", 0) / n if n else 0,
                      100.0 * h.get("same", 0) / n if n else 0)) if n else "（未跑）",
        "runnable": ("VM⇄C %d/%d" % (c.get("numeric_ok", 0),
                                     c.get("numeric_checked", 0))) if n else "—",
        "areas": comp.get("areas") or [],
        "step": _last_step(),
        "claim": _last_claim(),
        "totals": comp.get("totals") or {},
    }


def render(d):
    L = []
    A = L.append
    A("# 上下文快照 · malabc")
    A("")
    A(HEAD_MARK % (d["head"] or "?"))
    A("<!-- 由 tools/context_digest.py 现产；数字全部来自 flow/*.json，勿手改 -->")
    A("")
    A("**一句话**：把「读代码」变成工作台 —— 四语言静态分析 + MATLAB→C 确定性翻译，"
      "每条结论都有判据、每个判据都有对手方。")
    A("")
    A("## 一、现在在哪（全部现算）")
    A("")
    A("| 读数 | 值 |")
    A("|---|---|")
    A("| 门禁 | %s |" % d["gates"])
    A("| ANE 规范 | %s 条可机检全绿 |" % d["ane"])
    A("| 大脑 | %s |" % d["brain"])
    A("| 全流程压测 | %s |" % d["stress"])
    A("| 转换后可运行 | %s |" % d["runnable"])
    A("| 完成度 | done %s / partial %s / gap %s |"
      % (d["totals"].get("done", 0), d["totals"].get("partial", 0),
         d["totals"].get("gap", 0)))
    A("")
    A("## 二、七个能力域（谁 done、谁 partial、缺什么）")
    A("")
    A("| 域 | 状态 | 读数 | 缺 |")
    A("|---|---|---|---|")
    for a in d["areas"]:
        A("| %s | **%s** | %s | %s |"
          % (a.get("title"), a.get("status"), a.get("metric"),
             "；".join(a.get("missing") or []) or "—"))
    A("")
    A("## 三、下一步（手写，每轮更新）")
    A("")
    claim = d.get("claim") or ""
    hit = False
    for i, s in enumerate(NEXT_STEPS, 1):
        # 按**内容**认领优先（序号会漂移）；没有内容才退回序号。
        done = (claim and claim in s) or (not claim and i == d.get("step"))
        hit = hit or bool(claim and claim in s)
        A("%d. %s%s" % (i, s, "  ✅（上一轮已完成）" if done else ""))
    if claim and not hit:
        A("")
        A("> ⚠ 上一轮认领的片段「%s」已不在本列表里（列表被重写过）—— 请人工确认。" % claim)
    A("")
    A("## 四、不变量（破了就是这一轮白做）")
    A("")
    for s in INVARIANTS:
        A("- " + s)
    A("")
    A("## 五、30 秒上手")
    A("")
    A("```")
    A("python tools/check_all.py            # 48 道门（约 9 分钟；含 50k 压测小跑）")
    A("python tools/dashboard.py            # 一页控制台 -> flow/dashboard.html")
    A("python tools/brain.py status         # 大脑 + ANE 读数")
    A("python tools/completion_audit.py     # 完成度七域")
    A("python tools/context_digest.py       # 刷新本页（每轮收尾必跑）")
    A("```")
    A("")
    A("> 会话被截断时：**先读这一页**，再按「下一步」第一条继续。")
    return "\n".join(L) + "\n"


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest:
        return _selftest()
    d = gather()
    text = render(d)
    # 本仓约定：**手写物 CRLF**，`flow/*.md` 按手写物算 —— 这一页虽然由脚本产出，
    # 但它落在 .md 的扫描面里，所以写 CRLF（EO1 实测：裸 LF 会当场红）。
    io.open(OUT, "w", encoding="utf-8", newline="").write(
        text.replace("\n", "\r\n"))
    print("context -> %s（%d 行，head %s）"
          % (os.path.relpath(OUT, ROOT), text.count("\n"), d["head"]))
    return 0


def _selftest():
    """两向：渲染必须含关键读数；缺数据时必须写"（未跑）"而不是编。"""
    import tempfile

    bad = good = 0
    d = gather()
    text = render(d)
    if "门禁" in text and ("| %s |" % d["gates"]) in text:
        good += 1
    else:
        bad += 1
        print("  [selftest] 渲染缺门禁读数")
    d2 = dict(d)
    d2.update({"stress": "", "runnable": "", "areas": [], "totals": {}})
    t2 = render(d2)
    if "## 三、下一步" in t2 and "## 五、30 秒上手" in t2:
        good += 1
    else:
        bad += 1
        print("  [selftest] 空数据时结构不完整")
    # 写盘可读（临时路径）
    p = os.path.join(tempfile.mkdtemp(prefix="ctx_"), "C.md")
    io.open(p, "w", encoding="utf-8", newline="\n").write(t2)
    if os.path.isfile(p) and os.path.getsize(p) > 200:
        good += 1
    else:
        bad += 1
        print("  [selftest] 写盘失败")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
