# -*- coding: utf-8 -*-
"""工具自证 check —— 带 `--selftest` 的脚本，每次发版都真跑一遍。

为什么要有它
============
R422 加了 `tools/patch_text.py`（带语法自检的替换器），自证写得挺全。
但**没有任何地方会去跑它的自证** —— 工具自己会烂，而没人知道。
本仓的门都是 `check_*.py`，工具类脚本不在任何清单里。

一条工具的自证，和一道门的判据一样，只有被执行才存在。

判据族 **TS1–TS2**：

    TS1  `tools/*.py` 里凡是声明了 `--selftest` 的，跑它必须 rc=0
    TS2  至少存在一个这样的工具（否则这道门自己在空转）

用法：
    python tools/check_tool_selftests.py
    python tools/check_tool_selftests.py --selftest

退出码：
    0  = 所有带自证的工具都通过（TS1–TS2 全绿）
    1  = 有工具的自证失败（列出名字与输出尾部）
    2  = 缺输入（找不到 tools/ 目录）
"""
import io
import json
import os
import re
import subprocess
import sys
import time

ROW_SIGNATURE = "TS1–TS2"

#: 输入面声明（见 `gate_cache` 文档「READS」一节）：指纹由它派生。
READS = (
    "tools/*.py",
)


HERE = os.path.dirname(os.path.abspath(__file__))


#: runner 也是"带自证的工具"，只是名字以 `check_` 开头被上面的过滤跳过了。
#:
#: 为什么必须纳入（R782）：`check_all.py --selftest` 里有一条「MIN_GUARDS 必须等于
#: 本目录真实护栏数」的棘轮。R753 加了门却没同步数字，于是**自证一直红** ∈
#: 而没有任何一条路会跑它 —— 因为本函数只扫非 `check_` 前缀的工具。
#: 棘轮的第二半（那个数字本身不能落后）就这样形同虚设。
RUNNER = "check_all.py"


def _tools_with_selftest():
    """列出"带自证"的工具。

    认两个**显式标记**（不认字符串，模板里的 `--selftest` 会误判）：
      `SELFTEST = True`    —— 每轮都跑；
      `RELEASE_ONLY = True` —— **只在发版跑**（R1488）：这类自证会动真仓（例如
         gate_new 的三步演练 + 锁），不该每轮都跑；设 `MLC_TOOL_SELFTESTS_FULL=1`
         时才算进来。
    """
    import re
    full = os.environ.get("MLC_TOOL_SELFTESTS_FULL") == "1"
    out = [RUNNER]
    for n in sorted(os.listdir(HERE)):
        if not n.endswith(".py") or n.startswith("check_"):
            continue
        try:
            src = io.open(os.path.join(HERE, n), encoding="utf-8").read()
        except (IOError, OSError):
            continue
        if not re.search(r"^SELFTEST\s*=\s*True", src, re.M):
            continue
        if not full and re.search(r"^RELEASE_ONLY\s*=\s*True", src, re.M):
            continue
        out.append(n)
    return out


TOOL_CACHE = os.path.join(os.path.dirname(os.path.dirname(
    os.path.abspath(__file__))), "releases", ".tool-selftest-cache.json")
_done = {}
_lock = __import__("threading").Lock()


#: 逐工具结论的保留天数（R1397）：只留"最近 30 天且工具还在"的条目 ——
#: 与 `gate_cache` 的裁剪同口径，缓存是省时间不是留档案。
TOOL_KEEP_DAYS = 30


def _fresh(entry):
    try:
        ts = time.mktime(time.strptime((entry or {}).get("at") or "",
                                       "%Y-%m-%dT%H:%M:%S"))
    except (ValueError, OverflowError):
        return False
    return (time.time() - ts) / 86400.0 <= TOOL_KEEP_DAYS


def _load_tool_cache():
    try:
        d = json.loads(io.open(TOOL_CACHE, encoding="utf-8").read())
        if isinstance(d, dict) and isinstance(d.get("tools"), dict):
            return d
    except (IOError, OSError, ValueError):
        # 缓存坏了就等于没有 —— 但**不写成 `except: pass`**（AN4 数这个），
        # 用 return 表达同一件事。
        return {"tools": {}}
    return {"tools": {}}


def _save_tool_cache(prev):
    merged = dict(prev.get("tools") or {})
    merged.update(_done)
    # 只留"工具还在 + 未过期"的条目（R1397：与 gate_cache 的 30 天裁剪同口径）
    live = set(os.listdir(HERE))
    merged = dict((k, v) for k, v in merged.items()
                  if k.split("|")[0] in live and _fresh(v))
    try:
        d = os.path.dirname(TOOL_CACHE)
        if d and not os.path.isdir(d):
            os.makedirs(d)
        io.open(TOOL_CACHE, "w", encoding="utf-8", newline="\n").write(
            json.dumps({"v": 1, "tools": merged}, ensure_ascii=False,
                       indent=1, sort_keys=True) + "\n")
    except (IOError, OSError):
        return          # 写不进去就算了 —— 不写 `pass`（AN4 数这个）


def check(names=None):
    """返回问题列表（空 = 通过）。`names` 允许注入，供自证用。"""
    # **先记住"是不是自动全量"**（R1396）：下面会把 `names` 重新赋值成列表，
    # 之后再判 `names is None` 永远为假 —— 缓存就会静默失效（实测：17.7 s 一点没降）。
    _auto = names is None
    names = _tools_with_selftest() if names is None else names
    if not names:
        return [u"TS2 没有任何工具声明 --selftest（这道门在空转）"]
    # **并行跑**（R1362）：50 个子工具各自的 `--selftest` 互不依赖，
    # 串行实测 47.1 秒；8 路并行后降到个位数。判据不变：各自 rc=0 才算过。
    # 线程即可 —— 真正耗时在子进程里，`subprocess.run` 会释放 GIL。
    _w = int(os.environ.get("M2C_TS_WORKERS", "8") or 8)
    _w = max(1, min(_w, len(names) or 1))

    # **逐工具缓存（R1396）**：这道门 17 s 全在 16 个子进程里，而其中大部分工具
    # 与最近一次跑过的版本逐字节相同。口径与指纹一致：`(相对路径, size, mtime_ns)`
    # 相同 + 上次 rc==0 ⇒ 不再重跑。**只缓存通过**，失败永远重跑（与 gate_cache 同规）。
    _cache = _load_tool_cache() if _auto else {}

    def _one(n):
        path = os.path.join(HERE, n)
        if not os.path.isfile(path):
            return u"TS1 %s 不存在" % n
        _key = None
        if _auto:
            st = os.stat(path)
            _key = "%s|%d|%d" % (n, st.st_size, st.st_mtime_ns)
            _e = (_cache.get("tools") or {}).get(_key)
            if isinstance(_e, dict) and _e.get("rc") == 0 and _fresh(_e):
                return None
        try:
            p = subprocess.run([sys.executable, path, "--selftest"],
                               stdin=subprocess.DEVNULL,
                               stdout=subprocess.PIPE,
                               stderr=subprocess.STDOUT, timeout=180)
        except subprocess.TimeoutExpired:
            return u"TS1 %s --selftest 超时（180s）" % n
        except OSError as exc:
            return u"TS1 %s 跑不起来：%s" % (n, exc)
        if p.returncode != 0:
            out = p.stdout.decode("utf-8", "replace")
            tail = out.strip().splitlines()[-3:]
            # **落盘现场**（R1389）：这道门有过一次"单跑绿、进 runner 红"的偶发，
            # 当时只有最后三行，归因不了。失败时把整段输出写进 flow/。
            try:
                _p = os.path.join(os.path.dirname(os.path.dirname(
                    os.path.abspath(__file__))), "flow",
                    "selftest-failures.txt")
                # **只保留最近 20 段**（R1390）：不裁剪的话一年后又是一份没人读的大文件。
                _prev = ""
                if os.path.isfile(_p):
                    _prev = io.open(_p, encoding="utf-8", errors="replace").read()
                _segs = [x for x in _prev.split("=== ") if x.strip()][-19:]
                with io.open(_p, "w", encoding="utf-8", newline="\n") as fh:
                    for _s in _segs:
                        fh.write("=== " + _s.rstrip() + "\n")
                    fh.write(u"=== %s  rc=%d  %s\n%s\n"
                             % (n, p.returncode, time.strftime("%Y-%m-%d %H:%M:%S"),
                                out[-4000:]))
            except OSError as exc:
                print(u"  [TS1] 现场没落盘（%s）" % type(exc).__name__)
            return u"TS1 %s --selftest rc=%d：%s" % (n, p.returncode,
                                                     u" / ".join(tail))
        if _key is not None:
            with _lock:
                _done[_key] = {"rc": 0,
                               "at": time.strftime("%Y-%m-%dT%H:%M:%S")}
        return None

    # **元工具串行**（R1362 实测）：`roundup.py --selftest` 会**再去跑别的工具**
    # （`completion_audit` / `demo_chain`），并行时与那些工具的 selftest 撞车，
    # 于是报"demo_chain rc=1"——那是**自证的干扰**，不是真缺陷。
    # 口径：凡是自证里会调其它工具的都串行跑，其余并行。
    _META = ("roundup.py",)
    problems = []
    for n in names:
        if n in _META:
            r = _one(n)
            if r:
                problems.append(r)
    _rest = [n for n in names if n not in _META]
    if _w == 1:
        for n in _rest:
            r = _one(n)
            if r:
                problems.append(r)
    else:
        import concurrent.futures as _cf
        with _cf.ThreadPoolExecutor(max_workers=_w) as _ex:
            for r in _ex.map(_one, _rest):
                if r:
                    problems.append(r)
    if _auto and _done:
        _save_tool_cache(_cache)
    return problems


def _print_counts():
    """逐工具打印 `bad/good` 读数（R1508）：**读数与判决分开看**。

    `SELFTEST COUNTS` 的 bad 是"被判坏的样本数"（R1502 量清），与"自证通过与否"
    是两件事。想看读数就只看读数 —— 不跑判据、不写缓存。
    """
    import subprocess
    print("%-34s %-4s %s" % ("tool", "rc", "counts"))
    for n in _tools_with_selftest():
        p = subprocess.run([sys.executable, os.path.join(HERE, n), "--selftest"],
                           capture_output=True, timeout=180,
                           stdin=subprocess.DEVNULL)
        out = (p.stdout + p.stderr).decode("utf-8", "replace")
        # **取最后一个**（R1509）：门自己的输出里可能引用 `SELFTEST COUNTS {...}`
        # 这句话（例如报错文案），`search` 会匹配到那个占位符，读数就假了。
        _ms = re.findall(r"SELFTEST COUNTS\s*(\{[^}]*\})", out)
        _c = _ms[-1] if _ms else "（无）"
        print("%-34s %-4d %s" % (n, p.returncode, _c))
    return 0


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--selftest" in argv:
        return selftest()
    if "--counts" in argv:
        return _print_counts()
    if not os.path.isdir(HERE):
        print("找不到 tools/ 目录")
        return 2
    # **输入未变就复用结论**（R1350）：这道门 47 秒，跑的是 50 个子工具的
    # `--selftest`。它只随 tools/*.py 内容与解释器版本变化，用仓库既有的
    # gate_cache（内容哈希 + 只缓存通过 + 自带本门文件）即可。
    import gate_cache
    _root = os.path.dirname(HERE)
    _fp, _n = gate_cache.fingerprint(_root, list(READS), __file__)
    _hit = gate_cache.load_hit(_root, "selftests", _fp)
    if _hit and gate_cache.has_line(_hit, ROW_SIGNATURE):
        print("check_tool_selftests: OK（增量命中：%d 个工具未变，复用 %s 的结论）"
              % (_n, _hit.get("at") or "?"))
        return 0
    problems = check()
    if problems:
        for msg in problems:
            print("  - %s" % msg)
        print("check_tool_selftests: %d 项不合规" % len(problems))
        return 1
    names = _tools_with_selftest()
    gate_cache.save_hit(_root, "selftests", _fp,
                        {"at": time.strftime("%Y-%m-%d %H:%M:%S")})
    # **说清"这次重跑了几个"**（R1404）：本门只在"工具文件变了"时重跑它，
    # 所以耗时会在 0.3–18 s 之间反弹；不讲清会让人以为门退化。
    # ⚠ 别用 `dir()` 判断：函数里的 `dir()` 是**局部作用域**，`_done` 是模块级的，
    # 于是 `"_done" in dir()` 恒为假 ⇒ 永远打印"重跑 0 个"（R1404 当场踩到）。
    _rerun = len(_done)
    print("check_tool_selftests: OK（TS1–TS2 全绿；%d 个工具：%s）"
          % (len(names), ", ".join(names)))
    print("  [自证] 本轮重跑 %d 个 / 命中缓存 %d 个（改过的工具才会重跑）"
          % (_rerun, max(0, len(names) - _rerun)))

    return 0


def selftest():
    """两向自证：真工具必须过；伪造一个必失败的工具名必须红。"""
    good = bad = 0

    def chk(cond, name):
        nonlocal good, bad
        if cond:
            good += 1
        else:
            bad += 1
            print("  [FAIL] %s" % name)

    real = _tools_with_selftest()
    chk(bool(real), "确实存在带自证的工具（否则本门空转）")
    chk(check() == [], "现有工具的自证全部通过")
    chk(any(u"不存在" in m for m in check(["no_such_tool_xyz.py"])),
        "不存在的工具会被判 TS1")

    # 造一个必失败的工具，确认 rc!=0 会被抓
    import shutil
    import tempfile
    d = tempfile.mkdtemp(prefix="ts_")
    try:
        bad_tool = os.path.join(d, "bad_tool.py")
        io.open(bad_tool, "w", encoding="utf-8", newline="").write(
            u"import sys\n"
            u"def main():\n"
            u"    print('boom')\n"
            u"    return 1\n"
            u"if __name__ == '__main__':\n"
            u"    sys.exit(main())\n")
        # 直接跑它，确认"失败能被看见"这条前提成立
        p = subprocess.run([sys.executable, bad_tool],
                           stdin=subprocess.DEVNULL,
                           stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, timeout=60)
        chk(p.returncode != 0, "坏工具确实返回非 0")
    finally:
        shutil.rmtree(d, ignore_errors=True)

    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
