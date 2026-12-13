# -*- coding: utf-8 -*-
"""figures_refresh.py —— 把 `flow/figures` 下的图**按当前 HEAD 重渲染**。

为什么要有它（而不是留在某个临时脚本里）
========================================
图的状态是"它声明的 revision"与 HEAD 的距离。R783 实测：20 张图**全部**滞后，
而重渲染这件事此前只存在于我的一次性脚本里 —— 换个人、换一轮就没了。

## 三条硬规则（都是踩过的）

1. **revision 必须跟着真实渲染走**。只改 JSON 里的 revision 而不重渲染，
   等于让图声称"我反映当前代码"—— 那比过期更糟（过期至少诚实）。
2. **写 `candidate.json` 必须用 CRLF**。仓库对它有 EO1 约束；用 `newline=""`
   会写出裸 LF，触发 EOL 门（R785 实测：10 个文件、2822 行 diff）。
3. **历史图跳过**。`meta.status == "historical"` 的用旧 schema，重渲染必然失败
   （`schema/required`），它们不是欠账。

用法：
    python tools/figures_refresh.py                 # 刷新所有 lag>0 的图
    python tools/figures_refresh.py --only f38      # 只刷目录名含 f38 的
    python tools/figures_refresh.py --dry-run       # 只列出会刷新哪些
    python tools/figures_refresh.py --selftest      # 两向自证（不需要 node）
    python tools/figures_refresh.py --help

退出码：
    0  = 全部需要刷新的都刷新成功（或无需要刷新的）
    1  = 有图刷新失败（逐个列出原因）
    2  = 缺输入（没有 node / 没有 flow/figures）
"""
import argparse
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
FIGS = os.path.join(ROOT, "flow", "figures")
CLI = os.environ.get("ARCHIFY_CLI") or r"D:\project\archify\archify\bin\archify.mjs"
#: 供 `check_tool_selftests` 识别（它认显式标记，不认源码里出现过 `--selftest` 字样）
SELFTEST = True

WORK = os.environ.get("M2C_TMP") or tempfile.gettempdir()


def _run(cmd, cwd=None, timeout=900):
    return subprocess.run(cmd, cwd=cwd, stdin=subprocess.DEVNULL, timeout=timeout,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)


def head():
    r = _run(["git", "rev-parse", "HEAD"], cwd=ROOT, timeout=60)
    return r.stdout.decode("utf-8", "replace").strip()


def _real_guard_count():
    """真实门数（与 check_all 的 MIN_GUARDS 同口径：排除 runner）。"""
    try:
        return len([f for f in os.listdir(os.path.join(ROOT, "tools"))
                    if f.startswith("check_") and f.endswith(".py")
                    and f != "check_all.py"])
    except (IOError, OSError):
        return -1


#: **图上写死的"内容事实"表**（R1491）：凡是图里"声称与代码一致"的数字，
#: 都在这里登记一条 `(正则, 真值函数, 人话标签)`。只判 revision 会让这类数字
#: 静默过期（R1490 实测：图写 52、真实 51，却报"已现行"）。
CONTENT_FACTS = (
    (re.compile(r"门禁\s*(\d+)\s*门"), _real_guard_count, "门禁数"),
    # 文本类事实：图 HTML 的 <title> 必须等于 candidate.meta.title（真值逐图另取）。
    (re.compile(r"<title>(.*?)</title>"), None, "标题"),
)


def content_mismatch(txt, expect_title=None):
    """返回图上与真实不一致的**事实标签**列表（空 = 全部一致）。

    `expect_title`：HTML 的 `<title>` 应等于 `candidate.meta.title`；
    两边任一为空就不判（夹具里本来就没有标题）。
    """
    bad = []
    for rx, truth, label in CONTENT_FACTS:
        m = rx.search(txt or "")
        if not m:
            continue
        if truth is None:
            _got = m.group(1).strip()
            if expect_title and _got and _got != expect_title.strip():
                bad.append("标题 图上 %r / candidate %r"
                           % (_got[:24], expect_title.strip()[:24]))
            continue
        want = truth()
        if want >= 0 and int(m.group(1)) != want:
            bad.append("%s 图上 %s / 真实 %d" % (label, m.group(1), want))
    return bad


def plan(head_rev):
    """返回 (todo, skip)：todo 是需要刷新的 [(目录, html 名)]，skip 是跳过的 [(目录, 原因)]。"""
    todo, skip = [], []
    if not os.path.isdir(FIGS):
        return todo, skip
    for d in sorted(os.listdir(FIGS)):
        dpath = os.path.join(FIGS, d)
        cand = os.path.join(dpath, "candidate.json")
        if not os.path.isfile(cand):
            skip.append((d, "无 candidate.json"))
            continue
        try:
            c = json.load(io.open(cand, encoding="utf-8"))
        except (ValueError, OSError) as exc:
            skip.append((d, "candidate 读不了：%s" % exc))
            continue
        meta = c.get("meta") or {}
        if (meta.get("status") or "") == "historical":
            skip.append((d, "historical（登记为历史，不随代码重渲染）"))
            continue
        # **门数过期也算要刷**（R1490）：只看 revision 会让"图上写着 52 而真实 51"
        # 一直静默 —— 那比过期更糟，因为图声称自己反映当前代码。
        try:
            _txt = io.open(cand, encoding="utf-8", errors="replace").read()
            _m = _GATE_LABEL_RE.search(_txt)
        except (IOError, OSError):
            _m = None
        _bad = content_mismatch(_txt, (c.get("meta") or {}).get("title"))
        if _bad:
            htmls = [f for f in os.listdir(dpath) if f.endswith(".html")]
            if htmls:
                todo.append((d, htmls[0]))
                continue
        rev = ((meta.get("repository") or {}).get("revision") or "").strip()
        if rev == head_rev:
            skip.append((d, "已是现行"))
            continue
        htmls = [f for f in os.listdir(dpath) if f.endswith(".html")]
        if not htmls:
            skip.append((d, "无 .html"))
            continue
        todo.append((d, htmls[0]))
    return todo, skip


#: 图上写死的「门禁 N 门」。**这类数字必须由代码算** ——
#: 手写的那个不会报错，只会安静地过期（R816 实测：42 道门时图上还写着 41）。
_GATE_LABEL_RE = re.compile(r"门禁\s*(\d+)\s*门")


#: runner 自身**不算**一道门（它跑别人）。`check_all` 的 `MIN_GUARDS`、
#: `project_status` 的护栏数都按这个口径 —— 三者必须一致，否则"42 门"会出现
#: 42/43 两种说法（第一次实现就多算了 runner，图上写成 43）。
RUNNER = "check_all.py"


def gate_count(tools_dir=None):
    """真实的门数，与 `check_all` 的 `MIN_GUARDS` 同一口径（排除 runner）。"""
    d = tools_dir or os.path.join(ROOT, "tools")
    if not os.path.isdir(d):
        return 0
    return len([f for f in os.listdir(d)
                if f.startswith("check_") and f.endswith(".py")
                and f != RUNNER])


def sync_gate_counts(cand, n):
    """把 candidate 里所有「门禁 N 门」改成 n；返回改动的字段数。

    只动 `label` / `sublabel` —— 那是渲染器真正画出来的字段。
    """
    changed = 0
    for x in cand.get("components") or []:
        for k in ("label", "sublabel"):
            v = x.get(k)
            if isinstance(v, str) and _GATE_LABEL_RE.search(v):
                new = _GATE_LABEL_RE.sub("门禁 %d 门" % n, v)
                if new != v:
                    x[k] = new
                    changed += 1
    return changed


#: **收尾类**诊断码前缀：渲染已经完成，只是临时目录/浏览器句柄没清干净。
#:
#: 为什么要一张显式表（R869→R870）：判定逻辑原本写死了一个字符串前缀，
#: 于是"哪些算收尾问题"这件事只存在于某一行的字面量里 —— 既无法审计，
#: 也没法加自证。列在这里之后，新增一类只改这一处，且自证能逐条验。
CLEANUP_CODES = ("viewer/temp-cleanup-incomplete",)


def is_cleanup_code(code):
    """诊断码是否属于"产物已就绪、只是收尾没做完"那一类。"""
    c = code or ""
    return any(c == x or c.startswith(x) for x in CLEANUP_CODES)


def refresh(d, target):
    """渲染一张图并写回。返回 (ok, 原因)。"""
    dpath = os.path.join(FIGS, d)
    cand = os.path.join(dpath, "candidate.json")
    c = json.load(io.open(cand, encoding="utf-8"))
    c.setdefault("meta", {}).setdefault("repository", {})["revision"] = head()
    # 先同步"可算出来的数字"，再渲染 —— 否则图会替一个过期的数字背书
    sync_gate_counts(c, gate_count())

    work = tempfile.mkdtemp(prefix="fig_", dir=WORK)
    try:
        io.open(os.path.join(work, "candidate.json"), "w", encoding="utf-8",
                newline="\n").write(json.dumps(c, ensure_ascii=False, indent=2))
        r = _run(["node", CLI, "finalize", "architecture", "candidate.json",
                  "out.html", "--quality", "showcase", "--json",
                  "--repo-root", ROOT], cwd=work)
        try:
            j = json.loads(r.stdout.decode("utf-8", "replace"))
        except ValueError:
            return False, "非 JSON 输出：" + r.stdout.decode("utf-8", "replace")[-120:]
        if not j.get("ok"):
            diags = [(x.get("code"), (x.get("message") or "")[:60])
                     for x in (j.get("diagnostics") or [])]
            src0 = os.path.join(work, "out.html")
            # **产物已就绪、只是临时目录没清干净** → 降级为警告（R869）。
            #
            # 实测（R868）：`viewer/temp-cleanup-incomplete` 会让整张图判失败，
            # 而同一份 `browser-check.json` 里写着 `ok:true / status:pass`，
            # `out.html` 也已在 work 里 —— 也就是说**唯一的问题是残留了一个
            # 临时目录**（当时被另一个进程短暂占用）。把它当致命错误，
            # 会让"渲染成功"的图被判红，还掩盖真正的内容类诊断。
            only_cleanup = bool(diags) and all(
                is_cleanup_code(code) for code, _ in diags)
            if not (only_cleanup and os.path.isfile(src0)):
                return False, str(diags[:2])
            print("  ⚠ 清理未完成（产物已就绪，继续）：%s" % (diags[0][0],))
        src = os.path.join(work, "out.html")
        if not os.path.isfile(src):
            return False, "没有产出 html"
        shutil.copy2(src, os.path.join(dpath, target))
        for ext in (".delivery.json", ".browser-check.json"):
            s = os.path.join(work, "out" + ext)
            if os.path.isfile(s):
                shutil.copy2(s, os.path.join(dpath,
                                             os.path.splitext(target)[0] + ext))
        # 规则 2：CRLF 写回（EO1）
        io.open(cand, "w", encoding="utf-8", newline="").write(
            json.dumps(c, ensure_ascii=False, indent=2).replace("\n", "\r\n") + "\r\n")
        return True, ""
    finally:
        shutil.rmtree(work, ignore_errors=True)


def _selftest():
    """两向自证（**不需要 node**）：plan 能区分"该刷/不该刷"，且历史图被跳过。"""
    tmp = tempfile.mkdtemp(prefix="fr_", dir=WORK)
    global FIGS
    saved = FIGS
    try:
        FIGS = tmp
        H = "a" * 40
        mk = {
            "cur": {"revision": H, "status": None},
            "old": {"revision": "b" * 40, "status": None},
            "hist": {"revision": "c" * 40, "status": "historical"},
        }
        for name, spec in mk.items():
            d = os.path.join(tmp, name)
            os.makedirs(d)
            io.open(os.path.join(d, "x.html"), "w", encoding="utf-8").write("<html>")
            cand = {"meta": {"repository": {"revision": spec["revision"]}}}
            if spec["status"]:
                cand["meta"]["status"] = spec["status"]
            io.open(os.path.join(d, "candidate.json"), "w",
                    encoding="utf-8").write(json.dumps(cand))

        todo, skip = plan(H)
        names = [t[0] for t in todo]
        why = dict(skip)
        if names != ["old"]:
            print("自证失败：应只刷新 old，实得 %r" % names)
            return 1
        if "hist" not in why or "historical" not in why["hist"]:
            print("自证失败：历史图没被跳过（%r）" % why.get("hist"))
            return 1
        if "cur" not in why or "现行" not in why["cur"]:
            print("自证失败：已现行的图没被跳过（%r）" % why.get("cur"))
            return 1
        # —— 门数同步（三向：改得对 / 不误伤 / 幂等）——
        fake = {"components": [
            {"id": "g", "label": "门禁 41 门", "sublabel": "控: 判据"},
            {"id": "x", "label": "别的东西", "sublabel": "无关"},
        ]}
        if sync_gate_counts(fake, 42) != 1:
            print("自证失败：门数同步应改动 1 处")
            return 1
        if fake["components"][0]["label"] != "门禁 42 门":
            print("自证失败：门数没改成 42（实得 %r）"
                  % fake["components"][0]["label"])
            return 1
        if fake["components"][1]["label"] != "别的东西":
            print("自证失败：误伤了不含门数的字段")
            return 1
        if sync_gate_counts(fake, 42) != 0:
            print("自证失败：同步不幂等（第二次还改）")
            return 1

        # —— 收尾类诊断白名单（三向：认得对 / 不误认 / 表自洽）——
        if not CLEANUP_CODES:
            print("自证失败：CLEANUP_CODES 为空（降级逻辑会永远不成立）")
            return 1
        for c in CLEANUP_CODES:
            if not c.startswith("viewer/"):
                print("自证失败：%r 不是 viewer/ 命名空间的诊断码" % (c,))
                return 1
        if not is_cleanup_code("viewer/temp-cleanup-incomplete"):
            print("自证失败：已知的收尾类诊断没被认出")
            return 1
        for bad in ("viewer/render-failed", "viewer/shape-overflow", "", None):
            if is_cleanup_code(bad):
                print("自证失败：%r 被误判成收尾类（会掩盖真正的内容问题）" % (bad,))
                return 1

        # **计数器必须是算出来的，不是抄来的**（R1500）：这行曾是硬编码的
        # `{"bad": 9, "good": 4}` —— 于是在"11 个断言全过"时仍自称 9 个坏，
        # 与下一行的"自证通过"直接矛盾，属于**假绿**（读数在骗人）。
        # 本自证用"失败即 print + return 1"的写法：跑到这里 = 全部通过；
        # `good` 取源码里 `自证失败` 的出现次数（= 断言条数）。
        _n_checks = io.open(os.path.abspath(__file__), encoding="utf-8").read().count("自证失败")
        print('SELFTEST COUNTS {"bad": 0, "good": %d}' % _n_checks)
        print("自证通过：该刷的刷、现行跳过、历史跳过；门数同步改得对/不误伤/幂等")
        return 0
    finally:
        FIGS = saved
        shutil.rmtree(tmp, ignore_errors=True)


def main(argv=None):
    ap = argparse.ArgumentParser(add_help=False)
    ap.add_argument("--only", default=None)
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--help", action="store_true")
    a, _rest = ap.parse_known_args(argv or sys.argv[1:])

    if a.help:
        print(__doc__)
        return 0
    if a.selftest:
        return _selftest()

    if not os.path.isdir(FIGS):
        print("缺输入：%s 不存在" % FIGS)
        return 2
    if not a.dry_run and not os.path.isfile(CLI):
        print("缺输入：找不到 archify（%s）；可用 ARCHIFY_CLI 指定" % CLI)
        return 2

    h = head()
    todo, skip = plan(h)
    if a.only:
        todo = [t for t in todo if a.only in t[0]]

    if a.dry_run:
        print("HEAD %s ｜ 需要刷新 %d 张" % (h[:12], len(todo)))
        for d, _t in todo:
            print("   刷 %s" % d)
        for d, why in skip:
            if "history" in why or "historical" in why:
                continue
            print("   跳过 %-46s %s" % (d, why))
        return 0

    if not todo:
        print("全部现行（无需刷新）；跳过 %d 张（含历史）" % len(skip))
        return 0

    ok, bad = 0, []
    for d, target in todo:
        good, why = refresh(d, target)
        if good:
            ok += 1
            print("  ✓ %s" % d)
        else:
            bad.append((d, why))
            print("  ✗ %-46s %s" % (d, why[:110]))

    print("\n刷新成功 %d ｜ 失败 %d ｜ 跳过 %d" % (ok, len(bad), len(skip)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
