# -*- coding: utf-8 -*-
"""逐用例耗时落盘（R1356）。

为什么要有它：套件跑到 90% 之后会**中途退出**，而 `--durations` 只在
"正常结束"时打印 —— 于是"哪条用例慢/哪条把会话带走"永远看不到。
本钩子在**每条用例结束时就追加一行**到 `flow/test-durations.jsonl`
（`flush` 到磁盘），所以哪怕进程被杀，现场也留下来。

用法：
    python -m pytest tests -q          # 跑完看 flow/test-durations.jsonl
    python tools/test_durations.py     # 汇总：最慢的 20 条 / 未正常结束的那条

它**不改任何判据**：只观察，不干预；写盘失败也不影响测试结果。
"""
import faulthandler
import io
import json
import os
import time

# **崩溃要留栈**（R1359）：pytest 在 ~88% 处"整条进程消失"、失败清单 0 条 ——
# 那是进程级死亡（C 层段错误 / 解释器被杀），不是用例判红。faulthandler 会在
# 进程死时把 Python 栈打到 stderr，把"死在哪"从不可知变成可查。
faulthandler.enable()

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "flow", "test-durations.jsonl")

_T0 = {}


def pytest_runtest_setup(item):
    _T0[item.nodeid] = time.time()


def pytest_runtest_logreport(report):
    # ⚠ **只认 call 阶段**（R1356 实测纠错）：早先也认 setup，于是每条的计时在
    # setup 结束时就被 pop 掉 —— 928 条只记出 8.7 秒，而套件实际 15 分钟。
    # 慢在 fixture 建/拆与 teardown 的，会被单独记成 `setup`/`teardown` 行。
    if report.when not in ("call", "setup", "teardown"):
        return
    if report.when == "setup":
        # setup 只登记起点；真正的耗时要等 call（或 setup 失败）再算
        if report.failed or report.skipped:
            t0 = _T0.pop(report.nodeid, None)
            if t0 is None:
                return
        else:
            return
    else:
        t0 = _T0.pop(report.nodeid, None)
        if t0 is None:
            return
    try:
        os.makedirs(os.path.dirname(OUT), exist_ok=True)
        with io.open(OUT, "a", encoding="utf-8", newline="\n") as fh:
            fh.write(json.dumps({"ts": time.strftime("%Y-%m-%d %H:%M:%S"),
                                 "nodeid": report.nodeid,
                                 "s": round(time.time() - t0, 2),
                                 "outcome": report.outcome},
                                ensure_ascii=False) + "\n")
            fh.flush()
    except OSError as exc:
        # 不许静默（ANE 第七条）：写不进去也要说出来，否则"计时突然没了"查无实据
        print("conftest: 耗时没写成（%s）" % type(exc).__name__, flush=True)
