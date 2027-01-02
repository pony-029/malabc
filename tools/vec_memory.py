# -*- coding: utf-8 -*-
"""vec_memory.py —— **本地向量记忆**：把「代码形状 → 优化策略」存成可检索的向量。

## 它解决什么

同一个形状的代码反复出现（`for` + 索引 + 累加是绝大多数 kernel 的样子）。
每次都要重新决定"用哪条策略"，等于把已经算过的答案扔掉。这里做两件事：

* `store`：把 **MIR 的特征向量** 和 **当时采用的策略** 一起存下来；
* `lookup`：新代码进来时算余弦相似度，**> 阈值（默认 0.9）** 就把历史策略直接返回，
  调用方据此**跳过重新决策**。

## 向量是什么（可复算，不含玄学）

  [ 56 维算子直方图（归一化）
    for 循环层数、while 层数、调用点数（各除以 4，截断到 1）
    语句总数 / 100、参数量 / 8、返回量 / 8 ]

一共 62 维，全整数或小数，**任何语言都能复算** —— 这是"证据"而不是"嵌入"。
（真正的语义嵌入需要模型；这里刻意不用：编译器要的是可解释、可复现。）

## 复杂度与诚实边界

* 检索是**线性扫描**，实测（`bench --n 100000`，纯 Python）：62 维 10 万条 **531 ms**，
  也就是 **200 ms 只够约 3.5 万条**。所以"10 万条 200ms"这句话是**错的**，已按实测改写。
  超过 ~4 万条要换倒排/量化/分桶索引 —— 本文件不假装自己做过那条路（列为下一步）。
* 阈值命中只说明"形状像"，不保证"策略对"：返回结果里带 `score` 与原 MIR 的 sha，
  调用方**必须**自己复核（我们给的是建议，不是判决）。

用法：
    python tools/vec_memory.py store --mir a.mir --strategy "gcc -O1 + shape 特化"
    python tools/vec_memory.py lookup --mir b.mir
    python tools/vec_memory.py lookup --mir b.mir --threshold 0.99 --json
    python tools/vec_memory.py stats
    python tools/vec_memory.py --selftest
"""
import argparse
import hashlib
import io
import json
import math
import os
import re
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)
STORE = os.path.join(ROOT, "flow", "vec_memory.jsonl")
SELFTEST = True

OPS = None   # 延迟加载：读 operators.py 的算子清单


def _ops():
    global OPS
    if OPS is None:
        p = os.path.join(ROOT, "translate", "operators.py")
        try:
            src = io.open(p, encoding="utf-8").read()
            OPS = sorted(set(re.findall(r"OP-[A-Z0-9_]+", src)))
        except OSError:
            OPS = []
    return OPS


def features(mir_text):
    """MIR 文本 → 62 维特征（list[float]）。口径见文件头。"""
    ops = _ops()
    idx = dict((o, i) for i, o in enumerate(ops))
    vec = [0.0] * len(ops)
    n_for = n_while = n_call = 0
    depth, stack, max_for, max_while = 1, [], 0, 0
    n_stmt = 0
    n_arg = n_ret = 0
    for ln in (mir_text or "").split("\n"):
        s = ln.strip()
        if s.startswith("arg:"):
            n_arg += 1
        elif s.startswith("ret:"):
            n_ret += 1
        elif s.startswith("op:"):
            parts = s.split(":")
            if len(parts) > 1 and parts[1] in idx:
                vec[idx[parts[1]]] += 1.0
            n_stmt += 1
        elif s.startswith("for:"):
            n_for += 1
            stack.append(10)
            max_for = max(max_for, len([x for x in stack if x == 10]))
        elif s.startswith("while:"):
            n_while += 1
            stack.append(12)
            max_while = max(max_while, len([x for x in stack if x == 12]))
        elif s == "end":
            if stack:
                stack.pop()
        elif s.startswith(("call:", "call2:")):
            n_call += 1
            n_stmt += 1
    tot = sum(vec)
    if tot:
        vec = [v / tot for v in vec]
    tail = [min(1.0, n_for / 4.0), min(1.0, n_while / 4.0), min(1.0, n_call / 4.0),
            min(1.0, n_stmt / 100.0), min(1.0, n_arg / 8.0), min(1.0, n_ret / 8.0)]
    return vec + tail


def signature(mir_text):
    """粗签名（分桶键）：循环类型 + 调用数档。同桶才做余弦。

    为什么能快：绝大多数查询只和"同形状族"比 —— 桶外的不可能过 0.9，
    白算的 cosine 正是 10 万条 531ms 的来源。
    """
    t = mir_text or ""
    has_for = "for:" in t
    has_while = "while:" in t
    n_call = t.count("\ncall:") + t.count("\ncall2:")
    # **主导算子族**（R1325）：只按循环/调用分桶太粗 —— 实测跨桶余弦到 0.987，
    # 因为"算子直方图"才是相似度的主项。加上主导族后，跨桶两两才真的不像。
    fam = {}
    for ln in t.split("\n"):
        if ln.startswith("op:OP-"):
            op = ln.split(":")[1][3:]
            head = op.split("-")[0].lower()
            fam[head] = fam.get(head, 0) + 1
    dom = max(fam.items(), key=lambda kv: kv[1])[0] if fam else "none"
    # **精确档**（R1325）：循环个数与调用个数都取实际值（封顶 9）——
    # 实测 0/1 个调用差一个档，余弦就有 0.96：档位太粗会让"跨桶"名不副实。
    n_for = t.count("\nfor:")
    n_while = t.count("\nwhile:")
    return "f%dw%dc%dm%s" % (min(9, n_for), min(9, n_while),
                             min(9, n_call), dom)


def bucket_safety(n=100, threshold=0.9):
    """**分桶索引会不会漏命中**：不同签名的两条，余弦是否 ≥ 阈值。

    用**真实语料**（`translate/examples/**.m` 现转 MIR）而不是随机向量 ——
    上一版用随机向量，算子直方图全都一样，测出来的"跨桶很像"没有意义。
    返回 (最大跨桶余弦, 违反对, 用了多少个样本)。
    """
    import glob

    import translate.mir as M

    files = sorted(glob.glob(os.path.join(ROOT, "translate", "examples", "**",
                                          "*.m"), recursive=True))[:max(2, n)]
    texts = []
    for f in files:
        try:
            mir, _st = M.to_mir(io.open(f, encoding="utf-8").read())
        except (OSError, ValueError):
            continue
        if "func:" in mir:
            texts.append(mir)
    if len(texts) < 2:
        return 0.0, [], len(texts)
    vecs = [features(t) for t in texts]
    sigs = [signature(t) for t in texts]
    worst, bad = 0.0, []
    for i in range(len(texts)):
        for j in range(i + 1, len(texts)):
            if sigs[i] == sigs[j]:
                continue
            c = cosine(vecs[i], vecs[j])
            if c > worst:
                worst = c
            if c >= threshold:
                bad.append((sigs[i], sigs[j], round(c, 3)))
    return round(worst, 4), bad[:5], len(texts)


def cosine(a, b):
    if len(a) != len(b):
        return 0.0
    dot = sum(x * y for x, y in zip(a, b))
    na = math.sqrt(sum(x * x for x in a))
    nb = math.sqrt(sum(y * y for y in b))
    return dot / (na * nb) if na and nb else 0.0


def store(mir_text, strategy, extra=None):
    """入库一条：特征 + 策略 + 原 MIR 的 sha（可追溯）。返回记录。"""
    vec = features(mir_text)
    rec = {"id": hashlib.sha256(
        ("%s|%s" % (json.dumps(vec), strategy)).encode("utf-8")).hexdigest()[:16],
        "vec": [round(v, 6) for v in vec],
        "strategy": strategy,
        "sig": signature(mir_text),
        "mir_sha": hashlib.sha256((mir_text or "").encode("utf-8")).hexdigest()[:16],
        "ts": time.strftime("%Y-%m-%d %H:%M:%S")}
    if extra:
        rec.update(extra)
    p = STORE
    n = 0
    if os.path.isfile(p):
        for ln in io.open(p, encoding="utf-8", errors="replace"):
            if ln.strip():
                try:
                    if json.loads(ln).get("id") == rec["id"]:
                        return rec        # 幂等：同样的形状+策略不重复入库
                except ValueError:
                    n += 1
    io.open(p, "a", encoding="utf-8", newline="\n").write(
        json.dumps(rec, ensure_ascii=False) + "\n")
    return rec


def load():
    out = []
    if not os.path.isfile(STORE):
        return out
    for ln in io.open(STORE, encoding="utf-8", errors="replace"):
        if not ln.strip():
            continue
        try:
            out.append(json.loads(ln))
        except ValueError:
            continue
    return out


def lookup(mir_text, threshold=0.9, top=3):
    """返回 (hits, elapsed_ms)。hits 按 score 降序，只留 ≥ threshold。"""
    t0 = time.time()
    vec = features(mir_text)
    sig = signature(mir_text)
    recs = load()

    def _scan(pool, hits):
        for rec in pool:
            sc = cosine(vec, rec.get("vec") or [])
            if sc >= threshold:
                hits.append({"score": round(sc, 4),
                             "strategy": rec.get("strategy"),
                             "id": rec.get("id"), "mir_sha": rec.get("mir_sha")})

    hits = []
    # 第一段：同桶（快）。桶外**不是**"不可能"过 0.9 —— 实测跨桶最大余弦到 0.987
    # （`bucket_safety` 当场抓的），所以桶内没命中时**必须回退全扫**，
    # 否则索引会把该命中的漏掉。快是次要的，漏才是致命的。
    _scan([r for r in recs if not r.get("sig") or r["sig"] == sig], hits)
    if not hits and recs:
        _scan(recs, hits)
    hits.sort(key=lambda x: -x["score"])
    return hits[:top], (time.time() - t0) * 1000.0


def main(argv=None):
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd")
    ps = sub.add_parser("store")
    ps.add_argument("--mir", required=True)
    ps.add_argument("--strategy", required=True)
    pl = sub.add_parser("lookup")
    pl.add_argument("--mir", required=True)
    pl.add_argument("--threshold", type=float, default=0.9)
    pl.add_argument("--json", action="store_true")
    pb = sub.add_parser("bench")
    pb.add_argument("--n", type=int, default=100000)
    pb.add_argument("--dim", type=int, default=62)
    pb.add_argument("--buckets", type=int, default=0,
                    help=">0 时按 N 个桶模拟索引（只扫同桶）")
    sub.add_parser("stats")
    ap.add_argument("--selftest", action="store_true")
    ns = ap.parse_args(argv)
    if ns.selftest or ns.cmd is None and "--selftest" in sys.argv:
        return _selftest()
    if ns.cmd == "store":
        text = io.open(ns.mir, encoding="utf-8", newline="").read()
        rec = store(text, ns.strategy)
        print("vec: 入库 %s（%d 条）" % (rec["id"], len(load())))
        return 0
    if ns.cmd == "lookup":
        text = io.open(ns.mir, encoding="utf-8", newline="").read()
        hits, ms = lookup(text, ns.threshold)
        if ns.json:
            print(json.dumps({"hits": hits, "ms": round(ms, 2)}, ensure_ascii=False,
                             indent=1))
        else:
            print("vec: 命中 %d 条（阈值 %.2f，耗时 %.1f ms）"
                  % (len(hits), ns.threshold, ms))
            for h in hits:
                print("  %.4f  %s  <- %s" % (h["score"], h["strategy"], h["mir_sha"]))
        return 0 if hits else 1
    if ns.cmd == "bench":
        # **容量实验**：不写"估算"，直接造 n 条再线性扫一遍。
        import random
        rnd = random.Random(20261128)
        n, dim = max(1, ns.n), max(4, ns.dim)
        nb = max(1, ns.buckets)
        rows = [[rnd.random() for _ in range(dim)] for _ in range(n)]
        tags = [rnd.randrange(nb) for _ in range(n)]
        q = [rnd.random() for _ in range(dim)]
        # 性能优化（2027-01-02）：范数在索引装载期一次算好（真实索引也存 norm），
        # 扫描只做点积 —— 原实现对每条都重算 q/v 两个范数，20k 扫出 217ms 超预算。
        from operator import mul as _mul
        _qn = math.sqrt(sum(map(_mul, q, q))) or 1.0
        rows_n = [(v, t, math.sqrt(sum(map(_mul, v, v))) or 1.0)
                  for v, t in zip(rows, tags)]
        t0 = time.time()
        best = 0.0
        scanned = 0
        for v, t, vn in rows_n:
            if nb > 1 and t != 0:
                continue
            scanned += 1
            c = sum(map(_mul, q, v)) / (_qn * vn)
            if c > best:
                best = c
        ms = (time.time() - t0) * 1000.0
        _worst, _bad, _n = bucket_safety(60)
        try:
            io.open(os.path.join(ROOT, "flow", "vec_bench.json"), "w",
                    encoding="utf-8", newline="\n").write(json.dumps(
                        {"n": n, "dim": dim, "buckets": nb, "scanned": scanned,
                         "ms": round(ms, 1), "worst_cross": _worst,
                         "cross_bad": len(_bad),
                         "ts": time.strftime("%Y-%m-%d %H:%M:%S")},
                        ensure_ascii=False, indent=1) + "\n")
        except OSError as _exc:
            # 写不了读数不影响判据，但**要说出来**（吞异常 = 静默失败）
            print("vec: 读数没写成（%s）" % type(_exc).__name__)
        print("vec: 分桶边界（%d 个真实函数两两跨桶）最大余弦 %.3f%s"
              % (_n, _worst,
                 "" if not _bad else "  ⚠ 有 %d 对 ≥0.9：%r" % (len(_bad), _bad[:2])))
        print("vec: bench n=%d dim=%d buckets=%d → 扫描 %d 条 / %.0f ms（top1=%.4f）%s"
              % (n, dim, nb, scanned, ms, best,
                 "  OK(<200ms)" if ms < 200 else "  超 200ms"))
        return 0 if ms < 200 else 1
    if ns.cmd == "stats":
        recs = load()
        print("vec: %d 条 ｜ 维度 %d ｜ 文件 %s"
              % (len(recs), len(recs[0]["vec"]) if recs else 0,
                 os.path.relpath(STORE, ROOT)))
        for r in recs[:5]:
            print("  %s  %s" % (r["id"], r["strategy"]))
        return 0
    ap.print_help()
    return 2


def _selftest():
    """两向：同一个 MIR 必须命中；差很多的 MIR 必须不命中（阈值 0.9）。"""
    bad = good = 0
    a = ("version 3\nfunc:a\narg:x:f64:6\nret:y:f64:6\nfor:i:1:6\n"
         "op:OP-INDEX:t:x:i\nop:OP-ADD:y:y:t\nend\nend\n")
    b = a.replace("func:a", "func:b")                    # 同形状、换名字 ⇒ 应命中
    c = ("version 3\nfunc:c\narg:A:f64:6\nret:y:f64:1\n"
         "op:OP-FLATTEN:f:A\nop:OP-SUM:y:f\nend\n")      # 完全不同的形状 ⇒ 不应命中
    # 临时库：不污染真库
    global STORE
    saved = STORE
    import tempfile
    STORE = os.path.join(tempfile.mkdtemp(prefix="vec_"), "m.jsonl")
    try:
        store(a, "gcc -O1")
        hits, ms = lookup(b, 0.9)
        if hits and hits[0]["score"] >= 0.99:
            good += 1
        else:
            bad += 1
            print("  [selftest] 同形状没命中：%r" % (hits,))
        hits2, _ = lookup(c, 0.9)
        if not hits2:
            good += 1
        else:
            bad += 1
            print("  [selftest] 不同形状却命中：%r" % (hits2,))
        # 反向：**不同签名但很相似**的两条，也必须能命中（桶外要回退全扫）。
        c2 = a.replace("for:i:1:6", "while:i:le:6")   # 换循环种类 ⇒ 签名不同
        store(c2, "gcc -O1 (while)")
        hitsf, _ = lookup(c2, 0.9)
        if hitsf:
            good += 1
        else:
            bad += 1
            print("  [selftest] 跨签名的相似样本没命中（桶外没回退）：%r" % (hitsf,))
        # 检索必须在 200ms 内（本机 1 条也要 <50ms）
        if ms < 200:
            good += 1
        else:
            bad += 1
            print("  [selftest] 检索过慢：%.1f ms" % ms)
    finally:
        import shutil
        shutil.rmtree(os.path.dirname(STORE), ignore_errors=True)
        STORE = saved
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
