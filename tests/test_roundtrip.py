# -*- coding: utf-8 -*-
"""**往返验证**：`.m → MIR → .m' → 跑数值`，与原函数真值比对。

## 为什么这条最重要

正向错译会编译不过或跑出怪值，很快暴露；**回译错了生成的是合法 MATLAB**：
语法完美、能跑、有输出，只是算的不是同一件事。唯一可信的验收是
**在目标语言里执行并比对数值**。

## 为什么逐个函数跑、且给短超时

第一版把整个目录交给一次 Octave（driver 里串起所有函数），结果**跑满 600 秒超时** ——
某个回译产物死循环（`while` 的条件变量被改坏之类），一个坏函数拖垮整批，
而且**看不出是哪一个**。逐函数 + 20 秒上限之后，坏的那个只影响自己，并被记为 `hang`。

`hang` 不算失败（它说明回译器在该形态上不保语义），但**计入分母并打出来** ——
不能让"跳过"悄悄把成功率抬高。
"""
import io
import os
import shutil
import subprocess
import sys
import tempfile

import pytest

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, ROOT)

from translate import unmir as U            # noqa: E402
import tools.parity_report as PR             # noqa: E402
from translate import mir_eval               # noqa: E402

CORPUS = os.path.join(ROOT, "translate", "examples", "numeric")
MIR_PY = os.path.join(ROOT, "translate", "mir.py")
TMPROOT = os.environ.get("M2C_TMP") or r"E:\temp\matlabc"
PER_FN_TIMEOUT = 20          # 单个函数上限：死循环只赔 20 秒


def _mir_one(src, out):
    return subprocess.run([sys.executable, MIR_PY, src, "-o", out],
                          stdin=subprocess.DEVNULL, timeout=300,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT)


def _values(cli, funcs, addpath, workdir):
    """跑一个函数，返回值串；超时/失败返回标记。"""
    drv = os.path.join(workdir, "drv.m")
    io.open(drv, "w", encoding="utf-8", newline="\n").write(PR._driver(funcs))
    try:
        rc, out = PR._run([cli, "--no-gui", "--quiet", "--eval",
                           "addpath('%s'); run('%s')"
                           % (addpath.replace("\\", "/"), drv.replace("\\", "/"))],
                          cwd=workdir, timeout=PER_FN_TIMEOUT)
    except subprocess.TimeoutExpired:
        return "hang"
    if rc != 0:
        return "error"
    got = PR._c_lines(out)
    f = funcs[0].name
    return got[f].split(": ", 1)[1].strip() if f in got else "missing"


CHUNK = 6                     # 一批多少个函数（实测：一轮 Octave 启动 ≈1s）


def _values_batch(cli, funcs_list, addpath, workdir):
    """一批函数用**一个** Octave 进程算完（R1359）。

    为什么要有它：旧实现**每个函数起一个进程**（60 个函数 × 2 侧 = 120 次启动），
    实测 119.6 秒 —— 其中绝大部分是解释器启动开销，不是计算。
    整批失败/超时返回 None，调用方**退回逐函数**，保住"哪个函数坏"的归因。
    """
    drv = os.path.join(workdir, "drv_batch.m")
    io.open(drv, "w", encoding="utf-8", newline="\n").write(PR._driver(funcs_list))
    try:
        rc, out = PR._run([cli, "--no-gui", "--quiet", "--eval",
                           "addpath('%s'); run('%s')"
                           % (addpath.replace("\\", "/"), drv.replace("\\", "/"))],
                          cwd=workdir,
                          timeout=PER_FN_TIMEOUT * max(1, len(funcs_list)))
    except subprocess.TimeoutExpired:
        return None
    if rc != 0:
        return None
    got = PR._c_lines(out)
    res = {}
    for f in funcs_list:
        v = got.get(f.name)
        if not v:
            # **解析不全就整批作废**（R1359）：宁可退回逐函数拿到确切归因，
            # 也不要拿一个"missing"去冒充"这个函数跑不出来"。
            return None
        res[f.name] = v.split(": ", 1)[1].strip()
    return res


def _batch_or_one(cli, items, addpath, workdir, jobs=4):
    """按 CHUNK 分批；某批失败就**只把该批**退回逐函数（归因不丢）。

    **批之间并行**（R1369）：60 个函数 × 2 侧 = 20 次 Octave 启动（每次约 2 秒），
    串行实测 42 秒 —— 而装箱之后，**最慢的那条用例就是整趟的下限**，
    所以它必须自己变快。每批落**自己的**子目录，批间无共享文件名。
    """
    out = {}
    parts = [items[i:i + CHUNK] for i in range(0, len(items), CHUNK)]

    def _run(idx, part):
        _d = os.path.join(workdir, "b%d" % idx)
        os.makedirs(_d, exist_ok=True)
        # `mir_eval.parse` 每项返回**函数列表**，`_driver` 要的是扁平列表
        got = _values_batch(cli, [f for _fn, fs in part for f in fs],
                            addpath, _d)
        if got is not None:
            return got
        r = {}
        for fn, funcs in part:
            r[fn] = _values(cli, funcs, addpath, _d)
        return r

    if jobs > 1 and len(parts) > 1:
        import concurrent.futures as _cf
        with _cf.ThreadPoolExecutor(max_workers=max(1, jobs)) as _ex:
            for got in _ex.map(lambda t: _run(*t), list(enumerate(parts))):
                out.update(got)
    else:
        for i, part in enumerate(parts):
            out.update(_run(i, part))
    return out


def _norm(s):
    return " ".join((s or "").split())


@pytest.mark.skipif(PR._octave_cli() is None, reason="没有 Octave/MATLAB 参考实现")
def test_roundtrip_values_match():
    cli = PR._octave_cli()
    base = TMPROOT if os.path.isdir(TMPROOT) else None
    d = tempfile.mkdtemp(prefix="m2c_rt_", dir=base)
    back_dir = os.path.join(d, "back")
    mir_dir = os.path.join(d, "mir")
    work = os.path.join(d, "work")
    for p in (back_dir, mir_dir, work):
        os.makedirs(p, exist_ok=True)

    same, diff, skip, hang = [], [], [], []
    try:
        # **先建链、再批量求值**（R1359）：批量要求把"所有能跑的函数"先攒齐，
        # 于是把原来的"边建边跑"拆成两段 —— 建链顺序不变、判据不变。
        # **建链也并行**（R1371）：每个 `.m` 要起一个 `translate/mir.py` 子进程
        # （60 个文件 ⇒ 串行约 12 s）。建链彼此独立、各写各的 `.mir`，
        # 所以按文件名并行；**跳过清单仍按原顺序**拼回去（判据读的是列表）。
        def _prep(fn):
            src = os.path.join(CORPUS, fn)
            mir = os.path.join(mir_dir, fn + ".mir")
            if _mir_one(src, mir).returncode != 0 or not os.path.isfile(mir):
                return (fn, None, "skip")
            out_m = os.path.join(back_dir, fn)
            if U.convert(mir, out_m):
                return (fn, None, "skip")    # 有算子回译不了：不算它的账
            funcs = mir_eval.parse(io.open(mir, encoding="utf-8").read())
            if len(funcs) != 1 or funcs[0].unmapped:
                return (fn, None, "skip")
            return (fn, funcs, "ok")

        _names = [f for f in sorted(os.listdir(CORPUS)) if f.endswith(".m")]
        import concurrent.futures as _cf
        with _cf.ThreadPoolExecutor(max_workers=4) as _ex:
            _prepped = list(_ex.map(_prep, _names))
        items = []
        for fn, funcs, tag in _prepped:
            if tag == "ok":
                items.append((fn, funcs))
            else:
                skip.append(fn)
                _p = os.path.join(back_dir, fn)
                if os.path.isfile(_p):
                    os.remove(_p)

        _va = _batch_or_one(cli, items, CORPUS, work)
        _vb = _batch_or_one(cli, items, back_dir, work)
        for fn, funcs in items:
            va = _va.get(fn, "missing")
            if va in ("hang", "error", "missing"):
                skip.append(fn)              # 原函数就跑不出来：不是回译的锅
                continue
            vb = _vb.get(fn, "missing")
            if vb == "hang":
                hang.append(fn)
            elif vb == "error" or vb == "missing":
                diff.append((fn, _norm(va), vb))
            elif _norm(va) == _norm(vb):
                same.append(fn)
            else:
                diff.append((fn, _norm(va), _norm(vb)))
    finally:
        shutil.rmtree(d, ignore_errors=True)

    total = len(same) + len(diff) + len(hang)
    assert total > 0, "没有一个函数完成往返（整条链路断了）"
    print("往返一致 %d/%d ｜ 不一致 %d ｜ 超时 %d ｜ 跳过 %d"
          % (len(same), total, len(diff), len(hang), len(skip)))
    if diff or hang:
        print("  问题函数：%r" % ((diff[:4] + [(h, "hang") for h in hang[:4]]),))
    assert not diff, "往返数值不一致：%r" % (diff[:4],)
    assert not hang, "回译产物死循环（20s 超时）：%r" % (hang[:4],)
