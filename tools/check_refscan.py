# -*- coding: utf-8 -*-
"""跨模块引用门（RF1–RF3）：`<模块>.<属性>` 必须真实存在，且**不许 import 被扫模块**。

为什么单独成门（而不是留在 pytest 里）
======================================
`test_r1453` 已经证明了这套分析可行（含遮蔽判定）。但它只在跑整套 `tests/` 时才执行，
而"搬家漏改引用"是**每次改动都可能引入**的问题 —— 它应该跟着门禁走。

判据
----
    RF1 引用存在：`tools/*.py` 的顶层名必须覆盖所有 `<模块>.<属性>` 的引用
    RF2 不执行：扫描过程**不许 import** 任何被扫模块（`build_vsix` 一 import 就构建+安装）
    RF3 遮蔽不误报：局部变量（dict / for / except-as）同名时不算模块引用

用法
----
    python tools/check_refscan.py            # 扫全仓 tools + tests
    python tools/check_refscan.py --json     # 机器可读
    python tools/check_refscan.py --selftest

退出码
------
    0 = RF1–RF3 全绿
    1 = 有引用指向不存在的属性
    2 = 缺输入（找不到 tools/ 或 refscan 模块）
"""
from __future__ import print_function

import json
import os
import sys

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

ROW_SIGNATURE = "RF1–RF3"

#: 判据标题（H2b 要求前缀在源码里"发得出"）。
FAMILY_DOC = {
    "RF1 引用存在": "每个 <模块>.<属性> 都要在 tools/*.py 的顶层名里存在",
    "RF2 不执行": "扫描不许 import 被扫模块（build_vsix 一 import 就构建并安装）",
    "RF3 遮蔽不误报": "局部变量同名时不算模块引用",
}

#: 输入面声明（见 `gate_cache` 文档「READS」一节）：指纹由它派生。
READS = (
    "tools/*.py",
    "tests/*.py",
)


def _sys_path():
    for p in (ROOT, HERE):
        if p not in sys.path:
            sys.path.insert(0, p)


#: [模块数, 被扫文件数] —— 只用于报告（不参与判据）
_LAST_SCAN = [0, 0]

def scan(dirs=("tools", "tests")):
    """返回 (problems, rows)。"""
    _sys_path()
    try:
        import refscan
    except ImportError as e:
        return ["RS0 导不进 refscan：%s" % e], []
    tools_dir = os.path.join(ROOT, "tools")
    if not os.path.isdir(tools_dir):
        return ["RS0 找不到 tools/"], []
    mods = refscan.modules_from_tools(tools_dir)
    paths = []
    for rel in dirs:
        d = os.path.join(ROOT, rel)
        if not os.path.isdir(d):
            continue
        paths += [os.path.join(d, f) for f in sorted(os.listdir(d))
                  if f.endswith(".py")]
    bad = refscan.missing_refs(paths, mods)
    rows = [{"file": f, "ref": r} for f, r in bad]
    _LAST_SCAN[0] = len(mods)
    _LAST_SCAN[1] = len(paths)
    problems = ["RF1 %s：%s 不存在" % (f, r) for f, r in bad]
    # RS2：refscan 里不许出现 import 被扫模块的调用（`import_module`/`__import__`）
    src = ""
    try:
        src = open(os.path.join(tools_dir, "refscan.py"), encoding="utf-8").read()
    except (IOError, OSError) as _e:
        problems.append("RF2 读不到 tools/refscan.py（%s）" % _e)
    for tok in ("import_module(", "__import__("):
        if tok in src:
            problems.append("RF2 refscan.py 里出现 %s —— 扫描不许执行被扫模块" % tok)
    return problems, rows


def selftest():
    """两向自证：好样本放行、坏样本必须被抓。"""
    good = bad = 0
    _sys_path()
    try:
        import refscan
    except ImportError:
        print('SELFTEST COUNTS {"bad": 1, "good": 0}')
        print("  [FAIL] 导不进 refscan")
        return 1
    import ast as _ast

    NL = chr(10)

    # ① 好样本：遮蔽 → 不算引用缺失
    ok_src = NL.join(['def f(d):',
                      '    brain = d.get("brain") or {}',
                      '    return brain.get("x")']) + NL
    m = {"brain": {"get"}}
    tmp = os.path.join(ROOT, "flow", "_rs_selftest_ok.py")
    io_open = __import__("io").open
    io_open(tmp, "w", encoding="utf-8").write(ok_src)
    try:
        got = refscan.missing_refs([tmp], m)
    finally:
        os.remove(tmp)
    if not got:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 遮蔽样本被误报：%r" % (got,))

    # ② 坏样本：真缺失必须被抓
    bad_src = NL.join(['def h():',
                       '    return brain.definitely_missing()']) + NL
    io_open(tmp, "w", encoding="utf-8").write(bad_src)
    try:
        got2 = refscan.missing_refs([tmp], m)
    finally:
        os.remove(tmp)
    if got2:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 真缺失没被抓到")

    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def _write_help(text):
    try:
        sys.stdout.write(text)
        sys.stdout.flush()
        return True
    except Exception:                                  # noqa: BLE001
        return False


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--help" in argv or "-h" in argv:
        if not _write_help(__doc__):
            return 2
        return 0
    if "--selftest" in argv:
        return selftest()
    problems, rows = scan()
    if "--json" in argv:
        print(json.dumps({"signature": ROW_SIGNATURE, "rows": rows,
                          "problems": problems, "ok": not problems},
                         ensure_ascii=False, indent=1))
        return 0 if not problems else 1
    if problems:
        for p in problems:
            print("  - " + p)
        print("check_refscan: %d 项不合规" % len(problems))
        return 1
    print("check_refscan: OK（%s 全绿：%d 个模块 / %d 个文件，引用零缺失；扫描不 import）"
          % (ROW_SIGNATURE, _LAST_SCAN[0], _LAST_SCAN[1]))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
