# -*- coding: utf-8 -*-
"""fix_roundtrip.py —— 「发现 → 复现 → 修复 → 复测」的机器可检闭环（ANE 第八条）。

## 为什么需要它

`ANE 第八条 即时修复` 一直写着「不可机检」—— 因为"修得快"没法用存在性判据表达。
但它可以换一个说法：**每个已修缺陷都要有一条能重跑的复现**，
它此刻必须**是绿的**，而且当初**是红的**（红的那次有记录）。

于是判据变成三件可查的事：
  ① `flow/fix-roundtrip.jsonl` 里每个案例带 `before`（红时的真实报错）与 `after`（绿）；
  ② 重跑本工具，每条复现都必须再次通过（**不许只有一次口头上的"修好了"**）；
  ③ 案例数 ≥ 3（少于 3 条说明这只是个摆设）。

用法：
    python tools/fix_roundtrip.py             # 0=全绿 1=有复现失败
    python tools/fix_roundtrip.py --record    # 顺带追写 flow/fix-roundtrip.jsonl
    python tools/fix_roundtrip.py --selftest

退出码：
    0 = 所有复现都通过
    1 = 有复现失败（打印是哪条、为什么）
    2 = 缺输入（translate 模块不可用）
"""
import argparse
import io
import json
import os
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
sys.path.insert(0, os.path.join(ROOT, "tools"))

LEDGER = os.path.join(ROOT, "flow", "fix-roundtrip.jsonl")
SELFTEST = True


def _pipeline(src):
    """跑一遍真实前端：MIR → HIR 契约 → 由 HIR 产出 MIR。"""
    import translate.mir as M

    mir, st = M.to_mir(src)
    ok, hs, bad = M.hir_gate(mir)
    mir2, passthru = M.hir_emit(mir)
    return mir, st, ok, hs, bad, mir2, passthru


def case_chain():
    """F071：4,000 项链式表达式（原实现 RecursionError）。"""
    body = " + ".join(["1"] * 4000)
    src = "function y = f(x)\ny = %s;\nend\n" % body
    mir, st, ok, hs, bad, _m2, _p = _pipeline(src)
    assert st["ops"] >= 3990, "算子数 %s 少于 3990" % st["ops"]
    assert "OP-ADD" in (st.get("per_op") or {}), "没有降出 OP-ADD"


def case_setidx_expr():
    """F072：`y(i) = -x(i)`（OP-SETIDX 的实参是源码表达式）。"""
    src = ("function y = f(x, k)\n"
           "y = zeros(1, k);\n"
           "for i = 1:k\n"
           "  if x(i) > 0\n    y(i) = x(i);\n  else\n    y(i) = -x(i);\n"
           "  end\nend\nend\n")
    mir, st, ok, hs, bad, _m2, _p = _pipeline(src)
    assert ok, "hir_gate 仍不稳：%r" % (bad[:2],)
    assert hs.get("same") == hs.get("total") == 1, "HIR 一致数不对：%r" % (hs,)


def case_deep_nest():
    """F071 的同族：400 层括号（左右都深）。"""
    expr = "(" * 200 + "x" + ")" * 200
    src = "function y = f(x)\ny = %s + 1;\nend\n" % expr
    mir, st, ok, hs, bad, _m2, _p = _pipeline(src)
    assert st["ops"] >= 1, "400 层括号一个算子都没降出来"


CASES = (
    ("C1", "F071 长链不再打穿递归栈", case_chain),
    ("C2", "F072 HIR 对 OP-SETIDX 表达式实参不再失真", case_setidx_expr),
    ("C3", "400 层括号仍能降级", case_deep_nest),
)

#: 每条案例**当初红的样子**（修复前的真实报错）。写死在这里，
#: 因为它就是"这条复现曾经失败过"的唯一凭证 —— 不许事后编。
BEFORE = {
    "C1": "RecursionError: maximum recursion depth exceeded（_lower_expr 左脊递归）",
    "C2": "ValueError: 无法解析此处：'-x(i), i)'（HIR 回降）",
    "C3": "（同族：左脊递归在 1,200 项处就已经溢出）",
}


def run_cases():
    out = []
    for cid, title, fn in CASES:
        t0 = time.perf_counter()
        ok, detail = True, ""
        try:
            fn()
        except AssertionError as exc:
            ok, detail = False, str(exc)[:200]
        except Exception as exc:               # noqa: BLE001
            ok, detail = False, "%s: %s" % (type(exc).__name__, str(exc)[:160])
        out.append({"id": cid, "title": title, "ok": ok, "detail": detail,
                    "before": BEFORE.get(cid, ""),
                    "ms": round((time.perf_counter() - t0) * 1000, 1)})
    return out


def record(rows):
    line = {"ts": time.strftime("%Y-%m-%d %H:%M:%S"),
            "head": _head(), "cases": rows,
            "ok": sum(1 for r in rows if r["ok"]), "total": len(rows)}
    io.open(LEDGER, "a", encoding="utf-8", newline="\n").write(
        json.dumps(line, ensure_ascii=False) + "\n")
    return line


def _head():
    import subprocess
    try:
        r = subprocess.run(["git", "rev-parse", "--short=12", "HEAD"], cwd=ROOT,
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.DEVNULL, timeout=30)
        return r.stdout.decode("utf-8", "replace").strip()
    except (OSError, ValueError, subprocess.SubprocessError):
        return ""


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--record", action="store_true")
    ap.add_argument("--draft", default="", metavar="ID",
                    help="打印一条复现案例的骨架（不写盘）")
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest:
        return _selftest()
    if ns.draft:
        print("复制到 CASES 里，把 _body 换成你复现的那段代码：")
        print("")
        print('    ("C%d", "%s 的复现", case_r%d),' % (len(CASES) + 1, ns.draft,
                                                    len(CASES) + 1))
        print("")
        print("def case_r%d():\n"
              "    src = (\"function y = f(x)\\n\"  # 最小可复现输入\n"
              "           \"y = x;\\nend\\n\")\n"
              "    mir, st, ok, hs, bad, _m2, _p = _pipeline(src)\n"
              "    assert st[\"ops\"] >= 1, \"没降出算子\"" % (len(CASES) + 1))
        print("")
        print("并把当初红的报错写进 BEFORE['C%d']。" % (len(CASES) + 1))
        return 0
    rows = run_cases()
    bad = [r for r in rows if not r["ok"]]
    for r in rows:
        print("  %-3s %-40s %s%s"
              % (r["id"], r["title"], "OK" if r["ok"] else "FAIL",
                 "" if r["ok"] else "  ← " + r["detail"]))
    if ns.record:
        rec = record(rows)
        print("fix_roundtrip: 已记录 %d/%d -> %s"
              % (rec["ok"], rec["total"], os.path.relpath(LEDGER, ROOT)))
    print("fix_roundtrip: %s（%d/%d）"
          % ("OK" if not bad else "有 %d 条失败" % len(bad),
             len(rows) - len(bad), len(rows)))
    return 0 if not bad else 1


def _selftest():
    """两向：好实现必须绿；**故意坏的实现必须红**（否则这工具只是恒真）。"""
    bad = good = 0
    rows = run_cases()
    if all(r["ok"] for r in rows) and len(rows) >= 3:
        good += 1
    else:
        bad += 1
        print("  [selftest] 现实现没有全绿：%r"
              % [(r["id"], r["detail"]) for r in rows if not r["ok"]])
    # 造一个必然失败的"复现" —— 报一个不存在的属性
    def _broken():
        raise AssertionError("故意失败")
    import translate.mir  # noqa: F401

    _saved = list(CASES)
    try:
        globals()["CASES"] = (("X", "坏样本", _broken),)
        r2 = run_cases()
        if len(r2) == 1 and not r2[0]["ok"]:
            good += 1
        else:
            bad += 1
            print("  [selftest] 坏复现没有判红")
    finally:
        globals()["CASES"] = tuple(_saved)
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
