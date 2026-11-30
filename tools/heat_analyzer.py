# -*- coding: utf-8 -*-
"""heat_analyzer.py —— **静态热度分析**：在 MIR 上给循环/调用算 heat_score，并把标签注回 MIR。

## 它算的是什么（口径写死，可复算）

对每个函数，从 MIR 语句流里数：

    热度 = 10^(所在循环深度) × 该语句的权重

  * `op:` 权重 1，`call:` / `call2:` 权重 3（跨函数跳转比普通算子贵）；
  * `for:` 的循环体按 **×10** 计入，`while:` 按 **×12**（while 的迭代次数通常不可静态判定，
    按"更可能长期驻留"处理 —— 这是**启发式**，写在名字里，不假装是测量值）；
  * 函数内 `call` 到本文件的其它函数时，把**被调方的热度 ×0.5** 加进来（只算一层，防环）；
  * 最后线性归一到 `0..1000`（`min(1000, round(h))`）。

所以它是**静态启发式**，不是运行期采样：同一份 MIR 永远得到同一个分。
真正的运行期热点（分支命中率、真实迭代次数）不在本工具的射程内 —— 这里只回答
"哪些地方**值得**插计数器"。

## 注入什么

在每个函数的 `arg:/ret:` 之后写一行：

    # @m2c hotspot: true, heat_score: 950, kind: while_nest

`m2c` 会把 `# @m2c ...` 原样带到 C 的函数头（`mir.rs` 的 `notes` + `emit.rs`），
于是**标签在最终 C 里可见**，而不只是在 MIR 里。

用法：
    python tools/heat_analyzer.py --mir flow/demo/demo.mir          # 打印排名
    python tools/heat_analyzer.py --mir x.mir --apply --out y.mir   # 注入标签
    python tools/heat_analyzer.py --mir x.mir --apply               # 原地改写
    python tools/heat_analyzer.py --selftest
"""
import argparse
import io
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)
SELFTEST = True

#: 循环体的放大倍数（for / while）。
FOR_MUL = 10
WHILE_MUL = 12
#: 调用语句的权重（跳转比普通算子贵）。
CALL_W = 3
#: 被调方热度的折扣（只算一层，够了；再深就是"猜测调用次数"）。
CALLEE_DISCOUNT = 0.5


def parse(mir_text):
    """MIR 文本 → [{name, args, rets, lines}]；只做本工具需要的部分。"""
    funcs, cur = [], None
    for ln in (mir_text or "").split("\n"):
        s = ln.rstrip()
        if s.startswith("func:"):
            cur = {"name": s[5:].strip(), "lines": [], "args": 0, "rets": 0}
            funcs.append(cur)
            continue
        if cur is None:
            continue
        if s.startswith("arg:"):
            cur["args"] += 1
        elif s.startswith("ret:"):
            cur["rets"] += 1
        cur["lines"].append(s)
    return funcs


def score_func(lines, depth_mul=1):
    """算一个函数的热度（未归一）+ 它含哪些语句类型。

    深度用**栈**回退（`end` 弹一层），不用整除 —— 整除在 for/while 混排时
    会把 `depth // 12` 后再 `// 10` 算错，误差会一路累积。
    """
    total = 0.0
    kinds = set()
    depth = 1
    stack = []
    for s in lines:
        if s.startswith(("for:", "while:")):
            stack.append(FOR_MUL if s.startswith("for:") else WHILE_MUL)
            depth *= stack[-1]
            kinds.add("loop")
            continue
        if s == "end":
            if stack:
                depth //= stack.pop()
            continue
        if s.startswith("op:"):
            total += 1.0 * depth
            kinds.add("op")
        elif s.startswith(("call:", "call2:")):
            total += float(CALL_W) * depth
            kinds.add("call")
    return total, kinds


def analyze(mir_text, cap=1000):
    """返回 [{name, raw, heat, kind, callers}]，按 heat 降序。"""
    funcs = parse(mir_text)
    raw = {}
    kinds = {}
    for f in funcs:
        r, k = score_func(f["lines"])
        raw[f["name"]] = r
        kinds[f["name"]] = k
    # 被调方折扣（一层）
    callees = {}
    for f in funcs:
        names = []
        for s in f["lines"]:
            m = re.match(r"^call2?:([^:]+):([^:]+):", s)
            if m:
                names.append(m.group(2))
        callees[f["name"]] = names
    total = {}
    for f in funcs:
        t = raw[f["name"]]
        for c in callees[f["name"]]:
            t += CALLEE_DISCOUNT * raw.get(c, 0.0)
        total[f["name"]] = t
    # **绝对**热度：`min(cap, round(raw))`。按"本文件最大值"归一会让
    # 单函数的文件永远 1000（与另一个 1 条算子的文件同分）—— 那不可比较。
    out = []
    for f in funcs:
        h = min(cap, int(round(total[f["name"]])))
        k = kinds[f["name"]]
        if "loop" in k and any(s.startswith("while:") for s in f["lines"]):
            kind = "while_nest" if any(s.startswith("for:") for s in f["lines"]) else "while"
        elif "loop" in k:
            kind = "for"
        elif "call" in k:
            kind = "call_host"
        else:
            kind = "flat"
        out.append({"name": f["name"], "raw": round(total[f["name"]], 2),
                    "heat": h, "kind": kind, "args": f["args"], "rets": f["rets"]})
    out.sort(key=lambda x: -x["heat"])
    return out


def _threshold():
    """判定阈值：读 `flow/heat_stats.json` 的 p90（缺文件就 30）。

    阈值**跟着语料走**：语料热分布变了，`--stats` 重写 JSON，注入时就用新值
    —— 不再是一个写死的常量（R1332）。
    """
    import json
    p = os.path.join(ROOT, "flow", "heat_stats.json")
    try:
        d = json.load(io.open(p, encoding="utf-8"))
        v = int(d.get("p90") or 0)
        return v if v > 0 else 30
    except (OSError, ValueError):
        return 30


def inject(mir_text, rows, threshold=0):
    """把标签写回 MIR：插在**每个函数**的 `ret:` 之后（`func:` 之后才属于这个函数）。"""
    by = dict((r["name"], r) for r in rows)
    out, cur = [], None
    pending = False          # 本函数是否已经写过标签（幂等）
    for ln in (mir_text or "").split("\n"):
        s = ln.rstrip()
        if s.startswith("func:"):
            cur = s[5:].strip()
            pending = False
            out.append(ln)
            continue
        if s.startswith("# @m2c hotspot"):
            pending = True   # 已有标签：不再重复插（否则每次跑都多一行）
            out.append(ln)
            continue
        # 标签插在参数/返回值声明之后、第一条语句之前
        if cur and s and not s.startswith(("arg:", "ret:", "#")):
            r = by.get(cur)
            if (not pending) and r and r["heat"] >= threshold and r["heat"] > 0:
                out.append("# @m2c hotspot: true, heat_score: %d, kind: %s, "
                           "hot_threshold: %d"
                           % (r["heat"], r["kind"], _threshold()))
            cur = None
        out.append(ln)
    return "\n".join(out)


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--mir", default="")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--out", default="")
    ap.add_argument("--threshold", type=int, default=0)
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--stats", action="store_true",
                    help="统计语料 heat 分布（p50/p75/p90）并写 flow/heat_stats.json")
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest:
        return _selftest()
    if ns.stats:
        return _stats()
    if not ns.mir or not os.path.isfile(ns.mir):
        print("heat: 缺 --mir <file>")
        return 2
    text = io.open(ns.mir, encoding="utf-8", newline="").read()
    rows = analyze(text)
    if ns.json:
        print(json.dumps(rows, ensure_ascii=False, indent=1))
    else:
        for r in rows:
            print("  %-16s heat=%-4d kind=%-10s raw=%s"
                  % (r["name"], r["heat"], r["kind"], r["raw"]))
    if ns.apply:
        new = inject(text, rows, ns.threshold)
        dst = ns.out or ns.mir
        io.open(dst, "w", encoding="utf-8", newline="\n").write(new)
        print("heat: 已注入 %d 个函数 -> %s" % (len(rows), os.path.relpath(dst, ROOT)))
    return 0


def _stats():
    """语料 heat 分位 → 判定阈值该定在哪（R1329：30 就是 p90，写死也要有出处）。"""
    import glob
    import json

    import translate.mir as M

    hs = []
    for f in glob.glob(os.path.join(ROOT, "translate", "examples", "**", "*.m"),
                       recursive=True):
        try:
            mir, _st = M.to_mir(io.open(f, encoding="utf-8", errors="replace").read())
        except (OSError, ValueError):
            continue
        for r in analyze(mir):
            if r["heat"] > 0:
                hs.append(r["heat"])
    hs.sort()
    n = len(hs)
    if not n:
        print("heat: 没有可统计的样本")
        return 1
    p50, p75, p90 = hs[n // 2], hs[int(n * 0.75)], hs[int(n * 0.90)]
    print("heat: n=%d  p50=%d  p75=%d  p90=%d  max=%d"
          % (n, p50, p75, p90, hs[-1]))
    io.open(os.path.join(ROOT, "flow", "heat_stats.json"), "w",
            encoding="utf-8", newline="\n").write(json.dumps(
                {"n": n, "p50": p50, "p75": p75, "p90": p90, "max": hs[-1]},
                ensure_ascii=False, indent=1) + "\n")
    return 0


def _selftest():
    """两向：有循环的必须比平铺高；注入必须幂等；标签必须能被 m2c 带进 C。"""
    bad = good = 0
    flat = "version 3\nfunc:a\narg:x:f64:4\nret:y:f64:4\nop:OP-ABS:y:x\nend\n"
    loop = ("version 3\nfunc:b\narg:x:f64:4\nret:y:f64:4\nfor:i:1:4\n"
            "op:OP-ABS:y:x\nop:OP-ADD:y:y:x\nop:OP_MUL:y:y:x\nend\nend\n")
    ra, rb = analyze(flat)[0], analyze(loop)[0]
    if rb["raw"] > ra["raw"] and ra["kind"] == "flat" and rb["kind"] == "for":
        good += 1
    else:
        bad += 1
        print("  [selftest] 循环没有比平铺更热：%r %r" % (ra, rb))
    # 幂等：注入两次，标签只应出现一次
    once = inject(loop, analyze(loop))
    twice = inject(once, analyze(loop))
    if once.count("hotspot: true") == 1 and twice.count("hotspot: true") == 1:
        good += 1
    else:
        bad += 1
        print("  [selftest] 注入不幂等：%d / %d"
              % (once.count("hotspot: true"), twice.count("hotspot: true")))
    # 标签必须出现在 m2c 的 C 输出里（这是"注入"与"自我安慰"的分界）
    m2c = os.path.join(ROOT, "rust", "m2c", "target", "release", "m2c.exe")
    if os.path.isfile(m2c):
        import subprocess
        import tempfile
        d = tempfile.mkdtemp(prefix="heat_")
        p = os.path.join(d, "h.mir")
        io.open(p, "w", encoding="utf-8", newline="\n").write(once)
        try:
            r = subprocess.run([m2c, "emit", "--mir", p], cwd=ROOT,
                               stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                               stderr=subprocess.STDOUT, timeout=120)
            out = (r.stdout or b"").decode("utf-8", "replace")
            if "/* @m2c hotspot:" in out:
                good += 1
            else:
                bad += 1
                print("  [selftest] C 里没有 hotspot 标签")
        finally:
            import shutil
            shutil.rmtree(d, ignore_errors=True)
    else:
        bad += 1
        print("  [selftest] 缺 m2c.exe，无法验证标签透传")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
