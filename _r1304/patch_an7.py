# -*- coding: utf-8 -*-
"""ANE 第八条进门（AN7）：即时修复 = 缺陷 → 复现 → 修复 → 复测 的机器可检闭环。"""
import io
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
P = os.path.join(ROOT, "tools", "check_ane.py")
s = io.open(P, encoding="utf-8", newline="").read().replace("\r\n", "\n")

# ① 文档：表里加一行；把"第八条收不进来"改成"已收进来"
old = "| **第十条 全景白盒** | 无黑盒 | `full_report.html` + `progress.py` 产物存在 |\n"
new = ("| **第八条 即时修复** | 缺陷 → 复现 → 修复 → 复测 | `flow/fix-roundtrip.jsonl` 有 ≥3 条复现，"
       "且**现在重跑**全过（不是「曾经通过了」） |\n"
       "| **第十条 全景白盒** | 无黑盒 | `full_report.html` + `progress.py` 产物存在 |\n")
assert s.count(old) == 1
s = s.replace(old, new)

old = ('**收不进来的**（明确写在这里，避免假装覆盖）：\n'
       '* 第八条「即时修复」—— 依赖 MIR 层的自愈实现深度，无法用存在性判据表达；\n'
       '* 第三/十一章（D0–D3 分级、L0–L5 成熟度）—— 需要人工评级，本门只报"未评"。\n')
new = ('**收不进来的**（明确写在这里，避免假装覆盖）：\n'
       '* 第三/十一章（D0–D3 分级、L0–L5 成熟度）—— 需要人工评级，本门只报"未评"。\n'
       '\n'
       '> 第八条曾经也在这里（"无法用存在性判据表达"）。R1304 换了个说法收进来：\n'
       '> 它不需要判"修得快"，只需要判**修过的每个缺陷都有一条能重跑的复现，且此刻是绿的**\n'
       '> —— 这是可机检的，而且比"修得快"更难糊弄。\n')
assert s.count(old) == 1
s = s.replace(old, new)

s = s.replace("    0 = 六条全部成立\n", "    0 = 七条全部成立\n")

# ② 判据：第八条
old = ('    # **判据前缀**（R999）')
new = ('''    # 第八条：即时修复 —— 每个已修缺陷都要有一条**能重跑**的复现
    ok8, d8 = _fix_roundtrip()
    rows.append({"clause": "第八条", "title": "即时修复（缺陷→复现→修复→复测）",
                 "ok": ok8, "detail": d8})
    if not ok8:
        gaps.append("第八条：%s" % d8)

    # **判据前缀**（R999）''')
assert s.count(old) == 1
s = s.replace(old, new)

# ③ 前缀表 + 签名
old = ('    _code = {"第四条": "AN1", "第五条": "AN2", "第六条": "AN3",\n'
       '             "第七条": "AN4", "第九条": "AN5", "第十条": "AN6"}')
new = ('    _code = {"第四条": "AN1", "第五条": "AN2", "第六条": "AN3",\n'
       '             "第七条": "AN4", "第九条": "AN5", "第十条": "AN6",\n'
       '             "第八条": "AN7"}')
assert s.count(old) == 1
s = s.replace(old, new)

old = ('#: 六条可机检条款，逐个写出便于核对：\n'
       '#: **AN1** 第四条小脑可审计 ｜ **AN2** 第五条四信号 ｜ **AN3** 第六条见证校验\n'
       '#: ｜ **AN4** 第七条静默失败基线 ｜ **AN5** 第九条人类授权 ｜ **AN6** 第十条白盒\n'
       'ROW_SIGNATURE = "AN1–AN6"')
new = ('#: 七条可机检条款，逐个写出便于核对：\n'
       '#: **AN1** 第四条小脑可审计 ｜ **AN2** 第五条四信号 ｜ **AN3** 第六条见证校验\n'
       '#: ｜ **AN4** 第七条静默失败基线 ｜ **AN5** 第九条人类授权 ｜ **AN6** 第十条白盒\n'
       '#: ｜ **AN7** 第八条即时修复（复现必须此刻仍绿）\n'
       'ROW_SIGNATURE = "AN1–AN7"')
assert s.count(old) == 1
s = s.replace(old, new)

# ④ 自证：6 → 7
s = s.replace('    if len(rows) == 6 and all("ok" in r and "detail" in r for r in rows):',
              '    if len(rows) == 7 and all("ok" in r and "detail" in r for r in rows):')

# ⑤ 助手
old = "\ndef audit():\n"
new = '''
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
    try:
        r = subprocess.run([sys.executable, tool], cwd=ROOT,
                           stdin=subprocess.DEVNULL,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                           timeout=240)
    except (OSError, ValueError, subprocess.SubprocessError) as exc:
        return False, "重跑失败：%s" % exc
    ok = r.returncode == 0
    return ok, "%s 复现台账 %d 条，重跑%s" % (
        "AN7", n_cases, "通过" if ok else "失败（有复现此刻是红的）")


def audit():
'''
assert s.count(old) == 1
s = s.replace(old, new)

io.open(P, "w", encoding="utf-8", newline="").write(s.replace("\n", "\r\n"))
print("patched check_ane.py (AN7)")
