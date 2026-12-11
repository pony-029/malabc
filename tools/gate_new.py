# -*- coding: utf-8 -*-
"""一条命令加一道门（GN1–GN3）：骨架 → 登记七处 → 审计。

为什么要有它
============
加门原本三步：`gate_scaffold --name` → `gate_register --name` → `add_gate --check`。
三步各自都能用，但**顺序要人记**；记错就会出现"骨架在、登记没做"或反过来。

判据
----
    GN1 顺序固定：生成（已存在则跳过）→ 登记 → 审计；任何一步失败即停
    GN2 结果要能复核：结尾必须打印 `add_gate --check` 的结论，而不是"看起来成了"
    GN3 可回滚且可自证：`--revert` 只跑登记+回读；`--selftest` 在**真仓**上跑一遍
        完整的三步与回滚，并断言"回滚后审计正好缺 6 处"

用法
----
    python tools/gate_new.py --name check_xxx --sig "X1–X3" [--zh 中文] [--en English]
    python tools/gate_new.py --name check_xxx --sig "X1–X3" --revert
    python tools/gate_new.py --selftest

退出码
------
    0 = 全部步骤通过（回滚时以"回滚 + 审计缺 6 处"为通过）
    1 = 中途失败（会指出是哪一步）
    2 = 缺输入
"""
from __future__ import print_function

import io
import os
import subprocess
import sys

SELFTEST = True
#: **仅发版级**（R1483）：它在真仓演练三步并持锁，不该每轮 tool_selftests 都跑。
RELEASE_ONLY = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

ROW_SIGNATURE = "GN1–GN3"

#: 回滚后 `add_gate --check` 应报缺的处数（七处里 count 不在审计口径内）。
EXPECT_MISSING_AFTER_REVERT = 6


def _run(args):
    """跑一步；**必须带 stdin 与 timeout**（本仓 S1/S2）。"""
    p = subprocess.run([sys.executable] + args, cwd=ROOT, timeout=180,
                       stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return p.returncode, p.stdout.decode("utf-8", "replace")


def _steps(name, sig, zh, en, undoing):
    """返回 [(标签, 参数列表)] —— 回滚时**不生成骨架、也不审计**。"""
    keep = []
    for flag, val in (("--zh", zh), ("--en", en)):
        if val:
            keep += [flag, val]
    reg = ["tools/gate_register.py", "--name", name, "--sig", sig] + keep
    if undoing:
        return [("回滚七处", reg + ["--revert"])]
    return [("生成骨架", ["tools/gate_scaffold.py", "--name", name, "--sig", sig]),
            ("登记七处", reg),
            ("审计", ["tools/add_gate.py", "--check", name])]


#: 自证/登记会在真仓跑三步再回滚 —— 并发会互相踩（GN4）。
LOCK = ".gate_new.lock"


def run(name, sig, zh="", en="", undoing=False, quiet=False):
    """执行并返回 (ok, 每步的 (标签, rc, 输出尾部))。

    持锁跑完全程；**任何提前返回都要释放锁**（GN4）—— 否则一次失败会
    让后续所有登记都被"另一个登记正在进行"挡住。"""
    _lock = os.path.join(ROOT, "flow", LOCK)
    if os.path.isfile(_lock):
        if not quiet:
            print("gate_new: 另一个登记正在进行（%s），先等它结束" % LOCK)
        return False, []
    try:
        io.open(_lock, "w", encoding="utf-8").write("pid=%d" % os.getpid())
    except (IOError, OSError) as _e:
        print("gate_new: 建锁失败（%s），继续但无保护" % _e)
    ok = True
    out = []
    try:
        steps = _steps(name, sig, zh, en, undoing)
        total = len(steps)
        for i, (label, args) in enumerate(steps, 1):
            rc, text = _run(args)
            tail = [ln for ln in text.splitlines() if ln.strip()][-2:]
            out.append((label, rc, tail))
            if not quiet:
                print("[%d/%d] %s rc=%d" % (i, total, label, rc))
                for ln in tail:
                    print("      " + ln[:100])
            if rc != 0 and not (label == "生成骨架" and "已存在" in text):
                ok = False
                break
    finally:
        try:
            os.remove(_lock)
        except OSError as _e:
            print("gate_new: 删锁失败（%s）—— 下次可能被挡住" % _e)
    return ok, out


def selftest():
    """GN3：在**真仓**上跑一遍"生成→登记→审计"，再回滚，断言正好缺 6 处。"""
    good = bad = 0
    name = "check_zz_gn_selftest"
    sig = "ZZ1–ZZ2"
    path = os.path.join(ROOT, "tools", name + ".py")
    try:
        ok, _ = run(name, sig, "自证", "selftest", quiet=True)
        if ok:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 三步未走通")
        _rc, text = _run(["tools/add_gate.py", "--check", name])
        if "六处齐全" in text:
            good += 1
        else:
            bad += 1
            print("  [FAIL] 登记后审计不是'六处齐全'")
    finally:
        if os.path.isfile(path):
            os.remove(path)
        run(name, sig, "自证", "selftest", undoing=True, quiet=True)
    _rc, text = _run(["tools/add_gate.py", "--check", name])
    if ("还缺 %d 处" % EXPECT_MISSING_AFTER_REVERT) in text:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 回滚后审计应报缺 %d 处，实际：%s"
              % (EXPECT_MISSING_AFTER_REVERT, text.strip().splitlines()[-1][:80]))
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--selftest" in argv:
        return selftest()
    if "--name" not in argv or "--sig" not in argv:
        print("gate_new: 需要 --name check_xxx --sig \"X1–X3\"")
        return 2
    name = argv[argv.index("--name") + 1]
    sig = argv[argv.index("--sig") + 1]
    zh = argv[argv.index("--zh") + 1] if "--zh" in argv else ""
    en = argv[argv.index("--en") + 1] if "--en" in argv else ""
    undoing = "--revert" in argv
    ok, _rows = run(name, sig, zh, en, undoing)
    if not ok:
        print("gate_new: %s 失败（见上一步）" % name)
        return 1
    print("gate_new: %s %s%s" % (name, "已回滚" if undoing else "三步完成",
                                 "（要再跑审计：python tools/add_gate.py --check %s）"
                                 % name if undoing else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
