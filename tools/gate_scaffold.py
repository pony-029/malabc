# -*- coding: utf-8 -*-
"""门骨架生成器（GS1–GS2）：把"新门长什么样"固化成模板，而不是靠记忆。

模板在 `tools/_gate_scaffold.py.tmpl` —— **单独一个文件**，因为把整份骨架
塞进 Python 字符串时，换行与引号的转义几乎每次都会写错（R1460 实录：
连续三次生成出 `SyntaxError` 的骨架）。

用法
----
    python tools/gate_scaffold.py --name check_xxx --sig "X1–X3"
    python tools/gate_scaffold.py --selftest

判据
----
    GS1 不覆盖：目标已存在就拒绝（并说明），绝不静默改写别人的门
    GS2 生成物可跑：写完**立刻** compile 一遍；编不过就把文件删掉并报错

退出码
------
    0 = 已生成（或无需生成）
    1 = 目标已存在 / 生成物不可编译（已回滚）
    2 = 缺输入（缺模板或参数）
"""
from __future__ import print_function

import io
import os
import sys

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
TMPL = os.path.join(HERE, "_gate_scaffold.py.tmpl")

ROW_SIGNATURE = "GS1–GS2"


def make(name, sig):
    """返回 (路径, 说明, ok)。"""
    if not name.startswith("check_"):
        return None, "门名要以 check_ 开头", False
    if not os.path.isfile(TMPL):
        return None, "缺模板 %s" % TMPL, False
    path = os.path.join(ROOT, "tools", name + ".py")
    if os.path.exists(path):
        return path, "%s 已存在（不覆盖）" % os.path.basename(path), False
    first = sig.replace("–", "-").split("-")[0].strip()
    text = io.open(TMPL, encoding="utf-8").read()
    text = text.replace("@NAME@", name).replace("@SIG@", sig)
    text = text.replace("@FIRST@", first)
    io.open(path, "w", encoding="utf-8", newline="").write(text)
    # **写完立刻编译**（GS2）：骨架自己都编不过，就别留给下一个人。
    try:
        compile(text, path, "exec")
    except SyntaxError as e:
        os.remove(path)
        return None, "生成物不可编译，已回滚：%s" % e, False
    return path, "已生成 %s" % os.path.basename(path), True


def selftest():
    good = bad = 0
    # ① 好样本：生成到临时名，必须可编译；用完删掉
    name = "check_zz_scaffold_probe"
    path, why, ok = make(name, "ZZ1–ZZ2")
    if ok and os.path.isfile(path):
        good += 1
        os.remove(path)
    else:
        bad += 1
        print("  [FAIL] 生成失败：%s" % why)
    # ② 坏样本：已存在的目标必须拒绝
    if os.path.isfile(os.path.join(ROOT, "tools", "check_ane.py")):
        _p, _why, _ok = make("check_ane", "A1–A2")
        if not _ok:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 覆盖了已存在的 check_ane.py")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--selftest" in argv:
        return selftest()
    if "--name" not in argv or "--sig" not in argv:
        print("gate_scaffold: 需要 --name check_xxx --sig \"X1–X3\"")
        return 2
    name = argv[argv.index("--name") + 1]
    sig = argv[argv.index("--sig") + 1]
    path, why, ok = make(name, sig)
    print("gate_scaffold: %s" % why)
    if ok:
        print("gate_scaffold: 下一步 1) 填 FAMILY_DOC 与 scan() 2) "
              "python tools/add_gate.py --check %s" % name)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
