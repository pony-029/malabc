# -*- coding: utf-8 -*-
"""MIR 元数据三字段（R1379 / Phase F 第 42 轮）。

给**每条 `op:` 行**生成一行注释元数据：

    # @m2c meta depth=<嵌套深度> dist=<数据流距离> slot=<语句序号>

为什么是**后置注记**而不是改发射器：`rust/m2c/src/mir.rs` 的解析器有一行
`if line.is_empty() || line.starts_with('#') { continue; }` —— 所有 `#` 行整行跳过。
所以注记**不改 C 输出、不改 `--reproducible` 的逐字节相等、不改旧 MIR 的读法**，
是纯增量（2026-12-07 实测该行代码）。

三字段的口径（都**只读派生**，不得反向改变任何结论）：

* `depth`：该 op 处在几层 `for:` / `while:` / `if:` 内（1 开始为最外层为 1？不：
  顶层语句 depth=0，进一层 +1）。`end` 出栈。
* `dist`：该 op 的输入变量里，**最晚被写**的那一个距现在几条 op（0 = 没有可追的写）。
* `slot`：op 行在该函数内的序号（1 开始）。

用法：

    python translate/mir_meta.py <mir>          # 打注记后的文本
    python translate/mir_meta.py <mir> --strip  # 去掉注记（应逐字节回到输入）
"""
import io
import re
import sys

META_RE = re.compile(r"^\s*#\s*@m2c meta depth=(\d+) dist=(\d+) slot=(\d+)\s*$")


def _is_frame_open(line):
    return (line.startswith("for:") or line.startswith("while:")
            or line.startswith("if:"))


def _op_parts(line):
    """`op:ID:lhs:a1:a2…` → (id, lhs, args)；形状不对返回 None。"""
    if not line.startswith("op:"):
        return None
    parts = line.split(":")[1:]
    if len(parts) < 2:
        return None
    return parts[0], parts[1], parts[2:]


def annotate(text):
    """返回注记后的文本（只在 `op:` 行前插入一行注释，别的一字不动）。"""
    # **保留原始换行风格**：否则"只加注释"会连带把 CRLF 改成 LF，
    # 而"去掉注记后逐字节回到原文"这条判据就永远不成立。
    _nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(_nl)
    last_write = {}          # 变量 → 写它的 op 的 slot
    depth = 0
    slot = 0
    out = []
    for raw in lines:
        line = raw.strip()
        if _is_frame_open(line):
            depth += 1
        elif line == "end" and depth > 0:
            depth -= 1
        op = _op_parts(line)
        if op is not None:
            slot += 1
            _oid, lhs, args = op
            seen = [last_write[a] for a in args if a in last_write]
            dist = (slot - max(seen)) if seen else 0
            out.append("# @m2c meta depth=%d dist=%d slot=%d"
                       % (depth, dist, slot))
            last_write[lhs] = slot
        out.append(raw)
    return _nl.join(out)


def strip_meta(text):
    """去掉注记行（其余逐字节保留，含换行风格）。"""
    _nl = "\r\n" if "\r\n" in text else "\n"
    keep = [seg for seg in text.split(_nl) if not META_RE.match(seg)]
    return _nl.join(keep)


def fields_of(text):
    """取回 [(slot, depth, dist)]，供判据比对。"""
    out = []
    for seg in text.replace("\r\n", "\n").split("\n"):
        m = META_RE.match(seg)
        if m:
            out.append((int(m.group(3)), int(m.group(1)), int(m.group(2))))
    return out


def _selftest():
    bad = good = 0
    src = ("version 3\nfunc:f\narg:x:f64\nret:y:f64\n"
           "op:OP-CONST:y:x\n"
           "for:i:1:3\n"
           "op:OP-MUL:z:y:i\n"
           "end\n"
           "op:OP-ADD:w:z:y\nend\n")
    ann = annotate(src)
    f = fields_of(ann)
    # 三字段都出现，slot 连续
    if [x[0] for x in f] == [1, 2, 3]:
        good += 1
    else:
        bad += 1
        print("  [selftest] slot 不是 1..N：%r" % (f,))
    # depth：循环里那条是 1
    if f[1][1] == 1 and f[0][1] == 0 and f[2][1] == 0:
        good += 1
    else:
        bad += 1
        print("  [selftest] depth 不对：%r" % (f,))
    # dist：z 读 y（slot1）⇒ 2-1=1；w 读 z(2) 与 y(1) ⇒ 3-2=1
    if f[1][2] == 1 and f[2][2] == 1:
        good += 1
    else:
        bad += 1
        print("  [selftest] dist 不对：%r" % (f,))
    # 反向：strip 后逐字节回到原文
    if strip_meta(ann) == src:
        good += 1
    else:
        bad += 1
        print("  [selftest] strip 之后与原文不等")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    if "--selftest" in argv:
        return _selftest()
    strip = "--strip" in argv
    args = [a for a in argv if not a.startswith("--")]
    if not args:
        print(__doc__)
        return 2
    text = io.open(args[0], encoding="utf-8").read()
    sys.stdout.write(strip_meta(text) if strip else annotate(text))
    return 0


if __name__ == "__main__":
    sys.exit(main())
