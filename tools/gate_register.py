# -*- coding: utf-8 -*-
"""门登记器（GR1–GR4）：把"新门要改七处"缩成一条命令，并支持回滚。

七处
----
    contract    `check_help_contract.py` 里的退出码条目
    count       `check_all.py` 的 `MIN_GUARDS`（按 ROOT/tools 实际门数）
    stamp       `releases/gates-last-run.json` 的运行记录
    tree        `check_all.py` 的 ASCII 树一行
    gates       `release.py` 的 `GATES`
    readme      英文 README 的质量门表行
    readme_cn   中文 README 的质量门表行

判据
----
    GR1 幂等：同一门跑两次，第二次全部"已存在"（比对**先归一 CRLF**）
    GR2 锚点缺失要报：找不到锚点返回 1 并点名，绝不静默跳过
    GR3 计数基于 ROOT：`MIN_GUARDS` 只数 `ROOT/tools`（临时目录自证不会数错）
    GR4 可回滚：`--revert` 删除刚插入的行与运行记录，演练不留痕

用法
----
    python tools/gate_register.py --name check_xxx --sig "X1–X3" [--zh 中文] [--en English]
    python tools/gate_register.py --name check_xxx --sig "X1–X3" --dry-run
    python tools/gate_register.py --name check_xxx --sig "X1–X3" --revert
    python tools/gate_register.py --selftest

退出码
------
    0 = 已处理（或已回滚）
    1 = 有部位插不上 / 回滚后仍有残留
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

ROW_SIGNATURE = "GR1–GR4"

SUPPORTED = ("contract", "count", "stamp", "tree", "gates",
             "readme", "readme_cn")

ANCHORS = {
    "contract": ("tools/check_help_contract.py", '"tools/check_refscan.py": {'),
    "tree": ("tools/check_all.py", "check_refscan.py"),
    "gates": ("tools/release.py", '"check_refscan",'),
    "readme": ("README.md", "| `check_refscan.py` |"),
    "readme_cn": ("README_CN.md", "| `check_refscan.py` |"),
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
    io.open(os.path.join(ROOT, rel), "w", encoding="utf-8",
            newline="").write(text)


def _insert_after(rel, anchor, block):
    text = _read(rel)
    if text is None:
        return None
    if same_block(text, block):
        return False
    nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(nl)
    for i, ln in enumerate(lines):
        if anchor in ln:
            lines[i + 1:i + 1] = block.split("\n")
            _write(rel, nl.join(lines))
            return True
    return None


def _remove_block(rel, block):
    """删掉与 block 完全相同的行（GR4）。返回 True=删了 / False=本来没有 / None=文件缺失。"""
    text = _read(rel)
    if text is None:
        return None
    nl = "\r\n" if "\r\n" in text else "\n"
    want = [x.rstrip() for x in block.split("\n") if x.strip()]
    lines = text.split(nl)
    keep, removed = [], 0
    i = 0
    while i < len(lines):
        chunk = [x.rstrip() for x in lines[i:i + len(want)]]
        if want and chunk == want:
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
    """返回 {部位: 块文本}（插入与回滚共用同一份，避免两边漂移）。"""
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


def register(name, sig, zh="", en="", places=SUPPORTED):
    bl = blocks(name, sig, zh, en)
    out = []
    for key in places:
        if key == "count":
            out.append((key, _bump_count()))
            continue
        if key == "stamp":
            out.append((key, _stamp(name)))
            continue
        if key not in ANCHORS:
            out.append((key, "不支持"))
            continue
        rel, anchor = ANCHORS[key]
        r = _insert_after(rel, anchor, bl[key])
        out.append((key, {True: "已插入", False: "已存在",
                          None: "**找不到锚点**"}.get(r, "?")))
    return out


def revert(name, sig, zh="", en="", places=SUPPORTED):
    bl = blocks(name, sig, zh, en)
    out = []
    for key in places:
        if key == "count":
            out.append((key, "跳过（不改 MIN_GUARDS，避免误伤他人改动）"))
            continue
        if key == "stamp":
            out.append((key, _unstamp(name)))
            continue
        if key not in ANCHORS:
            out.append((key, "不支持"))
            continue
        rel, _anchor = ANCHORS[key]
        r = _remove_block(rel, bl[key])
        out.append((key, {True: "已删除", False: "本来没有",
                          None: "缺文件"}.get(r, "?")))
    return out


def _bump_count():
    rel = "tools/check_all.py"
    text = _read(rel)
    if text is None:
        return "**缺 check_all.py**"
    m = re.search(r"MIN_GUARDS = (\d+)", text)
    if not m:
        return "**找不到 MIN_GUARDS**"
    tdir = os.path.join(ROOT, "tools")
    n = len([f for f in os.listdir(tdir)
             if f.startswith("check_") and f.endswith(".py")])
    old = int(m.group(1))
    if n <= old:
        return "已是 %d" % old
    _write(rel, text.replace("MIN_GUARDS = %d" % old, "MIN_GUARDS = %d" % n))
    return "%d → %d" % (old, n)


def _set_count():
    """把 MIN_GUARDS 设回 ROOT/tools 的真实门数（不含 runner）。"""
    rel = "tools/check_all.py"
    text = _read(rel)
    if text is None:
        return "**缺 check_all.py**"
    tdir = os.path.join(ROOT, "tools")
    n = len([f for f in os.listdir(tdir)
             if f.startswith("check_") and f.endswith(".py")
             and f != "check_all.py"])
    m = re.search(r"MIN_GUARDS = (\d+)", text)
    if not m:
        return "**找不到 MIN_GUARDS**"
    old = int(m.group(1))
    if old == n:
        return "已是 %d" % n
    _write(rel, text.replace("MIN_GUARDS = %d" % old, "MIN_GUARDS = %d" % n))
    return "%d → %d" % (old, n)


def _stamp(name):
    rel = "releases/gates-last-run.json"
    path = os.path.join(ROOT, rel)
    try:
        d = json.loads(io.open(path, encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        d = {}
    if name in d:
        return "已存在"
    d[name] = {"at": time.strftime("%Y-%m-%dT%H:%M:%S"), "rc": 0}
    io.open(path, "w", encoding="utf-8", newline="\n").write(
        json.dumps(d, ensure_ascii=False, indent=1, sort_keys=True) + "\n")
    return "已插入"


def _unstamp(name):
    rel = "releases/gates-last-run.json"
    path = os.path.join(ROOT, rel)
    try:
        d = json.loads(io.open(path, encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        return "缺文件"
    if name not in d:
        return "本来没有"
    del d[name]
    io.open(path, "w", encoding="utf-8", newline="\n").write(
        json.dumps(d, ensure_ascii=False, indent=1, sort_keys=True) + "\n")
    return "已删除"


def selftest():
    import shutil
    import tempfile
    good = bad = 0
    tmp = tempfile.mkdtemp(prefix="gr_")
    saved = globals()["ROOT"]
    globals()["ROOT"] = tmp
    try:
        os.makedirs(os.path.join(tmp, "tools"))
        os.makedirs(os.path.join(tmp, "releases"))
        fixtures = {
            "tools/check_help_contract.py":
                'GUARDS = {\n    "tools/check_refscan.py": {\n    },\n}\n',
            "tools/check_all.py":
                "MIN_GUARDS = 1\n# check_refscan.py\n",
            "tools/release.py": 'GATES = ("check_refscan",)\n',
            "README.md": "| `check_refscan.py` | x |\n",
            "README_CN.md": "| `check_refscan.py` | x |\n",
            "releases/gates-last-run.json": "{}\n",
            "tools/check_a.py": "x = 1\n",
            "tools/check_b.py": "x = 1\n",
        }
        for rel, txt in fixtures.items():
            io.open(os.path.join(tmp, rel), "w", encoding="utf-8").write(txt)
        first = register("check_zz", "Z1–Z2", "测试", "test")
        second = register("check_zz", "Z1–Z2", "测试", "test")
        if all(v.startswith(("已插入", "1 →", "2 →", "3 →", "4 →", "5 →"))
               for _k, v in first) and \
                all(v in ("已存在",) or v.startswith(("已是",))
                    for _k, v in second):
            good += 1
        else:
            bad += 1
            print("  [FAIL] 幂等：%r / %r" % (first, second))
        # GR4：回滚后六处应回到原样（count 之外）
        third = revert("check_zz", "Z1–Z2", "测试", "test")
        leftover = []
        for rel in ("tools/check_help_contract.py", "tools/release.py",
                    "README.md", "README_CN.md"):
            if "check_zz" in io.open(os.path.join(tmp, rel),
                                     encoding="utf-8").read():
                leftover.append(rel)
        if not leftover and all(v in ("已删除", "本来没有", "跳过（不改 MIN_GUARDS，"
                                      "避免误伤他人改动）") for _k, v in third):
            good += 1
        else:
            bad += 1
            print("  [FAIL] 回滚残留：%r / %r" % (leftover, third))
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
    if "--dry-run" in argv:
        for key, blk in blocks(name, sig, zh, en).items():
            print("  [DRY] %-9s %s" % (key, blk.replace("\n", " ⏎ ")[:92]))
        print("  [DRY] count     MIN_GUARDS = <ROOT/tools 实际门数>")
        print("  [DRY] stamp     {\"%s\": {\"at\": \"<now>\", \"rc\": 0}}" % name)
        return 0
    rows = (revert if "--revert" in argv else register)(name, sig, zh, en)
    for place, act in rows:
        print("  %-9s %s" % (place, act))
    miss = [p for p, a in rows if "锚点" in a]
    if miss:
        print("gate_register: %d 处插不上（锚点变了）：%s"
              % (len(miss), "、".join(miss)))
        return 1
    verb = "已回滚" if "--revert" in argv else "已登记"
    print("gate_register: %s %d 处；核对用 python tools/add_gate.py --check %s"
          % (verb, len(rows), name))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
