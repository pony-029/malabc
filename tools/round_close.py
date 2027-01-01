# -*- coding: utf-8 -*-
"""**轮次收尾**：一条命令完成「感知 + 成长 + 记本轮 + 打印脑状态三段」。

    python tools/round_close.py --goal "把 lo=i-w 修到 10/10" --result "未达成：范围缩到 27 行"

## 为什么要有它（用户第二次提醒我忘了）

前两轮的报告里我**没有写脑状态** —— 因为"记得写"这件事本身没有任何东西在守。
于是把收尾做成**一条命令**，再由门（`check_brain_growth` 的 BG7）检查
`flow/rounds.jsonl` 的**最后一条**是否与当前知识库一致：

* 不跑 `round_close` → 库变了而轮次记录没变 → BG7 红
* 跑了但没带 `--goal/--result` → BG7 红（"记了什么"必须能读出来）

## 落盘格式（每轮一行）

    {"ts":..., "goal":..., "result":..., "entries":19, "lessons_added":2,
     "brief": {"senses":..., "knowledge":..., "growth":...}}

`lessons_added` 允许为 0（有些轮次纯粹是诊断），但**必须显式写** ——
"这轮没学到东西"是一句结论，而"没写"不是。

退出码：
    0 = 已记录
    1 = 记了但有异议（如知识库条数倒退）
    2 = 缺输入（知识库不存在）
"""
import argparse
import io
import json
import os
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import brain  # noqa: E402

ROUNDS = os.path.join(ROOT, "flow", "rounds.jsonl")


def _head():
    """当前提交的短散列（12 位）。

    为什么要它：台账里的「第 N 轮」如果不带提交号，就无法与代码对账 ——
    实测（R1285）：git 的 `R1278`、路线图的「第 38 轮」、复盘的 `R164`、
    `rounds.jsonl` 的时间戳——四套编号互不映射。带上 head 之后，
    至少新记录能被 `git show <head>` 直接核对。
    """
    try:
        import subprocess
        r = subprocess.run(["git", "rev-parse", "--short=12", "HEAD"],
                           cwd=ROOT, stdin=subprocess.DEVNULL,
                           stdout=subprocess.PIPE,
                           stderr=subprocess.DEVNULL, timeout=30)
        return r.stdout.decode("utf-8", "replace").strip()
    except (OSError, ValueError, subprocess.SubprocessError):
        return ""


def _last_total():
    """上一轮记录里的条数（用于算本轮新增了几条教训）。"""
    if not os.path.isfile(ROUNDS):
        return None
    last = None
    for ln in io.open(ROUNDS, encoding="utf-8"):
        ln = ln.strip()
        if not ln:
            continue
        try:
            last = json.loads(ln)
        except ValueError:
            continue
    return (last or {}).get("entries")


def close(goal, result, note="", step=0, claim="", evidence=None,
          no_lessons=False, attempts=None, attempt_in=None):
    st = brain.senses(write=True)          # 感知先刷新
    cur, _prev, _delta = brain.growth()    # 再记快照
    total = cur["total"]
    prev = _last_total()
    added = None if prev is None else total - prev

    b = brain.brief(multi=True).splitlines()
    rec = {
        "ts": time.strftime("%Y-%m-%d %H:%M:%S"),
        "head": _head(),
        "goal": goal,
        "result": result,
        "entries": total,
        "lessons_added": added,
        "brief": {"senses": b[0] if len(b) > 0 else "",
                  "knowledge": b[1] if len(b) > 1 else "",
                  "growth": b[2] if len(b) > 2 else ""},
    }
    # **本轮失败次数**（R1555）：用于识别"最易错的文件/区块"；None = 没记。
    if attempts is not None:
        rec["attempts"] = int(attempts)
    # **失败落在哪个文件**（R1557）：只有次数无法改进，要能指向最易错的块。
    if attempt_in:
        rec["attempt_in"] = [x.strip() for x in attempt_in.split(",") if x.strip()]
    if note:
        rec["note"] = note
    # R1319（用户定的规范）：**每轮必须留下证据指针** —— 没有证据的"做完了"等于没说。
    rec["evidence"] = [e for e in (evidence or []) if e]
    if no_lessons:
        rec["no_lessons"] = True    # 显式声明：本轮没有新教训（不是"忘了记"）
    if step:
        # R1315：本轮完成的是 CONTEXT.md「下一步」里的第几条（1 起）。
        rec["step"] = int(step)
    if claim:
        # R1318：**当场校验**认领片段是否真在当前「下一步」里。
        # 早先只在渲染时才发现失配（页面上一行小字），那时人已经走了。
        try:
            import context_digest as _C
            if not any(claim in x for x in _C.NEXT_STEPS):
                print("[round] 认领片段不在当前「下一步」里：%r" % claim)
                print("[round] 先把 flow/CONTEXT.md 的列表对齐，或换一个片段；本次**未记录**")
                return 2
        except Exception as _exc:             # noqa: BLE001
            # 拿不到列表就不拦，但**要说出来**（吞掉异常等于"静默通过"）。
            print("[round] 认领校验跳过（%s）" % type(_exc).__name__)
        # R1317：**按内容认领**。序号会随"下一步"重写而漂移（实测指错过一行），
        # 所以认领时同时记下那句话的片段；渲染时按片段找，找不到就明说。
    import jsonsafe as _js
    _js.append_line(ROUNDS, rec)
    return rec


#: 收尾动作表（R1525）：**顺序即语义** —— 先定文字（目录），再出页面（控制台）。
#: 加"刷图"之类只需在这里加一行；每步失败只提示、不判红（收尾不该拦住轮次）。
#: 收尾动作表（R1525/R1531）：**(名字, 脚本, 参数, 开关环境变量或 None)**。
#: 顺序即语义：先定数据（完成度）→ 再定文字（目录）→ 最后出页面（控制台）。
#: 带开关的步骤默认**不跑**（例如刷图要 12 s），设 `=1` 才启用。
FINALIZE_STEPS = (("完成度", "completion_audit.py", (), None),
                  ("目录", "check_doc_flags.py", ("--toc",), None),
                  ("控制台", "dashboard.py", (), None),
                  ("图", "figures_refresh.py", (), "MLC_FINALIZE_FIGURES"),)


def _finalize(argv=None):
    """跑收尾动作（R1519/R1525）。`--dry-run` 只打印表，不执行 —— 便于自证。"""
    here = os.path.dirname(os.path.abspath(__file__))
    dry = "--dry-run" in (argv or [])
    for name, script, args, gate in FINALIZE_STEPS:
        if gate and os.environ.get(gate) != "1":
            if dry:
                print("[round] 收尾步骤：%s 默认跳过（设 %s=1 才跑）"
                      % (name, gate))
            continue
        path = os.path.join(here, script)
        if dry:
            # 顺序的理由要打出来（R1527）：只列步骤名，读者不知道为什么这个次序。
            print("[round] 收尾步骤：%s ← %s %s ｜ 先定数据，再定文字，最后出页面"
                  % (name, script, " ".join(args)))
            continue
        if not os.path.isfile(path):
            print("[round] %s 没刷新（缺 %s）—— 不判红" % (name, script))
            continue
        try:
            import subprocess
            r = subprocess.run([sys.executable, path] + list(args),
                               timeout=60, stdin=subprocess.DEVNULL,
                               stdout=subprocess.PIPE,
                               stderr=subprocess.STDOUT)
            if r.returncode != 0:
                print("[round] %s 没刷新（rc=%d）—— 不判红"
                      % (name, r.returncode))
        except (OSError, subprocess.SubprocessError) as e:
            print("[round] %s 没刷新（%s）—— 不判红" % (name, e))


def _selftest():
    """自证（R1529）：收尾表**顺序即语义**，且每步都必须存在。"""
    bad = good = 0
    names = [t[0] for t in FINALIZE_STEPS]
    if names[:3] == ["完成度", "目录", "控制台"]:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 收尾顺序不对：%r" % (names,))
    here = os.path.dirname(os.path.abspath(__file__))
    miss = [t[1] for t in FINALIZE_STEPS
            if not os.path.isfile(os.path.join(here, t[1]))]
    if not miss:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 收尾脚本不存在：%r" % (miss,))
    # 带开关的步骤默认不跑（R1532）：图那步必须挂环境变量，否则每轮多 12 s。
    gated = [t for t in FINALIZE_STEPS if t[3]]
    if len(gated) == 1 and gated[0][3] == "MLC_FINALIZE_FIGURES":
        good += 1
    else:
        bad += 1
        print("  [FAIL] 可选步骤的开关不对：%r" % ([t[3] for t in gated],))
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    ap = argparse.ArgumentParser(description="轮次收尾：感知+成长+记录")
    # **只读动作不该被业务参数拦住**（R1526）：`--goal/--result` 只有在真正记录
    # 轮次时才必需；`--dry-run` 这种只读模式必须能在不给它们的情况下跑通。
    ap.add_argument("--goal", default=None, help="本轮唯一目标")
    ap.add_argument("--result", default=None, help="达成/未达成，一句话")
    ap.add_argument("--note", default="")
    ap.add_argument("--evidence", default="",
                    help="本轮证据（逗号分隔的路径/读数）；BG9 要求非空")
    ap.add_argument("--no-lessons", action="store_true",
                    help="显式声明本轮没有新教训")
    ap.add_argument("--claim", default="",
                    help="按内容认领：写下本轮做完的那条「下一步」")
    ap.add_argument("--attempt-in", default="",
                    help="失败落在哪些文件（逗号分隔）；配合 --attempts 用")
    ap.add_argument("--attempts", type=int, default=None,
                    help="本轮工具调用失败次数（不填就是没记）")
    ap.add_argument("--step", type=int, default=0,
                    help="本轮完成的是 CONTEXT.md 下一步里的第几条（1 起）")
    ap.add_argument("--selftest", action="store_true",
                    help="自证：断言收尾步骤表与顺序")
    ap.add_argument("--dry-run", action="store_true",
                    help="只打印收尾步骤，不记录轮次、不刷新产物")
    ns = ap.parse_args(argv)

    if getattr(ns, "selftest", False):
        return _selftest()

    if ns.dry_run:
        _finalize(["--dry-run"])
        return 0
    if not ns.goal or not ns.result:
        print("round_close: 记录轮次需要 --goal 与 --result（只读可用 --dry-run）")
        return 2

    ev = [x.strip() for x in (ns.evidence or "").split(",") if x.strip()]
    rec = close(ns.goal, ns.result, ns.note, ns.step, ns.claim, ev,
                no_lessons=ns.no_lessons, attempts=ns.attempts,
                attempt_in=ns.attempt_in)
    if not isinstance(rec, dict):
        # claim 校验失败时 close() 返回 2（未记录）；不能继续当记录去索引。
        return rec if isinstance(rec, int) else 1
    print(rec["brief"]["senses"])
    print(rec["brief"]["knowledge"])
    print(rec["brief"]["growth"])
    if rec.get("step"):
        print("[round] 已标记：CONTEXT.md 下一步第 %d 条完成" % rec["step"])
    print("[round] 已记录：%s ｜ 本轮新增教训 %s 条"
          % (rec["ts"], "首次" if rec["lessons_added"] is None
             else rec["lessons_added"]))
    # **顺带报归并进度**（R1425）：`groups` 是只读索引，覆盖多少条一眼可见，
    # 免得索引随时间悄悄落后（"归并了"与"以为归并了"要能分开）。
    try:
        import json as _json
        _fp = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                           "flow", "failures.json")
        _d = _json.loads(io.open(_fp, encoding="utf-8").read())
        _n = len(_d.get("entries") or [])
        _g = sum(len((v or {}).get("ids") or [])
                 for v in (_d.get("groups") or {}).values())
        print("[round] 归并索引覆盖 %d/%d 条（groups 只做索引，不改条目）" % (_g, _n))
    except (IOError, OSError, ValueError):
        print("[round] 归并索引读不出来（本轮不报覆盖率）")
    _finalize(argv)
    return 0


if __name__ == "__main__":
    sys.exit(main())
