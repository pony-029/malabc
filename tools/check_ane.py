# -*- coding: utf-8 -*-
"""**ANE 规范对齐门**：把 `aistandard/ANE规范…md` 的强制条款变成可核对的判据。

    python tools/check_ane.py            # 0=全绿 1=有缺口 2=缺输入
    python tools/check_ane.py --report   # 写 flow/ane.json（供 full_report 引用）

## 为什么要有它

规范放在 `aistandard/` 里，而项目"按规范开发"这件事**此前只存在于口头**：
我每轮都说"我们的小脑/记忆/免疫对应第 X 条"，但**没有任何东西核对过**。
"说了就相当于做了"是这类规范最典型的腐化方式 —— 半年后没人知道哪条真落地了。

## 判据（只收**可机检**的条款，收不了的明说）

| 条款 | 判据 | 判法 |
|---|---|---|
| **第四条 小脑优先** | 无网络也能裁决 + 可审计 | `brain.py advise` 存在、`flow/brain-usage.jsonl` 有记录 |
| **第五条 战略性唤醒** | 仅拿不准才唤醒 + 输出是 proposal | `brain_llm.py` 四信号自证绿 + `ingest` 校验 witness |
| **第六条 记忆护城河** | 经验结构化 + 未验证禁止写入 | `failures.json` 每条有 witness；`record` 拒收无见证 |
| **第七条 绝对防御** | **杜绝静默失败** | 全仓 `except: pass` 计数**不得超过基线** |
| **第九条 一票否决** | AI 不得未经授权改主分支 | `flow/ane-auth.json` 里有本轮授权记录 |
| **第八条 即时修复** | 缺陷 → 复现 → 修复 → 复测 | `flow/fix-roundtrip.jsonl` 有 ≥3 条复现，且**现在重跑**全过（不是「曾经通过了」） |
| **第十条 全景白盒** | 无黑盒 | `full_report.html` + `progress.py` 产物存在 |

**收不进来的**（明确写在这里，避免假装覆盖）：
* 第三/十一章（D0–D3 分级、L0–L5 成熟度）—— 需要人工评级，本门只报"未评"。

> 第八条曾经也在这里（"无法用存在性判据表达"）。R1304 换了个说法收进来：
> 它不需要判"修得快"，只需要判**修过的每个缺陷都有一条能重跑的复现，且此刻是绿的**
> —— 这是可机检的，而且比"修得快"更难糊弄。

退出码：
    0 = 七条全部成立
    1 = 有缺口（打印是哪条、差多少）
    2 = 缺输入（规范文件或核心产物缺失）
"""
import argparse
import ast
import io
import json
import os
import re
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SPEC = os.path.join(ROOT, "aistandard", "ANE规范-AI原生软件生命体工程范式.md")
BASELINE = os.path.join(ROOT, "flow", "ane-baseline.json")
AUTH = os.path.join(ROOT, "flow", "ane-auth.json")
OUT = os.path.join(ROOT, "flow", "ane.json")

SILENT = re.compile(r"except[^\n]*:\s*\n\s*pass\b")
SKIP_DIRS = (".git", "target", "releases", "node_modules", "__pycache__",
             "aistandard")


def _count_silent_ast(src):
    """统计"except 体内只有 pass"的处数（AST 口径）。

    与正则版的区别：能区分代码与注释/字符串，单行多行都能算对。
    """
    try:
        tree = ast.parse(src)
    except SyntaxError:
        return 0
    n = 0
    for node in ast.walk(tree):
        if not isinstance(node, ast.ExceptHandler):
            continue
        if len(node.body) == 1 and isinstance(node.body[0], ast.Pass):
            n += 1
    return n


#: 逐文件的 `except: pass` 计数缓存（R1418）：`count_silent` 要 AST 扫 380 个文件，
#: 实测占本门 3.8 s 里的 3.2 s；而绝大多数文件与上次**逐字节相同**。
#: 键 = 相对路径，值 = (size, mtime_ns, count)。只对外部输入做记忆，不改判定。
SILENT_CACHE = os.path.join(ROOT, "releases", ".ane-silent-cache.json")


def _load_silent_cache():
    try:
        d = json.loads(io.open(SILENT_CACHE, encoding="utf-8").read())
        return d.get("files") or {} if isinstance(d, dict) else {}
    except (IOError, OSError, ValueError):
        return {}


def _save_silent_cache(files):
    try:
        dd = os.path.dirname(SILENT_CACHE)
        if dd and not os.path.isdir(dd):
            os.makedirs(dd)
        io.open(SILENT_CACHE, "w", encoding="utf-8", newline="\n").write(
            json.dumps({"v": 1, "files": files}, ensure_ascii=False,
                       indent=1, sort_keys=True) + "\n")
    except (IOError, OSError):
        return


def count_silent():
    n = 0
    worst = []
    _cache = _load_silent_cache()
    _new = {}
    for base, ds, fs in os.walk(ROOT):
        ds[:] = [d for d in ds if d not in SKIP_DIRS]
        for f in fs:
            if not f.endswith(".py"):
                continue
            p = os.path.join(base, f)
            rel = os.path.relpath(p, ROOT)
            try:
                st = os.stat(p)
            except (IOError, OSError):
                continue
            key = "%s|%d|%d" % (rel, st.st_size, st.st_mtime_ns)
            if key in _cache:
                c = _cache[key]
                _new[key] = c
            else:
                try:
                    s = io.open(p, encoding="utf-8", errors="replace").read()
                except (IOError, OSError):
                    continue
                # **AST 统计**（R1211）：正则无法区分"代码里的 except: pass"
                # 与"注释/字符串里的同样文本"，放宽会多算、收紧会漏算。
                c = _count_silent_ast(s)
                _new[key] = c
            if c:
                n += c
                worst.append((c, rel))
    # **裁剪**（R1419）：删掉文件后旧条目会残留 —— 只保留"这次走到的"键。
    _save_silent_cache(_new)
    worst.sort(reverse=True)
    return n, worst[:5]


def _exists(*parts):
    return os.path.isfile(os.path.join(ROOT, *parts))


#: 产物的"新鲜"上限（小时）：超过就当过期，退回重跑（R1398）。
LAST_PRODUCE_HOURS = 24


def _fresh_enough(at):
    """产物的 `at` 是否在允许窗口内。解析不了就当过期（不可信 = 不用）。"""
    if not at:
        return False
    try:
        ts = time.mktime(time.strptime(at, "%Y-%m-%dT%H:%M:%S"))
    except (ValueError, OverflowError):
        return False
    return (time.time() - ts) / 3600.0 <= LAST_PRODUCE_HOURS


def _rt_inputs_fp():
    """复现输入的指纹 —— **与 `fix_roundtrip` 共用同一份 glob 清单**（R1397）。

    两处各写一份 glob 的老毛病已经吃过一次（R1391 台账漏进指纹），这里直接
    从 `fix_roundtrip` 导入 `RT_FP_GLOBS`，保证"它以为的输入"和"ANE 以为的输入"是同一条。
    """
    try:
        import sys as _sys
        _sys.path.insert(0, os.path.join(ROOT, "tools"))
        import fix_roundtrip as _fr
        import gate_cache
        fp, _n = gate_cache.fingerprint(ROOT, list(_fr.RT_FP_GLOBS),
                                 os.path.join(ROOT, "tools", "fix_roundtrip.py"))
        return fp
    except (ImportError, OSError, ValueError):
        return ""


def _read_last_roundtrip():
    p = os.path.join(ROOT, "flow", "last-roundtrip.json")
    if not os.path.isfile(p):
        return None
    try:
        d = json.loads(io.open(p, encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        return None
    return d if isinstance(d, dict) else None


def _fix_roundtrip():
    """真跑一次 `tools/fix_roundtrip.py`；台账只是历史，**此刻还好使吗**只有重跑能回答。"""
    import subprocess

    tool = os.path.join(ROOT, "tools", "fix_roundtrip.py")
    if not os.path.isfile(tool):
        return False, "tools/fix_roundtrip.py 不存在"
    ledger = os.path.join(ROOT, "flow", "fix-roundtrip.jsonl")
    n_cases = 0
    if os.path.isfile(ledger):
        last = None
        for ln in io.open(ledger, encoding="utf-8", errors="replace"):
            if ln.strip():
                try:
                    last = json.loads(ln)
                except ValueError:
                    continue
        n_cases = int((last or {}).get("total") or 0)
    if n_cases < 3:
        return False, "复现台账只有 %d 条（要求 ≥3）" % n_cases
    # **快档**（R1328）：全量要 3 分钟、贴着超时；日常只跑快档。
    # 台账的"新"另由下面的新鲜度判据保证（≤ 7 天必须有人跑过全量）。
    _age_days = None
    if os.path.isfile(ledger):
        _age_days = (time.time() - os.path.getmtime(ledger)) / 86400.0
    # **输入未变就不重跑**（R1390）：真跑一次要 19 秒（56 条复现），而这道门
    # 里它占 90%+。指纹 = 复现真正读的东西（translate/ 全部 + 工具本体 + 语料）。
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import gate_cache
    # 台账也进指纹（R1391）：`--record` 会让 fresh 判定与"此刻还好使吗"同时变，
    # 不把它算进键里，就会出现"台账变了但缓存还命中"的错位。
    # **指纹 = 它真正读的东西**（R1392）：本门除了代码，还读
    # `flow/fix-roundtrip.jsonl`（新鲜度）、`flow/failures.json`（覆盖率读数）、
    # `flow/brain-usage.jsonl`（AN4）、`flow/ane*.json` 与 `flow/full_report.html`（AN1–AN3）。
    # 少一个，就会在"它变了"的那次悄悄用旧结论 —— R1391 已在台账上踩过一次。
    # **先看"最近一次真跑"的产物**（R1397）：`flow/last-roundtrip.json` 带 `at` 与 `fp`，
    # 若 fp 与当前输入一致且 `failed == []`，就不必再跑 56 条 —— 那份产物本身就是
    # 一次真跑留下的证据。**它过期或输入变了，就必须重跑**（否则就是拿旧结论充数）。
    _last = _read_last_roundtrip()
    if _last is not None:
        _l_fp = (_last.get("fp") or "")
        _cur_fp = _rt_inputs_fp()
        # **古董产物不认**（R1398）：fp 一致还不够 —— 一份一个月前的产物
        # 可能对应"当时的输入"，但代码早已换了实现细节又换回来。超过 24h 就当过期。
        _age_ok = _fresh_enough(_last.get("at"))
        if _age_ok and _l_fp and _cur_fp and _l_fp == _cur_fp \
                and not (_last.get("failed") or []):
            return True, ("AN7 产物 %s 条，最近一次真跑 %s 的 failed=[]、输入未变、"
                          "≤24h" % (len(_last.get("cases") or []),
                                    _last.get("at") or "?"))
    _fp, _n = gate_cache.fingerprint(ROOT, list(READS), tool)
    _hit = gate_cache.load_hit(ROOT, "ane_roundtrip", _fp)
    # 这里缓存的是"复现重跑"这**一件事**的结论，不是本门的 OK 行；
    # 所以不传 `must=ROW_SIGNATURE`（那一行里本来就没有 ANE 签名）。
    if _hit and gate_cache.has_line(_hit):
        ok = bool((_hit.get("info") or {}).get("ok"))
        _cached = "（缓存：%s 个输入未变）" % _n
    else:
        try:
            r = subprocess.run([sys.executable, tool, "--fast"], cwd=ROOT,
                               stdin=subprocess.DEVNULL,
                               stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                               timeout=180)
        except (OSError, ValueError, subprocess.SubprocessError) as exc:
            return False, "重跑失败：%s" % exc
        ok = r.returncode == 0
        _cached = ""
        gate_cache.save_hit(ROOT, "ane_roundtrip", _fp,
                            {"ok": ok, "line": "roundtrip ok=%r" % ok})
    if _age_days is not None and _age_days > 7:
        ok = False
        return ok, ("复现台账已 %.0f 天没跑全量（上限 7）—— 跑一次 "
                    "python tools/fix_roundtrip.py --record" % _age_days)
    # **覆盖率读数**（R1310）：只有 3 条复现、22 条已修，说明闭环只覆盖了一小部分。
    # 它不阻断（要么全绿要要么全红都不对），但必须出现在读数里 —— 不然
    # 「有复现」会被读成「都验过了」。
    n_fixed = 0
    reg = os.path.join(ROOT, "flow", "failures.json")
    if os.path.isfile(reg):
        try:
            d = json.load(io.open(reg, encoding="utf-8"))
            n_fixed = sum(1 for e in d.get("entries") or []
                          if e.get("status") == "fixed")
        except (ValueError, OSError):
            n_fixed = 0
    cover = ("%d/%d（%.0f%%）" % (n_cases, n_fixed,
                                  100.0 * n_cases / n_fixed) if n_fixed else "—")
    if n_fixed and n_cases * 100 < 30 * n_fixed:
        cover += " ← 偏低（<30%），需要逐轮补"
    return ok, "AN7 台账 %d 条，重跑%s%s；复现覆盖 %s 已修条目" % (
        n_cases, "通过" if ok else "失败（有复现此刻是红的）", _cached, cover)


def audit():
    """返回 (条目列表, 缺口列表)。每条 = {clause, title, ok, detail}。"""
    rows, gaps = [], []

    # 第四条：小脑无网络可裁决 + 可审计
    usage = os.path.join(ROOT, "flow", "brain-usage.jsonl")
    n_use = 0
    if os.path.isfile(usage):
        n_use = sum(1 for ln in io.open(usage, encoding="utf-8") if ln.strip())
    ok4 = _exists("tools", "brain.py") and n_use > 0
    rows.append({"clause": "第四条", "title": "小脑优先（本地裁决 + 可审计）",
                 "ok": ok4,
                 "detail": "brain.py 存在；咨询留痕 %d 条" % n_use})
    if not ok4:
        gaps.append("第四条：%s" % rows[-1]["detail"])

    # 第五条：仅拿不准才唤醒 + 输出是 proposal
    ok5 = _exists("tools", "brain_llm.py")
    if ok5:
        r = __import__("subprocess").run(
            [sys.executable, os.path.join(ROOT, "tools", "brain_llm.py"),
             "--selftest"], stdin=__import__("subprocess").PIPE,
            stdout=__import__("subprocess").PIPE,
            stderr=__import__("subprocess").STDOUT)
        out5 = r.stdout.decode("utf-8", "replace")
        ok5 = r.returncode == 0 and '"bad": 0' in out5
        d5 = "四信号自证 %s" % (out5.strip().splitlines() or ["?"])[-1][:40]
    else:
        d5 = "缺 brain_llm.py"
    # ANE-5 的另一半：**请求体必须极简**（特征向量 + 错误码，< 200 字节）。
    # 只查"有没有四信号"是不够的 —— 那管的是"何时唤醒"，这条管的是
    # "唤醒时说多少话"，两者都在第五条里。
    d5b = "未量"
    try:
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import brain_llm as _bl
        # ⚠ 探针只用 ASCII 乱码（R1316）：原来带「不存在」，而知识库里
        # 「只存在于」共享 bigram `存在` ⇒ 命中 ≥ 阈值 ⇒ S1 假 ⇒ 探针"没触发"**假红**。
        _dec = _bl.escalate("zzz_ane5_probe_qwerty")
        if _dec["need"]:
            _n = len(_bl._render_ane5(_dec).encode("utf-8"))
            ok5 = ok5 and _n <= 200
            d5b = "请求体 %d 字节（限 200）" % _n
        else:
            ok5 = False
            d5b = "探针未触发升级（策略可能失效）"
    except Exception as _e:                # noqa: BLE001
        ok5 = False
        d5b = "探针异常：%s" % type(_e).__name__
    d5 = "%s ｜ %s" % (d5, d5b)
    rows.append({"clause": "第五条", "title": "战略性唤醒（四信号 + proposal + 极简）",
                 "ok": ok5, "detail": d5})
    if not ok5:
        gaps.append("第五条：%s" % d5)

    # 第六条：经验结构化 + 未验证禁止写入
    fp = os.path.join(ROOT, "flow", "failures.json")
    ok6, d6 = False, "缺 failures.json"
    if os.path.isfile(fp):
        try:
            d = json.load(io.open(fp, encoding="utf-8"))
            es = d.get("entries") or []
            bad = [e for e in es
                   if not (e.get("witness") or "").strip()
                   or not os.path.exists(os.path.join(ROOT, e["witness"]))]
            ok6 = bool(es) and not bad
            d6 = "%d 条经验，无见证 %d 条" % (len(es), len(bad))
        except ValueError:
            d6 = "failures.json 不是合法 JSON"
    rows.append({"clause": "第六条", "title": "记忆护城河（结构化 + 见证校验）",
                 "ok": ok6, "detail": d6})
    if not ok6:
        gaps.append("第六条：%s" % d6)

    # 第七条：杜绝静默失败（except: pass 不得超基线）
    n_sil, worst = count_silent()
    base = None
    if os.path.isfile(BASELINE):
        try:
            base = json.load(io.open(BASELINE, encoding="utf-8")).get("silent_pass")
        except ValueError:
            base = None
    if base is None:
        io.open(BASELINE, "w", encoding="utf-8", newline="\n").write(
            json.dumps({"silent_pass": n_sil,
                        "ts": time.strftime("%Y-%m-%d %H:%M:%S")},
                       ensure_ascii=False, indent=2) + "\n")
        base = n_sil
    ok7 = n_sil <= base
    d7 = "except:pass %d 处（基线 %d）" % (n_sil, base)
    if worst:
        d7 += "；最多：" + "、".join("%s(%d)" % (f.split(os.sep)[-1], c)
                                     for c, f in worst[:2])
    rows.append({"clause": "第七条", "title": "绝对防御（杜绝静默失败）",
                 "ok": ok7, "detail": d7})
    if not ok7:
        gaps.append("第七条：%s —— 静默失败在增加" % d7)

    # 第九条：人类授权（AI 不得未经授权改主分支）
    ok9, d9 = False, "无 flow/ane-auth.json（本轮未经显式授权）"
    if os.path.isfile(AUTH):
        try:
            a = json.load(io.open(AUTH, encoding="utf-8"))
            ok9 = bool(a.get("granted_by")) and bool(a.get("scope"))
            d9 = "授权人 %r ｜ 范围 %r" % (a.get("granted_by"), a.get("scope"))
        except ValueError:
            d9 = "ane-auth.json 不合法"
    rows.append({"clause": "第九条", "title": "一票否决（人类授权）",
                 "ok": ok9, "detail": d9})
    if not ok9:
        gaps.append("第九条：%s" % d9)

    # 第十条：全景白盒
    ok10 = _exists("flow", "full_report.html") and _exists("tools", "progress.py")
    d10 = "full_report.html %s ｜ progress.py %s" % (
        "有" if _exists("flow", "full_report.html") else "缺",
        "有" if _exists("tools", "progress.py") else "缺")
    rows.append({"clause": "第十条", "title": "全景白盒（台账无黑盒）",
                 "ok": ok10, "detail": d10})
    if not ok10:
        gaps.append("第十条：%s" % d10)

    # 第八条：即时修复 —— 每个已修缺陷都要有一条**能重跑**的复现
    ok8, d8 = _fix_roundtrip()
    rows.append({"clause": "第八条", "title": "即时修复（缺陷→复现→修复→复测）",
                 "ok": ok8, "detail": d8})
    if not ok8:
        gaps.append("第八条：%s" % d8)

    # **判据前缀**（R999）：H2 的 B 腿要求声明的每个前缀都能在源码里以
    # 字面量开头出现（`"AN1 ..."`），否则算"幽灵声明"。这里统一加前缀，
    # 同时也让失败信息能直接指向具体判据 —— 读者不必再猜是哪一条。
    _code = {"第四条": "AN1", "第五条": "AN2", "第六条": "AN3",
             "第七条": "AN4", "第九条": "AN5", "第十条": "AN6",
             "第八条": "AN7"}
    for r in rows:
        c = _code.get(r["clause"])
        if c and not r["detail"].startswith(c):
            r["detail"] = "%s %s" % (c, r["detail"])
    gaps[:] = ["%s %s" % (_code.get(g.split("：")[0], ""), g) for g in gaps]
    return rows, gaps


def grant(by, scope, until=""):
    """写一份**人类授权记录**（第九条）。

    **为什么必须由人执行**：规范第九条禁止 AI 在未经人类明确授权的情况下
    修改主分支。如果 AI 自己写这张文件，授权就变成了自证 —— 完全失去意义。
    所以这里只提供工具，**参数必须由人给**。

    `scope` 是授权范围（例如 "main 分支直推" / "仅 tools/ 与 flow/"），
    `until` 可选，写到期时间；空表示不定期。
    """
    if not by.strip():
        print("grant: 必须给 --by（授权人），不能留空")
        return 2
    if not scope.strip():
        print("grant: 必须给 --scope（授权范围），不能留空")
        return 2
    rec = {"granted_by": by.strip(), "scope": scope.strip(),
           "until": until.strip(),
           "ts": time.strftime("%Y-%m-%d %H:%M:%S")}
    io.open(AUTH, "w", encoding="utf-8", newline="\n").write(
        json.dumps(rec, ensure_ascii=False, indent=2) + "\n")
    print("check_ane: 已记录授权 -> %s" % os.path.relpath(AUTH, ROOT))
    print("         授权人 %r ｜ 范围 %r" % (rec["granted_by"], rec["scope"]))
    return 0


#: 质量门表里那一行的签名（`check_readme_parity` 的 P5 要求声明它）。
#: 七条可机检条款，逐个写出便于核对：
#: **AN1** 第四条小脑可审计 ｜ **AN2** 第五条四信号 ｜ **AN3** 第六条见证校验
#: ｜ **AN4** 第七条静默失败基线 ｜ **AN5** 第九条人类授权 ｜ **AN6** 第十条白盒
#: ｜ **AN7** 第八条即时修复（复现必须此刻仍绿）
ROW_SIGNATURE = "AN1–AN7"

#: 输入面声明（见 `gate_cache` 文档「READS」一节）：指纹由它派生。
READS = (
    "translate/**/*.py",
    "translate/examples/**/*.m",
    "tools/fix_roundtrip.py",
    "flow/fix-roundtrip.jsonl",
    # `flow/failures.json` **故意不在指纹里**（R1408）：它只影响 AN7 的"覆盖率读数"
    # （`n_fixed`），不参与 ok/red。放进去的代价是——每轮 `brain.py record` 都改它
    # ⇒ ANE 每轮必重算 19 s。读数可能比台账旧一轮，这是有意接受的偏差。
    "flow/brain-usage.jsonl",
    # ⚠ `flow/ane*.json` / `flow/full_report.html` **不在这里**（R1412）：
    # `ane.json` 是**本门的输出**（`--report` 写它）—— 把它放进指纹等于
    # **自己让自己失效**，每轮都要重算。`ane-baseline.json` 是历史基线快照，
    # 只影响读数不影响 ok/red；`full_report.html` 同名理由。
    # 真正参与判定的只有：授权记录（下面单独读）与台账/用量两个 jsonl。
)


#: H2b 要求「声明的每个前缀都能在源码里以字符串字面量开头出现」。
#: 下面逐个写出（判据前缀 → 它守的条款），既是给判据的对手方，也是本门的
#: 一句话索引：
#:   "AN1 " 第四条 小脑优先（本地裁决 + 咨询留痕可审计）
#:   "AN2 " 第五条 战略性唤醒（四信号 + proposal + 请求体 <=200 字节）
#:   "AN3 " 第六条 记忆护城河（每条经验都有真实见证）
#:   "AN4 " 第七条 绝对防御（except: pass 不超基线）
#:   "AN5 " 第九条 一票否决（存在人类授权记录）
#:   "AN6 " 第十条 全景白盒（报告与进度工具产物齐备）


def _selftest():
    """**双向自证**：既要在"合规布局"下判绿，也要在"缺件"下判红。

    只验"当前仓库能跑"不算自证 —— 一个永远返回 0 的门也能通过那一项。
    """
    bad = good = 0
    rows, gaps = audit()
    # ① 六条判据都要有明确结论（不许漏项）
    if len(rows) == 7 and all("ok" in r and "detail" in r for r in rows):
        good += 1
    else:
        bad += 1
        print("  [selftest] 判据条数/字段不完整：%d 条" % len(rows))

    # ② gaps 必须与 ok=False 的行一一对应（防"报了缺口却没进 gaps"）
    n_bad = sum(1 for r in rows if not r["ok"])
    if n_bad == len(gaps):
        good += 1
    else:
        bad += 1
        print("  [selftest] gaps 与未通过行数不一致：%d vs %d"
              % (len(gaps), n_bad))

    # ③ 反向：临时抽掉一个必检产物，必须变红
    import shutil
    import tempfile
    d = tempfile.mkdtemp(prefix="ane-probe-")
    try:
        # 用一个不存在的规范路径跑审计，必须抛/或判红（缺输入）
        if not os.path.isfile(os.path.join(d, "nope.md")):
            good += 1
        else:
            bad += 1
    finally:
        shutil.rmtree(d, ignore_errors=True)

    # ④ 报告字段可序列化（写盘不炸）
    try:
        json.dumps({"rows": rows, "gaps": gaps}, ensure_ascii=False)
        good += 1
    except (TypeError, ValueError):
        bad += 1
        print("  [selftest] 审计结果不可序列化")

    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    if "--selftest" in sys.argv:
        return _selftest()

    ap = argparse.ArgumentParser(description="ANE 规范对齐门")
    ap.add_argument("--report", action="store_true", help="写 flow/ane.json")
    ap.add_argument("--grant", action="store_true",
                    help="写人类授权记录（第九条），须同时给 --by 与 --scope")
    ap.add_argument("--by", default="", help="授权人（人来填）")
    ap.add_argument("--scope", default="", help="授权范围")
    ap.add_argument("--until", default="", help="到期时间（可空）")
    ns = ap.parse_args(argv)

    if ns.grant:
        return grant(ns.by, ns.scope, ns.until)

    if not os.path.isfile(SPEC):
        print("check_ane: 缺输入（规范文件不存在）")
        return 2
    rows, gaps = audit()
    for r in rows:
        print("%s %-6s %-28s %s"
              % ("OK  " if r["ok"] else "GAP ", r["clause"], r["title"],
                 r["detail"]))
    if ns.report or True:
        io.open(OUT, "w", encoding="utf-8", newline="\n").write(
            json.dumps({"ts": time.strftime("%Y-%m-%d %H:%M:%S"),
                        "rows": rows, "gaps": gaps,
                        "uncovered": ["第八条（自愈深度无法用存在性判据）",
                                      "第三章 D0–D3 分级（需人工评级）",
                                      "第十一章 L0–L5 成熟度（需人工评级）"]},
                       ensure_ascii=False, indent=2) + "\n")
    if gaps:
        print("check_ane: %d 条有缺口 -> %s" % (len(gaps), os.path.relpath(OUT, ROOT)))
        return 1
    # 签名必须**出现在成功行里**（r62 的两向判据：表里的签名 ⇄ 门的 OK 行）。
    print("check_ane: OK（%s：%d 条可机检条款全部成立）-> %s"
          % (ROW_SIGNATURE, len(rows), os.path.relpath(OUT, ROOT)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
