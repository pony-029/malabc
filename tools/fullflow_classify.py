# -*- coding: utf-8 -*-
"""**三段链路失败分类器**：把 3 180 例里没过的那批，逐例说清「卡在哪、为什么」。

    python tools/fullflow_classify.py --corpus <目录> --out flow/fullflow-classify.json
    python tools/fullflow_classify.py --n 3180 --jobs 12 --out flow/fullflow-classify.json
    python tools/fullflow_classify.py --selftest

## 它回答什么

`flow/fullflow.json` 只给总数（3180 例里 2715 过 = 85.4%），**没给 465 个失败长什么样**
（findings 里那句「279 个全是二维数组」是更早一次 3 000 例的旧结论，与当前计数对不上）。
本工具做两件事：

1. 用 `three_links_report.analyze_one`（同一条三段链路）逐例跑；
2. 把失败**分成**：解析/未映射 → m2c 生成失败 → gcc 编译失败 → 生成物跑不出数 →
   算子序列变化，并按文件名里的形状族（mat4x4 / mat2x3 / …）聚合。

## 判定口径

逐例记录 `link1`（MIR 零未映射）· `link2`（m2c→C→gcc→跑出数）· `link3`（C 反推回的算子多重集不变）。
本工具只**复用** `analyze_one` 的结论并分类，不改它的判定。

## 退出码

    0 = 分类完成（或 --selftest 通过）
    1 = 自检失败
    2 = 缺输入（没有语料 / 目录不存在）
"""
import argparse
import io
import json
import math
import os
import re
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
if HERE not in sys.path:
    sys.path.insert(0, HERE)
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

ROW_SIGNATURE = "CL1–CL2"


def _shape_of(name):
    """从 gen_cases 的文件名里取形状族：`000000_add_scalar_scalar_v0` → `scalar`。

    取第一次 `_<形状>_` / `_<形状>_v` 的写法：形状名都在 op 后面。取不到就 `?`。
    """
    base = name[:-2] if name.endswith(".m") else name
    parts = base.split("_")
    for p in parts:
        if p in ("scalar", "vec1", "vec3", "vec8", "vec16", "vec32", "vec64",
                 "mat2x3", "mat4x4", "bcast", "row", "col"):
            return p
    return "?"


def _vm_values(mir_text):
    """R1575：用参考解释器 `mir_eval` 跑一遍 MIR，返回第一函数返回数组的扁平值；算不了 None。"""
    try:
        from translate import mir_eval as E
        funcs = E.parse(mir_text)
        if not funcs:
            return None
        # 无形状注解入参与 C main 的 `assumed shape [4]`（1..4）同口径（R1587）
        out = E.run_all(funcs, shapeless=E.Arr([1.0, 2.0, 3.0, 4.0],
                                                [4])).get(funcs[0].name)
        if not out:
            return None
        vals = []
        for arr in out:
            if arr is None or not hasattr(arr, "data"):
                return None
            vals.extend(arr.data)
        return vals
    except Exception:        # noqa: BLE001 - VM 算不了就 skip，不影响三段判定
        return None


def _c_values(run_full):
    """从 C main 的 stdout 里取 `f: <数值…>`；跳过/unimplemented 返回 None。"""
    for ln in (run_full or "").replace("\r\n", "\n").splitlines():
        m = re.match(r"^([A-Za-z_]\w*):\s*(.+)$", ln.strip())
        if not m or m.group(1) != "f":
            continue
        body = m.group(2).strip()
        low = body.lower()
        if "unimplemented" in low or "skipped" in low:
            return None
        # R1594/B2：MinGW `printf("%.17g", NaN)` 输出 `-nan(ind)` / `nan` 等平台写法；
        # 归一并接受为 float('nan')，否则 VM 对拍会把 0/0 这类 NaN 结果错判成 skip。
        vals = []
        for tok in body.split():
            if re.match(r"^[-+]?nan(\(.*\))?$", tok, re.I):
                vals.append(float("nan"))
                continue
            try:
                vals.append(float(tok))
            except ValueError:
                return None
        return vals
    return None


def _vm_compare(rec):
    """VM（mir_eval）与 C 输出逐值比对：ok / mismatch / skip。

    只有 link1+link2 都 ok 才比；VM 算不了（缺算子实现/不可驱动）标 skip。
    数值不一致会把该例归入失败类「⑦ 数值不一致（VM vs C）」——三段链路"能跑"
    不等于"跑对"，这是 R1575 补的那道数值关。
    """
    if rec.get("link1") != "ok" or rec.get("link2") != "ok":
        return "skip"
    cvals = _c_values(rec.get("run_full") or rec.get("run") or "")
    vvals = _vm_values(rec.get("mir") or "")
    if cvals is None or vvals is None:
        return "skip"
    if len(cvals) != len(vvals):
        return "mismatch"
    for x, y in zip(cvals, vvals):
        if math.isnan(x) and math.isnan(y):
            continue
        if math.isinf(x) or math.isinf(y):
            if x != y:
                return "mismatch"
            continue
        if not math.isclose(x, y, rel_tol=1e-9, abs_tol=1e-12):
            return "mismatch"
    return "ok"


def classify(rec):
    """把一条 analyze_one 的记录归到一个类别（纯函数，可自检）。"""
    # R1594/C2：前端形状/策略拒收要单列为 ④，不算通过，也不混进 ② MLC_ERR。
    if "reject:" in (rec.get("mir") or "") or "skipped (reject:" in (rec.get("run") or ""):
        return "④ 策略拒收（前端拒绝/不支持特性）"
    if rec.get("link1") != "ok":
        return "① 解析/未映射"
    # **桩不算通过**（R1558）：C 里写着 `TODO(shape)` 并 `return MLC_UNIMPLEMENTED;`，
    # gcc 编得过、跑起来只打印 `f: unimplemented` 且退出码 0 —— link2 会当它 ok。
    # 这时 link3 报"算子序列变化"只是**症状**；真因是形状推不出来（二维数组）。
    _c = rec.get("c") or ""
    _run = rec.get("run") or ""
    if "TODO(shape)" in _c or "unimplemented" in _run.lower():
        return "② m2c→C：TODO(shape) 桩（形状推不出）"
    # R1577：即使 link2 被误记 ok，`f: error` / `f: unknown`（MLC_ERR）也不许算通过
    if re.search(r"(?m)^\S+:\s*(error|unknown)\s*$", _run):
        return "② m2c→C：运行期 MLC_ERR（f: error）"
    if rec.get("link2") != "ok":
        note = rec.get("note") or ""
        if "gcc 编译失败" in note:
            return "② m2c→C：gcc 编译失败"
        if "没生成 .c" in note:
            return "② m2c→C：没生成 .c"
        if "m2c build 失败" in note:
            return "② m2c→C：m2c build 失败"
        if "跑不出数" in note:
            return "② m2c→C：生成物跑不出数"
        if "运行期返回错误" in note:
            return "② m2c→C：运行期 MLC_ERR（f: error）"
        return "② m2c→C：其它"
    if rec.get("link3") != "ok":
        return "③ C 回推：算子序列变化"
    if rec.get("vm") == "mismatch":
        return "⑦ 数值不一致（VM vs C）"
    return "通过"


def classify_run(corpus, jobs=8, limit=0, progress=True):
    """跑一遍语料并聚合。返回 (summary, rows)。"""
    import three_links_report as tlr

    names = sorted(f for f in os.listdir(corpus) if f.endswith(".m"))
    # **语料指纹**（R1562）：仅靠 total 说不清"跑的是哪一批"——记文件数与名字哈希，
    # 让同一份 gen_cases 产物可被复核对上（seed 逐次累加，名字是确定的）。
    import hashlib
    # R1581：指纹要覆盖**内容**，不能只哈希文件名 —— 改模板阈值后名字没变、
    # 旧指纹一字不差（实测 ff_c6/ff_c7 撞了同一个 5031b61b735fbe5b）。
    _h = hashlib.sha1()
    for _nm in names:
        _h.update(_nm.encode("utf-8"))
        _h.update(b"\0")
        try:
            _h.update(hashlib.sha1(io.open(os.path.join(corpus, _nm), "rb")
                                   .read()).digest())
        except (IOError, OSError):
            _h.update(b"!unreadable")   # 不静默：不可读也要进入指纹（AN4 不许 except:pass）
    _fp = _h.hexdigest()[:16]
    if limit:
        names = names[:limit]
    work = tempfile.mkdtemp(prefix="ffc_")

    def _one(fn):
        try:
            rec = tlr.analyze_one(os.path.join(corpus, fn), work)
        except Exception as e:  # noqa: BLE001 — 逐例失败不许拖垮整轮
            return {"name": fn, "link1": "fail", "link2": "skip", "link3": "skip",
                    "note": "例外：%s: %s" % (type(e).__name__, e), "src": "",
                    "vm": "skip"}
        rec["vm"] = _vm_compare(rec)
        return rec

    recs = []
    t0 = time.time()
    with ThreadPoolExecutor(max_workers=max(1, int(jobs))) as ex:
        for i, r in enumerate(ex.map(_one, names), 1):
            recs.append(r)
            if progress and (i % 200 == 0 or i == len(names)):
                sys.stdout.write("\r[%d/%d] %.0fs   " % (i, len(names), time.time() - t0))
                sys.stdout.flush()
    if progress:
        sys.stdout.write("\n")

    cats = {}
    by_shape = {}
    fail_rows = []
    for r in recs:
        c = classify(r)
        cats[c] = cats.get(c, 0) + 1
        sh = _shape_of(r.get("name") or "")
        d = by_shape.setdefault(sh, {"pass": 0, "fail": 0})
        if c == "通过":
            d["pass"] += 1
        else:
            d["fail"] += 1
            fail_rows.append({"name": r.get("name"), "cat": c,
                              "note": (r.get("note") or "")[:160],
                              "shape": sh})
    vm = {"checked": 0, "ok": 0, "mismatch": 0, "skip": 0, "skip_details": []}
    for r in recs:
        v = r.get("vm") or "skip"
        if v == "ok":
            vm["checked"] += 1
            vm["ok"] += 1
        elif v == "mismatch":
            vm["checked"] += 1
            vm["mismatch"] += 1
        else:
            vm["skip"] += 1
            cat = classify(r)
            mir = r.get("mir") or ""
            run = r.get("run") or ""
            reason = (r.get("note") or "")[:160]
            if cat.startswith("④"):
                m = [x.strip() for x in mir.splitlines() if x.startswith("reject:")]
                bucket = "④ 策略拒收"
                reason = (m[0] if m else "reject")[:160]
                re_eval = "策略拒收类：前端应保留 reject 原因与维数；需要支持/改写合法形状后再用合法样本复评，不计通过"
            elif cat.startswith("①"):
                bucket = "① 解析/未映射"
                reason = reason or "MIR unmapped / parse fail"
                re_eval = "补前端降级或登记 KNOWN_LIMITS；复评须有真值与三端对拍"
            elif cat.startswith("②"):
                bucket = "② 生成 C 错/运行期 MLC_ERR"
                reason = reason or (run[:120] or "runtime error")
                re_eval = "定位 C 生成或运行期错误；修后 vm.skip 必须下降且数值对拍 ok"
            else:
                bucket = "VM-infra/不可驱动"
                reason = reason or "VM cannot drive/compare"
                re_eval = "修 VM 驱动或算子实现；人工复核前不得视为通过"
            vm["skip_details"].append({"name": r.get("name"), "bucket": bucket,
                                       "reason": reason, "re_eval_cond": re_eval})
    total = len(recs)
    passed = cats.get("通过", 0)
    summary = {
        "ts": time.strftime("%Y-%m-%d %H:%M:%S"),
        "corpus": os.path.abspath(corpus),
        "total": total,
        "pass": passed,
        "fail": total - passed,
        "rate": round(100.0 * passed / total, 1) if total else 0.0,
        "jobs": jobs,
        "corpus_files": len(names),
        "corpus_fp": _fp,
        "secs": round(time.time() - t0, 1),
        "cats": dict(sorted(cats.items(), key=lambda kv: -kv[1])),
        "vm": vm,
        "by_shape": dict(sorted(by_shape.items(), key=lambda kv: -kv[1]["fail"])),
        "fail_examples": fail_rows[:40],
    }
    return summary, recs


def _selftest():
    good = bad = 0
    # CL1：分类函数把五种失败分开（纯函数，不跑 gcc）
    cases = [
        ({"link1": "fail", "note": ""}, "① 解析/未映射"),
        ({"link1": "ok", "link2": "fail", "note": "gcc 编译失败"}, "② m2c→C：gcc 编译失败"),
        ({"link1": "ok", "link2": "fail", "note": "生成物跑不出数"}, "② m2c→C：生成物跑不出数"),
        ({"link1": "ok", "link2": "ok", "link3": "fail", "note": "算子序列变化"},
         "③ C 回推：算子序列变化"),
        ({"link1": "ok", "link2": "ok", "link3": "fail", "c": "/* TODO(shape): x */"},
         "② m2c→C：TODO(shape) 桩（形状推不出）"),
        ({"link1": "ok", "link2": "ok", "link3": "fail", "run": "f: unimplemented"},
         "② m2c→C：TODO(shape) 桩（形状推不出）"),
        ({"link1": "ok", "link2": "ok", "link3": "ok"}, "通过"),
        ({"link1": "ok", "link2": "ok", "link3": "ok", "vm": "mismatch"},
         "⑦ 数值不一致（VM vs C）"),
        ({"link1": "ok", "link2": "fail", "note": "运行期返回错误状态（MLC_ERR）"},
         "② m2c→C：运行期 MLC_ERR（f: error）"),
        ({"link1": "ok", "link2": "ok", "link3": "ok", "run": "f: error"},
         "② m2c→C：运行期 MLC_ERR（f: error）"),
    ]
    ok_cls = all(classify(r) == want for r, want in cases)
    # R1578：run_is_error（three_links_report 判 link2 用的纯函数）正反例
    ok_run = True
    import three_links_report as _tlr
    for s_txt, want in (("f: 1 2 3", False), ("f: error", True),
                        ("a: assumed shape [4]\r\nf: error", True),
                        ("f: unimplemented", False), ("f: unknown", True)):
        if _tlr.run_is_error(s_txt) != want:
            ok_run = False
            print("  [selftest] run_is_error(%r) != %r" % (s_txt, want))
    ok = ok_cls and ok_run
    if ok:
        good += 1
    else:
        bad += 1
        print("  [selftest] CL1 classify 分错类：%r"
              % ([classify(r) for r, _ in cases],))
    # CL2：形状解析（文件名里的族）
    got = [_shape_of(n) for n in ("000028_add_mat4x4_mat4x4_v0.m",
                                  "000000_add_scalar_scalar_v0.m", "x.m")]
    if got == ["mat4x4", "scalar", "?"]:
        good += 1
    else:
        bad += 1
        print("  [selftest] CL2 形状解析错：%r" % (got,))
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--selftest" in argv:
        return _selftest()
    ap = argparse.ArgumentParser(description="三段链路失败分类器")
    ap.add_argument("--corpus", default="", help="已有 .m 语料目录")
    ap.add_argument("--n", type=int, default=0, help="用 gen_cases 现生成 N 例")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0, help="只跑前 K 个（冒烟用；0=全部）")
    ap.add_argument("--out", default=os.path.join(ROOT, "flow", "fullflow-classify.json"))
    a = ap.parse_args(argv)
    gen_args = {"n": a.n, "corpus_arg": a.corpus, "jobs": a.jobs, "limit": a.limit}

    corpus = a.corpus
    tmp = None
    if not corpus:
        if not a.n:
            print("缺输入：要给 --corpus 或 --n")
            return 2
        import subprocess
        tmp = tempfile.mkdtemp(prefix="ffc_corpus_")
        r = subprocess.run([sys.executable, os.path.join(HERE, "gen_cases.py"),
                            "--n", str(a.n), "--out", tmp],
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                           stdin=subprocess.DEVNULL, timeout=600)
        if r.returncode != 0:
            print("gen_cases 失败：%s" % r.stdout.decode("utf-8", "replace")[-300:])
            return 2
        corpus = tmp
    if not os.path.isdir(corpus):
        print("缺输入：语料目录不存在：%s" % corpus)
        return 2

    summary, _recs = classify_run(corpus, jobs=a.jobs, limit=a.limit)
    summary["gen"] = gen_args
    io.open(a.out, "w", encoding="utf-8", newline="\n").write(
        json.dumps(summary, ensure_ascii=False, indent=1) + "\n")
    print("分类：%d 例 → 通过 %d（%.1f%%），未过 %d（%d 例/%.0fs）"
          % (summary["total"], summary["pass"], summary["rate"],
             summary["fail"], summary["total"], summary["secs"]))
    for c, n in summary["cats"].items():
        print("  %-28s %4d" % (c, n))
    print("已写出 %s" % a.out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
