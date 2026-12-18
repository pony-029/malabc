# -*- coding: utf-8 -*-
"""门的"增量判定"公共件 —— 指纹与结果缓存。

为什么要有它
============
R429 先给 `check_py36_clean` 做了增量（3.9s → 0.18s），做法是"算指纹、
没变就复用通过结论"。这类逻辑一旦第二道门也要用，就该抽出来 ——
否则两份实现会在"哪些文件算进指纹"上慢慢分叉，而**分叉的后果是
某道门悄悄漏检，却仍然显示 OK**。

判据
----
指纹覆盖哪些文件由调用方给（`globs`），但**永远加上调用方脚本自身**：
检查器改了，结论必须重算。

安全约定（写死在这里，不留给调用方）
----------------------------------
* 只缓存 **rc == 0**（通过）。失败必须每次重算 —— 否则"改坏又改回"
  时旧结论会错位，而这正是最容易被忽略的一类假绿。
* 指纹里存 `cache_version`：本模块语义变了就整体作废。

用法：
    from gate_cache import fingerprint, load_hit, save_hit
    fp = fingerprint(REPO, ["*.py", "tools/*.py"], __file__)
    if load_hit(REPO, "py36", fp):
        print("…（增量命中，跳过重扫）")
        return 0
    ...
    save_hit(REPO, "py36", fp, {"files": n})
    return 0

`READS` 约定（R1394 / R1395）
-----------------------------
带缓存的门在模块级写：

    READS = ("translate/**/*.py", "flow/failures.json", ...)

调用点只写 `fingerprint(root, list(READS), __file__)` —— **指纹由声明派生**，
不许在调用处再抄一遍 glob（两处写必然分叉）。`test_r1394` 用 AST 核这条。

glob 走本模块的 `_pat_to_re`（globstar 口径）：`**/` 零或多层、`*` 单层。
**不要用 `fnmatch`** —— 它的 `*` 跨 `/`，会让 `translate/**/*.py` 盖不住
`translate/mir.py`（R1395 实测的假绿）。

**使用约定（R1391）**：命中后打算**重放那一行**的调用方，必须传 `must=ROW_SIGNATURE`。
签名改动后，旧缓存里存的是「没有签名的那一行」，重放它会让下游（如 r62 两向判据）
当场红 —— 这不是缓存"过期"，是**重放内容的契约变了**。

"""
import hashlib
import io
import json
import os

#: 声明本工具支持 --selftest（`check_tool_selftests` 据此纳入发版跑）
SELFTEST = True

CACHE_VERSION = 5   # R1594/B7：新增 rules+corpus_fp 全局绑定盐（v4 缓存全部失效重算）

#: 命中标记**只有一个事实源**（R1407）：runner 在门的输出里找它，门在
#: `hit_output` 里打它。以前是两处各写一份字符串，改一处文案就让统计全线误报
#: （R1406 实测：46/47 被记成"未命中"，20 s 读成 38 s）。
HIT_MARK = "[增量]"
CACHE_PATH = os.path.join("releases", ".gate-cache.json")

#: 这些目录不参与指纹（生成物 / 缓存 / 依赖）。
SKIP_DIRS = {".git", "releases", "__pycache__", "node_modules", ".matlabc",
             ".archify", ".venv", "venv"}


def _pat_to_re(pat):
    """把 glob 转成**路径语义**的正则（R1395）。

    为什么不能直接用 `fnmatch`：`fnmatch` 的 `*` 会跨 `/`，于是
    `translate/**/*.py` 匹配 `translate/sub/a.py` 却**不**匹配 `translate/mir.py`
    （实测），而 `translate/*.py` 反过来两者都匹配 —— 两套语义混用会让
    "改了一个顶层文件、缓存却仍然命中"，也就是**用旧结论回答新问题**。

    本实现按 globstar 口径：
      * `**/` → 零或多层目录；`**` → 任意（含 `/`）；
      * `*` → 单层内任意；`?` → 单层内一个字符。
    """
    import re
    i, n = 0, len(pat)
    out = []
    while i < n:
        c = pat[i]
        if c == "*":
            if pat[i:i + 3] == "**/":
                out.append("(?:.*/)?")
                i += 3
                continue
            if pat[i:i + 2] == "**":
                out.append(".*")
                i += 2
                continue
            out.append("[^/]*")
            i += 1
            continue
        if c == "?":
            out.append("[^/]")
            i += 1
            continue
        out.append(re.escape(c))
        i += 1
    return re.compile("^" + "".join(out) + "$")


def _expand(root, patterns):
    """把 glob 列表展开成路径集合（不跨入 SKIP_DIRS），按 globstar 口径。"""
    regexes = [_pat_to_re(p) for p in patterns]
    out = []
    for dirpath, dirnames, filenames in os.walk(root):
        dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
        for n in filenames:
            rel = os.path.relpath(os.path.join(dirpath, n), root)
            rel = rel.replace("\\", "/")
            for rx in regexes:
                if rx.match(rel):
                    out.append(rel)
                    break
    return sorted(set(out))


def selftest():
    """两向自证：无关文件变化仍命中，相关文件变化必须失效。"""
    import shutil
    import tempfile
    good = bad = 0

    def chk(cond, name):
        nonlocal good, bad
        if cond:
            good += 1
        else:
            bad += 1
            print("  [FAIL] %s" % name)

    # **glob 语义**（R1396）：`**/` 必须匹配零或多层，`*` 只匹配单层 ——
    # 这两条正是"改顶层文件缓存仍命中"的根因（R1395 实测）。
    # ⚠ 循环变量**不能叫 `_path`**：本模块有一个同名函数，Python 的循环变量会泄漏
    # 到函数作用域，把 `_path(d)` 覆盖成字符串（R1396 当场踩到 `TypeError`）。
    for _gp, _gpath, _gwant in (
            ("translate/**/*.py", "translate/mir.py", True),
            ("translate/**/*.py", "translate/sub/a.py", True),
            ("translate/*.py", "translate/sub/a.py", False),
            ("*.py", "tools/x.py", False)):
        chk(bool(_pat_to_re(_gp).match(_gpath)) == _gwant,
            "glob 语义：%s × %s 应为 %r" % (_gp, _gpath, _gwant))

    d = tempfile.mkdtemp(prefix="gc_")
    try:
        io.open(os.path.join(d, "a.py"), "w", encoding="utf-8").write(u"x = 1\n")
        io.open(os.path.join(d, "note.txt"), "w", encoding="utf-8").write(u"n\n")
        fp1, n1 = fingerprint(d, ["*.py"], __file__)
        chk(n1 == 1, "只统计匹配到的文件（%d）" % n1)
        save_hit(d, "k", fp1, {"x": 1})
        chk(load_hit(d, "k", fp1) is not None, "同指纹应命中")

        # 无关文件变了 → 指纹不变 → 仍命中
        io.open(os.path.join(d, "note.txt"), "w", encoding="utf-8").write(u"m\n")
        fp2, _ = fingerprint(d, ["*.py"], __file__)
        chk(fp2 == fp1, "无关文件（.txt）不影响指纹")
        chk(load_hit(d, "k", fp2) is not None, "无关文件变化仍命中")

        # 相关文件变了 → 指纹变 → 必须失效
        io.open(os.path.join(d, "a.py"), "w", encoding="utf-8").write(u"x = 2\n")
        fp3, _ = fingerprint(d, ["*.py"], __file__)
        chk(fp3 != fp1, "相关文件变化必须改变指纹")
        chk(load_hit(d, "k", fp3) is None, "指纹变了不能命中")

        # 失败永不缓存：把 key 写成 rc=1 也应该取不到
        save_hit(d, "k2", fp3)
        data = _read(d)
        data["items"]["k2"]["rc"] = 1
        io.open(_path(d), "w", encoding="utf-8").write(
            json.dumps(data, ensure_ascii=False))
        chk(load_hit(d, "k2", fp3) is None, "rc!=0 的缓存不算命中")
    finally:
        shutil.rmtree(d, ignore_errors=True)

    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 1 if bad else 0


def _binding_salt(root):
    """全局绑定盐（R1594/B7，P1-B6-01）：缓存键必须同时绑定
    - 规则/大脑台账：flow/failures.json 内容哈希；
    - 语料口径：flow/fullflow-classify.json 的稳定 corpus_fp 字段（不含 ts/耗时）。
    缺文件时用 "missing" 占位（临时夹具 selftest 仍可复现）；存在即内容变化就得失效。
    """
    b = []
    try:
        blob = io.open(os.path.join(root, "flow", "failures.json"), "rb").read()
        b.append("rules=" + hashlib.sha256(blob).hexdigest()[:16])
    except (IOError, OSError):
        b.append("rules=missing")
    try:
        obj = json.load(io.open(os.path.join(root, "flow", "fullflow-classify.json"),
                                encoding="utf-8"))
        b.append("corpus=" + str(obj.get("corpus_fp") or "missing"))
    except (IOError, OSError, ValueError, TypeError):
        b.append("corpus=missing")
    return "|".join(b).encode("utf-8")


def fingerprint(root, patterns, own_file=None):
    """返回 (指纹, 文件数)。`own_file` 一般是调用方的 `__file__`。"""
    h = hashlib.sha256()
    h.update(("v%d|" % CACHE_VERSION).encode())
    h.update(b"|binding|" + _binding_salt(root) + b"|")
    for p in [own_file] if own_file else []:
        try:
            st = os.stat(p)
            h.update(b"|own|" + str(int(st.st_mtime_ns)).encode() +
                     b"|" + str(st.st_size).encode())
        except OSError:
            pass
    files = _expand(root, patterns)
    for rel in files:
        try:
            st = os.stat(os.path.join(root, rel))
            blob = io.open(os.path.join(root, rel), "rb").read()
            digest = hashlib.sha256(blob).hexdigest()[:16]
        except (IOError, OSError):
            continue
        # 只有 (mtime, size) 不够：**同长度**改写若落在同一时间戳刻度内，
        # 指纹不变 -> 该失效时仍命中 -> 增量变成漏检。
        # 这个缺陷是 gate_cache 自己的自证抓到的。
        h.update(("%s|%d|%d|%s;" % (rel, int(st.st_mtime_ns), st.st_size,
                                   digest)).encode("utf-8"))
    return h.hexdigest(), len(files)


def _path(root):
    return os.path.join(root, CACHE_PATH)


def _read(root):
    try:
        return json.loads(io.open(_path(root), encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        return {}


def load_hit(root, key, fp):
    """命中则返回缓存里的 info（dict），否则 None。"""
    data = _read(root)
    if data.get("v") != CACHE_VERSION:
        return None
    item = (data.get("items") or {}).get(key) or {}
    if item.get("fp") == fp and item.get("rc") == 0:
        return item
    return None


#: 条目保留天数（R1394）。缓存是"省时间"，不是"留档案"；30 天没再命中的
#: 条目（门改名/被删/长期不跑）只会让文件变大、让人误以为还有这道门。
KEEP_DAYS = 30


def _prune(items, now=None):
    """丢掉过旧条目，返回 (保留, 丢掉数)。"""
    import time
    now = now or time.time()
    keep, gone = {}, 0
    for k, v in (items or {}).items():
        at = (v or {}).get("at") or ""
        try:
            ts = time.mktime(time.strptime(at, "%Y-%m-%dT%H:%M:%S"))
        except (ValueError, OverflowError):
            gone += 1          # 时间戳坏了 = 不可信，当过期
            continue
        if (now - ts) / 86400.0 > KEEP_DAYS:
            gone += 1
            continue
        keep[k] = v
    return keep, gone


def save_hit(root, key, fp, info=None):
    """记录一次**通过**。失败永远不写。"""
    data = _read(root)
    if data.get("v") != CACHE_VERSION:
        data = {"v": CACHE_VERSION, "items": {}}
    data["items"], _n_gone = _prune(data.get("items"))
    data.setdefault("items", {})[key] = {
        "fp": fp, "rc": 0,
        "at": __import__("time").strftime("%Y-%m-%dT%H:%M:%S"),
        "info": info or {},
    }
    try:
        p = _path(root)
        d = os.path.dirname(p)
        if d and not os.path.isdir(d):
            os.makedirs(d)
        io.open(p, "w", encoding="utf-8", newline="").write(
            json.dumps(data, ensure_ascii=False, indent=1) + u"\n")
    except (IOError, OSError):
        pass


if __name__ == "__main__":
    import sys
    if "--selftest" in sys.argv:
        raise SystemExit(selftest())
    print(__doc__)
    raise SystemExit(0)

def hit_output(hit, fallback):
    """命中时**该打印什么**：优先逐字重放上次的成功行（R1352）。

    为什么必须有它：下游有判据在解析门的输出（r62 找签名、13 条用例找
    "49 个 check_*.py" 这类数字）。缓存只省**计算**，不能改**可见输出** ——
    命中时打一句简版，等于让缓存把结论的形状也改了。
    返回 (要打印的行, 增量说明行)。
    """
    line = (hit.get("info") or {}).get("line") or fallback
    return line, "  %s 复用 %s 的结论（输入未变）" % (HIT_MARK, hit.get("at") or "?")

def has_line(hit, must=None):
    """这条命中里有没有存下**上次的成功行**。

    没有就别用 —— 老缓存（本功能之前存的）只存了计数，命中时只能打一句简版，
    而下游判据读的正是那一行（r55 实测因此红）。缺行 = 当作未命中，重算一次。
    """
    line = (hit.get("info") or {}).get("line") or ""
    if not line:
        return False
    # `must`（R1390）：命中的那一行还必须包含指定字样。典型用法是传门的
    # `ROW_SIGNATURE` —— 签名改动后，旧缓存里存的是**没有签名的那一行**，
    # 用它重放会让下游（r62 两向判据）当场红。缺字样 = 当作未命中，重算一次。
    if must and must not in line:
        return False
    return True
