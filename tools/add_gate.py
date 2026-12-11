# -*- coding: utf-8 -*-
"""加门登记审计/助手（AG1–AG2）：一道门要在**六个地方**登记，靠记忆必然漏。

来由（R1456 实录）：注册 `check_refscan` 时先后红了四类判据 ——
合同缺条目（H2b/O3）、ASCII 树写错行（H2d）、散文数字没跟着涨（N1）、
发版清单缺注册（RG2）。每一处都能被门抓到，但**一次只报一处**，
于是"加门"变成一轮轮的补丁。

用法
----
    python tools/add_gate.py --check check_refscan    # 只看还缺哪几处（只读）
    python tools/add_gate.py --check check_refscan --json

判据
----
    AG1 六个登记点**要么都有、要么都报**：缺一个就点名，别让人自己找
    AG2 只读：`--check` 绝不写文件（写完再查会掩盖"刚才到底缺了什么"）

退出码
------
    0 = 六处齐全
    1 = 有缺口（逐处点名）
    2 = 缺输入（找不到仓库根）
"""
from __future__ import print_function

import io
import json
import os
import sys

SELFTEST = True

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)

ROW_SIGNATURE = "AG1–AG2"


def _read(rel):
    try:
        return io.open(os.path.join(ROOT, rel), encoding="utf-8",
                       errors="replace").read()
    except (IOError, OSError):
        return ""


def audit(name):
    """返回 [(部位, 是否齐全, 说明)]。`name` 形如 `check_refscan`（不带 .py）。"""
    fn = name + ".py"
    out = []

    # ① 合同条目
    c = _read("tools/check_help_contract.py")
    has = ('"tools/%s": {' % fn) in c
    out.append(("contract", has, "GUARD_CONTRACT 里的退出码条目"))

    # ② 门数下限
    a = _read("tools/check_all.py")
    has = ("check_%s.py" % name.split("check_")[-1] in a) if name.startswith("check_") else (name in a)
    out.append(("check_all/tree", "contract" in a and has, "ASCII 树里的门行"))

    # ③ 发版清单
    r = _read("tools/release.py")
    has = ('"%s"' % name) in r
    out.append(("release.GATES", has, "发版门清单"))

    # ④⑤ 双语 README 表
    for rel in ("README.md", "README_CN.md"):
        t = _read(rel)
        has = ("`%s.py`" % name) in t
        out.append((rel, has, "质量门表里的一行"))

    # ⑥ 运行记录
    try:
        st = json.loads(_read("releases/gates-last-run.json") or "{}")
    except ValueError:
        st = {}
    out.append(("gates-last-run.json", name in st, "上次真跑的记录（RG3 要）"))
    return out


def selftest():
    """两向自证：已登记的门必须"六处齐全"，故意编的门必须报缺。"""
    good = bad = 0
    ok = audit("check_refscan")
    missing = [p for p, has, _ in ok if not has]
    if not missing:
        good += 1
    else:
        bad += 1
        print("  [FAIL] 已登记的 check_refscan 仍缺：%r" % (missing,))
    fake = audit("check_this_gate_does_not_exist")
    if all(not has for _, has, _ in fake):
        good += 1
    else:
        bad += 1
        print("  [FAIL] 不存在的门居然被判齐全")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def _write_help(text):
    try:
        sys.stdout.write(text)
        sys.stdout.flush()
        return True
    except Exception:                                  # noqa: BLE001
        return False


def _last_degrade(name):
    """**上次登记有没有降级**（R1481/R1483）：留痕要有人读，且**不许只报第一条**。"""
    path = os.path.join(ROOT, "flow", "gate-register-last.json")
    try:
        d = json.loads(io.open(path, encoding="utf-8").read())
    except (IOError, OSError, ValueError):
        return
    ws = d.get("warnings") or []
    if not ws:
        return
    print("add_gate: 上次登记有 %d 条降级（%s）" % (len(ws), d.get("ts")))
    for w in ws[:3]:
        print("    - " + str(w)[:80])
    if len(ws) > 3:
        print("    … 另有 %d 条，见 flow/gate-register-last.json" % (len(ws) - 3))

def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--help" in argv or "-h" in argv:
        if not _write_help(__doc__):
            return 2
        return 0
    if "--selftest" in argv:
        return selftest()
    if "--check" not in argv:
        print("add_gate: 需要 --check <门名>（例：--check check_refscan）")
        return 2
    i = argv.index("--check")
    if i + 1 >= len(argv):
        print("add_gate: --check 后面要跟门名")
        return 2
    name = argv[i + 1]
    rows = audit(name)
    missing = [(p, why) for p, has, why in rows if not has]
    if "--json" in argv:
        print(json.dumps({"gate": name,
                          "rows": [{"place": p, "ok": has, "what": w}
                                   for p, has, w in rows],
                          "missing": [p for p, _ in missing],
                          "ok": not missing}, ensure_ascii=False, indent=1))
        return 0 if not missing else 1
    for p, has, why in rows:
        print("%s %-22s %s" % ("[OK  ]" if has else "[MISS]", p, why))
    _last_degrade(name)
    if missing:
        print("add_gate: %s 还缺 %d 处：%s"
              % (name, len(missing), "、".join(p for p, _ in missing)))
        # **哪几处能自动补**要由工具说：清单只在一处定义（gate_register.AUDIT_NAMES）。
        _auto_names = ()
        try:
            import sys as _sys
            if HERE not in _sys.path:
                _sys.path.insert(0, HERE)
            import gate_register as _gr
            _auto_names = tuple(_gr.AUDIT_NAMES.values())
        except (ImportError, AttributeError):
            _auto_names = ("contract", "check_all/tree", "release.GATES",
                           "gates-last-run.json")
        _auto = [p for p, _w in missing if p in _auto_names]
        if _auto:
            print("add_gate: 其中 %s 可用 python tools/gate_register.py --name %s 自动补"
                  % ("/".join(_auto), name))
        return 1
    print("add_gate: %s 六处齐全" % name)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
