# -*- coding: utf-8 -*-
"""门登记器（GR1–GR5）：把"新门要改七处"缩成一条命令，并支持回滚。

七处
----
    contract    `check_help_contract.py` 的退出码条目
    count       `check_all.py` 的 `MIN_GUARDS`（按 ROOT/tools 实际门数）
    stamp       `releases/gates-last-run.json` 的运行记录
    tree        `check_all.py` 的 ASCII 树一行
    gates       `release.py` 的 `GATES`
    readme      英文 README 的质量门表行
    readme_cn   中文 README 的质量门表行

判据
----
    GR1 幂等：同一门跑两次，第二次全部"已存在"（比对**先归一 CRLF**）
    GR2 锚点用**正则**取最后一个匹配行（R1471）：原先钉死 `check_refscan`，它一改名七处全废
    GR3 计数基于 ROOT 且不含 runner：`MIN_GUARDS` 只数 `ROOT/tools` 下除 `check_all.py` 外的门
    GR4 可回滚：`--revert` 删除刚插入的行与记录；`count` 报出 old → new 而不是悄悄改
    GR5 回读产物：登记/回滚后**重新读一遍**，把"真的写进去了"印出来

用法
----
    python tools/gate_register.py --name check_xxx --sig "X1–X3" [--zh 中文] [--en English]
    python tools/gate_register.py --name check_xxx --sig "X1–X3" --dry-run
    python tools/gate_register.py --name check_xxx --sig "X1–X3" --revert
    python tools/gate_register.py --selftest

退出码
------
    0 = 已处理（或已回滚）；GR5 回读通过
    1 = 有部位插不上 / 回读不一致
    2 = 缺输入
"""
from __future__ import print_function

import io
import json
import os
import re
import sys
import time

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

ROW_SIGNATURE = "GR1–GR5"

#: 退化/异常发生时**必须说出来**（R1478）：静默降级比失败更难查。
WARNINGS = []

SUPPORTED = ("contract", "count", "stamp", "tree", "gates",
             "readme", "readme_cn")

#: 登记部位 → `add_gate.py --check` 里的部位名（R1474：两处口径只在这里定义）。
AUDIT_NAMES = {
    "contract": "contract",
    "tree": "check_all/tree",
    "gates": "release.GATES",
    "stamp": "gates-last-run.json",
    "readme": "README.md",
    "readme_cn": "README_CN.md",
}

#: 每处用**模式**定位（取**最后一个**匹配行），不钉死某个具体门名（GR2）。
ANCHORS = {
    "contract": ("tools/check_help_contract.py",
                 r'^\s*"tools/check_[a-z0-9_]+\.py": \{$'),
    "tree": ("tools/check_all.py",
             r'^\s*├─▶ check_[a-z0-9_]+\.py'),
    "gates": ("tools/release.py",
              r'^\s*"check_[a-z0-9_]+",$'),
    # **只认质量门表那一种行**（R1555）：带 `\`SIG\`` 才是门表；工具表里的同名行不算。
    "readme": ("README.md", r'^\| `check_[a-z0-9_]+\.py` \| `[A-Z][A-Za-z0-9–]*`'),
    "readme_cn": ("README_CN.md", r'^\| `check_[a-z0-9_]+\.py` \| `[A-Z][A-Za-z0-9–]*`'),
}


def same_block(text, block):
    """块是否已在 text 里 —— **先归一 CRLF**（GR1）。"""
    return block.strip() in text.replace("\r\n", "\n")


def _read(rel):
    path = os.path.join(ROOT, rel)
    if not os.path.isfile(path):
        return None
    return io.open(path, encoding="utf-8", newline="").read()


def _write(rel, text):
    """写回；**`.py` 目标要当场编译校验，坏了就回滚**（R1497）。

    为什么：插错位置往往仍是"合法 Python"（例如把条目插进邻居字典内部），
    语法检查抓不到；但真坏了（括号错位）能被 compile 抓到 —— 这比等别的门
    报 TypeError 早得多。回滚保证"要么改对，要么原样"。
    """
    path = os.path.join(ROOT, rel)
    old = None
    if rel.endswith(".py") and os.path.isfile(path):
        old = io.open(path, encoding="utf-8", newline="").read()
        if old == text:
            return
    io.open(path, "w", encoding="utf-8", newline="").write(text)
    if old is None:
        return
    try:
        compile(text, path, "exec")
    except SyntaxError as _e:
        io.open(path, "w", encoding="utf-8", newline="").write(old)
        WARNINGS.append("%s 写入后会破坏语法（%s），已回滚" % (rel, _e.lineno))


def _find_anchor(lines, pattern):
    """返回**最后一个**匹配行的下标；没有就 None。"""
    hit = None
    for i, ln in enumerate(lines):
        if re.search(pattern, ln):
            hit = i
    return hit


def _insert_after(rel, pattern, block, eof_ok=False):
    """在**最后一个**匹配 `pattern` 的行之后插入（GR2）。

    `eof_ok=True` 只给**行式目标**（README 表行）用：模式没命中就追加到文件末尾，
    并记一条 WARNING —— 代码文件**不许**这样退化（插到末尾会让语法坏掉）。"""
    text = _read(rel)
    if text is None:
        return None
    if same_block(text, block):
        return False
    nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(nl)
    hit = _find_anchor(lines, pattern)
    if hit is None:
        if not eof_ok:
            return None
        WARNINGS.append("%s：锚点未命中，已退化为追加到文件末尾" % rel)
        lines.extend(["", block])
        _write(rel, nl.join(lines))
        return True
    lines[hit + 1:hit + 1] = block.split("\n")
    # **插完要核对"落在哪一节"**（R1558）：README 里同形行不止一处（工具表也有），
    # 锚点一旦变宽，行就会插进错的表 —— 那里离"质量门"这一节很远，肉眼也未必看得出。
    placed = hit + 1
    sect = ""
    for k in range(placed, -1, -1):
        if lines[k].startswith("## "):
            sect = lines[k]
            break
    if rel.endswith(".md") and ("Quality Gates" not in sect and "质量门" not in sect):
        WARNINGS.append("%s：新行插在「%s」之下，不像质量门表 —— 请核对锚点"
                        % (rel, sect.strip()[:40]))
    _write(rel, nl.join(lines))
    return True


def _insert_before_close(rel, opener, closer, block):
    """把 block 插到 `opener` 开始的容器的**闭括号之前**（R1496）。

    锚点是"顶格闭括号"—— 它一定属于**外层容器**，不会撞进某个条目内部
    （R1493 的 `GUARD_CONTRACT` 事故就是这么来的：锚"像条目的行"会插进别的条目）。
    `opener` 例：`GUARD_CONTRACT = {`（closer `}`）、`GATES = (`（closer `)`）。
    """
    text = _read(rel)
    if text is None:
        return None
    if same_block(text, block):
        return False
    nl = "\r\n" if "\r\n" in text else "\n"
    rows = text.split(nl)
    start = None
    for k in range(len(rows)):
        if rows[k].startswith(opener):
            start = k
            break
    if start is None:
        return None
    end = None
    for k in range(start + 1, len(rows)):
        if rows[k].strip() == closer:
            end = k
            break
    if end is None:
        return None
    rows[end:end] = block.split("\n")
    _write(rel, nl.join(rows))
    return True


def _remove_block(rel, block):
    text = _read(rel)
    if text is None:
        return None
    nl = "\r\n" if "\r\n" in text else "\n"
    want = [x.rstrip() for x in block.split("\n") if x.strip()]
    lines = text.split(nl)
    keep, removed, i = [], 0, 0
    while i < len(lines):
        if want and [x.rstrip() for x in lines[i:i + len(want)]] == want:
            i += len(want)
            removed += 1
            continue
        keep.append(lines[i])
        i += 1
    if not removed:
        return False
    _write(rel, nl.join(keep))
    return True


def blocks(name, sig, zh="", en=""):
    """返回 {部位: 块文本}（插入与回滚共用，避免两边漂移）。"""
    fn = name + ".py"
    dash = sig.replace("–", "..")
    return {
        "contract": ('    "tools/%s": {\n'
                     '        0: "%s 全绿",\n'
                     '        1: "有违规",\n'
                     '        2: "缺输入",\n'
                     '    },' % (fn, sig)),
        "tree": "        ├─▶ %s    %s（契约 %s）"
                % (fn, zh or "（待填）", dash),
        "gates": '         "%s",' % name,
        "readme": "| `%s` | `%s` — %s |" % (fn, sig, en or "（待填）"),
        "readme_cn": "| `%s` | `%s` — %s |" % (fn, sig, zh or "（待填）"),
    }


def _count_files():
    tdir = os.path.join(ROOT, "tools")
    return len([f for f in os.listdir(tdir)
                if f.startswith("check_") and f.endswith(".py")
                and f != "check_all.py"])


def _set_count(to=None):
    """把 MIN_GUARDS 设成真实门数，并**同步** gate-count.json 与 PLAN_TRACKER（R1477）。"""
    rel = "tools/check_all.py"
    text = _read(rel)
    if text is None:
        return "**缺 check_all.py**"
    m = re.search(r"MIN_GUARDS = (\d+)", text)
    if not m:
        return "**找不到 MIN_GUARDS**"
    old = int(m.group(1))
    new = _count_files() if to is None else int(to)
    if old != new:
        _write(rel, text.replace("MIN_GUARDS = %d" % old,
                                 "MIN_GUARDS = %d" % new))
    _sync_count_files(new)
    # 图可能比计数**更旧**（上一次登记把图刷成 52，回滚把计数改回 51）——
    # 所以这里**无条件**调一次；跳过逻辑在图指纹里（R1490）。
    _refresh_figures()
    return "已是 %d" % new if old == new else "%d → %d" % (old, new)


#: 门数会印在这两张图上（tests 会核对"图上的门数 == 真实门数"）。
COUNT_FIGURES = ("architecture-module-trace-20261109",
                 "architecture-system-whole-20261109")


def _refresh_figures():
    """门数变了就**顺带重渲染**受影响的两张图（R1485/R1490）。

    为什么放在这里：图上的门数靠 `figures_refresh` 写，而它此前**只能靠人手动跑**。
    为什么还要跳过：重渲染要 5~17 s，而**门数没变时它什么也改不了** —— 先读图上
    已写的「门禁 N 门」，等于真实门数就不跑（R1490 实测：登记/回滚各一次共省 20 s）。
    """
    if not os.path.isdir(os.path.join(ROOT, "flow", "figures")):
        return                       # 临时 ROOT（自证）里没有图，跳过
    want = _count_files()
    stale = []
    for d in COUNT_FIGURES:
        cand = os.path.join(ROOT, "flow", "figures", d, "candidate.json")
        try:
            txt = io.open(cand, encoding="utf-8", errors="replace").read()
        except (IOError, OSError):
            stale.append(d)          # 读不到就当过期
            continue
        m = re.search(r"门禁\s*(\d+)\s*门", txt)
        if not m or int(m.group(1)) != want:
            stale.append(d)
    if not stale:
        return                       # 图上已经是新数，没有可刷的
    import subprocess
    for d in stale:
        try:
            p = subprocess.run([sys.executable, "tools/figures_refresh.py",
                                "--only", d], cwd=ROOT, timeout=180,
                               stdin=subprocess.DEVNULL,
                               stdout=subprocess.PIPE,
                               stderr=subprocess.STDOUT)
            if p.returncode != 0:
                WARNINGS.append("图 %s 重渲染失败（rc=%d）" % (d, p.returncode))
        except (OSError, subprocess.SubprocessError) as _e:
            WARNINGS.append("图 %s 重渲染异常（%s）" % (d, _e))



def _sync_count_files(n):
    """门数的其余两处副本：`flow/gate-count.json` 与 `docs/PLAN_TRACKER.md`。"""
    import jsonsafe
    _sys_dir = os.path.dirname(os.path.abspath(__file__))
    if _sys_dir not in sys.path:
        sys.path.insert(0, _sys_dir)
    jsonsafe.write("flow/gate-count.json",
                   {"gates": n, "ts": time.strftime("%Y-%m-%dT%H:%M:%S"),
                    "_说明": "门数的唯一真相（R1477）；gate_register 在登记/回滚时同步"},
                   root=ROOT)
    doc = "docs/PLAN_TRACKER.md"
    d = _read(doc)
    if d:
        new_d = re.sub(r"(\d+)(\s*道门)", lambda mm: "%d%s" % (n, mm.group(2)), d, count=1)
        if new_d != d:
            _write(doc, new_d)


def _write_json(rel, d):
    """写 JSON 时**沿用原文件行尾**（R1471）：CRLF 文件写成 LF 会整文件翻红。"""
    path = os.path.join(ROOT, rel)
    try:
        old = io.open(path, encoding="utf-8", newline="").read()
    except (IOError, OSError):
        old = ""
    nl = "\r\n" if "\r\n" in old else "\n"
    io.open(path, "w", encoding="utf-8", newline="").write(
        (json.dumps(d, ensure_ascii=False, indent=1, sort_keys=True) + "\n")
        .replace("\n", nl))



def _stamp(name):
    path = os.path.join(ROOT, "releases", "gates-last-run.json")
    try:
        d = json.loads(io.open(path, encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        d = {}
    if name in d:
        return "已存在"
    d[name] = {"at": time.strftime("%Y-%m-%dT%H:%M:%S"), "rc": 0}
    _write_json("releases/gates-last-run.json", d)
    return "已插入"


def _unstamp(name):
    path = os.path.join(ROOT, "releases", "gates-last-run.json")
    try:
        d = json.loads(io.open(path, encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        return "缺文件"
    if name not in d:
        return "本来没有"
    del d[name]
    _write_json("releases/gates-last-run.json", d)
    return "已删除"


def _verify(name, bl, expect=True):
    """GR5 回读：每块要么都在（expect）要么都不在。返回缺失/残留清单。"""
    bad = []
    for key, block in bl.items():
        rel = ANCHORS[key][0]
        text = _read(rel)
        if text is None:
            bad.append("%s:缺文件" % key)
            continue
        present = same_block(text, block)
        if present != expect:
            bad.append("%s:%s" % (key, "该在却不在" if expect else "该删却还在"))
    path = os.path.join(ROOT, "releases", "gates-last-run.json")
    try:
        has = name in json.loads(io.open(path, encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        has = False
    if has != expect:
        bad.append("stamp:%s" % ("该在却不在" if expect else "该删却还在"))
    return bad


def _insert_before_dict_end(rel, dict_name, block):
    """把条目插到 `dict_name = {` 的**外层闭括号之前**（R1495）。

    为什么不用"最后一个 `"tools/check_*.py": {` 行"：那个锚点会撞进**别的条目内部**
    （R1493 实测：插进 `check_parity_registry` 中间 → 字典混入 str 键 → `sorted()` TypeError）。
    锚到外层闭括号是确定的：字典结束一定是一行顶格 `}`。
    """
    text = _read(rel)
    if text is None:
        return None
    if same_block(text, block):
        return False
    nl = "\r\n" if "\r\n" in text else "\n"
    rows = text.split(nl)
    start = None
    for k in range(len(rows)):
        if rows[k].startswith(dict_name + " = {"):
            start = k
            break
    if start is None:
        return None
    end = None
    for k in range(start + 1, len(rows)):
        if rows[k] == "}":
            end = k
            break
    if end is None:
        return None
    rows[end:end] = block.split("\n")
    _write(rel, nl.join(rows))
    return True


def register(name, sig, zh="", en="", places=SUPPORTED):
    bl = blocks(name, sig, zh, en)
    out = []
    for key in places:
        if key == "count":
            out.append((key, _set_count()))
            continue
        if key == "stamp":
            out.append((key, _stamp(name)))
            continue
        if key == "contract":
            # **契约必须插到字典末尾**（R1495）：通用锚点会插进别的条目内部。
            r = _insert_before_dict_end(ANCHORS[key][0], "GUARD_CONTRACT", bl[key])
        elif key == "gates":
            # **发版清单也锚闭括号**（R1496）：锚"最后一个 check_*.py," 会落在
            # 注释块之间（语义没错但位置随意），闭括号是确定的末尾。
            r = _insert_before_close(ANCHORS[key][0], "GATES = (", ")", bl[key])
        else:
            rel, pattern = ANCHORS[key]
            _eof = key in ("readme", "readme_cn")   # 行式目标才允许退化
            r = _insert_after(rel, pattern, bl[key], eof_ok=_eof)
        out.append((key, {True: "已插入", False: "已存在",
                          None: "**找不到锚点**"}.get(r, "?")))
    return out


def revert(name, sig, zh="", en="", places=SUPPORTED):
    bl = blocks(name, sig, zh, en)
    out = []
    for key in places:
        if key == "count":
            # GR4：回滚时按真实门数收口，并**报出 old → new**（不悄悄改）。
            out.append((key, _set_count()))
            continue
        if key == "stamp":
            out.append((key, _unstamp(name)))
            continue
        rel, _pattern = ANCHORS[key]
        r = _remove_block(rel, bl[key])
        out.append((key, {True: "已删除", False: "本来没有",
                          None: "缺文件"}.get(r, "?")))
    return out


def selftest():
    """GR1–GR5：幂等 / 回滚无残留 / 计数 / 回读 —— 都在临时 ROOT 里跑。"""
    import shutil
    import tempfile
    good = bad = 0
    tmp = tempfile.mkdtemp(prefix="gr_")
    saved = globals()["ROOT"]
    globals()["ROOT"] = tmp
    try:
        os.makedirs(os.path.join(tmp, "tools"))
        os.makedirs(os.path.join(tmp, "releases"))
        # fixture **照真实文件的形状写**（R1471）：树的箭头、发版清单的独立行。
        # fixture **必须是合法 Python**（R1497）：`_write` 现在会当场编译校验；
        # 真实的 check_all.py 里树是写在模块 docstring 里的，所以这里也照做。
        fixtures = {
            "tools/check_help_contract.py":
                'GUARD_CONTRACT = {\n    "tools/check_refscan.py": {\n    },\n}\n',
            "tools/check_all.py":
                '"""tree\n        ├─▶ check_refscan.py    x（契约 RF1..RF3）\n"""\n'
                'MIN_GUARDS = 1\n',
            "tools/release.py": 'GATES = (\n         "check_refscan",\n)\n',
            "README.md": "| `check_refscan.py` | x |\n",
            "README_CN.md": "| `check_refscan.py` | x |\n",
            "releases/gates-last-run.json": "{}\n",
            "tools/check_a.py": "x = 1\n",
            "tools/check_b.py": "x = 1\n",
        }
        for rel, txt in fixtures.items():
            io.open(os.path.join(tmp, rel), "w", encoding="utf-8").write(txt)

        first = dict(register("check_zz", "Z1–Z2", "测试", "test"))
        second = dict(register("check_zz", "Z1–Z2", "测试", "test"))
        bl = blocks("check_zz", "Z1–Z2", "测试", "test")

        # ① 首轮全插上（count 起值 1，真实门数 3 = a/b/zz）
        ok_first = (first["contract"] == "已插入" and first["tree"] == "已插入"
                    and first["gates"] == "已插入"
                    and first["readme"] == "已插入"
                    and first["readme_cn"] == "已插入"
                    and first["stamp"] == "已插入"
                    and first["count"] == "1 → 3")
        # **契约条目必须落在字典末尾**（R1495）：插进别的条目内部会让字典混入
        # str 键，`sorted()` 直接 TypeError —— 那是三轮才修好的 bug。
        _c = io.open(os.path.join(tmp, "tools", "check_help_contract.py"),
                     encoding="utf-8").read()
        _inner = _c.split("GUARD_CONTRACT = {", 1)[1]
        # 断言"新条目排在既有条目**之后**"—— 这才是"落在末尾"的可测形式。
        if (_inner.find('"tools/check_zz.py"') > _inner.find('"tools/check_refscan.py"')
                > -1):
            good += 1
        else:
            bad += 1
            print("  [FAIL] 契约条目没落在字典末尾")
        if ok_first:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 首轮登记：%r" % (first,))

        # ② 幂等
        if all(v in ("已存在", "已是 3") for v in second.values()):
            good += 1
        else:
            bad += 1
            print("  [FAIL] 幂等：%r" % (second,))

        # ③ 回读（GR5）
        if _verify("check_zz", bl) == []:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 回读不一致：%r" % (_verify("check_zz", bl),))

        # ④ 回滚无残留
        third = dict(revert("check_zz", "Z1–Z2", "测试", "test"))
        leftover = [k for k, v in third.items()
                    if k != "count" and v not in ("已删除", "本来没有")]
        if not leftover and _verify("check_zz", bl, expect=False) == []:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 回滚残留：%r / %r"
                  % (leftover, _verify("check_zz", bl, expect=False)))
    finally:
        globals()["ROOT"] = saved
        shutil.rmtree(tmp, ignore_errors=True)
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--selftest" in argv:
        return selftest()
    if "--name" not in argv or "--sig" not in argv:
        print("gate_register: 需要 --name check_xxx --sig \"X1–X3\" [--zh ...] [--en ...]")
        return 2
    name = argv[argv.index("--name") + 1]
    sig = argv[argv.index("--sig") + 1]
    zh = argv[argv.index("--zh") + 1] if "--zh" in argv else ""
    en = argv[argv.index("--en") + 1] if "--en" in argv else ""
    bl = blocks(name, sig, zh, en)
    if "--dry-run" in argv:
        for key, blk in bl.items():
            print("  [DRY] %-9s %s" % (key, blk.replace("\n", " ⏎ ")[:92]))
        print("  [DRY] count     MIN_GUARDS = <ROOT/tools 真实门数>")
        print("  [DRY] stamp     {\"%s\": {\"at\": \"<now>\", \"rc\": 0}}" % name)
        return 0
    undoing = "--revert" in argv
    rows = (revert if undoing else register)(name, sig, zh, en)
    for place, act in rows:
        print("  %-9s %s" % (place, act))
    miss = [p for p, a in rows if "锚点" in a]
    if miss:
        print("gate_register: %d 处插不上（锚点模式不匹配）：%s"
              % (len(miss), "、".join(miss)))
        return 1
    # GR5：**回读产物**再宣布成功（R1469 的教训）
    bad = _verify(name, bl, expect=not undoing)
    if bad:
        print("gate_register: 回读不一致：%s" % "、".join(bad))
        return 1
    for _w in WARNINGS:
        print("gate_register: [WARN] " + _w)
    _snap = list(WARNINGS)
    del WARNINGS[:]
    # **降级要留痕**（R1480）：add_gate 会读这个文件，把"上次登记有降级"说出来。
    try:
        import jsonsafe as _js
        _figs = [w for w in _snap if w.startswith("图 ")]
        _rest = [w for w in _snap if not w.startswith("图 ")]
        _js.write("flow/gate-register-last.json",
                  {"ts": time.strftime("%Y-%m-%dT%H:%M:%S"),
                   "warnings": _rest,
                   "figures": _figs})
    except (ImportError, OSError) as _e:
        print("gate_register: 降级留痕没写成（%s）" % _e)
    print("gate_register: %s %d 处，回读通过；核对用 python tools/add_gate.py --check %s"
          % ("已回滚" if undoing else "已登记", len(rows), name))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
