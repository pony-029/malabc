# -*- coding: utf-8 -*-
"""**项目大脑**：把"失败登记表"从静态笔记变成会干预流程的机制。

    python tools/brain.py advise "要给报告加一个新字段"     # 动手前先问
    python tools/brain.py record --title "..." --symptom "..." \\
        --root-cause "..." --rule "..." --witness tools/xxx.py
    python tools/brain.py similar "字符串拼接"   # 同类语句（带 file:line，可核对）
    python tools/brain.py report                            # 出 flow/brain.html
    python tools/brain.py status                            # 一行健康度

## 三种角色，缺一不可

| 阶段 | 做什么 | 没有它会怎样 |
|---|---|---|
| **动手前** `advise` | 按任务描述检索历史上同类的坑，返回「规则 + 见证」 | 同样的错换个场景再犯一次 |
| **处置后** `record` | 追加一条（自动校验 witness 存在） | 教训留在对话里，下一个人看不到 |
| **回顾时** `report` | 统计 + 聚类 + 生成"下一步建议" | 只有明细没有方向 |

## `advise` 的检索为什么是词袋而不是模型

不需要语义理解 —— 因为**错误的描述本身就很具体**（"列全 0"、"witness 不存在"、
"README 没提"）。词袋 + 权重足够把相关条目排到前面，而且**可复现、可解释**
（能说出"因为命中了 字段/中断 这几个词"——由 `_match_words()` 现算，CLI 逐条打印）。

接 LLM 时替换 `_score` 即可，接口不变。
"""
import argparse
import io
import json
import math
import os
import re
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

#: 让 `tools/check_tool_selftests.py`（TS1）每次发版都真跑本文件自证。
#: R1279 起：二级检索的判据（概念词表 / IDF / 空结果语义）都要有对手方。
SELFTEST = True
REG = os.path.join(ROOT, "flow", "failures.json")
HTML = os.path.join(ROOT, "flow", "brain.html")

STOP = set("""
的 了 是 在 和 与 或 都 也 就 而 及 对 从 到 把 被 让 给 用 一个 一种 这 那 它
the a an is are was were to of in on for and or not with by as at it this that
""".split())


def load():
    if not os.path.isfile(REG):
        return {"version": 1, "entries": []}
    return json.load(io.open(REG, encoding="utf-8"))


def save(d):
    # **统一走 jsonsafe**（R1479）：行尾策略只在一处实现。
    _d = os.path.dirname(os.path.abspath(__file__))
    if _d not in sys.path:
        sys.path.insert(0, _d)
    import jsonsafe
    jsonsafe.write(os.path.relpath(REG, ROOT) if "ROOT" in globals()
                   else REG, d, root=None)


def _tokens(text):
    """粗分词：英文按词、中文按 2-gram —— 够用且不引入依赖。"""
    text = (text or "").lower()
    out = set()
    for w in re.findall(r"[a-z_][a-z0-9_]{2,}", text):
        if w not in STOP:
            out.add(w)
    han = re.findall(r"[\u4e00-\u9fff]+", text)
    for seg in han:
        for i in range(len(seg) - 1):
            out.add(seg[i:i + 2])
    return out


def _score(query, e):
    """命中权重：`rule` 与 `symptom` 最重要（它们最接近"下次会遇到的样子"）。"""
    q = _tokens(query)
    if not q:
        return 0.0
    s = 0.0
    for field, w in (("rule", 3.0), ("symptom", 2.5), ("title", 2.0),
                     ("root_cause", 1.5)):
        t = _tokens(e.get(field) or "")
        if t:
            s += w * len(q & t) / (len(t) ** 0.5)
    return s


def _match_words(query, e):
    """一条命中**因为命中了哪些词** —— 四个字段合起来看，排序后返回。

    这是 `advise()` 可解释性的那一半：分数说"有多相关"，
    命中词说"凭什么相关"。两者都在，人才能判断该不该信。
    """
    q = _tokens(query)
    if not q:
        return []
    seen = set()
    for field in ("rule", "symptom", "title", "root_cause"):
        seen |= _tokens(e.get(field) or "")
    return sorted(q & seen)


def advise(text, k=5, log=True):
    d = load()
    ranked = sorted(((_score(text, e), e) for e in d["entries"]),
                    key=lambda x: -x[0])
    hits = [(s, e) for s, e in ranked if s > 0][:k]
    # **留痕在 advise 里**，不在 CLI 里（R935）：流程监控是直接调函数的，
    # 若只在 CLI 记录，那条最有价值的调用（每阶段自动咨询）反而不会留痕。
    if log:
        _append_usage("advise", text, hits)
    # **命中某组时把通则一起说出来**（R1432）：索引的价值在于"决定发生的时刻"
    # 就能看到那句话，而不是要人去打开 failures.json 再找。
    hit_ids = set(e["id"] for _s, e in hits)
    rules = ((d.get("groups_meta") or {}).get("rules") or {})
    for g, spec in (d.get("groups") or {}).items():
        if hit_ids & set((spec or {}).get("ids") or []) and rules.get(g):
            hits.append((0, {"id": "GROUP:" + g, "title": rules[g],
                             "symptom": "（组通则）", "rule": rules[g],
                             "status": "rule", "witness": ""}))
    return hits


def record(title, symptom, root_cause, rule, witness, status="fixed",
           commit="", note=""):
    """追加一条。**witness 必须存在** —— 没有见证的错误只算故事。"""
    d = load()
    if witness and not os.path.exists(os.path.join(ROOT, witness)):
        return None, "witness 不存在：%s（没有见证 = 没做防复发）" % witness
    used = {e["id"] for e in d["entries"]}
    n = 1
    while ("F%03d" % n) in used:
        n += 1
    e = {"id": "F%03d" % n, "title": title, "symptom": symptom,
         "root_cause": root_cause, "rule": rule, "witness": witness,
         "status": status, "commit": commit,
         # R1288：新条目落日期。历史条目**没有**这个字段 ——
         # 不回填（回填就是编日期），而是在读数里单独报「无日期」。
         "since": time.strftime("%Y-%m-%d")}
    if note:
        e["note"] = note
    d["entries"].append(e)
    save(d)
    return e, ""


def health(d=None):
    d = d or load()
    es = d["entries"]
    fixed = sum(1 for e in es if e["status"] == "fixed")
    wit = sum(1 for e in es if e.get("witness")
              and os.path.exists(os.path.join(ROOT, e["witness"])))
    return {"total": len(es), "fixed": fixed, "open": len(es) - fixed,
            "witnessed": wit,
            "coverage": (100.0 * wit / len(es)) if es else 0.0}


#: ANE 规范里**可机检**的六条（其余条款明确不收，见 tools/check_ane.py 的 docstring）。
ANE_CLAUSES = ("第四条", "第五条", "第六条",
               "第七条", "第九条", "第十条")


def ane(path=None):
    """ANE 条款读数（由 `tools/check_ane.py --report` 产出）；缺文件返回 None。

    为什么要进大脑：「项目按规范开发」这句话此前只能在一道门的
    stdout 里看到；大脑自己不知道它对应哪条规范，就会在“动手前”给出跟规范
    无关的建议。读数进来之后，`status` 与前端面板都能直接报。
    """
    p = path or os.path.join(ROOT, "flow", "ane.json")
    if not os.path.isfile(p):
        return None
    try:
        d = json.load(io.open(p, encoding="utf-8"))
    except (ValueError, OSError):
        return None
    rows = d.get("rows") or []
    ok = sum(1 for r in rows if r.get("ok"))
    return {"ts": d.get("ts", ""), "ok": ok, "total": len(rows),
            "rows": rows,
            "gaps": [r for r in rows if not r.get("ok")]}


def open_age(today=None, entries=None):
    """未闭条目的年龄：`{open, dated, undated, oldest_days}`。

    为什么要分「有日期 / 无日期」：登记表直到 R1287 都没时间字段。
    把没日期的当成 0 天，「最老」就永远是 0 —— 那是一个会说谎的读数。
    """
    import datetime
    es = entries if entries is not None else load()["entries"]
    t = today or datetime.date.today()
    open_n = dated = 0
    oldest = None
    for e in es:
        if e.get("status") != "open":
            continue
        open_n += 1
        txt = (e.get("since") or "").strip()
        try:
            d = datetime.datetime.strptime(txt, "%Y-%m-%d").date()
        except ValueError:
            continue
        dated += 1
        age = (t - d).days
        if oldest is None or age > oldest:
            oldest = age
    return {"open": open_n, "dated": dated, "undated": open_n - dated,
            "oldest_days": oldest}


#: 给项目的建议 —— 由**登记内容**推出，不是写死的文案
TOPICS = [
    ("登记/记账", ("登记", "记账", "README", "发现性", "字段", "列")),
    ("报错文案", ("文案", "报错", "TODO", "归因", "消息")),
    ("格式化/模板", ("格式化", "模板", "CSS", "转义", "string.Template")),
    ("解析/切分", ("解析", "切分", "end", "深度", "depth", "块")),
    ("契约/默认值", ("契约", "默认", "严格", "宽松", "断言", "判据")),
    ("数据通道", ("stdout", "接通", "sidecar", "捕获", "数据源")),
]


def suggestions(d=None, k=4):
    """按"未闭 + 高频类别"给下一步建议。"""
    d = d or load()
    out = []
    for e in d["entries"]:
        if e["status"] != "fixed":
            out.append((100, "先闭合 %s：%s" % (e["id"], e["title"])))
    counts = {}
    for e in d["entries"]:
        blob = " ".join(str(e.get(f) or "") for f in
                        ("title", "symptom", "root_cause", "rule"))
        for name, kws in TOPICS:
            if any(kw in blob for kw in kws):
                counts[name] = counts.get(name, 0) + 1
    for name, c in sorted(counts.items(), key=lambda x: -x[1]):
        if c >= 2:
            out.append((c * 10, "「%s」类已犯 %d 次 —— 该为它加一条**自动判据**，"
                               "而不是继续靠记性" % (name, c)))
    out.sort(key=lambda x: -x[0])
    return [t for _, t in out[:k]]


def render(d=None):
    from string import Template

    d = d or load()
    h = health(d)
    es = sorted(d["entries"], key=lambda e: e["id"])
    sug = suggestions(d)

    cards = []
    for e in es:
        color = "#2ea043" if e["status"] == "fixed" else "#d29922"
        lab = "已修" if e["status"] == "fixed" else "未闭"
        cards.append("""
    <section class="e">
      <h3><span class="id">{id}</span> {title}
          <span class="badge" style="background:{c}">{lab}</span></h3>
      <p><b>现象</b> {sym}</p>
      <p><b>根因</b> {rc}</p>
      <p class="rule"><b>规则</b> {rule}</p>
      <p class="wit"><b>见证</b> <code>{w}</code>{cm}</p>
    </section>""".format(id=e["id"], title=e["title"], c=color, lab=lab,
                         sym=e["symptom"].replace("<", "&lt;"),
                         rc=e["root_cause"].replace("<", "&lt;"),
                         rule=e["rule"].replace("<", "&lt;"),
                         w=e["witness"],
                         cm=(" ｜ 修复 " + e["commit"]) if e.get("commit") else ""))

    sug_html = "".join("<li>%s</li>" % s for s in sug) or "<li>暂无</li>"
    tpl = Template("""<!DOCTYPE html>
<html lang="zh-CN"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>项目大脑 · 失败知识与反馈</title>
<style>
  :root{--bg:#f6f8fa;--fg:#1f2328;--mut:#57606a;--card:#fff;--line:#d0d7de}
  @media (prefers-color-scheme:dark){
    :root{--bg:#0d1117;--fg:#e6edf3;--mut:#8b949e;--card:#161b22;--line:#30363d}
  }
  *{box-sizing:border-box}
  body{margin:0;padding:34px 20px;background:var(--bg);color:var(--fg);
       font:15px/1.7 -apple-system,"Segoe UI","Microsoft YaHei",sans-serif}
  .wrap{max-width:960px;margin:0 auto}
  h1{font-size:26px;margin:0 0 6px}
  .sub{color:var(--mut);margin:0 0 22px}
  .kpis{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));
        gap:12px;margin:0 0 22px}
  .kpi{background:var(--card);border:1px solid var(--line);border-radius:12px;
       padding:14px 16px}
  .kpi b{display:block;font-size:23px;font-variant-numeric:tabular-nums}
  .kpi span{color:var(--mut);font-size:12.5px}
  .panel{background:var(--card);border:1px solid var(--line);border-radius:14px;
         padding:16px 20px;margin:0 0 16px}
  .panel h2{font-size:16px;margin:0 0 10px}
  .panel ol{margin:0;padding-left:22px}
  .panel li{margin:4px 0;font-size:13.5px}
  .e{background:var(--card);border:1px solid var(--line);border-radius:12px;
     padding:14px 18px;margin:0 0 10px}
  .e h3{font-size:15px;margin:0 0 8px;display:flex;align-items:center;gap:9px}
  .id{font:12px ui-monospace,Consolas,monospace;color:var(--mut)}
  .badge{color:#fff;font-size:11px;padding:1px 8px;border-radius:999px;
         font-weight:600;margin-left:auto}
  .e p{margin:3px 0;font-size:13.5px}
  .e b{color:var(--mut);font-weight:600;margin-right:6px}
  .rule{background:rgba(46,160,67,.07);border-radius:8px;padding:7px 10px}
  .wit{color:var(--mut);font-size:12.5px}
  footer{color:var(--mut);font-size:12.5px;margin-top:20px;text-align:center}
</style></head><body><div class="wrap">
  <h1>项目大脑 · 失败知识与反馈</h1>
  <p class="sub">$n 条真实错误 ｜ 每条都带"下次再犯会红的见证" ｜ 生成于 $ts</p>
  <div class="kpis">
    <div class="kpi"><b>$n</b><span>登记条目</span></div>
    <div class="kpi"><b>$fx</b><span>已修</span></div>
    <div class="kpi"><b>$op</b><span>未闭</span></div>
    <div class="kpi"><b>$cov%</b><span>见证覆盖率</span></div>
  </div>
  <section class="panel">
    <h2>给项目的下一步建议（由登记内容推出）</h2>
    <ol>$sug</ol>
  </section>
  $cards
  <footer>由 <code>tools/brain.py report</code> 生成 — 建议不是写死的文案，
          而是按"未闭条目 + 高频类别"算出来的</footer>
</div></body></html>
""")
    return tpl.substitute(n=h["total"], fx=h["fixed"], op=h["open"],
                          cov="%.0f" % h["coverage"], ts=time.strftime("%Y-%m-%d %H:%M"),
                          sug=sug_html, cards="\n".join(cards))


#: **成长快照**：每轮追加一行。大脑要能被看出来在长，否则它只是"一次性的笔记"。
GROWTH = os.path.join(ROOT, "flow", "brain-growth.jsonl")


def _usage_count():
    n = 0
    if os.path.isfile(USAGE):
        for ln in io.open(USAGE, encoding="utf-8"):
            if ln.strip():
                n += 1
    return n


def snapshot():
    """当前大脑的四个可观测维度。

    * `total` / `fixed` / `open` —— 知识量
    * `coverage` —— 有多少条真的带"会变红的见证"
    * `usage` —— 被读取过多少次（知识库没人读 = 墓志铭）
    * `dups` —— 同一规则被记了几次（重复本身是"该自动化"的信号）
    """
    d = load()
    h = health(d)
    rules = {}
    for e in d["entries"]:
        r = (e.get("rule") or "").strip()
        if r:
            rules[r] = rules.get(r, 0) + 1
    return {"ts": time.strftime("%Y-%m-%d %H:%M:%S"),
            "total": h["total"], "fixed": h["fixed"], "open": h["open"],
            "coverage": round(h["coverage"], 1), "usage": _usage_count(),
            "dups": sum(1 for v in rules.values() if v > 1)}


def growth(write=True):
    """追加一次快照并返回 (本次, 上次, 趋势说明)。

    **为什么每轮都要记**：只看当前条数无法区分"这轮长了 3 条"和"这轮什么都没记"。
    趋势才是机制在起作用的证据。
    """
    cur = snapshot()
    prev = None
    if os.path.isfile(GROWTH):
        lines = [ln for ln in io.open(GROWTH, encoding="utf-8") if ln.strip()]
        if lines:
            try:
                prev = json.loads(lines[-1])
            except ValueError:
                prev = None
    if write:
        io.open(GROWTH, "a", encoding="utf-8", newline="\n").write(
            json.dumps(cur, ensure_ascii=False) + "\n")
    delta = ""
    if prev:
        dt = cur["total"] - prev.get("total", 0)
        du = cur["usage"] - prev.get("usage", 0)
        delta = "（较上次：条目 %+d，咨询 %+d）" % (dt, du)
    return cur, prev, delta


#: **小脑的"感觉"**：把项目当前读数抓成一份快照。
#: 知识库回答"以前踩过什么坑"，感知回答"现在是什么状态" —— 两者缺一，
#: 小脑就只能凭记忆说话（而记忆里的读数往往是几轮之前的）。
STATE = os.path.join(ROOT, "flow", "brain-state.json")

#: 感知的**来源**：字段名 -> 相对路径。BG6 用它判"感觉是否比事实旧"。
SOURCES = {
    "scale": os.path.join(ROOT, "flow", "scale.json"),
    "kern": os.path.join(ROOT, "flow", "kern.json"),
    "figures": os.path.join(ROOT, "flow", "status.json"),
    "registry": os.path.join(ROOT, "flow", "failures.json"),
    # 最近一次 harness 分组复查的结果（不是全部 42 门 —— 文件名别骗人）
    "checks": os.path.join(ROOT, "flow", "gates.json"),
}


def _read_json(p):
    if not os.path.isfile(p):
        return None
    try:
        return json.load(io.open(p, encoding="utf-8"))
    except (ValueError, OSError):
        return None


def senses(write=True):
    """抓一次项目现状。缺读数记 None —— "没量过"不等于"量了是 0"。"""
    sc = _read_json(SOURCES["scale"]) or {}
    num = sc.get("numeric") or {}
    kn = _read_json(SOURCES["kern"]) or {}
    fg = _read_json(SOURCES["figures"]) or {}
    ck = _read_json(SOURCES["checks"]) or {}
    d = load()
    h = health(d)

    st = {
        "ts": time.strftime("%Y-%m-%d %H:%M:%S"),
        "scale": {"full": sc.get("full"), "total": sc.get("total"),
                  "rate": num.get("rate"), "compared": num.get("common"),\
                  "mismatch": num.get("mismatch"), "c_error": num.get("c_error")},
        "kern": {"full": kn.get("full"), "total": kn.get("total"),
                 "compile_ok": kn.get("compile_ok")},
        "figures": {"current": (fg.get("figures") or {}).get("current"),
                    "stale": (fg.get("figures") or {}).get("stale"),
                    "max_lag": (fg.get("figures") or {}).get("max_lag")},
        # 门禁：最近一次 harness 复查（passed/total），没有就是 None
        "checks": {"passed": ck.get("passed"), "total": ck.get("total"),
                   "at": ck.get("ts"), "scope": ck.get("scope")},
        "brain": {"total": h["total"], "open": h["open"],
                  "coverage": round(h["coverage"], 1)},
    }
    if write:
        io.open(STATE, "w", encoding="utf-8", newline="\n").write(
            json.dumps(st, ensure_ascii=False, indent=2) + "\n")
    return st


def _stem(p):
    return os.path.relpath(p, ROOT) if os.path.isfile(p) else None


def stale_senses(state_path=STATE, sources=None):
    """**感知是否比事实旧** —— 返回过期项列表（空 = 新鲜）。

    判据：`brain-state.json` 的 mtime 必须晚于每个来源文件的 mtime。
    为什么不是"时间差小于 N 分钟"：来源文件什么时候改是没有节奏的，
    真正要防的是"改了读数却没重新感知" —— 那和间隔多久无关。
    """
    src = sources or SOURCES
    if not os.path.isfile(state_path):
        return ["%s 不存在（从未感知过）" % _stem(state_path) or state_path]
    t_state = os.path.getmtime(state_path)
    out = []
    for name, p in src.items():
        if os.path.isfile(p) and os.path.getmtime(p) > t_state + 1e-6:
            out.append("%s 比感知新（%s 改过之后没重跑 brain senses）"
                       % (_stem(p), name))
    return out


def brief(multi=False):
    """状态摘要：**感知 / 知识 / 成长** 三段。

    只有一段（"多少条"）时，读的人不知道"这些条目管着什么样的现状"；
    三段合起来才是一幅可判断的图：现在什么状态 → 库里有啥 → 有没有在长。
    """
    d = load()
    h = health(d)
    s = snapshot()
    st = senses(write=False)
    sc, kn, fg = st["scale"], st["kern"], st["figures"]

    def _p(v, unit=""):
        return "未量" if v is None else ("%s%s" % (v, unit))

    chk = st.get("checks") or {}
    line1 = ("感知：合成语料 %s/%s 完全实现、一致率 %s%%；kern %s/%s、编译 %s；"
             "复查 %s/%s 组"
             % (_p(sc["full"]), _p(sc["total"]), _p(sc["rate"]),
                _p(kn["full"]), _p(kn["total"]), _p(kn["compile_ok"]),
                _p(chk.get("passed")), _p(chk.get("total"))))
    line2 = ("知识：%d 条（已修 %d / 未闭 %d）｜见证覆盖 %.0f%%｜咨询 %d 次"
             "｜重复规则 %d 条"
             % (h["total"], h["fixed"], h["open"], h["coverage"],
                s["usage"], s["dups"]))
    stale = stale_senses()
    line3 = ("成长：快照 %d 次%s"
             % (len([1 for ln in (io.open(GROWTH, encoding="utf-8")
                                  if os.path.isfile(GROWTH) else []) if ln.strip()]),
                "" if not stale else "｜**感知已过期**：%s" % stale[0]))
    if multi:
        return "%s\n%s\n%s" % (line1, line2, line3)
    return line2


def check():
    """**作为门执行**：有未闭条目、或条目缺合法见证 → 非零。

    为什么让大脑当门：知识库只有被**流程强制读取**时才真的起作用。
    放在这里而不是只做 `report`，是为了让"有未闭条目"这件事**卡住提交**，
    而不是躺在一个没人打开的页面里。
    """
    d = load()
    es = d["entries"]
    bad = []
    for e in es:
        w = (e.get("witness") or "").strip()
        if not w or not os.path.exists(os.path.join(ROOT, w)):
            bad.append("%s 的 witness 不成立：%r（没有见证 = 没做防复发）"
                       % (e["id"], w))
        if e.get("status") == "open":
            bad.append("%s 未闭合：%s（规则：%s）"
                       % (e["id"], e["title"], e.get("rule", "")))
    if bad:
        for b in bad:
            print("- %s" % b)
        print("brain check: %d 处未处理" % len(bad))
        return 1
    print("brain check: OK（%d 条，全部闭合且见证成立）" % len(es))
    return 0


#: 使用痕迹：每次 `advise` 命中都记一行，证明"大脑真的被读过"。
#: 没有它，"接进流程"只是口头承诺 —— 和登记表没人读是同一类问题。
USAGE = os.path.join(ROOT, "flow", "brain-usage.jsonl")


def _append_usage(cmd, query, hits):
    try:
        line = json.dumps({"ts": time.strftime("%Y-%m-%d %H:%M:%S"),
                           "cmd": cmd, "query": (query or "")[:120],
                           "hits": [e["id"] for _, e in hits]},
                          ensure_ascii=False)
        f = io.open(USAGE, "a", encoding="utf-8", newline="\n")
        with f:
            f.write(line + "\n")
    except (IOError, OSError):
        pass


def main(argv=None):
    ap = argparse.ArgumentParser(description="项目大脑：失败知识 + 反馈")
    ap.add_argument("cmd", choices=("advise", "similar", "record", "report",
                                    "status",
                                    "check", "growth", "brief", "senses"))
    ap.add_argument("text", nargs="?", help="advise 的任务描述")
    ap.add_argument("--title"), ap.add_argument("--symptom")
    ap.add_argument("--root-cause", dest="root_cause")
    ap.add_argument("--rule"), ap.add_argument("--witness")
    ap.add_argument("--status", default="fixed")
    ap.add_argument("--commit", default="")
    ns = ap.parse_args(argv)

    if ns.cmd == "status":
        h = health()
        print("brain: %d 条（已修 %d / 未闭 %d）｜见证覆盖 %.0f%%"
              % (h["total"], h["fixed"], h["open"], h["coverage"]))
        _ane = ane()
        if _ane is None:
            print("      ANE 条款：读不到 flow/ane.json（先跑 tools/check_ane.py --report）")
        else:
            _bad = [r.get("clause") for r in _ane["gaps"]]
            print("      ANE 条款：%d/%d 全绿%s（%s）"
                  % (_ane["ok"], _ane["total"],
                     "；缺：" + "、".join(_bad) if _bad else "",
                     "、".join(ANE_CLAUSES)))
        _a = open_age()
        print("      未闭年龄：有日期 %d / 无日期 %d（历史欠账）｜最老 %s"
              % (_a["dated"], _a["undated"],
                 ("%d 天" % _a["oldest_days"])
                 if _a["oldest_days"] is not None else "—"))
        return 0

    if ns.cmd == "senses":
        st = senses()
        print("[brain] 感知 -> %s" % os.path.relpath(STATE, ROOT))
        print("        合成语料 %s/%s ｜ 一致率 %s%% ｜ kern %s/%s"
              % (st["scale"]["full"], st["scale"]["total"],
                 st["scale"]["rate"], st["kern"]["full"], st["kern"]["total"]))
        bad = stale_senses()
        if bad:
            print("        ⚠ %s" % bad[0])
        return 0

    if ns.cmd == "brief":
        print(brief(multi=True))
        return 0

    if ns.cmd == "growth":
        cur, prev, delta = growth()
        print("[brain] 快照 %s" % delta if delta else "[brain] 首次快照")
        print("        %d 条 ｜ 已修 %d ｜ 未闭 %d ｜ 见证 %.0f%% ｜ 咨询 %d 次"
              % (cur["total"], cur["fixed"], cur["open"], cur["coverage"],
                 cur["usage"]))
        print("        -> %s" % os.path.relpath(GROWTH, ROOT))
        return 0

    if ns.cmd == "check":
        return check()

    if ns.cmd == "similar":
        # R1282：二级检索一直只能从 Python 里调 —— 能力没有可执行入口，
        # 等于没有。这里给一个：一句话或一段语句 → 三条可核对的同类写法。
        if not ns.text:
            print("需要一句描述或一段语句（例如 字符串拼接 / v{end+1} = x;）",
                  file=sys.stderr)
            return 2
        hits = advise_unmapped(ns.text, k=5)
        if not hits:
            print("[brain] 没有同类语句 —— 词面与概念都没命中（不假装相关）")
            return 0
        print("[brain] 同类语句 %d 条（每条带 file:line，可打开核对）："
              % len(hits))
        for _x in hits:
            _at = (_x.get("at") or [{}])[0]
            print("  [%.2f] %-6s %s"
                  % (_x["score"], _x.get("why") or "-", _x["src"]))
            print("         @%s:%s（via %s%s）"
                  % (_at.get("file", "?"), _at.get("line", "?"),
                     _x.get("via", ""),
                     ("；命中 " + "、".join(_x.get("hits") or []))
                     if _x.get("hits") else ""))
        return 0

    if ns.cmd == "advise":
        # R1314：动手前先给**交接页**，再给历史经验。
        # 会话被截断后，接手的人最先需要的不是某条经验，而是"现在在哪、下一步第几条"。
        print("[brain] 上下文快照：flow/CONTEXT.md（七域状态 + 下一步编号）")
        hits = advise(ns.text or "")   # 留痕在 advise 内部统一记
        if not hits:
            print("[brain] 没有历史条目与这次任务相关 —— 但请动手后回来 record")
            # R1288：「没有先例」正是二级检索该上场的时候（与 escalate 的 S1 同一策略）。
            # 这里**不改变 advise 的返回**，只是把"退一步能看到什么"补在人眼前。
            _sim = advise_unmapped(ns.text or "", k=3)
            if _sim:
                print("[brain] 退一步看同类语句（带 file:line，可打开核对）：")
                for _x in _sim:
                    _at = (_x.get("at") or [{}])[0]
                    print("  [%.2f] %-6s %s  @%s:%s"
                          % (_x["score"], _x.get("why") or "-",
                             _x["src"], _at.get("file", "?"),
                             _at.get("line", "?")))
            return 0
        print("[brain] 动手前请先看这 %d 条（按相关度排序）：" % len(hits))
        for s, e in hits:
            print("  %s [%.1f] %s" % (e["id"], s, e["title"]))
            _mw = _match_words(ns.text or "", e)
            if _mw:
                print("        命中词：%s" % "、".join(_mw[:6]))
            print("        规则：%s" % e["rule"])
            print("        见证：%s（%s）" % (e["witness"], e["status"]))
        return 0

    if ns.cmd == "record":
        for k in ("title", "symptom", "root_cause", "rule", "witness"):
            if not getattr(ns, k):
                print("record 缺 --%s" % k.replace("_", "-"), file=sys.stderr)
                return 2
        e, err = record(ns.title, ns.symptom, ns.root_cause, ns.rule,
                        ns.witness, ns.status, ns.commit)
        if err:
            print(err, file=sys.stderr)
            return 1
        print("[brain] 已登记 %s：%s（见证 %s）" % (e["id"], e["title"],
                                                  e["witness"]))
        if (e.get("status") or "") == "fixed":
            # ANE 第八条（AN7）：只有「修好了」这句话不算，得有一条**此刻会重跑**的复现。
            print("[brain] 这是「已修」—— 按 ANE 第八条，去补一条可重跑的复现：")
            print("        python tools/fix_roundtrip.py --draft %s" % e["id"])
        return 0

    io.open(HTML, "w", encoding="utf-8", newline="\n").write(render())
    print("[brain] HTML -> %s" % HTML)
    return 0


# ────────────────────────────────────────────────────────────────
# 二级检索：在 unmapped 语料里找"同类语句长什么样"（R1272）
#
# 为什么需要它：`advise()` 检索的是 63 条**人工总结的经验**，
# 它们回答"这个错我们怎么处理的"；但当某类错误**从未被总结过**时，
# 需要退一步看"同类语句在真实工程里怎么写的、之前为什么降级失败"。
#
# 语料来源：`flow/unmapped-corpus.jsonl`（43,428 条，去重后，
# 每条带 `at:[{file,line}]` —— 这是它能被复核的唯一原因）。
#
# ⚠ R1279 实测出的两个缺陷（都已修，并各配自证）：
#   ① **中文查询召回恒为 0** —— 语料是 MATLAB 源码（ASCII），
#      `列全 0 类型推断` / `字符串拼接` 一个词也对不上；
#   ② **分数是裸重叠计数** —— `=` `(` `)` `;` 这类标点人人都有，
#      于是 `cell 数组赋值` 的三条结果并列 score=1，没有区分度。
#   修法：概念词表（中文/英文 → `why` 类别）+ IDF 余弦 + 频次微调；
#   并要求**至少命中一个词级 token 或一个概念**，否则返回空（不假装相关）。
# ────────────────────────────────────────────────────────────────

_UNMAPPED_TOK = re.compile(r"[A-Za-z_][A-Za-z0-9_]*|[^\sA-Za-z0-9_]")
_WORD_TOK = re.compile(r"^[a-z_][a-z0-9_]*$")
_SHAPE_ID = re.compile(r"(?<![A-Za-z0-9_])[A-Za-z_][A-Za-z0-9_]*(?![A-Za-z0-9_])")
_SHAPE_NUM = re.compile(r"\d+")
_UNMAPPED_CACHE = {"items": None, "mtime": None, "target": None, "idf": None}

#: **概念词表**（R1279）：把"人话"折成语料里的 `why` 类别。
#:
#: 为什么是表而不是模型：它要**能逐条核对、能写自证**（模型只能说"像"）。
#: 这张表回答的是"这个问题属于哪一类降级"，也就是 `why` 字段本身的分类学。
#: ⚠ 英文词按**词边界**匹配（`cell` 不命中 `excellent`），中文按子串匹配。
_UNMAPPED_CONCEPTS = (
    ("strlit", (u"字符串", u"字符", u"文本", u"引号",
                "string", "strlit", "quote")),
    ("struct", (u"结构体", u"字段", "struct", "field")),
    ("cell", (u"元胞", u"单元数组", u"大括号", "cell", "brace")),
    ("call2", (u"调用", u"函数", "call", "callee", "function")),
    ("cond", (u"条件", u"判断", "cond", "condition")),
    ("control", (u"控制流", u"循环", u"异常",
                 "control", "try", "for", "while")),
    ("nested", (u"嵌套", u"多层", "nested")),
    ("idx2", (u"下标", u"索引", "index", "idx")),
    # ⚠ R1290：`other` 是**兜底类别**（`...` / `endmethods` / `print_usage ();` 混在一起），
    # 把「运算符」映射到它只会召回垃圾 —— 宁可不映射，让查询老实返回空。
    # R1284：语料里真实存在、但原表没覆盖的三个类别（各 2-16 条）。
    # 「表只覆盖了一部分类别」不会报错，只会让这几类问题**永远查不到** ——
    # 与拼错类别是同一类静默失效，所以自证 ⑦ 对全表一视同仁。
    ("shadowed", (u"遮蔽", u"重名", "shadowed", "shadow")),
    ("sideeffect", (u"副作用", "sideeffect")),
    ("blockmarker", (u"块注释", "blockmarker")),
)

#: 类别命中一次值多少分。词面余弦最高 10 分，所以 3.0 是**强先验**：
#: 「问的是哪一类降级」应当先于「字面像不像」；同类别里再按字面与频次排。
#: ⚠ R1279 实测：1.0 太弱 ——  的第一条不是 cell 类。
UNMAPPED_CAT_BONUS = 3.0

#: 频次（`n` = 该语句在真实工程里出现的次数）只做**微调**：
#: "最常见的同类写法"是参考，不该压过词面相似度。
UNMAPPED_FREQ_W = 0.05

#: **精简语料优先**（R1274）：5,000 条 / 1.30 MB，覆盖 39.1% 的原始出现次数。
#: 全量 43,428 条 / 11.6 MB 的加载要 2.6 秒，对命令行工具太重；
#: 设 `M2C_UNMAPPED_FULL=1` 可强制用全量（查长尾时用）。
UNMAPPED_CORPUS_TOP = os.path.join(ROOT, "flow", "unmapped-corpus-top.jsonl")
UNMAPPED_CORPUS = os.path.join(ROOT, "flow", "unmapped-corpus.jsonl")


def _tokens_of(src):
    return frozenset(_UNMAPPED_TOK.findall((src or "").lower()))


def _idf_of(items):
    """IDF：`log(1 + N/(1+df))` —— 人人都有的标点自然趋近 0。"""
    df = {}
    for it in items:
        tok = it.get("_tok")
        if tok is None:
            tok = _tokens_of(it.get("src"))
        for t in tok:
            df[t] = df.get(t, 0) + 1
    n = float(len(items)) or 1.0
    return dict((t, math.log(1.0 + n / (1.0 + c))) for t, c in df.items())


def _load_unmapped():
    """懒加载 + mtime 失效；加载时**预分词 + 预算 IDF/词重**，只做一次。"""
    if os.environ.get("M2C_UNMAPPED_FULL") == "1":
        target = UNMAPPED_CORPUS
    elif os.path.isfile(UNMAPPED_CORPUS_TOP):
        target = UNMAPPED_CORPUS_TOP
    else:
        target = UNMAPPED_CORPUS
    if not os.path.isfile(target):
        return []
    mt = os.path.getmtime(target)
    if (_UNMAPPED_CACHE["items"] is not None
            and _UNMAPPED_CACHE["mtime"] == mt
            and _UNMAPPED_CACHE["target"] == target):
        return _UNMAPPED_CACHE["items"]
    items = []
    try:
        with io.open(target, encoding="utf-8") as f:
            for ln in f:
                ln = ln.strip()
                if not ln:
                    continue
                it = json.loads(ln)
                it["_tok"] = _tokens_of(it.get("src"))
                items.append(it)
    except (IOError, OSError, ValueError):
        return []
    idf = _idf_of(items)
    for it in items:
        it["_mass"] = sum(idf.get(t, 0.0) for t in it["_tok"]) or 1.0
    _UNMAPPED_CACHE["items"] = items
    _UNMAPPED_CACHE["mtime"] = mt
    _UNMAPPED_CACHE["target"] = target
    _UNMAPPED_CACHE["idf"] = idf
    return items


def _concepts(text):
    """把查询折成 `why` 类别（纯函数，可自证）。返回去重后的类别列表。"""
    t = (text or "").lower()
    out = []
    for why, words in _UNMAPPED_CONCEPTS:
        for w in words:
            if _WORD_TOK.match(w):
                if re.search(r"(?<![a-z0-9_])" + re.escape(w) + r"(?![a-z0-9_])", t):
                    out.append(why)
                    break
            elif w in t:
                out.append(why)
                break
    return out


def _shape(src):
    """把一条语句压成**形状**：标识符 -> I，数字 -> N，空白不参与。

    为什么要它：`case 'char'` 与 `case 'sdpvar'` 形状相同 ——
    三条同形结果只等于一条，看同类写法的价值就被浪费了。
    """
    t = _SHAPE_ID.sub("I", src or "")
    t = _SHAPE_NUM.sub("N", t)
    # 空白不是形状：cell(1,1) 与 cell (0,1) 是同一种写法的两种排版。
    t = re.sub(r"\s+", " ", t).strip()
    t = re.sub(r"\s*([^\w ])\s*", r"\1", t)
    # 行尾分号只是抑制回显，不改变形状。
    return t.rstrip(";").strip()


def _rank_unmapped(items, text, k=5, idf=None):
    """排序核心：**纯函数**（同样的 items/text/idf 必得同样结果），供自证注入。

    「纯」到什么程度：不读文件、不读环境变量、不改全局缓存 ——
    这样"必然命中/必然不命中"两侧才都能被构造出来。
    """
    qt = _tokens_of(text)
    words = set(t for t in qt if _WORD_TOK.match(t))
    cats = _concepts(text)
    if not words and not cats:
        return []                      # 只有标点/空白 ⇒ 不假装相关
    if idf is None:
        idf = _idf_of(items)
    qmass = sum(idf.get(t, 0.0) for t in words) or 1.0

    scored = []
    for i, it in enumerate(items):
        tok = it.get("_tok")
        if tok is None:
            tok = _tokens_of(it.get("src"))
        why = it.get("why") or ""
        shared = words & tok
        if not shared and why not in cats:
            continue                   # 一个词级 token 都没命中 ⇒ 不列
        mass = it.get("_mass")
        if mass is None:
            mass = sum(idf.get(t, 0.0) for t in tok) or 1.0
        s = 0.0
        for t in shared:
            s += idf.get(t, 0.0)
        if s:
            s = 10.0 * s / math.sqrt(qmass * mass)      # IDF 余弦 -> 0..10
        if why in cats:
            s += UNMAPPED_CAT_BONUS
        s += UNMAPPED_FREQ_W * math.log(1.0 + (it.get("n") or 0))
        # R1283：不只给分，还要说得出"凭什么" —— 按 IDF 从高到低取前 3 个共享词。
        _top = sorted(shared, key=lambda t: (-idf.get(t, 0.0), t))[:3]
        scored.append((s, i, it, why in cats, _top))

    scored.sort(key=lambda x: (-x[0], x[1]))            # 同分按语料顺序
    out, seen_shape = [], set()
    for s, _i, it, by_why, _top in scored:
        if len(out) >= k:
            break
        sh = _shape(it["src"])
        if sh in seen_shape:
            continue                    # 同形克隆只留分最高的那条
        seen_shape.add(sh)
        out.append({"score": round(s, 2), "src": it["src"],
                    "why": it.get("why", ""), "n": it.get("n", 0),
                    "at": it.get("at", []),
                    "via": "why" if by_why else "tok",
                    "hits": _top})
    return out


def advise_unmapped(text, k=5):
    """在真实工程的未映射语句里找最相似的 k 条（**带 file:line，可复核**）。

    与 `advise()` 的分工：
      * `advise()`     -> "这个错我们总结过什么经验"（63 条，人工）
      * `advise_unmapped()` -> "同类语句在真实工程里长什么样、为什么降级"
    两者可以串起来用；返回里每条都带 `at`，所以结论能被打开文件核对。

    返回的 `via` 说明这条是**怎么被召回的**：
      * `"why"` —— 查询命中了概念词表（例如「字符串」→ `strlit`），
        此时即使查询是中文、一个代码 token 都没有，也能召回同类语句；
      * `"tok"` —— 只靠词面命中（标识符/关键字），分数是 IDF 余弦（0..10）。
    """
    items = _load_unmapped()
    if not items:
        return []
    return _rank_unmapped(items, text, k, idf=_UNMAPPED_CACHE.get("idf"))


def _selftest():
    """双向自证（TS1）：每条新判据都要有「必然命中」与「必然不命中」两侧。

    只验"能召回"是假绿 —— 一个恒返回前 k 条的实现同样"能召回"。
    """
    bad = 0

    def _mk(src, why, n):
        return {"src": src, "why": why, "n": n, "at": []}

    items = [
        _mk("s = ['a' 'b'];", "strlit", 50),
        _mk("fprintf('%d', x);", "strlit", 40),
        _mk("y = this.field;", "struct", 90),
        _mk("c = cell(1, n);", "cell", 80),
        _mk("if (zzz_rare > 0)", "cond", 5),
        _mk("if (nargin < 2)", "cond", 900),
    ]

    # ① 中文概念能召回同类（旧实现这里恒为 0 条）
    r = _rank_unmapped(items, u"字符串字面量怎么处理", 2)
    if r and all(x["why"] == "strlit" for x in r):
        pass
    else:
        bad += 1
        print("  [selftest] 中文概念没召回 strlit：%r" % ([x["why"] for x in r],))

    # ② 纯标点 ⇒ 空（不假装相关）；旧实现会返回一堆 score=1
    r = _rank_unmapped(items, "= ( ) ; [ ]", 3)
    if not r:
        pass
    else:
        bad += 1
        print("  [selftest] 纯标点查询返回了 %d 条（应为 0）" % len(r))

    # ③ IDF：罕见标识符必须排在第一（词面唯一命中）
    r = _rank_unmapped(items, "zzz_rare if", 2)
    if r and "zzz_rare" in r[0]["src"]:
        pass
    else:
        bad += 1
        print("  [selftest] IDF 没把罕见标识符排前：%r"
              % ([x["src"] for x in r],))

    # ④ 英文词边界：`excellent` 不许命中 `cell`
    r = _rank_unmapped(items, "excellent", 3)
    if not r:
        pass
    else:
        bad += 1
        print("  [selftest] 词边界失效（excellent 命中了什么）：%r"
              % ([x["src"] for x in r],))

    # ⑤ 确定性 + 字段兼容（调用方按 score/src/why/n/at 取用）
    a = _rank_unmapped(items, u"结构体字段", 3)
    b = _rank_unmapped(items, u"结构体字段", 3)
    keys = ("score", "src", "why", "n", "at", "via")
    if a == b and a and all(all(k in x for k in keys) for x in a):
        pass
    else:
        bad += 1
        print("  [selftest] 不确定或字段不全：%r" % (a,))

    # ⑥ 真实语料（若在）：中文查询必须能召回，且每条都带 at 可复核
    real = _load_unmapped()
    if real:
        r = advise_unmapped(u"字符串拼接", 3)
        if r and all(x["at"] for x in r):
            pass
        else:
            bad += 1
            print("  [selftest] 真实语料上「字符串拼接」召回 %d 条（at 不全）"
                  % len(r))

    # ⑦ 概念词表的每个类别都必须是语料里**真实出现**过的 why
    #
    # 拼错一个类别（strlit -> strlst）不会抛错，只会让那条概念**永远不命中** ——
    # 这是静默失效，必须由自证拦住。语料缺失时如实少算一项（不假装通过）。
    if real:
        seen = set(it.get("why") for it in real)
        missing = [w for w, _ in _UNMAPPED_CONCEPTS if w not in seen]
        if missing:
            bad += 1
            print("  [selftest] 概念词表里的类别在语料里不存在：%r" % (missing,))
    # ⑧ 同形折叠：三条 `case '...'` 只留一条，不同形状必须都留
    _clones = [_mk("case 'char'", "strlit", 10),
               _mk("case 'double'", "strlit", 9),
               _mk("case 'single'", "strlit", 8),
               _mk("s = ['a' 'b'];", "strlit", 7)]
    _r8 = _rank_unmapped(_clones, u"字符串", 3)
    _shapes = set(_shape(x["src"]) for x in _r8)
    if (len(_r8) == 2 and len(_shapes) == 2
            and _shape("case 'x'") == _shape("case 'y'")
            and _shape("cell(1,1)") == _shape("cell (0,1);")):
        good8 = True
    else:
        good8 = False
        bad += 1
        print("  [selftest] 同形折叠不成立：%r" % ([x["src"] for x in _r8],))
    # ⑨ advise 无先例时要退一步给同类语句（R1288）
    # 用替身把 advise 置空，证明**分支接线**：没有先例 ⇒ 二级检索被显示。
    import contextlib
    _orig_advise = advise
    globals()["advise"] = lambda text, k=5, log=True: []
    try:
        _buf = io.StringIO()
        with contextlib.redirect_stdout(_buf):
            _rc9 = main(["advise", u"副作用"])
        _out9 = _buf.getvalue()
        ok9 = _rc9 == 0 and "退一步看同类语句" in _out9
    finally:
        globals()["advise"] = _orig_advise
    if ok9:
        pass
    else:
        bad += 1
        print("  [selftest] advise 无先例时没退一步：rc=%s out=%r"
              % (_rc9, _out9[:80]))

    # ⑩ _match_words：说得出命中词，也说得出口径（无关就是空）
    _e10 = {"title": "字段顺序错", "symptom": "列全 0",
            "rule": "先按字段名对齐", "root_cause": "结构体字段错位"}
    _ok10a = _match_words(u"字段 对齐", _e10) == [u"字段", u"对齐"]
    _ok10b = _match_words("zzz_qqq", _e10) == []
    if _ok10a and _ok10b:
        pass
    else:
        bad += 1
        print("  [selftest] _match_words 两侧不成立：%r"
              % (_match_words(u"字段 对齐", _e10),))

    # ⑪ hits：说出命中词，且**区分性强的词排在前面**
    _r11 = _rank_unmapped([
        _mk("if (zzz_rare > 0)", "cond", 5),
        _mk("if (nargin < 2)", "cond", 900)],
        "zzz_rare if", 2)
    if _r11 and _r11[0]["hits"] and _r11[0]["hits"][0] == "zzz_rare":
        pass
    else:
        bad += 1
        print("  [selftest] hits 没按 IDF 排序：%r"
              % ([x.get("hits") for x in _r11],))

    # ⑫ open_age：有日期的算年龄，没日期的单独报（不冒充 0 天）
    import datetime as _dt
    _a12 = open_age(today=_dt.date(2026, 11, 27), entries=[
        {"id": "X", "status": "open", "since": "2026-11-17"},
        {"id": "Y", "status": "open"},
        {"id": "Z", "status": "fixed", "since": "2020-01-01"}])
    if (_a12["open"], _a12["dated"], _a12["undated"],
            _a12["oldest_days"]) == (2, 1, 1, 10):
        pass
    else:
        bad += 1
        print("  [selftest] open_age 不对：%r" % (_a12,))

    n_total = 12 if real else 11
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, n_total - bad))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    if "--selftest" in sys.argv[1:]:
        sys.exit(_selftest())
    sys.exit(main())
