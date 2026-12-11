# -*- coding: utf-8 -*-
"""JSON 落盘收口（JS1–JS2）：写 JSON 时**沿用原文件行尾**。

为什么单独一个模块
==================
R1471 实测：`gate_register` 用 `newline="\\n"` 写 `gates-last-run.json`，而该文件是
CRLF ⇒ 回滚之后仍显示 **268 行 diff**。同一个坑在四个工具里各写一遍，谁改谁踩。

判据
----
    JS1 保留行尾：探测原文件用 CRLF 还是 LF，按原样写回（新文件按 LF）
    JS2 原子替换：先写 `.tmp` 再 `os.replace`，写一半崩掉不会留半截 JSON

用法
----
    from jsonsafe import write
    write("releases/gates-last-run.json", data)      # data 是 dict/list

    python tools/jsonsafe.py --selftest
"""
from __future__ import print_function

import io
import json
import os
import sys

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

ROW_SIGNATURE = "JS1–JS2"


def _newline_of(text):
    return "\r\n" if "\r\n" in text else "\n"


def write_path(path, data):
    """按 path 现有行尾写 JSON（绝对路径版；不存在则 LF）。"""
    old = ""
    if os.path.isfile(path):
        try:
            old = io.open(path, encoding="utf-8", newline="").read()
        except (IOError, OSError):
            old = ""
    nl = _newline_of(old)
    text = json.dumps(data, ensure_ascii=False, indent=1, sort_keys=True) + "\n"
    text = text.replace("\n", nl)
    _dir = os.path.dirname(path)
    if _dir:
        # **父目录不存在就建**（R1477）：自证在临时 ROOT 里写 flow/ 时不能炸。
        os.makedirs(_dir, exist_ok=True)
    tmp = path + ".tmp"
    io.open(tmp, "w", encoding="utf-8", newline="").write(text)
    os.replace(tmp, path)
    return len(text.encode("utf-8"))


def append_line(path, obj):
    """向 JSONL **追加一行**（R1481）：同样按现有行尾写，绝不混行尾。"""
    old = ""
    if os.path.isfile(path):
        try:
            old = io.open(path, encoding="utf-8", newline="").read()
        except (IOError, OSError):
            old = ""
    nl = _newline_of(old)
    _dir = os.path.dirname(path)
    if _dir:
        os.makedirs(_dir, exist_ok=True)
    line = json.dumps(obj, ensure_ascii=False) + nl
    io.open(path, "a", encoding="utf-8", newline="").write(line)
    return len(line.encode("utf-8"))


def write(rel, data, root=None):
    """按仓库相对路径写 JSON（沿用原行尾）。"""
    root = root or ROOT
    return write_path(os.path.join(root, rel), data)


def selftest():
    """JS1/JS2：CRLF 文件写回仍是 CRLF；LF 文件写回仍是 LF；且内容可再读。"""
    import shutil
    import tempfile
    good = bad = 0
    tmp = tempfile.mkdtemp(prefix="js_")
    try:
        p = os.path.join(tmp, "a.json")
        io.open(p, "wb").write(b'{\r\n "k": 1\r\n}\r\n')
        write("a.json", {"k": 2}, root=tmp)
        raw = io.open(p, "rb").read()
        if b"\r\n" in raw and b"\n" not in raw.replace(b"\r\n", b""):
            good += 1
        else:
            bad += 1
            print("  [FAIL] CRLF 未保留：%r" % (raw[:40],))
        if json.loads(raw.decode("utf-8"))["k"] == 2:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 内容写错")
        p2 = os.path.join(tmp, "b.json")
        io.open(p2, "wb").write(b'{\n "k": 1\n}\n')
        write("b.json", {"k": 3}, root=tmp)
        raw2 = io.open(p2, "rb").read()
        if b"\r\n" not in raw2:
            good += 1
        else:
            bad += 1
            print("  [FAIL] LF 文件被改成 CRLF")
        if not os.path.isfile(p2) is False:
            pass
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--selftest" in argv:
        return selftest()
    print("jsonsafe: 作为模块使用（from jsonsafe import write）")
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
