# -*- coding: utf-8 -*-
"""**缺口归因**：把未映射语句按"缺口性质"分类，回答"下一刀该切哪"。

    python tools/gap_attrib.py <目录> [-o flow/gap.json]

## 为什么要有它

`unmapped_stats.py` 告诉我"降级率 20.3%"，但不告诉我**剩下的 79.7% 里
哪些能修、哪些修不了**。而这两者的攻关成本差一个数量级：

* **语法缺口**（如 `if (n == 0)` 的括号）—— 改几行解析器就行；
* **运行时缺口**（string / cell / reshape / 外部内置）—— 要新增 C 侧类型与算子。

不分清楚，就会一直挑"看起来简单"的那条去试，而它可能正好是修不了的。

## 分类判据（写死，可复核）

| 类别 | 判据 | 成本 |
|---|---|---|
| `string-switch` | `case '…'` | 需 string 运行时 |
| `string-assign` | 赋值右侧是字符串字面量 | 需 string 运行时 |
| `cell` | 含 `{` / `}` | 需 cell 运行时 |
| `type-predicate` | `isscalar/isvector/isempty/ischar/…` | 有形状可静态折叠，否则需运行时 |
| `builtin-call` | `x = f(...)` 且 f 是已知需运行时的内置（reshape/permute/sort/…） | 需运行时 |
| `index-assign` | `x = x(...)` / 逻辑索引 | 需运行时 |
| `flatten` | 含 `(:)` | 语法 + 运行时 |
| `numeric-switch` | `case <数>` / `case {…}` | **语法可解** |
| `other` | 其余 | 待定 |

退出码：
    0 = 归因完成
    2 = 缺输入（目录不存在或没有 .m）
"""
import argparse
import collections
import io
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "translate"))
import mir as M  # noqa: E402

PRED = re.compile(r"\b(isscalar|isvector|ismatrix|isempty|ischar|isnumeric|"
                  r"islogical|isstruct|iscell|issparse|isa|class)\s*\(")
#: 需要 C 侧运行时的内置（纯语法救不了）
RT_BUILTIN = ("reshape", "permute", "ipermute", "sort", "sortrows", "unique",
              "lower", "upper", "tolower", "toupper", "strcmp", "sprintf",
              "num2str", "str2num", "fieldnames", "setfield", "getfield",
              "rows", "columns", "randperm", "pdist2", "accumarray")
CALL1 = re.compile(r"^([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*\(")


def classify(t):
    s = t.strip()
    if re.match(r"^case\s+['\"]", s):
        return "string-switch"
    if re.match(r"^case\b", s):
        return "numeric-switch"
    if re.search(r"\{|\}", s):
        return "cell"
    if re.search(r"'[^']*'", s) and "=" in s:
        return "string-assign"
    if PRED.search(s):
        return "type-predicate"
    m = CALL1.match(s)
    if m and m.group(2) in RT_BUILTIN:
        return "builtin-call"
    if re.search(r"\(:\)", s):
        return "flatten"
    _m = re.match(r"^([A-Za-z_]\w*)\s*=\s*([A-Za-z_]\w*)\s*\(", s)
    if _m:
        # R1580：区分「对自己取下标/掩码」（`x = x(...)`）与「调用别的函数」
        # （`T = diag(...)`）—— 原先都塞进 index-assign，391 条里多数其实是调用未知函数。
        if _m.group(1) == _m.group(2):
            return "index-assign"
        return "call-assign"
    return _other_sub(s)


def _other_sub(s):
    """把原来一个 `other` 大桶拆开（R1562）。

    实测 1235 条 other 里：赋值 274 · 杂项 253 · 条件/逻辑 227 · 调用 143 ·
    区间 135 · 转置 99 · 多返回值 52 · 复合赋值 19 · 续行 19 · 块 14。
    不拆开，`other` 永远是一个"再说"的垃圾桶，没法排序也没法报价。
    """
    # 多返回值 `[a, b] = f(...)`：与单输出是两套降级路径
    if re.match(r"^\[[^\]]*\]\s*=", s):
        return "multi-output"
    # 复合赋值 `+=` / `-=` / ...（不含 `==` / `<=` / `>=`）
    if re.search(r"(?<![=!<>])[+\-*/]=(?!=)", s):
        return "compound-assign"
    # 续行片段：以字符串或右括号/分号收尾的残片（上一条未映射语句的尾巴）
    if s.startswith(('"', "'")) or s.startswith((')', ';')):
        return "string-fragment" if s.startswith(('"', "'")) else "expr-continuation"
    # 条件/逻辑：比较与 && || ~
    if re.search(r"&&|\|\||[=!<>]=|(?<![=!<>])[<>]", s):
        return "condition-logical"
    # 转置 `'`
    if "'" in s:
        return "transpose"
    # 区间 / 冒号切片（`1:n`、`x(1):x(2)`、`V(:,k)`）—— 按"句子里有冒号"即可
    if ":" in s:
        return "colon-range"
    # 未知函数调用（名字不在已降级算子里）
    if re.match(r"^[A-Za-z_]\w*\s*\(", s) or re.search(r"=\s*[^=]*?\b[A-Za-z_]\w*\s*\(", s):
        return "call-unknown"
    if "=" in s:
        return "assign-expr"
    if re.match(r"^[A-Za-z_]\w*$", s):
        return "bare-ident"
    return "other"


#: 每一类"能不能靠语法解决"的结论（写死，供排序用）
COST = {
    "numeric-switch": "语法（低）",
    "flatten": "语法+运行时（中）",
    "type-predicate": "有形状可折叠（中）",
    "string-switch": "需 string 运行时（高）",
    "string-assign": "需 string 运行时（高）",
    "cell": "需 cell 运行时（高）",
    "builtin-call": "需运行时/外部实现（高）",
    "index-assign": "需运行时（高）",
    "call-assign": "未知函数/调用赋值（高）",
    "other": "待定",
    # R1562 子类（把 other 拆开后各自标代价）
    "multi-output": "语法+多返回值（中）",
    "compound-assign": "语法（低）",
    "string-fragment": "多行语句拆解（低）",
    "expr-continuation": "多行语句拆解（低）",
    "condition-logical": "逻辑运算/比较（中）",
    "transpose": "转置（中）",
    "colon-range": "区间/冒号（中）",
    "call-unknown": "未知函数/运行时（高）",
    "project-call": "工程内函数（跨文件/工程映射）",
    "assign-expr": "表达式（中）",
    "bare-ident": "标识符语句（低）",
}


def scan(src):
    cat = collections.Counter()
    calltop = collections.Counter()
    projtop = collections.Counter()
    condtop = collections.Counter()
    perr = []                                  # 解析抛异常的文件（不得静默跳过）
    rej_um = 0                                 # 被 reject 的函数里的 unmapped（非真缺口）
    cur_rej = False
    ex = {}
    files = [f for f in sorted(os.listdir(src)) if f.endswith(".m")]
    # **工程内定义的函数名**（R1565）：`load_model`、`print_usage` 这种在本目录里有
    # `function` 定义的调用，不是"缺内置"，而是"跨文件/工程映射"问题 —— 与真正的
    # 未知内置要分开，否则前者永远挤在未知函数的榜首。
    _defre = re.compile(
        r"^\s*function\s+(?:\[[^\]]*\]\s*=\s*|[A-Za-z_]\w*\s*=\s*)?"
        r"([A-Za-z_]\w*)\s*\(", re.M)
    defined = set()
    for f in files:
        try:
            _c = io.open(os.path.join(src, f), encoding="utf-8",
                         errors="replace").read()
        except (IOError, OSError):
            continue
        for _m in _defre.finditer(_c):
            defined.add(_m.group(1))
    for f in files:
        try:
            code = io.open(os.path.join(src, f), encoding="utf-8",
                           errors="replace").read()
            txt, _st = M.to_mir(code)
        except Exception as _e:            # noqa: BLE001 - 记录，不要静默吞（R1577）
            perr.append("%s: %s" % (f, type(_e).__name__))
            continue
        for ln in txt.splitlines():
            # R1584：`reject:` 的函数根本没有进翻译（形参/结构/cell 天生不支持）——
            # 它体内的 unmapped 不是"可补缺口"，单独计数，不混进分类榜。
            if ln.startswith("func:"):
                cur_rej = False
                continue
            if ln.startswith("reject:"):
                cur_rej = True
                continue
            if not ln.startswith("unmapped:"):
                continue
            if cur_rej:
                rej_um += 1
                continue
            t = ln[len("unmapped:"):].strip()
            k = classify(t)
            cat[k] += 1
            ex.setdefault(k, t[:70])
            # **子类细节**（R1563）：`call-unknown` 要知道是哪些函数名（否则"未知"仍是笼统的），
            # `condition-logical` 要知道是哪种比较/逻辑（解释器已有 vs 语法缺口）。
            if k == "call-unknown":
                nm0 = re.findall(r"\b([A-Za-z_]\w*)\s*\(", t)
                nm0 = nm0[-1] if nm0 else "?"
                if nm0 in defined:
                    k = "project-call"
                    cat[k] += 1
                    ex.setdefault(k, t[:70])
                    projtop[nm0] += 1
                    continue
            if k == "call-unknown":
                nm = re.findall(r"\b([A-Za-z_]\w*)\s*\(", t)
                calltop[nm[-1] if nm else "?"] += 1
            elif k == "condition-logical":
                st = t.strip()
                if "&&" in st:
                    p2 = "&&"
                elif "||" in st:
                    p2 = "||"
                elif "~" in st:
                    p2 = "~"
                elif "==" in st or "~=" in st:
                    p2 = "==/!="
                elif re.search(r"<=|>=|<|>", st):
                    p2 = "<=/>=/</>"
                else:
                    p2 = "other"
                condtop[p2] += 1
    tot = sum(cat.values())
    return {"source": src, "total": tot,
            "cats": [{"kind": k, "n": v, "pct": round(100.0 * v / tot, 1),
                      "cost": COST.get(k, "待定"), "sample": ex[k]}
                     for k, v in cat.most_common()],
            "parse_errors": perr,
            "rejected_unmapped": rej_um,
            "details": {"call-unknown": calltop.most_common(20),
                        "project-call": projtop.most_common(20),
                        "condition-logical": condtop.most_common(10)}}


def _selftest():
    """GA1：分类器在固定样例上分对（含 R1562 的 other 子类）。"""
    good = bad = 0
    cases = [
        ("case 'a'", "string-switch"),
        ("case 1", "numeric-switch"),
        ("x = {1};", "cell"),
        ("emsg = 'bad';", "string-assign"),
        ("if (! isvector (x))", "type-predicate"),
        ("x = sort (x(:));", "builtin-call"),
        ("y = [a b];", "assign-expr"),
        ("[a, b] = size (x);", "multi-output"),
        ("i += 2;", "compound-assign"),
        ("if (a > 0 && b > 0)", "condition-logical"),
        ("y = (1:n)';", "transpose"),
        ("v = [x(1):x(2)];", "colon-range"),
        ("foo_bar (x);", "call-unknown"),
    ]
    for t, want in cases:
        got = classify(t)
        if got == want:
            good += 1
        else:
            bad += 1
            print("  [selftest] %-24r 分到 %s，期望 %s" % (t, got, want))
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


def main(argv=None):
    argv = argv if argv is not None else sys.argv[1:]
    if "--selftest" in argv:
        return _selftest()
    ap = argparse.ArgumentParser(description="缺口归因")
    ap.add_argument("src")
    ap.add_argument("-o", "--out", default=os.path.join(ROOT, "flow", "gap.json"))
    ns = ap.parse_args(argv)
    if not os.path.isdir(ns.src):
        print("gap_attrib: 缺输入（目录不存在）")
        return 2
    d = scan(ns.src)
    if not d["total"]:
        print("gap_attrib: 缺输入（没有未映射语句）")
        return 2
    io.open(ns.out, "w", encoding="utf-8", newline="\n").write(
        json.dumps(d, ensure_ascii=False, indent=1) + "\n")
    print("[gap] %s ｜ 未映射 %d 条（另有 %d 条在 reject 函数内，不计）"
          % (ns.src, d["total"], d.get("rejected_unmapped", 0)))
    for c in d["cats"]:
        print("  %5d (%4.1f%%) %-16s %-24s %s"
              % (c["n"], c["pct"], c["kind"], c["cost"], c["sample"]))
    if d.get("parse_errors"):
        print("  ⚠ 解析抛异常 %d 个文件：%s"
              % (len(d["parse_errors"]), d["parse_errors"][:5]))
    dd = d.get("details") or {}
    for k in ("call-unknown", "project-call", "condition-logical"):
        if dd.get(k):
            print("  %s 明细：%s" % (k, "、".join("%s×%d" % (a, b) for a, b in dd[k][:8])))
    print("[gap] -> %s" % os.path.relpath(ns.out, ROOT))
    return 0


if __name__ == "__main__":
    sys.exit(main())
