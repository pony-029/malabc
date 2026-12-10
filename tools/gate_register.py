# -*- coding: utf-8 -*-
"""门登记器（GR1–GR3）：把"新门要改六处"缩成一条命令，**分批支持**。

为什么分批
==========
R1464 两次把整段登记逻辑塞进 `gate_scaffold.py`，两次都失败（`NameError`、CRLF 下
幂等比对永远不命中）。所以这次改成：**从空文件写起**，先只支持三处稳定部位
（合同 / 门数 / 运行记录），跑通再扩。剩余部位由 `add_gate.py --check` 报告。

判据
----
    GR1 幂等：同一门跑两次，第二次全部"已存在"（比对**先归一换行**）
    GR2 锚点缺失要报：找不到锚点就返回 1 并点名，绝不静默跳过
    GR3 计数基于 ROOT：`MIN_GUARDS` 只数 `ROOT/tools` 下的门（临时目录自证才不会数错）

用法
----
    python tools/gate_register.py --name check_xxx --sig "X1–X3"
    python tools/gate_register.py --name check_xxx --sig "X1–X3" --places contract,count
    python tools/gate_register.py --selftest

退出码
------
    0 = 请求的部位都已登记
    1 = 有部位插不上（锚点变了）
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

ROW_SIGNATURE = "GR1–GR3"

#: 本版支持的五处（README 两行由 `add_gate.py --check` 报告）
SUPPORTED = ("contract", "count", "stamp", "tree", "gates")

ANCHORS = {
    "contract": ("tools/check_help_contract.py", '"tools/check_refscan.py": {'),
    "tree": ("tools/check_all.py", "check_refscan.py"),
    "gates": ("tools/release.py", '"check_refscan",'),
}


def same_block(text, block):
    """块是否已在 text 里 —— **先归一 CRLF**（R1465）。

    仓库是 CRLF 而块是 LF：直接 `in` 永远不命中，于是第二次登记会重复插入。
    """
    return block.strip() in text.replace("\r\n", "\n")


def _insert_after(rel, anchor, block):
    path = os.path.join(ROOT, rel)
    if not os.path.isfile(path):
        return None
    text = io.open(path, encoding="utf-8", newline="").read()
    if same_block(text, block):
        return False
    nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(nl)
    for i, ln in enumerate(lines):
        if anchor in ln:
            lines[i + 1:i + 1] = block.split("\n")
            io.open(path, "w", encoding="utf-8", newline="").write(nl.join(lines))
            return True
    return None


def _contract(name, sig):
    block = ('    "tools/%s.py": {\n'
             '        0: "%s 全绿",\n'
             '        1: "有违规",\n'
             '        2: "缺输入",\n'
             '    },' % (name, sig))
    return _insert_after(*ANCHORS["contract"], block=block), "contract"


def _count(name, sig):
    path = os.path.join(ROOT, "tools", "check_all.py")
    if not os.path.isfile(path):
        return None, "count"
    text = io.open(path, encoding="utf-8", newline="").read()
    m = re.search(r"MIN_GUARDS = (\d+)", text)
    if not m:
        return None, "count"
    tdir = os.path.join(ROOT, "tools")
    n = len([f for f in os.listdir(tdir)
             if f.startswith("check_") and f.endswith(".py")])
    old = int(m.group(1))
    if n <= old:
        return False, "count"
    io.open(path, "w", encoding="utf-8", newline="").write(
        text.replace("MIN_GUARDS = %d" % old, "MIN_GUARDS = %d" % n))
    return True, "count"


def _stamp(name, sig):
    path = os.path.join(ROOT, "releases", "gates-last-run.json")
    try:
        d = json.loads(io.open(path, encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        d = {}
    if name in d:
        return False, "stamp"
    d[name] = {"at": time.strftime("%Y-%m-%dT%H:%M:%S"), "rc": 0}
    io.open(path, "w", encoding="utf-8", newline="\n").write(
        json.dumps(d, ensure_ascii=False, indent=1, sort_keys=True) + "\n")
    return True, "stamp"


def _tree(name, sig):
    block = ("        ├─▶ %s.py    （待填）（契约 %s）"
             % (name, sig.replace("–", "..")))
    return _insert_after(*ANCHORS["tree"], block=block), "tree"


def _gates(name, sig):
    block = '         "%s",' % name
    return _insert_after(*ANCHORS["gates"], block=block), "gates"


ARMS = {"contract": _contract, "count": _count, "stamp": _stamp,
        "tree": _tree, "gates": _gates}


def register(name, sig, places=SUPPORTED):
    out = []
    for key in places:
        fn = ARMS.get(key)
        if fn is None:
            out.append((key, "不支持（本版只做 %s）" % "/".join(SUPPORTED)))
            continue
        r, _ = fn(name, sig)
        out.append((key, {True: "已插入", False: "已存在",
                          None: "**找不到锚点**"}.get(r, "?")))
    return out


def _preview(key, name, sig):
    """返回即将插入的文本（不写文件）。"""
    if key == "contract":
        return ('    "tools/%s.py": {\n        0: "%s 全绿",\n'
                '        1: "有违规",\n        2: "缺输入",\n    },' % (name, sig))
    if key == "tree":
        return ("        ├─▶ %s.py    （待填）（契约 %s）"
                % (name, sig.replace("–", "..")))
    if key == "gates":
        return '         "%s",' % name
    if key == "count":
        return "MIN_GUARDS = <ROOT/tools 实际门数>"
    if key == "stamp":
        return '{"<name>": {"at": "<now>", "rc": 0}}'
    return ""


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
        io.open(os.path.join(tmp, "tools", "check_help_contract.py"), "w",
                encoding="utf-8").write(
                    'GUARDS = {\n    "tools/check_refscan.py": {\n    },\n}\n')
        io.open(os.path.join(tmp, "tools", "check_all.py"), "w",
                encoding="utf-8").write("MIN_GUARDS = 1\n# check_refscan.py\n")
        io.open(os.path.join(tmp, "tools", "release.py"), "w",
                encoding="utf-8").write('GATES = ("check_refscan",)\n')
        io.open(os.path.join(tmp, "releases", "gates-last-run.json"), "w",
                encoding="utf-8").write("{}\n")
        # 造两个门文件，让 count 能数到 3
        for extra in ("check_a.py", "check_b.py"):
            io.open(os.path.join(tmp, "tools", extra), "w",
                    encoding="utf-8").write("x = 1\n")
        first = register("check_zz", "Z1–Z2")
        second = register("check_zz", "Z1–Z2")
        if all(v == "已插入" for _k, v in first) and \
                all(v == "已存在" for _k, v in second):
            good += 1
        else:
            bad += 1
            print("  [FAIL] 幂等：%r / %r" % (first, second))
        # GR2：缺锚点必须报
        os.remove(os.path.join(tmp, "tools", "check_help_contract.py"))
        third = register("check_zz2", "Z1–Z2", places=("contract",))
        if third and "锚点" in third[0][1]:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 缺文件没报锚点缺失：%r" % (third,))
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
        print("gate_register: 需要 --name check_xxx --sig \"X1–X3\"")
        return 2
    name = argv[argv.index("--name") + 1]
    sig = argv[argv.index("--sig") + 1]
    places = SUPPORTED
    if "--places" in argv:
        places = tuple(argv[argv.index("--places") + 1].split(","))
    if "--dry-run" in argv:
        # **只读预览**（R1466）：演练时不必先备份再还原。
        for key in places:
            blk = _preview(key, name, sig)
            print("  [DRY] %-8s %s" % (key, (blk or "（无预览）").replace("\n", " ⏎ ")[:90]))
        return 0
    rows = register(name, sig, places)
    for place, act in rows:
        print("  %-10s %s" % (place, act))
    miss = [p for p, a in rows if "锚点" in a]
    if miss:
        print("gate_register: %d 处插不上：%s" % (len(miss), "、".join(miss)))
        return 1
    print("gate_register: 已处理 %d 处（本版支持 %s）；剩余部位用 "
          "python tools/add_gate.py --check %s 看"
          % (len(rows), "/".join(SUPPORTED), name))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
