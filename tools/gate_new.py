# -*- coding: utf-8 -*-
"""一条命令加一道门（GN1–GN2）：骨架 → 登记七处 → 审计。

为什么要有它
============
加门原本是三步：`gate_scaffold --name` → `gate_register --name` → `add_gate --check`。
三步各自都能用，但**顺序要人记**；顺序记错就会出现"骨架在、登记没做"或反过来。

判据
----
    GN1 顺序固定：生成（已存在则跳过）→ 登记 → 审计，且任何一步失败即停
    GN2 结果要能被复核：结尾必须打印 `add_gate --check` 的结论，而不是"看起来成了"

用法
----
    python tools/gate_new.py --name check_xxx --sig "X1–X3" [--zh 中文] [--en English]
    python tools/gate_new.py --name check_xxx --sig "X1–X3" --revert

退出码
------
    0 = 三步都过
    1 = 中途失败（会指出是哪一步）
    2 = 缺输入
"""
from __future__ import print_function

import os
import subprocess
import sys

SELFTEST = False

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

ROW_SIGNATURE = "GN1–GN2"


def _run(args):
    # **必须带 stdin 与 timeout**（S1/S2）：本仓有真实挂死案例。
    p = subprocess.run([sys.executable] + args, cwd=ROOT, timeout=180,
                       stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT)
    return p.returncode, p.stdout.decode("utf-8", "replace")


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--name" not in argv or "--sig" not in argv:
        print("gate_new: 需要 --name check_xxx --sig \"X1–X3\"")
        return 2
    name = argv[argv.index("--name") + 1]
    sig = argv[argv.index("--sig") + 1]
    extra = [x for i, x in enumerate(argv) if i and argv[i - 1] in ("--zh", "--en")]
    keep = []
    for flag in ("--zh", "--en"):
        if flag in argv:
            keep += [flag, argv[argv.index(flag) + 1]]
    undoing = "--revert" in argv

    steps = []
    if not undoing:
        steps.append(("生成骨架", ["tools/gate_scaffold.py", "--name", name,
                                   "--sig", sig]))
    steps.append(("登记七处", ["tools/gate_register.py", "--name", name,
                               "--sig", sig] + keep
                  + (["--revert"] if undoing else [])))
    if not undoing:
        # 回滚后审计必然报"缺 6 处"，那是**预期**，不是失败（R1472 实测）。
        steps.append(("审计", ["tools/add_gate.py", "--check", name]))

    for i, (label, args) in enumerate(steps, 1):
        rc, out = _run(args)
        tail = [ln for ln in out.splitlines() if ln.strip()][-2:]
        print("[%d/3] %s rc=%d" % (i, label, rc))
        for ln in tail:
            print("      " + ln[:100])
        if rc != 0 and not (i == 1 and "已存在" in out):
            print("gate_new: 第 %d 步失败（%s）" % (i, label))
            return 1
    print("gate_new: %s 三步完成（回滚后审计会显示缺几处，这是预期的）"
          % name)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
