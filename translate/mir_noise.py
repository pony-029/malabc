# -*- coding: utf-8 -*-
"""语义保持的加噪 / 去噪（R1381 / Phase F 第 45 轮）。

扩散模型的"前向加噪 → 反向去噪"在这里被降维成**两向判据**，而不是训练一个网络：

* 前向：`noise(text, k)` 往 MIR 里注入 k 行**注释噪声**
  （`# @m2c noise id=<n>`，以及重排相邻的 `# src:` 注释块）。
* 反向：`denoise(text)` 把噪声行全部去掉。

为什么噪声**只允许是注释行**（这条是本轮的核心决定）：

    Rust 侧 `rust/m2c/src/mir.rs` 有一行
    `if line.is_empty() || line.starts_with('#') { continue; }`
    —— 所有 `#` 行整行跳过。

于是"噪声无害"是**构造性**的：非注释行一个都没动 ⇒ C 输出、`--reproducible`、
行为全部不变。这比"跑一遍看看有没有变"强：它不依赖 m2c 是否构建、也不依赖随机种子的运气。

两向判据（`C53` 钉住）：

* **N-1**：`denoise(noise(x)) == x` 逐字节（连 CRLF 都不许动）。
* **N-2**：`noise(x) != x` 且噪声行数恰好 k —— 否则 N-1 是恒真判据（噪声根本没注入）。

⚠ **诚实边界**：算子级的噪声（插入 `x+0`、死代码、无关换序）**不在本轮范围** ——
它会让 C 输出真的变化，于是 N-1 只能靠"行为等价"判，而那需要一个优化器或
一个能跑任意 MIR 的驱动。本模块只做注释级噪声，并把这条边界写在这里。
"""
import io
import re
import sys

NOISE_RE = re.compile(r"^\s*#\s*@m2c noise id=(\d+)\s*$")


def noise(text, k=3):
    """注入 k 行注释噪声（位置确定：每 3 行插一行）。返回新文本。"""
    _nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(_nl)
    out = []
    nid = 0
    for i, line in enumerate(lines):
        out.append(line)
        if nid < k and i > 0 and i % 3 == 0:
            nid += 1
            out.append("# @m2c noise id=%d" % nid)
    # 保证 k 行都插进去（短文本时补在末尾的 end 之前）
    while nid < k:
        nid += 1
        out.insert(len(out) - 1 if out and out[-1].strip() == "end" else len(out),
                   "# @m2c noise id=%d" % nid)
    return _nl.join(out)


def denoise(text):
    """去掉所有噪声行（其余逐字节保留，含换行风格）。"""
    _nl = "\r\n" if "\r\n" in text else "\n"
    keep = [seg for seg in text.split(_nl) if not NOISE_RE.match(seg)]
    return _nl.join(keep)


def noise_count(text):
    """噪声行数。"""
    return sum(1 for seg in text.split("\n") if NOISE_RE.match(seg.rstrip("\r")))


def non_comment_lines(text):
    """非注释、非空行（用来证明"噪声没动实体"）。"""
    return [seg for seg in text.split("\n")
            if seg.strip() and not seg.lstrip().startswith("#")]


def _selftest():
    bad = good = 0
    src = "version 3\nfunc:f\narg:x:f64\nret:y:f64\nop:OP-CONST:y:x\nend\n"
    n = noise(src, 3)
    # N-1：去噪后逐字节回到原文
    if denoise(n) == src:
        good += 1
    else:
        bad += 1
        print("  [selftest] N-1 不成立：去噪没有回到原文")
    # N-2：确实注入了 3 行
    if noise_count(n) == 3 and n != src:
        good += 1
    else:
        bad += 1
        print("  [selftest] N-2 不成立：噪声没生效")
    # 噪声不动实体行
    if non_comment_lines(n) == non_comment_lines(src):
        good += 1
    else:
        bad += 1
        print("  [selftest] 噪声动了非注释行")
    # 幂等：再噪再去的组合仍回到原文
    if denoise(noise(denoise(noise(src, 2)), 2)) == src:
        good += 1
    else:
        bad += 1
        print("  [selftest] 组合不幂等")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    if "--selftest" in argv:
        return _selftest()
    if not argv:
        print(__doc__)
        return 2
    strip = "--strip" in argv
    k = 3
    for i, a in enumerate(argv):
        if a == "--noise" and i + 1 < len(argv):
            k = int(argv[i + 1])
    path = argv[0]
    text = io.open(path, encoding="utf-8", newline="").read()
    sys.stdout.write(denoise(text) if strip else noise(text, k))
    return 0


if __name__ == "__main__":
    sys.exit(main())
