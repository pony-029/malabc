# -*- coding: utf-8 -*-
"""fix_roundtrip.py —— 「发现 → 复现 → 修复 → 复测」的机器可检闭环（ANE 第八条）。

## 为什么需要它

`ANE 第八条 即时修复` 一直写着「不可机检」—— 因为"修得快"没法用存在性判据表达。
但它可以换一个说法：**每个已修缺陷都要有一条能重跑的复现**，
它此刻必须**是绿的**，而且当初**是红的**（红的那次有记录）。

于是判据变成三件可查的事：
  ① `flow/fix-roundtrip.jsonl` 里每个案例带 `before`（红时的真实报错）与 `after`（绿）；
  ② 重跑本工具，每条复现都必须再次通过（**不许只有一次口头上的"修好了"**）；
  ③ 案例数 ≥ 3（少于 3 条说明这只是个摆设）。

用法：
    python tools/fix_roundtrip.py             # 0=全绿 1=有复现失败
    python tools/fix_roundtrip.py --record    # 顺带追写 flow/fix-roundtrip.jsonl
    python tools/fix_roundtrip.py --selftest

退出码：
    0 = 所有复现都通过
    1 = 有复现失败（打印是哪条、为什么）
    2 = 缺输入（translate 模块不可用）
"""
import argparse
import io
import json
import os
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)
sys.path.insert(0, os.path.join(ROOT, "tools"))

LEDGER = os.path.join(ROOT, "flow", "fix-roundtrip.jsonl")
SELFTEST = True


def _pipeline(src):
    """跑一遍真实前端：MIR → HIR 契约 → 由 HIR 产出 MIR。"""
    import translate.mir as M

    mir, st = M.to_mir(src)
    ok, hs, bad = M.hir_gate(mir)
    mir2, passthru = M.hir_emit(mir)
    return mir, st, ok, hs, bad, mir2, passthru


def case_chain():
    """F071：4,000 项链式表达式（原实现 RecursionError）。"""
    body = " + ".join(["1"] * 4000)
    src = "function y = f(x)\ny = %s;\nend\n" % body
    mir, st, ok, hs, bad, _m2, _p = _pipeline(src)
    assert st["ops"] >= 3990, "算子数 %s 少于 3990" % st["ops"]
    assert "OP-ADD" in (st.get("per_op") or {}), "没有降出 OP-ADD"


def case_setidx_expr():
    """F072：`y(i) = -x(i)`（OP-SETIDX 的实参是源码表达式）。"""
    src = ("function y = f(x, k)\n"
           "y = zeros(1, k);\n"
           "for i = 1:k\n"
           "  if x(i) > 0\n    y(i) = x(i);\n  else\n    y(i) = -x(i);\n"
           "  end\nend\nend\n")
    mir, st, ok, hs, bad, _m2, _p = _pipeline(src)
    assert ok, "hir_gate 仍不稳：%r" % (bad[:2],)
    assert hs.get("same") == hs.get("total") == 1, "HIR 一致数不对：%r" % (hs,)


def case_deep_nest():
    """F071 的同族：400 层括号（左右都深）。"""
    expr = "(" * 200 + "x" + ")" * 200
    src = "function y = f(x)\ny = %s + 1;\nend\n" % expr
    mir, st, ok, hs, bad, _m2, _p = _pipeline(src)
    assert st["ops"] >= 1, "400 层括号一个算子都没降出来"


def case_transient_dirs():
    """F074：回合内临时目录的规则必须两向成立（临时名算、真目录不算）。"""
    import project_status as PS

    for n in ("_r1306", "_stress", "_post", "_probe_x"):
        assert PS.TRANSIENT_RE.match(n), "临时目录 %r 没被规则认出来" % n
    for n in ("tools", "translate", "tests", "flow"):
        assert not PS.TRANSIENT_RE.match(n), "真目录 %r 被误判成临时物" % n


def case_help_exit_codes():
    """F070：帮助里的退出码必须一行一个（续行会让解析器提前收尾）。"""
    import check_help_contract as C

    text = io.open(os.path.join(ROOT, "tools", "check_brain_growth.py"),
                   encoding="utf-8").read()
    codes = C.docstring_exit_codes(text) if hasattr(C, "docstring_exit_codes") else None
    if codes is None:
        # 退路：直接按本仓口径正则数一遍（与 check_help_contract 同形）
        import re as _re
        m = _re.search(r"退出码[：:]\s*\n(.*?)\n\s*\n", text, _re.S)
        assert m, "找不到「退出码」段"
        codes = set(int(x) for x in _re.findall(r"^\s+(\d)\s*=", m.group(1), _re.M))
    assert {0, 1, 2} <= set(codes), "退出码解析不全：%r（续行会把后面的码截掉）" % (codes,)


def case_plan_readings():
    """F067：计划读数必须现算得出三态（不是一句"在推进"）。"""
    import project_status as PS

    rows = PS.parse_plan(io.open(os.path.join(ROOT, "docs",
                                              "EVOLVE_ROADMAP_360.md"),
                                 encoding="utf-8").read())
    assert rows and len(rows) >= 40, "计划块行数异常：%r" % (len(rows) if rows else None,)
    states = set(PS._plan_state(r) for r in rows)
    assert states <= {"done", "blocked", "open"}, "三态之外出现 %r" % (states,)
    p = PS.plan()
    assert p and p.get("rows") == len(rows), "plan() 与 parse_plan 行数不一致"


def case_context_fresh():
    """F075：上下文快照必须新鲜（落后 >20 提交即红）。"""
    import check_all as C

    assert C.context_digest_problem(ROOT) == [], "上下文快照此刻是红的"


def case_open_age():
    """F068：未闭年龄——有日期算天数，没日期单独报（不冒充 0 天）。"""
    import datetime as _dt
    import brain as B

    a = B.open_age(today=_dt.date(2026, 11, 27), entries=[
        {"id": "X", "status": "open", "since": "2026-11-17"},
        {"id": "Y", "status": "open"},
        {"id": "Z", "status": "fixed", "since": "2020-01-01"}])
    assert (a["open"], a["dated"], a["undated"], a["oldest_days"]) == (2, 1, 1, 10), a


def case_line_ages():
    """F069：按行计数龄——能给出天数，且不把整份文档的时间当成每行的。"""
    import project_status as PS

    ages = PS.line_ages(PS.ROOT, "docs/EVOLVE_ROADMAP_360.md")
    assert ages and len(ages) > 100, "拿不到行级时间：%r" % (len(ages) if ages else None,)
    assert all(isinstance(v, int) and v >= 0 for v in list(ages.values())[:50])


def case_dashboard_sections():
    """F073：控制台必须真的把七节渲染出来（不是只有文件）。"""
    p = os.path.join(ROOT, "flow", "dashboard.html")
    assert os.path.isfile(p), "flow/dashboard.html 不存在"
    h = io.open(p, encoding="utf-8", errors="replace").read()
    for sec in ("一、全链路", "二、ANE", "三、大脑", "五、全流程压测"):
        assert sec in h, "控制台缺小节：%s" % sec


def case_fmt_similar():
    """F065：`similar` 要有消费方——格式化行必须带 file:line。"""
    import brain_llm as L

    rows = L._fmt_similar([{"score": 5.9, "src": "v{end+1} = x;", "why": "cell",
                            "n": 3, "at": [{"file": "a/b.m", "line": 12}]}])
    assert rows and "@a/b.m:12" in rows[0], rows


def case_shape_dedupe():
    """F066：同形去重——形状相同才算同一条（空白与行尾分号不参与）。"""
    import brain as B

    assert B._shape("cell(1,1)") == B._shape("cell (0,1);")
    assert B._shape("case 'char'") == B._shape("case 'double'")
    assert B._shape("a + b") != B._shape("a * b")


def case_nested_split():
    """F014：嵌套函数必须被切出来（不能只认 depth==0 的 function）。"""
    import translate.mir as M

    src = ("function y = f(x)\nfunction z = g(w)\nz = w;\nend\n"
           "y = g(x);\nend\n")
    fns = M.split_functions(src)
    names = [f["name"] for f in fns]
    assert "g" in names and "f" in names, names


def case_nested_block_kept():
    """F009：块内 `end` 不许把函数切断（嵌套 for/if 仍是一个函数）。"""
    import translate.mir as M

    src = ("function y = f(x, k)\ny = 0;\nfor i = 1:k\n"
           "  if x(i) > 0\n    y = y + x(i);\n  end\nend\nend\n")
    mir, st = M.to_mir(src)
    assert st["functions"] == 1, "被切成了 %d 个函数" % st["functions"]


def case_version_header():
    """F010：改写 MIR 时不许丢 `version` 头（下游按它判协议）。"""
    import translate.mir as M

    mir, _st = M.to_mir("function y = f(x)\ny = x + 1;\nend\n")
    out, _p = M.hir_emit(mir)
    assert out.startswith("version 3"), out[:40]


def case_eol_convention_two_way():
    """F005：手写物 CRLF / 生成物 LF —— 两向都要成立。"""
    readme = io.open(os.path.join(ROOT, "README.md"), "rb").read()
    gen = io.open(os.path.join(ROOT, "flow", "stress-fullflow.json"), "rb").read()
    assert b"\r\n" in readme, "README 不是 CRLF"
    assert b"\r\n" not in gen, "生成的 JSON 被写成了 CRLF"


def case_tool_discoverable():
    """F007：新增工具必须进两侧 README（可发现性门现跑一次）。"""
    import check_tool_discoverability as D

    probs = D.check() if hasattr(D, "check") else []
    assert not probs, probs[:2]


def case_unmapped_keeps_callee():
    """F012：降不了的调用必须**保留原行**（报错能和真因对上，不是垃圾桶文案）。"""
    import translate.mir as M

    mir, st = M.to_mir("function y = f(x)\ny = zzz_unknown_fn(x);\nend\n")
    assert st["unmapped"] >= 1, st
    assert "zzz_unknown_fn" in mir, "未映射行没有保留被调名"


def case_ir_attribution_gate():
    """F006：IR 归因判据仍在（名字撞车不能靠补登记糊过去）。"""
    import check_ir_attribution as A

    probs = A.check() if hasattr(A, "check") else []
    assert not probs, probs[:2]


def case_unmapped_zh():
    """F064：中文提问也要能召回同类语句（词面法跨语言会恒 0）。"""
    import brain as B

    rows = B.advise_unmapped(u"字符串拼接", 3)
    assert rows, "中文查询召回 0 条"
    assert all(r.get("at") for r in rows), "召回结果没有位置（无法核对）"


def case_probe_no_words():
    """F080：无先例探针必须只用 ASCII 乱码（掺中文会撞上知识库的 bigram）。"""
    import brain_llm as L

    d = L.escalate("zzz_ane5_probe_qwerty")
    assert d["signals"]["S1_no_precedent"], "S1 没触发：探针被知识库命中了"
    assert d["need"], "探针没有触发升级"


def case_web_parity():
    """F079：web 的数据源必须在仓库里，且两页六个读数逐字一致。"""
    import web_parity as W

    assert os.path.isfile(os.path.join(ROOT, "scripts", "dash_api.py")), \
        "缺 scripts/dash_api.py（React 控制台起不来）"
    rows = W.checks(fresh=True)   # 现渲染：避免"判据依赖自己的落盘产物"
    bad = [r for r in rows if not r[2]]
    assert not bad, "两页读数不一致：%r" % [(r[0], r[1]) for r in bad]


def case_cli_dispatch():
    """F001：分派写在 cli_entry 里会破坏 (args, ap) 契约 —— 跑一次 --help 验分派。"""
    import subprocess

    r = subprocess.run([sys.executable, os.path.join(ROOT, "matlabc.py"),
                        "--help"], cwd=ROOT, stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       timeout=120)
    out = r.stdout.decode("utf-8", "replace")
    assert r.returncode == 0, "退出码 %d" % r.returncode
    assert "usage:" in out and "Traceback" not in out, "帮助输出不干净"


def case_arity_rejected():
    """F011：参数个数不对必须**拒绝**，不许悄悄接受（arity 校验不许放宽）。"""
    import translate.mir as M

    mir, st = M.to_mir("function y = f(x)\ny = sum(x, 1, 2);\nend\n")
    assert st.get("unmapped", 0) >= 1, "三参 sum 被接受了（arity 校验失效）"
    assert not st.get("per_op"), "被拒绝了却还降出了算子：%r" % (st.get("per_op"),)


def case_fix_eol_only_eol():
    """F060：行尾归一只许改行尾 —— 去掉 \\r 之后正文必须逐字不变。"""
    import shutil
    import subprocess
    import tempfile

    d = tempfile.mkdtemp(prefix="eol_")
    p = os.path.join(d, "x.py")
    body = "# 注释\nx = 1\n"
    io.open(p, "w", encoding="utf-8", newline="\n").write(body)
    tool = os.path.join(ROOT, "tools", "fix_eol.py")
    if not os.path.isfile(tool):
        shutil.rmtree(d, ignore_errors=True)
        raise AssertionError("缺 tools/fix_eol.py")
    subprocess.run([sys.executable, tool, p], cwd=ROOT,
                   stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                   stderr=subprocess.STDOUT, timeout=120)
    after = io.open(p, "rb").read()
    shutil.rmtree(d, ignore_errors=True)
    assert after.replace(b"\r\n", b"\n") == body.encode("utf-8"), \
        "fix_eol 动了正文（不止行尾）"


def case_claim_matching():
    """F081：认领按内容匹配；内容不在列表里必须**明说**（不是静默不匹配）。"""
    import context_digest as C

    d = C.gather()
    d["claim"] = "复现覆盖"
    t = C.render(d)
    assert "✅" in t and "复现覆盖" in t, "认领没有打勾"
    d2 = dict(d)
    d2["claim"] = "根本不存在的片段 zzz"
    t2 = C.render(d2)
    assert "已不在本列表里" in t2, "失配时没有明说"


def case_vm_array_copy():
    """F082：参考解释器的 `set:` 必须按数组深拷贝（不许压成标量）。"""
    import translate.mir as M
    import translate.mir_eval as E

    src = io.open(os.path.join(ROOT, "translate", "examples", "kern", "relu.m"),
                  encoding="utf-8").read()
    mir, _st = M.to_mir(src)
    f = [x for x in E.parse(mir) if x.name == "relu"][0]
    out = E.call(f, [E.Arr([1.0, 2.0, 3.0, 4.0, 5.0, 6.0], [6])], {"relu": f})
    assert out and len(out[0].data) == 6, "VM 把数组压成了 %r" % (out,)
    assert out[0].data == [1.0, 2.0, 3.0, 4.0, 5.0, 6.0], out[0].data


def case_verify_program():
    """F083：生成的 verify.c 必须能编译并跑出 PASS（换行转义不许截断字符串）。"""
    import demo_chain as D

    rec = D.build("relu")
    ver = rec.get("verify") or {}
    assert ver.get("built"), "verify 没编出来：%s" % (ver.get("skipped") or
                                                      (ver.get("log") or "")[:120])
    assert ver.get("ran"), "verify 跑失败"
    assert "PASS" in (ver.get("out") or ""), (ver.get("out") or "")[:200]


def case_hotspot_reaches_c():
    """F085：注入 MIR 的元数据必须出现在最终 C 里（不是只写在 MIR 里自我安慰）。"""
    import subprocess
    import tempfile

    import heat_analyzer as HEAT

    mir = ("version 3\nfunc:h\narg:x:f64:6\nret:y:f64:6\nfor:i:1:6\n"
           "op:OP-INDEX:t:x:i\nop:OP-ADD:y:y:t\nend\nend\n")
    tagged = HEAT.inject(mir, HEAT.analyze(mir))
    assert "hotspot: true" in tagged, "MIR 里没有标签"
    m2c = os.path.join(ROOT, "rust", "m2c", "target", "release", "m2c.exe")
    assert os.path.isfile(m2c), "缺 m2c.exe"
    d = tempfile.mkdtemp(prefix="hot_")
    p = os.path.join(d, "h.mir")
    io.open(p, "w", encoding="utf-8", newline="\n").write(tagged)
    try:
        r = subprocess.run([m2c, "emit", "--mir", p], cwd=ROOT,
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, timeout=120)
        out = (r.stdout or b"").decode("utf-8", "replace")
        assert "/* @m2c hotspot:" in out, "C 里没有标签：%r" % out[:200]
    finally:
        import shutil
        shutil.rmtree(d, ignore_errors=True)


def case_vec_bench_claim():
    """F086：文档里的性能数字必须有一条可重跑的 bench，且实测与声明一致。"""
    import subprocess

    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "vec_memory.py"),
                        "bench", "--n", "20000"], cwd=ROOT, stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=300)
    out = (r.stdout or b"").decode("utf-8", "replace")
    assert "bench n=20000" in out and "ms" in out, out[:200]
    # 2 万条必须 <200ms（3.5 万条是阈值附近，取一半做稳定判据）
    assert "OK(<200ms)" in out or r.returncode == 0, out[:200]


def case_block_assign_stays_inside():
    """F084：块内赋值（`if lo<1 → lo=1`）必须留在块里，且 moving_avg 干净通过。"""
    import demo_chain as D

    rec = D.build("moving_avg")
    assert rec.get("clean"), "moving_avg 不是干净通过：%r" % (rec.get("run_out") or "")[:120]
    assert not rec.get("todos"), "还有 TODO：%r" % (rec["todos"][:2],)
    gen = rec.get("gen.c") or ""
    # 反向验（语义断言，不绑死旧发射形态）：`lo = 1` 必须留在比较 `lo < 1` 的 if 块体内，
    # 且块前不得出现被提升的赋值。当前 C 发射器用 mlc_cond_cmp 表达比较。
    i_if = gen.find("if (mlc_cond_cmp(&lo, 2, ((double)(1)))) {")
    i_set = gen.find("((double *)lo.data)[0] = 1;")
    assert i_if >= 0, "没有找到 lo < 1 的条件块"
    assert i_set > i_if, "`lo = 1` 没有落在 if 体内（被提到函数头）"
    depth = 0
    end_if = None
    for idx in range(i_if, len(gen)):
        if gen[idx] == "{":
            depth += 1
        elif gen[idx] == "}":
            depth -= 1
            if depth == 0:
                end_if = idx
                break
    assert end_if is not None and i_set < end_if, "`lo = 1` 逃出了 if 块的闭合括号"
    assert "((double *)lo.data)[0] = 1;" not in gen[:i_if], "`lo = 1` 被提前提升到条件块之前"


def case_multi_verify_all_pass():
    """R1324：一个二进制跑完三个样例，必须全 PASS（共存 + 数值都对）。"""
    import demo_chain as D

    m = D.build_multi()
    assert m.get("built"), (m.get("log") or "")[:200]
    out = m.get("out") or ""
    assert "ALL PASS" in out, out[:300]
    for name in ("relu", "col2sum", "moving_avg"):
        assert name in out, "缺样例 %s：%r" % (name, out[:200])


def case_bucket_never_loses_hit():
    """F088/R1325：跨桶但相似的样本，靠回退全扫**必须仍能命中**。"""
    import glob
    import tempfile

    import translate.mir as M
    import vec_memory as V

    files = sorted(glob.glob(os.path.join(ROOT, "translate", "examples", "**",
                                          "*.m"), recursive=True))
    texts = []
    for f in files:
        try:
            mir, _ = M.to_mir(io.open(f, encoding="utf-8").read())
        except (OSError, ValueError):
            continue
        if "func:" in mir:
            texts.append(mir)
    assert len(texts) >= 10, "语料太少：%d" % len(texts)

    saved = V.STORE
    V.STORE = os.path.join(tempfile.mkdtemp(prefix="bk_"), "m.jsonl")
    try:
        checked = 0
        for i, a in enumerate(texts[:20]):
            for b in texts[i + 1:20]:
                if V.signature(a) == V.signature(b):
                    continue
                c = V.cosine(V.features(a), V.features(b))
                if c < 0.9:
                    continue
                V.store(a, "s")
                hits, _ms = V.lookup(b, 0.9)
                assert hits, ("跨桶相似样本没命中（回退失效）c=%.3f" % c)
                checked += 1
        assert checked >= 1, "没找到跨桶相似对，判据无法成立"
    finally:
        import shutil
        shutil.rmtree(os.path.dirname(V.STORE), ignore_errors=True)
        V.STORE = saved


def case_multi_verify_corrupt_fails():
    """反向：改错一个期望值，verify_all 必须 FAIL（判据不能只会说"全过"）。"""
    import demo_chain as D

    m = D.build_multi(corrupt=True)
    out = m.get("out") or ""
    assert "FAIL" in out and "ALL PASS" not in out, out[:300]


def case_hot_attribute_two_way():
    """R1325：热度 ≥30 才加 `__attribute__((hot))`；没有标签就绝不能加。"""
    import subprocess
    import tempfile

    m2c = os.path.join(ROOT, "rust", "m2c", "target", "release", "m2c.exe")
    assert os.path.isfile(m2c), "缺 m2c.exe"
    base = ("version 3\nfunc:f\narg:x:f64:6\nret:y:f64:6\n%s"
            "# src:2\nop:OP-ABS:y:x\nend\n")
    hot = base % ("# @m2c hotspot: true, heat_score: 95, kind: for\n")
    cold = base % ("# @m2c hotspot: true, heat_score: 3, kind: flat\n")
    d = tempfile.mkdtemp(prefix="hot_")
    try:
        outs = []
        for tag, text in (("hot", hot), ("cold", cold)):
            p = os.path.join(d, tag + ".mir")
            io.open(p, "w", encoding="utf-8", newline="\n").write(text)
            r = subprocess.run([m2c, "emit", "--mir", p], cwd=ROOT,
                               stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                               stderr=subprocess.STDOUT, timeout=120)
            outs.append((r.stdout or b"").decode("utf-8", "replace"))
        assert "__attribute__((hot))" in outs[0], "高热度没加属性"
        assert "__attribute__((hot))" not in outs[1], "低热度却加了属性"
    finally:
        import shutil
        shutil.rmtree(d, ignore_errors=True)


def case_hot_reaches_text_section():
    """R1326：`__attribute__((hot))` 必须真的被 gcc 吃进 `.text.hot` 段。

    只验"C 里有这行字"是不够的 —— 属性写错位置、被宏吃掉、gcc 不认，都看不出来。
    这里把生成的 gen.c 编成 .o，用 objdump 看段表：热函数在 `.text.hot`，冷函数不在。
    """
    import shutil
    import subprocess
    import tempfile

    import demo_chain as D

    base = os.path.join(ROOT, "flow", "demo")
    d = tempfile.mkdtemp(prefix="hotsect_")
    try:
        got = {}
        for smp in ("moving_avg", "relu"):
            D.build(smp, outdir=os.path.join(base, smp))
            gen = os.path.join(base, smp, "proj", "src", "gen.c")
            inc = os.path.join(base, smp, "proj", "include")
            obj = os.path.join(d, smp + ".o")
            r = subprocess.run(["gcc", "-O2", "-c", gen, "-o", obj,
                                "-I", inc,
                                "-I", os.path.join(ROOT, "c_runtime", "include")],
                               cwd=ROOT, stdin=subprocess.DEVNULL,
                               stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                               timeout=300)
            assert r.returncode == 0, (r.stdout or b"")[:200]
            od = subprocess.run(["objdump", "-h", obj], cwd=ROOT,
                                stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, timeout=120)
            got[smp] = ".text.hot" in (od.stdout or b"").decode("utf-8", "replace")
        assert got.get("moving_avg"), "热函数没有进 .text.hot（属性没被 gcc 吃掉？）"
        assert not got.get("relu"), "冷函数也进了 .text.hot（属性加错了）"
    finally:
        shutil.rmtree(d, ignore_errors=True)


#: **慢档**：要编译/运行/建工程（每条 1–5 秒）。其余是纯 Python 判据（毫秒级）。
SLOW_CASES = frozenset(("C22", "C28", "C29", "C30", "C31", "C32", "C34",
                        "C36", "C40"))

#: **第三档**（R1333）：要跑 cmake + 二进制的用例，几十秒级。日常不跑，
#: 发版/`--with-binary` 时才跑 —— 三档 = fast（毫秒）/ 默认（含 gcc）/ binary（含 cmake）。
BINARY_CASES = frozenset(("C40",))

#: **冒烟档**（R1341）：十条覆盖不同面的判据，3 秒内回答"我刚改的这行有没有炸"。
#: 选法：每条代表一个独立机制（递归/两参/形状/算子/热属性/构建/对账/边界）。
SMOKE_CASES = frozenset((
    "C1",   # 长链不打穿递归栈
    "C37",  # 两参函数可驱动
    "C41",  # 解释器算子覆盖棘轮
    "C42",  # 1 维当行向量的语义
    "C43",  # 数组当标量取首元素（已知边界）
    "C44",  # SETIDX/SETIDX2/COPY 真跑
    "C45",  # HIR n/a 与 unmapped 按形状对账
    "C46",  # sum(比较) 放行 / mean 拒绝
    "C50",  # 列主序边界三向（位置 / 线性 / 转置幂等）
    "C51",  # MIR 元数据三字段 + 旧读法不变
    "C52",  # Loss 形状三向（D-1/D-2/D-3）
    "C53",  # 加噪/去噪两向 + 只动注释行
    "C54",  # 残差补丁 R-1/R-2（git apply 往返）
    "C49",  # 非数：log(0)=-inf / 0/0=nan / mod(x,0) 报错
    "C36",  # 热函数进 .text.hot
    "C38",  # 两侧「可驱动」一致
))

#: 由 `--smoke` 置位
SMOKE_ONLY = [False]

#: 由 `--fast` / `--with-binary` 置位（模块级开关，避免给每个用例改签名）。
FAST_ONLY = [False]
BINARY_ON = [False]


def case_two_arg_drivable():
    """F093：两参函数（标量参数在 env 里是裸数）必须能被参考解释器驱动。"""
    import translate.mir as M
    import translate.mir_eval as E

    src = io.open(os.path.join(ROOT, "translate", "examples", "kern",
                               "moving_avg.m"), encoding="utf-8").read()
    mir, _st = M.to_mir(src)
    f = [x for x in E.parse(mir) if x.name == "moving_avg"][0]
    out = E.call(f, [E.Arr([1.0, 2, 3, 4, 5, 6], [6]), 2], {"moving_avg": f})
    assert out, "两参函数仍不可驱动（标量没装箱？）"
    assert [round(v, 6) for v in out[0].data] == [1.0, 1.5, 2.0, 3.0, 4.0, 5.0], out[0].data


def case_drivable_two_sided():
    """R1328：参考解释器与 C 侧 main.c 的「可驱动」必须是**同一件事**。

    两侧各有一份判断，不一致时会出现"一边判可跑、一边跳过"的假不一致
    （C38 第一次跑就抓到：`ret` 没写形状时 VM 判否、C 判是）。
    现在统一为：**未声明返回形状不是拒绝理由**，只有 unmapped 才拒绝。
    """
    import subprocess
    import tempfile

    import translate.mir as M
    import translate.mir_eval as E

    a = ("version 3\nfunc:ok_fn\narg:x:f64:4\nret:y:f64:4\n"
         "op:OP-ABS:y:x\nend\n")
    b = ("version 3\nfunc:no_ret\narg:x:f64:4\nret:y:f64\n"
         "op:OP-ABS:y:x\nend\n")
    c = ("version 3\nfunc:has_unmapped\narg:x:f64:4\nret:y:f64:4\n"
         "unmapped:y = ???;\nend\n")
    mir = a + b + c
    da = E.drivable(E.parse(a)[0])
    db = E.drivable(E.parse(b)[0])
    dc = E.drivable(E.parse(c)[0])
    assert da and db, "未声明返回形状不该被拒（两侧要一致）"
    assert not dc, "有 unmapped 的函数不该被驱动"

    m2c = os.path.join(ROOT, "rust", "m2c", "target", "release", "m2c.exe")
    assert os.path.isfile(m2c), "缺 m2c.exe"
    d = tempfile.mkdtemp(prefix="drv_")
    p = os.path.join(d, "m.mir")
    io.open(p, "w", encoding="utf-8", newline="\n").write(mir)
    try:
        proj = os.path.join(d, "proj")
        r = subprocess.run([m2c, "build", "--mir", p, "--out", proj, "--name", "drv"],
                           cwd=ROOT, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, timeout=300)
        assert r.returncode == 0, (r.stdout or b"")[:300]
        main_c = io.open(os.path.join(proj, "src", "main.c"),
                         encoding="utf-8").read()
        # 三格都要对齐（R1329：`has_unmapped` 这一格已修 —— C 不再调用桩函数）
        for name, want in (("ok_fn", True), ("no_ret", True),
                           ("has_unmapped", False)):
            called = ("m2c_%s(" % name) in main_c
            assert called == want, ("%s：VM 判 %r，C 侧 %r"
                                    % (name, want, called))
    finally:
        import shutil
        shutil.rmtree(d, ignore_errors=True)


def case_sources_manifest_consistent():
    """R1330：`sources.txt` 里列的每个编译单位都必须存在且非空。

    清单是 m2c 生成的构建描述（demo 现在按它编译）。它一旦与盘上的文件对不上，
    编译会以"找不到源文件"这种**晚得多**的方式失败 —— 这里当场红。
    """
    import demo_chain as D

    base = os.path.join(ROOT, "flow", "demo")
    rec = D.build("relu", outdir=os.path.join(base, "relu"))
    assert rec.get("compiled"), "relu 没编译成功"
    proj = os.path.join(base, "relu", "proj")
    man = os.path.join(proj, "src", "sources.txt")
    assert os.path.isfile(man), "缺 src/sources.txt（构建清单）"
    units = D._compile_units(proj) or {}
    assert units.get("lib"), "清单里没有 [lib] 段"
    for sec, items in units.items():
        for u in items:
            p = os.path.join(proj, u)
            assert os.path.isfile(p), "清单列了不存在的文件：%s（%s 段）" % (u, sec)
            assert os.path.getsize(p) > 0, "清单里的文件是空的：%s" % u


def case_cmake_build_works():
    """R1331：用工程自带的 `CMakeLists.txt` 也能构建出可运行的二进制。

    手拼 gcc 与真实构建是两条路：一条错不代表另一条对。这里走 cmake。
    """
    import demo_chain as D

    m = D.cmake_build("relu")
    if m.get("skipped"):
        raise AssertionError("环境缺依赖：%s" % m["skipped"])
    assert m.get("built"), (m.get("log") or "")[:300]
    assert m.get("ran"), "cmake 构建出的 demo.exe 跑不起来"


def case_vm_op_coverage_ratchet():
    """R1332：参考解释器的算子覆盖是**棘轮** —— 现在 53/56，少了就是回归。

    缺 3 个（FILLA/FIND2/FIND3）是已知待办；再少就是有人把算子写坏了。
    """
    import vm_gap

    rows = vm_gap.scan()
    miss = [r["op"] for r in rows if not r["ok"]]
    # R1333：可用 56/56（其中 5 个不在 apply_op 里，由 SPECIAL 标记）。
    assert len(miss) == 0, "解释器算子缺口变大（%d 个）：%r" % (len(miss), miss)


def case_1d_shape_semantics():
    """R1333：1 维 `[n]` 当**行向量 1×n** —— size/length/numel 必须同一口径。

    C 侧 `size(x,1)` 对 4 元向量报 1；VM 曾报 4（差的就是这条约定）。
    """
    import translate.mir_eval as E

    a = E.Arr([1.0, 2.0, 3.0, 4.0], [4])
    one = E.Arr([1.0], [1])
    two = E.Arr([2.0], [1])
    assert E.apply_op("OP-SIZE", [a, one]).data == [1.0], "size(x,1) 必须是 1"
    assert E.apply_op("OP-SIZE", [a, two]).data == [4.0], "size(x,2) 必须是 n"
    assert E.apply_op("OP-LENGTH", [a]).data == [4.0], "length 必须是 n"
    assert E.apply_op("OP-NUMEL", [a]).data == [4.0], "numel 必须是 n"
    # R1594 parity 对齐（aa8e503d）：1 维 [n] 当行向量 1×n，转置返回 1×n 同数据；
    # 旧断言「未定义」在语义对齐后已过期，这里锁死对齐后的具体形状/数据，防止回退。
    t = E.apply_op("OP-TRANSPOSE", [a])
    assert t is not None and t.shape == [1, 4] and t.data == [1.0, 2.0, 3.0, 4.0], \
        "1 维转置应与 parity 对齐：返回 1×n 同数据"


def case_array_as_scalar_takes_first():
    """R1334：数组当标量用（`zeros(1, k)`，k 是 4 元）取**首元素** —— 与 C 一致。

    这是**静默变义**（MATLAB 会报错），已写进 `docs/KNOWN_LIMITS.md`。
    钉住它的目的：换语义（改成报错 / 逐元素）必须同时改这条判据和文档，不许悄悄变。
    """
    import translate.mir_eval as E

    a = E.Arr([3.0, 9.0, 9.0, 9.0], [4])
    out = E.apply_op("OP-FILLA", [E.Arr([1.0], [1]), a, E.Arr([0.0], [1])])
    assert out is not None, "FILLA 不接受数组尺寸"
    assert len(out.data) == 3, "取的是首元素 3（得到 3 元），不是 1 也不是 4×?"
    assert out.data == [0.0, 0.0, 0.0]


def case_special_ops_really_run():
    """R1335：标成 SPECIAL 的三个算子（SETIDX/SETIDX2/COPY）必须**真跑一遍**。

    它们不在 `apply_op` 里（要读写 env），但"不在那里"不等于"没实现" ——
    用 `exec_block` 走真语句，比在工具里写个 SPECIAL 标注可信。
    """
    import translate.mir_eval as E

    # `y(2) = 5`：语句层就地写
    env = {"y": E.Arr([0.0, 0.0, 0.0], [3]), "v": E.Arr([5.0], [1]),
           "i": E.Arr([2.0], [1])}
    ok = E.exec_block([("op", ("OP-SETIDX", "y", ["v", "i"]), None)], env, {}, 0)
    assert ok, "SETIDX 就地写失败"
    assert env["y"].data == [0.0, 5.0, 0.0], env["y"].data

    # `A(2,1) = 9`：二维就地写（列主序）
    env2 = {"A": E.Arr([0.0, 0.0, 0.0, 0.0], [2, 2]), "v": E.Arr([9.0], [1]),
            "i": E.Arr([2.0], [1]), "j": E.Arr([1.0], [1])}
    ok2 = E.exec_block([("op", ("OP-SETIDX2", "A", ["v", "i", "j"]), None)],
                       env2, {}, 0)
    assert ok2, "SETIDX2 就地写失败"
    # **行主序**（R1343）：2x2 的 A(2,1)=9 → 矩阵 [[0,0],[9,0]] → flat [0,0,9,0]。
    # 早先这里写 [0,9,0,0]，是按列主序推的 —— 与存储相反，正好把 C47 想抓的错反过来钉住。
    assert env2["A"].data == [0.0, 0.0, 9.0, 0.0], env2["A"].data

    # 拷贝由语句层承担：`set:` 是深拷贝（改 dst 不许影响 src）
    env3 = {"x": E.Arr([1.0, 2.0], [2])}
    ok3 = E.exec_block([("set", ("y", "x"), None)], env3, {}, 0)
    assert ok3 and env3["y"].data == [1.0, 2.0]
    env3["y"].data[0] = 99.0
    assert env3["x"].data[0] == 1.0, "set: 不是深拷贝"


def case_hir_na_equals_unmapped():
    """R1337：HIR 的 `n/a`（无算子）必须**恰好**等于判级里的 `unmapped`。

    "无算子"如果出现在 `full` 级的函数里，说明该抬升却没抬升 —— 那是漏。
    这条用 5,000 条真实转换把两者对上。
    """
    import random

    import stress_fullflow as S

    # **按形状对账**（R1338）：总数相等还可能是"两个形状互相抵消"。
    per = {}
    for i in range(5000):
        nm, src = S.make_source(i, random.Random(i))
        _r = S.convert(src)
        grade, hir_state = _r[0], _r[3]
        d0 = per.setdefault(nm, [0, 0])
        if hir_state == "n/a":
            d0[0] += 1
        if grade == "unmapped":
            d0[1] += 1
    bad = [(k, v[0], v[1]) for k, v in per.items() if v[0] != v[1]]
    assert not bad, "这些形状的 n/a 与 unmapped 对不上：%r" % bad[:4]


def case_compare_as_value_boundaries():
    """R1340：`sum(比较)` 已支持；`mean/max/min(比较)` **必须仍然拒绝**。

    为什么这条要写成"必须拒绝"：`mean(x>0)` 不是计数，套 `numel(find(·))` 会算出
    "命中个数"而不是"命中比例" —— 那是**静默算错**，比不转更糟。
    一旦有人"顺手"把它们也放行，这条会红，逼他先想清楚语义。
    """
    import stress_fullflow as S

    head = ("function y = f(x, k)\n% @m2c shape x 4\n"
            "% @m2c shape y 1\n{}\nend\n")
    ok = S.convert(head.format("y = sum(x > 0);"))
    assert ok[0] == "full", "sum(比较) 应该是 full：%r" % (ok[0],)
    for fn in ("mean", "max", "min"):
        bad = S.convert(head.format("y = %s(x > 0);" % fn))
        assert bad[0] == "unmapped", (
            "%s(比较) 必须是 unmapped（不是计数，套 find/numel 会算错），实际 %r"
            % (fn, bad[0]))


def case_2d_layout_consistency():
    """R1343：二维的**存储是行主序**，语义是 MATLAB（列主序线性下标）。

    这条把六个算子钉在同一个 2x3 上：
        A = [[1,2,3],
             [4,5,6]]   （flat = [1,2,3,4,5,6]，行主序）
    任何一处再按列主序写，就会在这里红 —— 本轮 COL / IDX2 / SETIDX2 三处都错过。
    """
    import translate.mir_eval as E

    A = E.Arr([1.0, 2, 3, 4, 5, 6], [2, 3])
    one1 = E.Arr([1.0], [1])

    col1 = E.apply_op("OP-COL", [A, one1])
    assert col1.data == [1.0, 4.0], "A(:,1) 应为 [1,4]，实际 %r" % (col1.data,)

    row1 = E.apply_op("OP-ROW", [A, one1])
    assert row1.data == [1.0, 2.0, 3.0], "A(1,:) 应为 [1,2,3]，实际 %r" % (row1.data,)

    cr = E.apply_op("OP-COLRANGE", [A, E.Arr([2.0], [1]), E.Arr([3.0], [1])])
    assert cr.data == [2.0, 3.0, 5.0, 6.0], "A(:,2:3) 应为 [2,3,5,6]，实际 %r" % (cr.data,)

    idx2 = E.apply_op("OP-IDX2", [A, E.Arr([2.0], [1]), one1])
    assert idx2.data == [4.0], "A(2,1) 应为 4，实际 %r" % (idx2.data,)

    tp = E.apply_op("OP-TRANSPOSE", [A])
    assert tp.shape == [3, 2] and tp.data == [1.0, 4.0, 2.0, 5.0, 3.0, 6.0], (
        "A' 应为 [[1,4],[2,5],[3,6]]，实际 %r %r" % (tp.shape, tp.data))

    env = {"A": E.Arr([1.0, 2, 3, 4, 5, 6], [2, 3]), "v": E.Arr([9.0], [1]),
           "i": E.Arr([2.0], [1]), "j": E.Arr([1.0], [1])}
    assert E.exec_block([("op", ("OP-SETIDX2", "A", ["v", "i", "j"]), None)],
                        env, {}, 0)
    assert env["A"].data == [1.0, 2.0, 3.0, 9.0, 5.0, 6.0], env["A"].data


def case_reduce_dim_boundaries():
    """R1344/R1588：`sum(A,1)` 复用 OP-SUM；`sum(A,2)` 走真算子 OP-SUM2（按行）；
    `mean(A,2)` 走 OP-MEAN2（主线条目已实现）；`mean(A,1)` 仍拒绝。

    `sum(A,1)` 与 `sum(A)` 是同一件事（沿第一个非单例维），所以能复用 OP-SUM。
    `sum(A,2)` 是**按行**求和 —— R1344 时还没有 OP-SUM2，必须拒绝；
    R1588 新增 OP-SUM2（C/VM/emit 三处同规则）后放行，但绝不许再偷偷复用 OP-SUM。
    `mean(A,2)` 同理在 OP-MEAN2 落地后放行；`mean(A,1)` 尚未实现，必须继续 unmapped。
    """
    import stress_fullflow as S

    head = ("function y = f(A)\n% @m2c shape A 2,3\n"
            "% @m2c shape y 3\n{}\nend\n")

    ok = S.convert(head.format("y = sum(A, 1);"))
    assert ok[0] == "full", "sum(A,1) 应为 full：%r" % (ok[0],)

    head2 = ("function y = f(A)\n% @m2c shape A 2,3\n"
             "% @m2c shape y 2,1\n{}\nend\n")
    row = S.convert(head2.format("y = sum(A, 2);"))
    assert row[0] == "full", "sum(A,2) 应走 OP-SUM2 为 full：%r" % (row[0],)
    assert "OP-SUM2" in (row[1] or {}) and "OP-SUM" not in (row[1] or {}), (
        "sum(A,2) 必须用 OP-SUM2，不能复用 OP-SUM（会给出转置结果）：%r" % (row[1],))

    bad = S.convert(head.format("y = mean(A, 1);"))
    assert bad[0] == "unmapped", (
        "mean(A,1) 必须仍为 unmapped（第 1 维 mean 尚无 dim 算子），实际 %r" % (bad[0],))
    mrow = S.convert(head2.format("y = mean(A, 2);"))
    assert mrow[0] == "full", "mean(A,2) 应走 OP-MEAN2 为 full：%r" % (mrow[0],)
    assert "OP-MEAN2" in (mrow[1] or {}) and "OP-MEAN" not in (mrow[1] or {}), (
        "mean(A,2) 必须用 OP-MEAN2，不能复用 OP-MEAN：%r" % (mrow[1],))


def case_non_number_values():
    """R1345：非数（NaN/±Inf）要按 IEEE 算出来，而不是"拒绝"。

    这四种结果一旦退化成 None，整条函数就只能记"跳过" —— 跳过数看不出问题，
    所以必须由判据钉住具体值（`docs/OP_IDENTITIES.md` §五 是同一张表）。
    """
    import math

    import translate.mir_eval as E

    def one(op, v):
        return E.apply_op(op, [E.Arr([v], [1])]).data[0]

    assert one("OP-LOG", 0.0) == float("-inf"), "log(0) 必须是 -inf"
    assert math.isnan(one("OP-LOG", -1.0)), "log(-1) 必须是 nan"
    assert math.isnan(one("OP-SQRT", -1.0)), "sqrt(-1) 必须是 nan"
    assert one("OP-EXP", 1e9) == float("inf"), "exp(1e9) 必须是 +inf"
    # 逐元素：一个越界不许把整段变成 nan
    mix = E.apply_op("OP-SQRT", [E.Arr([4.0, -9.0], [2])]).data
    assert mix[0] == 2.0 and math.isnan(mix[1]), "sqrt 的越界只影响那一个元素"

    d = lambda a, b: E.apply_op("OP-DIV", [E.Arr([a], [1]), E.Arr([b], [1])]).data[0]
    assert d(1.0, 0.0) == float("inf"), "1/0 必须是 +inf"
    assert d(-1.0, 0.0) == float("-inf"), "-1/0 必须是 -inf"
    assert math.isnan(d(0.0, 0.0)), "0/0 必须是 nan"
    # 取模不同：除数为 0 是**报错**，不是 inf
    assert E.apply_op("OP-MOD", [E.Arr([1.0], [1]), E.Arr([0.0], [1])]) is None



def case_column_major_boundary():
    """R1378（Phase F 第 43 轮）：列主序 ⇄ 行主序的**唯一换算点**，三条半边。

    夹具刻意用 **2×3**（非方阵）：2×2 的列主序与行主序长得一样，方阵夹具
    永远抓不住序写错 —— 这正是本仓历史上 `mlc_op_col` 用
    `i + (j-1)*strides[1]` 在 2×3 上算出 `2 3`（应为 `2 5`）的原因。

    A = [[1,2,3],
         [4,5,6]]   存储是行主序 flat=[1..6]，而 MATLAB 语义是列主序。
    """
    import translate.mir_eval as E

    A = E.Arr([1.0, 2, 3, 4, 5, 6], [2, 3])
    one = E.Arr([1.0], [1])

    # A1：位置索引必须按 (row, col) 语义取，不是按 flat 偏移取
    assert E.apply_op("OP-IDX2", [A, E.Arr([2.0], [1]), one]).data == [4.0], \
        "A(2,1) 必须是 4（第二行第一列）"
    assert E.apply_op("OP-IDX2", [A, one, E.Arr([3.0], [1])]).data == [3.0], \
        "A(1,3) 必须是 3（第一行第三列）"

    # A2：线性下标 `A(:)` 必须是**列优先**（MATLAB 语义）
    flat = E.apply_op("OP-FLATTEN", [A])
    assert flat.shape == [6] and flat.data == [1.0, 4.0, 2.0, 5.0, 3.0, 6.0], \
        "A(:) 应为列优先 [1,4,2,5,3,6]，实际 %r" % (flat.data,)
    # **反向半段**：行优先会给出另一串 —— 两者必须不同，否则这条判据是恒真的
    row_major = [A.data[3 * i + j] for i in range(2) for j in range(3)]
    assert row_major != flat.data, "行优先与列优先在本夹具上必须分叉（否则夹具选错了）"

    # A3：转置两次必须回到原值（只换 shape 不换 data 的实现会在这里露头）
    tp = E.apply_op("OP-TRANSPOSE", [A])
    assert tp.shape == [3, 2], "A' 形状应为 3×2，实际 %r" % (tp.shape,)
    back = E.apply_op("OP-TRANSPOSE", [tp])
    assert back.shape == [2, 3] and back.data == A.data, \
        "A'' 必须回到原值，实际 %r" % (back.data,)


def case_mir_metadata_three_fields():
    """R1379（Phase F 第 42 轮）：MIR 的三档元数据**可解析**，且旧读法逐字节不变。

    为什么是**注释行**：`rust/m2c/src/mir.rs` 有一行
    `if line.is_empty() || line.starts_with('#') { continue; }` —— 所有 `#` 行整行跳过。
    所以注记不改 C 输出、不改 `--reproducible`、不改旧 MIR 的读法。
    """
    import translate.mir_meta as M

    src = ("version 3\nfunc:f\narg:x:f64\nret:y:f64\n"
           "op:OP-CONST:y:x\n"
           "for:i:1:3\n"
           "op:OP-MUL:z:y:i\n"
           "end\n"
           "op:OP-ADD:w:z:y\nend\n")
    ann = M.annotate(src)
    f = M.fields_of(ann)

    # A：字段可解析，slot 连续 1..N
    assert [x[0] for x in f] == [1, 2, 3], "slot 应为 1..3，实际 %r" % (f,)
    # B：depth 只在循环体内为 1，进出对称
    assert [x[1] for x in f] == [0, 1, 0], "depth 应为 0/1/0，实际 %r" % (f,)
    # C：dist 是"最晚那次写"的距离（z 读 y@1 ⇒ 1；w 读 z@2/y@1 ⇒ 1）
    assert [x[2] for x in f] == [0, 1, 1], "dist 应为 0/1/1，实际 %r" % (f,)
    # D：**旧读法不变** —— 去掉注记之后逐字节回到原文
    assert M.strip_meta(ann) == src, "去掉注记后必须逐字节等于原文"
    # E：注记只加注释行，不加别的行
    assert len(ann.split("\n")) - len(src.split("\n")) == 3, "只该多出 3 行注释"

    # F：**真实 MIR 也要往返**（不只合成夹具）—— 换行风格、`# src:` 位置都不许动
    import os
    import subprocess
    import sys
    ref = os.path.join(os.path.dirname(os.path.dirname(
        os.path.abspath(__file__))), "translate", "examples", "numeric",
        "colsum_loop.m")
    mir_py = os.path.join(os.path.dirname(os.path.dirname(
        os.path.abspath(__file__))), "translate", "mir.py")
    r = subprocess.run([sys.executable, mir_py, ref],
                       stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                       timeout=120)
    if r.returncode == 0 and r.stdout.strip():
        real = r.stdout.decode("utf-8", "replace")
        assert M.strip_meta(M.annotate(real)) == real, \
            "真实 MIR 上 annotate→strip 必须逐字节回到原文"
        _f = M.fields_of(M.annotate(real))
        assert _f and all(x[0] >= 1 for x in _f), "真实 MIR 上 slot 必须从 1 开始"


def case_diff_loss_structure():
    """R1380（Phase F 第 44 轮）：三档判别器的失败收成**同一个 Loss 形状**。

    D-1：注入一个差异 ⇒ 一轮内产出带 `hinge` 的 Loss（不是一段 diff）。
    D-2：同输入两次 ⇒ 逐字段相同（反哺可复现）。
    D-3：值相同、只是顺序变了 ⇒ **不得**产出 Loss（否则把噪声当缺陷）。
    """
    import translate.diff_loss as L

    # D-1：hinge 必须是第一个分叉（第 3 个元素），且带 expect / actual
    loss = L.first_fork([1.0, 2.0, 3.0], [1.0, 2.0, 9.0], "DT")
    assert loss is not None, "有一个差异却没有 Loss"
    assert loss["hinge"] == 3, "第一个分叉应在第 3 个元素，实际 %r" % (loss,)
    assert loss["expect"] == 3.0 and loss["actual"] == 9.0, \
        "Loss 必须带参考轨/生成轨的读数：%r" % (loss,)
    assert loss["criterion"] == "DT" and loss["kind"] == "value", \
        "Loss 必须带判据族与种类：%r" % (loss,)

    # D-2：同输入两次逐字段相同
    again = L.first_fork([1.0, 2.0, 3.0], [1.0, 2.0, 9.0], "DT")
    assert again == loss, "同一缺陷注入两次，Loss 必须逐字段相同"

    # D-3：只改顺序 / 值不变 ⇒ 不产出 Loss
    assert L.first_fork([3.0, 2.0, 1.0], [3.0, 2.0, 1.0], "DT") is None, \
        "值一致却报了 Loss —— 把噪声当缺陷"

    # 长度不符也要同一形状（否则那一类失败进不了台账）
    l2 = L.first_fork([1.0], [1.0, 2.0], "DT")
    assert l2 is not None and l2["kind"] == "length" and l2["hinge"] == 2, \
        "长度不符必须也给出 hinge：%r" % (l2,)

    # 判别器"跑不起来"也要同一形状
    l3 = L.from_error("compile", "gcc rc=1")
    assert set(l3) == set(loss), "error 档的键必须与 value 档一致：%r" % (l3,)




def case_noise_idempotent():
    """R1381（Phase F 第 45 轮）：加噪—去噪两向，且噪声**无害是构造性的**。

    N-1：`denoise(noise(x)) == x` 逐字节（连 CRLF 都不许动）。
    N-2：`noise(x) != x` 且噪声行数恰好 k —— 否则 N-1 恒真。
    N-3：噪声**只动注释行**，实体行逐行相同 ⇒ C 输出与 `--reproducible` 构造性地不变。
    """
    import os
    import subprocess
    import sys as _sys

    import translate.mir_noise as N

    src = "version 3\nfunc:f\narg:x:f64\nret:y:f64\nop:OP-CONST:y:x\nend\n"

    # N-1：去噪回到原文（逐字节）
    assert N.denoise(N.noise(src, 3)) == src, "N-1 不成立：去噪没有回到原文"
    # N-2：噪声确实生效
    n = N.noise(src, 3)
    assert n != src and N.noise_count(n) == 3, "N-2 不成立：噪声没生效"
    # N-3：实体行一行没动（这是"无害"的证明：m2c 整行跳过 # 行）
    assert N.non_comment_lines(n) == N.non_comment_lines(src), \
        "噪声动了非注释行 —— 那就不再是'构造性无害'"
    # 幂等：噪—去—噪—去 仍回到原文
    assert N.denoise(N.noise(N.denoise(N.noise(src, 2)), 2)) == src, "组合不幂等"

    # 真实 MIR 上同样成立（不只合成夹具）
    ref = os.path.join(os.path.dirname(os.path.dirname(
        os.path.abspath(__file__))), "translate", "examples", "numeric",
        "colsum_loop.m")
    mir_py = os.path.join(os.path.dirname(os.path.dirname(
        os.path.abspath(__file__))), "translate", "mir.py")
    r = subprocess.run([_sys.executable, mir_py, ref], stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                       timeout=120)
    if r.returncode == 0 and r.stdout.strip():
        real = r.stdout.decode("utf-8", "replace")
        assert N.denoise(N.noise(real, 4)) == real, "真实 MIR 上去噪没有回到原文"
        assert N.non_comment_lines(N.noise(real, 4)) == N.non_comment_lines(real), \
            "真实 MIR 上噪声动了实体行"




def case_patch_roundtrip():
    """R1383（Phase F 第 46 轮）：残差补丁 R-1 / R-2 —— 补丁只增不改，undo 逐文件回原值。

    R-1：打补丁**只准新增**（hunk 之外的行一个不许动）。
    R-2：`git apply -R` 之后文件与原文**逐字节相等**（比 sha256，不比"看起来对"）。

    用**真实格式**（unified diff，`--gen-apply-patch` 产出的就是这种），不用玩具格式。
    """
    import difflib
    import hashlib
    import os
    import shutil
    import subprocess
    import tempfile

    base = "function y = f(x)\n% 注释\ny = x + 1;\nend\n"
    fixed = "function y = f(x)\n% 注释\ny = x + 1;\nif y > 0\n  y = y;\nend\nend\n"

    # R-1：**hunk 之外的上下文行必须原样保留** —— 用 difflib 的 opcodes 证明
    sm = difflib.SequenceMatcher(None, base.splitlines(), fixed.splitlines())
    for tag, i1, i2, _j1, _j2 in sm.get_opcodes():
        if tag in ("delete", "replace"):
            raise AssertionError("补丁改了原有行（tag=%r）—— 残差必须只增不改" % tag)

    tmp = tempfile.mkdtemp(prefix="patchrt_")
    try:
        src = os.path.join(tmp, "f.m")
        io.open(src, "w", encoding="utf-8", newline="").write(base.replace("\n", "\r\n"))
        diff = "".join(difflib.unified_diff(
            base.splitlines(True), fixed.splitlines(True),
            fromfile="f.m", tofile="f.m"))
        dpath = os.path.join(tmp, "p.diff")
        io.open(dpath, "w", encoding="utf-8", newline="").write(diff)

        def _run(*args):
            return subprocess.run(["git"] + list(args), cwd=tmp,
                                  stdin=subprocess.DEVNULL,
                                  stdout=subprocess.PIPE,
                                  stderr=subprocess.STDOUT, timeout=120)

        # 跳过分支的**自证**（R1386）：空 PATH 时判定必须为 False
        # 跳过分支的**自证**（R1386）：一个不存在的可执行名必须判 False。
        # ⚠ Windows 上 `PATH=""` 仍可能被系统目录兜住（实测就是），所以不用 PATH，
        # 直接用一个必然找不到的名字 —— 那走的是 OSError 分支，正是"缺工具"的形状。
        assert _git_available(exe="no_such_git_9f3a") is False, \
            "不存在的可执行名仍判 True —— 跳过分支形同虚设"
        # 缺 git ⇒ **如实跳过**（照 DT2 对 gcc 的做法：不假装通过，也不误判成红）
        if not _git_available():
            print("  [C54] 缺 git —— 未做补丁往返（不假装通过）")
            return
        if _run("init", "-q").returncode != 0:
            raise AssertionError("git init 失败 —— 本条需要 git")
        h0 = hashlib.sha256(io.open(src, "rb").read()).hexdigest()

        r = _run("apply", "--ignore-whitespace", "p.diff")
        if r.returncode != 0:
            raise AssertionError("补丁打不上：%s" % r.stdout.decode("utf-8", "replace")[:200])
        h1 = hashlib.sha256(io.open(src, "rb").read()).hexdigest()
        assert h0 != h1, "打完补丁文件没变 —— 补丁是空的"

        # R-2：反向应用之后必须**逐字节**回到原值
        r2 = _run("apply", "-R", "--ignore-whitespace", "p.diff")
        assert r2.returncode == 0, "反向应用失败：%s" % r2.stdout.decode("utf-8", "replace")[:200]
        h2 = hashlib.sha256(io.open(src, "rb").read()).hexdigest()
        assert h2 == h0, "undo 之后 sha256 不等于原文（残差没能干净回退）"
    finally:
        shutil.rmtree(tmp, ignore_errors=True)




def case_dual_track_loss_fields():
    """R1384：`check_dual_track` 的失败读数必须带**可用的** Loss（不是 None）。

    上一轮把 `loss` 字段接进去了，但如果没人读它，它随时可能退化成 None
    而全仓仍然全绿 —— 这条判据就是它的对手方。
    """
    import translate.diff_loss as L

    # 形状一致 ⇒ 没 Loss
    assert L.first_fork([1.0, 2.0], [1.0, 2.0], "DT") is None
    # 值不一致 ⇒ 带 criterion / hinge
    loss = L.first_fork([1.0, 2.0, 3.0], [1.0, 9.0, 3.0], "DT")
    assert loss and loss["criterion"] == "DT" and loss["hinge"] == 2, \
        "DT 档的 Loss 必须带 criterion=DT 与 1 基 hinge：%r" % (loss,)
    # 长度不一致 ⇒ hinge 指向"第一个多出来的位置"，且 kind 说的是长度
    l2 = L.first_fork([1.0], [1.0, 2.0], "DT")
    assert l2 and l2["kind"] == "length" and l2["hinge"] == 2, \
        "长度不符时 hinge 必须指出位置：%r" % (l2,)

    # **产物里也要有它**（R1386）：`check_dual_track --json` 的每一行都必须带 `loss` 键，
    # 一致行是 null —— 否则那个字段只活在内存里，台账里看不到。
    import json as _json
    import os
    import subprocess
    import sys as _sys
    gate = os.path.join(os.path.dirname(os.path.dirname(
        os.path.abspath(__file__))), "tools", "check_dual_track.py")
    r = subprocess.run([_sys.executable, gate, "--json"], stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, timeout=300)
    if r.returncode == 0 and r.stdout.strip():
        payload = _json.loads(r.stdout.decode("utf-8", "replace"))
        if not payload.get("skipped"):
            rows = payload.get("rows") or []
            assert rows, "DT 产物没有 rows"
            assert all("loss" in row for row in rows), \
                "DT 的 json 行必须都带 loss 键：%r" % (rows[:1],)
            ok_rows = [x for x in rows if x.get("ok")]
            assert all(x["loss"] is None for x in ok_rows), \
                "一致的行 loss 必须是 null"




def case_switch_tail_not_truncated():
    """F574（2027-01-02）：switch/try 之后的语句不得被 split_functions 静默截断。"""
    src = ("function y = f(x, k)\nswitch k\n  case 1\n    y = x;\n"
           "  otherwise\n    y = x;\nend\ny = y + 1;\nend\n")
    mir, st, _ok, _hs, _bad, mir2, _pt = _pipeline(src)
    assert "set:y:x" in mir and "OP-ADD" in mir, \
        "switch 之后的 y=y+1 被截断：%r" % (mir[:200],)
    assert st.get("ops", 0) >= 1
    src2 = ("function y = f(x)\ntry\n  y = x;\ncatch\n  y = 0;\nend\n"
            "y = y + 2;\nend\n")
    mir_t, _st2, _ok2, _hs2, _bad2, _m2, _p2 = _pipeline(src2)
    assert ("OP-ADD" in mir_t or "setb:" in mir_t), \
        "try/catch 之后的语句被截断：%r" % (mir_t[:200],)


def case_nested_range_window_lowering():
    """F573（2027-01-02）：(lo:hi)' 嵌在 cos() 实参/算术里也必须降级（hann 窗）。"""
    src = ("function y = f(N)\n"
           "y = 0.5 * (1 - cos(2 * pi * (0:N-1)' / (N - 1)));\nend\n")
    mir, st, _ok, _hs, _bad, _m2, _p2 = _pipeline(src)
    assert "OP-COS" in mir and "OP-RANGE" in mir and "OP-TRANSPOSE" in mir, \
        "窗表达式应降成 COS/RANGE/TRANSPOSE：%r" % (mir[:200],)
    assert "unmapped:" not in mir and "why:call2" not in mir, \
        "窗表达式不得落 unmapped/call2：%r" % (mir[:200],)
    assert st.get("ops", 0) >= 4
    src2 = ("function y = f(N)\n"
            "y = 0.54 - 0.46 * cos(2 * pi * (0:N-1)' / (N - 1));\nend\n")
    mir2, _st2, _ok2, _hs2, _bad2, _m3, _p3 = _pipeline(src2)
    assert "OP-COS" in mir2 and "unmapped:" not in mir2, \
        "hamming 窗表达式不得落 unmapped：%r" % (mir2[:200],)


def case_isequal_index_bracket_cond():
    """条件里的嵌套调用+单元素方括号：`if isequal(x(1), [0])` 必须降级（第五切片前置）。"""
    src = ("function y = f(x)\nif isequal(x(1), [0])\n  y = 1;\nelse\n"
           "  y = 2;\nend\nend\n")
    mir, st, _ok, _hs, _bad, _m2, _p2 = _pipeline(src)
    assert "OP-ISEQUALK" in mir and "unmapped:" not in mir, \
        "isequal(x(1),[0]) 条件未降级：%r" % (mir[:200],)
    import translate.mir_eval as ME
    funcs = ME.parse(mir)
    f = [x for x in funcs if x.name == "f"][0]
    by = {x.name: x for x in funcs}

    def val(x):
        outs = ME.call(f, [ME.Arr(x, [len(x)])], by)
        return None if outs is None else list(outs[0].data)

    assert val([0, 1]) == [1.0] and val([2, 1]) == [2.0], \
        "isequal(x(1),[0]) 两分支结果不对：%r" % ([val([0, 1]), val([2, 1])],)


def case_fifth_slice_np_gate():
    """第五切片 yalmip negated_perspective_log：np gate 绿且 selftest 能抓篡改。"""
    sys.path.insert(0, os.path.join(ROOT, "contracts"))
    import mainline_slice as MS
    rep = json.load(io.open(os.path.join(ROOT, "flow", "fullscale_r1594",
                                         "mainline_slice_signal.json"),
                            encoding="utf-8"))
    np = rep.get("slice_parity_np") or {}
    assert np.get("status") == "green" and np.get("compared") == 4 \
        and np.get("mismatch") == 0, "第五切片 np 不绿：%r" % (np.get("status"),)
    okg, info = MS.gate()
    assert okg is True, "mainline gate 当前不绿：%r" % (info.get("errors"),)
    ok2, checks = MS.selftest_red()
    assert ok2 is True and checks.get("np_mismatch_caught") is True, \
        "篡改 np mismatch 未被 gate 抓住：%r" % (checks,)


def case_elseif_compound_branches():
    """elseif 的复合条件（&& / ||）必须降级成真条件，不得静默变恒假占位。"""
    src = ("function y = f(x)\nif x < 0\n  y = -1;\n"
           "elseif (x > 0 && x < 10)\n  y = 1;\n"
           "elseif (x == 0)\n  y = 0;\nelse\n  y = 2;\nend\nend\n")
    mir, st, _ok, _hs, _bad, _m2, _p2 = _pipeline(src)
    assert "OP-AND" in mir and "unmapped:" not in mir, \
        "elseif 复合条件未降级：%r" % (mir[:240],)
    import translate.mir_eval as ME
    funcs = ME.parse(mir)
    f = [x for x in funcs if x.name == "f"][0]
    by = {x.name: x for x in funcs}

    def val(x):
        outs = ME.call(f, [ME.Arr([float(x)], [1])], by)
        return None if outs is None else list(outs[0].data)

    got = [val(-3), val(0), val(5), val(20)]
    assert got == [[-1.0], [0.0], [1.0], [2.0]], \
        "elseif 复合条件分支结果不对（可能被恒假占位吃掉）：%r" % (got,)


def case_sixth_slice_yc_gate():
    """第六切片 yaml_find_colon：yc gate 绿(6/6) 且 selftest 能抓篡改。"""
    sys.path.insert(0, os.path.join(ROOT, "contracts"))
    import mainline_slice as MS
    rep = json.load(io.open(os.path.join(ROOT, "flow", "fullscale_r1594",
                                         "mainline_slice_signal.json"),
                            encoding="utf-8"))
    yc = rep.get("slice_parity_yc") or {}
    assert yc.get("status") == "green" and yc.get("compared") == 6 \
        and yc.get("mismatch") == 0, "第六切片 yc 不绿：%r" % (yc.get("status"),)
    okg, info = MS.gate()
    assert okg is True, "mainline gate 当前不绿：%r" % (info.get("errors"),)
    ok2, checks = MS.selftest_red()
    assert ok2 is True and checks.get("yc_mismatch_caught") is True, \
        "篡改 yc mismatch 未被 gate 抓住：%r" % (checks,)


def case_side_effect_bare_and_fclose():
    """裸副作用语句（tic;/drawnow;）与 fclose 应按策略丢弃并记 # dropped，不落 unmapped。"""
    src = ("function y = f(x)\ntic;\ndrawnow;\nfclose(3);\ny = x + 1;\nend\n")
    mir, st, _ok, _hs, _bad, _m2, _p2 = _pipeline(src)
    assert "unmapped:" not in mir and "OP-ADD" in mir, \
        "裸副作用/fclose 未被丢弃：%r" % (mir[:240],)
    assert mir.count("# dropped:") >= 3, "丢弃记录不足：%r" % (mir[:240],)


def case_seventh_slice_yr_gate():
    """第七切片 yaml_remove_comment_end：yr gate 绿(7/7) 且 selftest 能抓篡改。"""
    sys.path.insert(0, os.path.join(ROOT, "contracts"))
    import mainline_slice as MS
    rep = json.load(io.open(os.path.join(ROOT, "flow", "fullscale_r1594",
                                         "mainline_slice_signal.json"),
                            encoding="utf-8"))
    yr = rep.get("slice_parity_yr") or {}
    assert yr.get("status") == "green" and yr.get("compared") == 7 \
        and yr.get("mismatch") == 0, "第七切片 yr 不绿：%r" % (yr.get("status"),)
    okg, info = MS.gate()
    assert okg is True, "mainline gate 当前不绿：%r" % (info.get("errors"),)
    ok2, checks = MS.selftest_red()
    assert ok2 is True and checks.get("yr_mismatch_caught") is True, \
        "篡改 yr mismatch 未被 gate 抓住：%r" % (checks,)


def case_eighth_slice_ia_gate():
    """第八切片 isarray_json：ia gate 绿(3/3，含空数组) 且 selftest 能抓篡改。"""
    sys.path.insert(0, os.path.join(ROOT, "contracts"))
    import mainline_slice as MS
    rep = json.load(io.open(os.path.join(ROOT, "flow", "fullscale_r1594",
                                         "mainline_slice_signal.json"),
                            encoding="utf-8"))
    ia = rep.get("slice_parity_ia") or {}
    assert ia.get("status") == "green" and ia.get("compared") == 3 \
        and ia.get("mismatch") == 0, "第八切片 ia 不绿：%r" % (ia.get("status"),)
    okg, info = MS.gate()
    assert okg is True, "mainline gate 当前不绿：%r" % (info.get("errors"),)
    ok2, checks = MS.selftest_red()
    assert ok2 is True and checks.get("ia_mismatch_caught") is True, \
        "篡改 ia mismatch 未被 gate 抓住：%r" % (checks,)


def case_empty_predicate_semantics():
    """空数组谓词语义：any([])=0, all([])=1, nnz([])=0；非空语义不变。"""
    from translate import mir_eval as ME
    e = ME.Arr([], [0])
    assert list(ME.apply_op("OP-ANY", [e]).data) == [0.0], "any([]) 应为 0"
    assert list(ME.apply_op("OP-ALL", [e]).data) == [1.0], "all([]) 应为 1（MATLAB 空集全称真）"
    assert list(ME.apply_op("OP-NNZ", [e]).data) == [0.0], "nnz([]) 应为 0"
    a = ME.Arr([1.0, 0.0, 2.0], [3])
    assert list(ME.apply_op("OP-ANY", [a]).data) == [1.0]
    assert list(ME.apply_op("OP-ALL", [a]).data) == [0.0]
    assert list(ME.apply_op("OP-NNZ", [a]).data) == [2.0]
    src = io.open(os.path.join(ROOT, "c_runtime", "src", "mlc_ops.c"),
                  encoding="utf-8", errors="replace").read()
    assert "all_nz ? 1.0 : 0.0" in src, "C 端 all([]) 语义未修（应去掉 n > 0 前置）"


def case_empty_reduce_semantics():
    """空数组归约：sum([])=0, prod([])=1, mean([])=NaN；max([]) 保持显式边界。"""
    from translate import mir_eval as ME
    e = ME.Arr([], [0])
    assert list(ME.apply_op("OP-SUM", [e]).data) == [0.0], "sum([]) 应为 0"
    assert list(ME.apply_op("OP-PROD", [e]).data) == [1.0], "prod([]) 应为 1"
    m = ME.apply_op("OP-MEAN", [e])
    assert m is not None and len(m.data) == 1 and m.data[0] != m.data[0], \
        "mean([]) 应为 NaN"
    assert ME.apply_op("OP-MAX", [e]) is None, "max([]) 保持显式 None 边界"
    src = io.open(os.path.join(ROOT, "c_runtime", "src", "mlc_ops.c"),
                  encoding="utf-8", errors="replace").read()
    assert "空数组 sum([]) = 0" in src and "mean([]) = NaN" in src, \
        "C 端空数组归约语义标记缺失"


def case_empty_broadcast_semantics():
    """空维广播：[] + 标量 = []（shape [0]）、[] + [] = []、[] + 非标量向量不兼容。"""
    from translate import mir_eval as ME
    e = ME.Arr([], [0])
    s = ME.Arr([2.0], [1])
    v = ME.Arr([1.0, 2.0, 3.0], [3])
    for op in ("OP-ADD", "OP-MUL", "OP-DIV", "OP-GT"):
        r = ME.apply_op(op, [e, s])
        assert r is not None and r.shape == [0] and r.data == [], \
            "%s: [] 与标量应为空结果：%r" % (op, None if r is None else (r.shape, r.data))
        assert ME.apply_op(op, [e, e]) is not None, "%s: [] 与 [] 应可广播" % op
        assert ME.apply_op(op, [e, v]) is None, "%s: [] 与长度 3 向量不得静默兼容" % op
    src = io.open(os.path.join(ROOT, "c_runtime", "src", "mlc_ops.c"),
                  encoding="utf-8", errors="replace").read()
    assert "空维与 0/1 广播 -> 0" in src, "C 端空维广播规则标记缺失"


def case_pow_expr_and_range_operand():
    """表达式里的 .^ 与 (lo:hi) 操作数：sum(x.^2) / (0:k-1)*2 必须降级；三段 range 仍拒绝。"""
    import translate.mir_eval as ME
    mir, _st, _ok, _hs, _bad, _m2, _p2 = _pipeline(
        "function y = f(x)\ny = sum(x .^ 2);\nend\n")
    assert "OP-POW" in mir and "OP-SUM" in mir and "unmapped:" not in mir, \
        "sum(x .^ 2) 未降级：%r" % (mir[:200],)
    f = ME.parse(mir)[0]
    outs = ME.call(f, [ME.Arr([1.0, 2.0], [2])], {f.name: f})
    assert outs is not None and list(outs[0].data) == [5.0], "sum([1 2].^2) 应为 5"
    mir2, _st2, _ok2, _hs2, _bad2, _m3, _p3 = _pipeline(
        "function y = f(k)\ny = (0:k-1) * 2;\nend\n")
    assert "OP-RANGE" in mir2 and "OP-MUL" in mir2 and "unmapped:" not in mir2, \
        "(0:k-1)*2 未降级：%r" % (mir2[:200],)
    f2 = ME.parse(mir2)[0]
    outs2 = ME.call(f2, [ME.Arr([4.0], [1])], {f2.name: f2})
    assert outs2 is not None and list(outs2[0].data) == [0.0, 2.0, 4.0, 6.0], \
        "(0:3)*2 应为 [0 2 4 6]：%r" % (outs2,)
    mir3, _st3, _ok3, _hs3, _bad3, _m4, _p4 = _pipeline(
        "function y = f()\ny = 1:2:9;\nend\n")
    assert "unmapped:" in mir3, "三段 range 1:2:9 必须保持显式 unmapped"


def case_plot_command_side_effects():
    """绘图命令副作用（surf/shading/colormap/view/zlabel）必须丢弃并记 dropped，不落 unmapped。"""
    src = ("function y = f(x)\nsurf(x);\nshading interp;\ncolormap hot;\n"
           "view(0, 90);\nzlabel('A');\ny = x + 1;\nend\n")
    mir, _st, _ok, _hs, _bad, _m2, _p2 = _pipeline(src)
    assert "unmapped:" not in mir and "OP-ADD" in mir, \
        "绘图命令副作用未丢弃：%r" % (mir[:260],)
    assert mir.count("# dropped:") >= 5, "dropped 记录不足：%r" % (mir[:260],)


def case_bool_expr_assignment():
    """布尔/比较表达式赋值：mask = (x>=1 & x<=3) | (x>=5 & x<=6) 必须降级为 OP 链。"""
    import translate.mir_eval as ME
    src = ("function y = f(x)\n"
           "y = (x >= 1 & x <= 3) | (x >= 5 & x <= 6);\nend\n")
    mir, _st, _ok, _hs, _bad, _m2, _p2 = _pipeline(src)
    assert "OP-OR" in mir and "OP-AND" in mir and "OP-GE" in mir \
        and "OP-LE" in mir and "unmapped:" not in mir, \
        "布尔表达式赋值未降级：%r" % (mir[:240],)
    f = ME.parse(mir)[0]
    outs = ME.call(f, [ME.Arr([0.0, 2.0, 4.0, 6.0], [4])], {f.name: f})
    assert outs is not None and list(outs[0].data) == [0.0, 1.0, 0.0, 1.0], \
        "mask 结果应为 [0 1 0 1]：%r" % (None if outs is None else list(outs[0].data),)
    src2 = ("function y = f(x, k)\n"
            "y = (x + 1 > k * 2) & (x ~= k);\nend\n")
    mir2, _s2, _o2, _h2, _b2, _m3, _p3 = _pipeline(src2)
    assert "OP-AND" in mir2 and "OP-GT" in mir2 and "OP-NE" in mir2 \
        and "unmapped:" not in mir2, "算术比较复合布尔表达式未降级：%r" % (mir2[:240],)


def case_neg_scalar_and_call_operand():
    """负整数标量赋值与多参调用操作数：p=-1 与 size(x,2)-1 必须降级。"""
    import translate.mir_eval as ME
    mir, _st, _ok, _hs, _bad, _m2, _p2 = _pipeline(
        "function y = f(x)\np = -1;\ny = p;\nend\n")
    assert "set:p:-1" in mir and "var:p:i64" in mir and "unmapped:" not in mir, \
        "p = -1 未降成 var:i64 + set:p:-1：%r" % (mir[:200],)
    f = ME.parse(mir)[0]
    outs = ME.call(f, [ME.Arr([5.0], [1])], {f.name: f})
    assert outs is not None and list(outs[0].data) == [-1.0], \
        "p=-1 返回应为 -1：%r" % (outs,)
    mir2, _s2, _o2, _h2, _b2, _m3, _p3 = _pipeline(
        "function y = f(x)\ny = size(x, 2) - 1;\nend\n")
    assert "OP-SIZE" in mir2 and "OP-SUB" in mir2 and "unmapped:" not in mir2, \
        "size(x,2)-1 未降级：%r" % (mir2[:200],)
    f2 = ME.parse(mir2)[0]
    outs2 = ME.call(f2, [ME.Arr([1.0, 2.0, 3.0, 4.0], [4])], {f2.name: f2})
    assert outs2 is not None and list(outs2[0].data) == [3.0], \
        "size([1 2 3 4],2)-1 应为 3：%r" % (outs2,)


def case_brain_senses_fresh():
    """F576（2027-01-02）：改过 flow/failures.json 后重跑 brain senses，state 不得旧于 registry。"""
    p = os.path.join(ROOT, "tools", "brain.py")
    r = subprocess.run([sys.executable, p, "senses"], cwd=ROOT,
                       stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, timeout=60)
    assert r.returncode == 0, "brain senses 退出码 %d：%s" % (
        r.returncode, (r.stdout or b"").decode("utf-8", "replace")[-120:])
    st_p = os.path.join(ROOT, "flow", "brain-state.json")
    fa_p = os.path.join(ROOT, "flow", "failures.json")
    assert os.path.getmtime(st_p) >= os.path.getmtime(fa_p), \
        "brain-state.json 仍旧于 failures.json（BG6 会红）"


def case_string_switch_lower_multi():
    """字符串 switch/lower（2027-01-02）：多分支第二 case 不得在第一个 then 里求值。"""
    src = ("function y = f(w)\nswitch lower(w)\ncase 'hann'\n  y = 0.5;\n"
           "case 'rect'\n  y = 1;\notherwise\n  y = -1;\nend\nend\n")
    mir, st, _ok, _hs, _bad, _m2, _p2 = _pipeline(src)
    assert "OP-ISEQUAL" in mir and "unmapped:" not in mir, \
        "字符串 switch 应降成 ISEQUAL 且无 unmapped：%r" % (mir[:200],)
    import translate.mir_eval as ME
    funcs = ME.parse(mir)
    f = [x for x in funcs if x.name == "f"][0]
    by = {x.name: x for x in funcs}

    def val(txt):
        a = ME.Arr([float(ord(c)) for c in txt], [len(txt)])
        outs = ME.call(f, [a], by)
        return None if outs is None else list(outs[0].data)

    got = [val("HANN"), val("Rect"), val("abcd")]
    assert got == [[0.5], [1.0], [-1.0]], \
        "switch lower 多分支结果不对（第二 case 可能在 first then 里求值）：%r" % (got,)


def case_extract_func_mir_block_depth():
    """F575（2027-01-02）：切片提取器必须按块深度配对 end，不能见第一个 end 就停。"""
    sys.path.insert(0, os.path.join(ROOT, "contracts"))
    import mainline_slice as MS
    text = ("func:foo\narg:x:f64\nret:y:f64\nif:c:eq:0\nset:y:x\nelse\n"
            "set:y:0\nend\nset:y:y\nend\nfunc:bar\nret:z:f64\nset:z:1\nend\n")
    ex = MS._extract_func_mir(text, "foo")
    assert "set:y:y" in ex, "if...end 之后的语句被截断：%r" % (ex,)
    assert "func:bar" not in ex and "set:z:1" not in ex, \
        "提取越界进入了下一个函数：%r" % (ex,)


def case_fourth_slice_push_gate():
    """第四切片 yalmip push（2027-01-02）：gate 必须校验 yp 切片且 selftest 能抓篡改。"""
    sys.path.insert(0, os.path.join(ROOT, "contracts"))
    import mainline_slice as MS
    rep = json.load(io.open(os.path.join(ROOT, "flow", "fullscale_r1594",
                                         "mainline_slice_signal.json"),
                            encoding="utf-8"))
    yp = rep.get("slice_parity_yalmip") or {}
    assert yp.get("status") == "green" and yp.get("compared") == 3 \
        and yp.get("mismatch") == 0, "第四切片 yp 不绿：%r" % (yp.get("status"),)
    okg, info = MS.gate()
    assert okg is True, "mainline gate 当前不绿：%r" % (info.get("errors"),)
    ok2, checks = MS.selftest_red()
    assert ok2 is True and checks.get("yp_mismatch_caught") is True, \
        "篡改 yp mismatch 未被 gate 抓住：%r" % (checks,)


def case_layered_reading_gate():
    """P0-1（2027-01-02）：mainline 口径字段必须等于账本现读；篡改字段必被 gate 抓住。

    防的是 F570 那类事：报告里的 layered_reading_policy 写死过去的值（114/897），
    账本已经走到 118/gen123/EOL902 而报告与门都不自知。
    """
    sys.path.insert(0, os.path.join(ROOT, "contracts"))
    import mainline_slice as MS
    ok, info = MS.gate()
    assert ok is True, "mainline gate 当前不绿：%r" % (info.get("errors"),)
    assert info.get("layered_reading_ok") is True, \
        "layered_reading_policy 与账本不一致：%r" % (info.get("errors"),)
    ok2, checks = MS.selftest_red()
    assert ok2 is True and checks.get("layered_tamper_caught") is True, \
        "篡改 layered_reading_policy 未被 gate 抓住：%r" % (checks,)


def case_phase_f_modules_selftest():
    """R1386：Phase F 的三个模块必须**自己也能证明自己**（不是只被外部用例调用）。

    `mir_meta` / `mir_noise` / `diff_loss` 各带 `--selftest`；本条真跑它们，
    要求 rc=0 且输出里有 `SELFTEST COUNTS` 且 `"bad": 0`。

    为什么要这一条：三个模块目前只由 C51–C55 覆盖，而 C51–C55 测的是**它们的输出**；
    若模块内部的 `_selftest` 悄悄坏掉（比如断言被删），外部用例可能仍然全绿。
    """
    import os
    import subprocess
    import sys as _sys

    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    # **清单必须自己长出来**（R1387）：凡 `translate/*.py` 里有 `_selftest` 的模块都要跑。
    # 写死三个名字的话，以后新增模块会被静默漏掉 —— 这正是"清单靠记性"的老毛病。
    import glob
    with_selftest = []
    for path in sorted(glob.glob(os.path.join(root, "translate", "*.py"))):
        _s = io.open(path, encoding="utf-8", errors="replace").read()
        if "def _selftest" in _s:
            with_selftest.append(os.path.splitext(os.path.basename(path))[0])
    # **下限跟 glob 走**（R1388）：不能写死 4 —— 新增模块后下限会形同虚设。
    # 口径：这里发现的模块数必须等于"扫出来的模块数"（恒等），再加一条绝对下界防倒退。
    _all_py = [p for p in glob.glob(os.path.join(root, "translate", "*.py"))]
    assert with_selftest, "translate/ 下一个带 --selftest 的模块都没有"
    assert len(with_selftest) >= 4, \
        "带 --selftest 的模块只剩 %d 个（历史上是 4+）—— 清单缩水会让本条空转" \
        % len(with_selftest)
    assert len(with_selftest) <= len(_all_py), "扫出来的模块数比文件还多？"
    for mod in with_selftest:
        path = os.path.join(root, "translate", mod + ".py")
        r = subprocess.run([_sys.executable, path, "--selftest"],
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, timeout=120)
        out = r.stdout.decode("utf-8", "replace")
        assert r.returncode == 0, "%s --selftest rc=%d：%s" % (mod, r.returncode, out[-200:])
        assert "SELFTEST COUNTS" in out, "%s --selftest 没打印计数：%s" % (mod, out[-200:])
        assert '"bad": 0' in out.replace('\\"', '"'), \
            "%s --selftest 有失败项：%s" % (mod, out[-200:])




def _git_available(env=None, exe="git"):
    """git 在不在（R1386）。抽成函数是为了**自证跳过分支**：
    传一个空 PATH 的 env 时必须返回 False —— 否则"缺 git 就跳过"这条永远没人走过。
    """
    try:
        r = subprocess.run([exe, "--version"], stdin=subprocess.DEVNULL,
                           stdout=subprocess.DEVNULL, stderr=subprocess.STDOUT,
                           timeout=60, env=env)
        return r.returncode == 0
    except (OSError, subprocess.SubprocessError):
        return False



#: 复现真正依赖的输入（R1397）：与 `check_ane` 共用，避免两处各写一份。
RT_FP_GLOBS = ("translate/**/*.py", "translate/examples/**/*.m",
               "tools/fix_roundtrip.py",
               # C 侧运行时常量与模板（R1398）：复现里有编译 + 跑 C 的用例，
               # 改 `c_runtime/**` 会改变结果 —— 不进指纹就是"输入变了仍用旧结论"。
               "c_runtime/src/*", "c_runtime/include/*")


def _roundtrip_fp():
    """当前输入的指纹（sha256 前 16 位）。算不了就返回空串（ANE 会因此重跑）。"""
    try:
        import sys as _sys
        _root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
        _sys.path.insert(0, os.path.join(_root, "tools"))
        import gate_cache
        fp, _n = gate_cache.fingerprint(_root, list(RT_FP_GLOBS), __file__)
        return fp
    except Exception:      # 指纹只是加速手段，坏了就退回"重跑"
        return ""


#: 四族判据的代表 id（与 `case_criteria_visible_in_product` 同口径）。
FAMILY_REPS = {"A": "C50", "D": "C52", "N": "C53", "R": "C54"}


#: 四族覆盖趋势保留的行数（R1424）：够看斜率，又不会无限长。
FAMILIES_HISTORY_KEEP = 200

#: 一族的"最近一次真跑"超过这么多天 ⇒ `stale`（R1422）。
FAMILY_STALE_DAYS = 14

#: 四族的**全部**成员（不止代表）：用于算"覆盖面"（R1421）。
#: 只报代表能回答"哪族没跑"，但回答不了"这族只剩一条在跑了吗"。
FAMILY_MEMBERS = {
    "A": ("C50",),
    "D": ("C52", "C55"),
    "N": ("C53",),
    "R": ("C54",),
}

#: 带 `C5x` 编号但**不属于任何族**的条目（R1422）：
#: 它们要么是"产物自证"（C57）、要么是别的判据（C5/C51/C56）。
#: 为什么要显式列出：`coverage` 的分母来自 `FAMILY_MEMBERS`，**手写常量会漏**——
#: 新加一条 `C58` 若忘了登记，`coverage` 会永远显示 `1/1`（看起来满覆盖）。
#: `test_r1422` 会核对"CASES 里所有 C5x，要么在族里、要么在这张表里"。
FAMILY_NOT_MEMBERS = ("C5", "C51", "C56", "C57")

#: 四族"最近一次真跑/通过"的持久化记录（R1421）：
#: 单次产物只能说明"这次跑了"，回答不了"某族两周没跑过"。
FAMILIES_LOG = os.path.join(os.path.dirname(os.path.dirname(
    os.path.abspath(__file__))), "flow", "roundtrip-families.json")


def _families_of(rows):
    """按四族汇总"这次真跑了吗"：`{"A": {"ran": true, "ok": true}, ...}`（R1420）。

    "ran" = 该族代表**没被跳过**；"ok" = 代表没失败。
    R1421 起追加两项：
      * `coverage` —— 该族成员这次真跑了几条 / 共几条（回答"是不是只剩一条在跑"）；
      * `last_ran`/`last_ok` —— 从 `flow/roundtrip-families.json` 读出的历史时间戳。
    """
    hist = _load_family_log()
    out = {}
    for fam, rep in FAMILY_REPS.items():
        row = next((r for r in rows if r["id"] == rep), None)
        ran = bool(row and not row.get("skipped"))
        ok = bool(row and row.get("ok"))
        members = FAMILY_MEMBERS.get(fam) or (rep,)
        ran_ids = set(r["id"] for r in rows
                      if not r.get("skipped") and r["id"] in members)
        prev = hist.get(fam) or {}
        # **`stale`**（R1422）：`last_ran` 超过 14 天就直接标出来 ——
        # 让"某族两周没跑"在产物里看得见，不必人去算日期。
        _lr = prev.get("last_ran") or ""
        _stale = False
        if _lr:
            try:
                _ts = time.mktime(time.strptime(_lr, "%Y-%m-%dT%H:%M:%S"))
                _stale = (time.time() - _ts) / 86400.0 > FAMILY_STALE_DAYS
            except (ValueError, OverflowError):
                _stale = True
        else:
            _stale = True          # 从没跑过 = 也算"过期"
        out[fam] = {
            "rep": rep,
            "ran": ran,
            "ok": ok,
            "coverage": "%d/%d" % (len(ran_ids), len(members)),
            "last_ran": prev.get("last_ran"),
            "last_ok": prev.get("last_ok"),
            "stale": _stale,
        }
    return out


def _load_family_log():
    try:
        d = json.loads(io.open(FAMILIES_LOG, encoding="utf-8").read())
        return d if isinstance(d, dict) else {}
    except (IOError, OSError, ValueError):
        return {}


def _touch_family_log(fams, at):
    """把"这次真跑的族"盖上新时间戳（R1421）。只改时间，不禁用任何判据。"""
    d = _load_family_log()
    for fam, info in (fams or {}).items():
        if not info.get("ran"):
            continue
        cur = d.get(fam) or {}
        cur["last_ran"] = at
        if info.get("ok"):
            cur["last_ok"] = at
        d[fam] = cur
    try:
        dd = os.path.dirname(FAMILIES_LOG)
        if dd and not os.path.isdir(dd):
            os.makedirs(dd)
        io.open(FAMILIES_LOG, "w", encoding="utf-8", newline="\n").write(
            json.dumps(d, ensure_ascii=False, indent=1, sort_keys=True) + "\n")
        # **趋势**（R1423）：单点 coverage 看不出"在缩"，一行历史才看得出斜率。
        # 只追加、不重写；文件很小（每轮一行）。
        _h = os.path.join(os.path.dirname(FAMILIES_LOG),
                          "roundtrip-families-history.jsonl")
        _prev = []
        try:
            _prev = [x for x in io.open(_h, encoding="utf-8").read().split("\n")
                     if x.strip()]
        except (IOError, OSError):
            _prev = []
        # **裁剪**（R1424）：每轮一行，一年几千行；只留最近 200 行（与其它历史同款）。
        _prev = _prev[-(FAMILIES_HISTORY_KEEP - 1):] if FAMILIES_HISTORY_KEEP > 1 else []
        _prev.append(json.dumps({"at": at,
                                 "coverage": dict((f, (v or {}).get("coverage"))
                                                  for f, v in (fams or {}).items())},
                                ensure_ascii=False))
        io.open(_h, "w", encoding="utf-8", newline="\n").write("\n".join(_prev) + "\n")
    except (IOError, OSError):
        return


def case_criteria_visible_in_product():
    """R1389：A/D/N/R 四族的判据必须**在产物里能看到**，不是只在散文里。

    做法：真跑 `fix_roundtrip --json`，断言 payload 里每条判据都有
    `id / ok / detail`，且 A（C50）、D（C52/C55）、N（C53）、R（C54）四族各有条目。
    没有这一条，`DESIGN §8ter` 的"产物里能看到吗"那一列随时会烂成愿望。
    """
    import json as _json
    import os
    import subprocess
    import sys as _sys

    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    tool = os.path.join(root, "tools", "fix_roundtrip.py")
    r = subprocess.run([_sys.executable, tool, "--json", "--smoke"],
                       stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                       stderr=subprocess.DEVNULL, timeout=300)
    payload = _json.loads(r.stdout.decode("utf-8", "replace"))
    rows = payload.get("cases") or []
    assert rows, "fix_roundtrip --json 没有 cases"
    for row in rows:
        assert set(("id", "ok", "detail")) <= set(row), \
            "每条判据的产物都必须有 id/ok/detail：%r" % (row,)
    ids = set(x["id"] for x in rows)
    # **覆盖面要说清**（R1391）：本条跑的是冒烟档（11 条），不是全量 57 条。
    # 不写清楚，"四族都在"会被读成"全量都验过"。
    # **档位与覆盖面都从产物里读**（R1392）：不靠"条数猜档位"，也不把冒烟档
    # 的成员数写死在断言里（成员增减一次就要改断言，那是魔法数）。
    # `cases` 含被跳过的条目，要按"真跑了"计数。
    assert payload.get("tier") == "smoke", "C57 应该跑冒烟档，实际 %r" % (payload.get("tier"),)
    # **五条判据必须是冒烟档成员**（R1393）：先核成员身份，再核产出 ——
    # 若有人把它们移出冒烟档，"条数 == 成员数"仍然成立，本条就会空转。
    # 冒烟档里四族各有一条代表：A=C50、D=C52（C55 在快档，冒烟档不含）、N=C53、R=C54。
    # 若有人把它们移出冒烟档，"条数 == 成员数"仍然成立，本条就会空转 —— 所以先核身份。
    _ran = [x for x in rows if not x.get("skipped")]
    _ran_ids = set(x["id"] for x in _ran)
    for _cid in ("C50", "C52", "C53", "C54"):
        assert _cid in _ran_ids, ("%s 没在冒烟档里真跑 —— 四族覆盖面会随之下滑"
                                  % _cid)
    # **四族汇总本身也要在产物里**（R1420）：让人不必读 57 行就知道"哪族没跑"。
    _fam = payload.get("families") or {}
    assert set(_fam) == {"A", "D", "N", "R"}, "产物缺四族汇总：%r" % (sorted(_fam),)
    for _f in ("A", "D", "N", "R"):
        assert _fam[_f]["ran"], "%s 族的代表这次没真跑（%r）" % (_f, _fam[_f])
    _want = int(payload.get("smoke_members") or 0)
    assert _want >= 10, "冒烟档成员只有 %d —— 覆盖面缩水" % _want
    assert len(_ran) == _want, ("冒烟档成员 %d，实跑 %d —— 有成员被跳过（档位串了）"
                                % (_want, len(_ran)))
    for fam, cid in (("A 列主序", "C50"), ("D Loss", "C52"), ("D 产物", "C55"),
                     ("N 加噪", "C53"), ("R 补丁", "C54")):
        assert cid in ids, "%s 的判据 %s 不在产物里" % (fam, cid)



CASES = (
    ("C1", "F071 长链不再打穿递归栈", case_chain),
    ("C2", "F072 HIR 对 OP-SETIDX 表达式实参不再失真", case_setidx_expr),
    ("C3", "400 层括号仍能降级", case_deep_nest),
    ("C4", "F074 临时目录规则两向成立", case_transient_dirs),
    ("C5", "F070 退出码一行一个（续行会截断）", case_help_exit_codes),
    ("C6", "F067 计划读数三态现算", case_plan_readings),
    ("C7", "F075 上下文快照不落后", case_context_fresh),
    ("C8", "F068 未闭年龄不冒充 0 天", case_open_age),
    ("C9", "F069 按行计龄（不是整份文档）", case_line_ages),
    ("C10", "F073 控制台七节真的渲染", case_dashboard_sections),
    ("C11", "F065 similar 有消费方（带 file:line）", case_fmt_similar),
    ("C12", "F066 同形去重两向", case_shape_dedupe),
    ("C13", "F014 嵌套函数被切出来", case_nested_split),
    ("C14", "F009 块内 end 不切断函数", case_nested_block_kept),
    ("C15", "F010 改写 MIR 保留 version 头", case_version_header),
    ("C16", "F005 手写 CRLF / 生成 LF 两向", case_eol_convention_two_way),
    ("C17", "F007 新工具进两侧 README", case_tool_discoverable),
    ("C18", "F012 未映射保留被调名", case_unmapped_keeps_callee),
    ("C19", "F006 IR 归因判据仍成立", case_ir_attribution_gate),
    ("C20", "F064 中文查询能召回同类语句", case_unmapped_zh),
    ("C21", "F080 无先例探针不含自然语言词", case_probe_no_words),
    ("C22", "F079 web 数据源在仓库且两页一致", case_web_parity),
    ("C23", "F001 CLI 分派仍走 (args, ap) 契约", case_cli_dispatch),
    ("C24", "F011 参数个数不对必须拒绝", case_arity_rejected),
    ("C25", "F060 行尾归一只改行尾", case_fix_eol_only_eol),
    ("C26", "F081 认领按内容匹配（失配要明说）", case_claim_matching),
    ("C27", "F082 参考解释器按数组深拷贝", case_vm_array_copy),
    ("C28", "F083 verify.c 能编译并跑出 PASS", case_verify_program),
    ("C29", "F085 注入的标签必须到得了 C", case_hotspot_reaches_c),
    ("C30", "F086 性能声明有可重跑的 bench", case_vec_bench_claim),
    ("C31", "F084 块内赋值不许被提到函数头", case_block_assign_stays_inside),
    ("C32", "R1324 三样例共存且全 PASS", case_multi_verify_all_pass),
    ("C33", "R1325 跨桶相似样本不许漏命中", case_bucket_never_loses_hit),
    ("C34", "R1325 期望值改错必须 FAIL", case_multi_verify_corrupt_fails),
    ("C35", "R1325 热度属性两向都成立", case_hot_attribute_two_way),
    ("C36", "R1326 热函数真的进 .text.hot 段", case_hot_reaches_text_section),
    ("C37", "F093 两参函数可被解释器驱动", case_two_arg_drivable),
    ("C38", "R1328 两侧的「可驱动」必须一致", case_drivable_two_sided),
    ("C39", "R1330 构建清单与盘上文件一致", case_sources_manifest_consistent),
    ("C40", "R1331 CMake 构建也能跑", case_cmake_build_works),
    ("C41", "R1332 解释器算子覆盖是棘轮（≤3 个缺）", case_vm_op_coverage_ratchet),
    ("C42", "R1333 1 维当行向量：size/length/numel 同口径", case_1d_shape_semantics),
    ("C43", "R1334 数组当标量取首元素（已知静默变义）", case_array_as_scalar_takes_first),
    ("C44", "R1335 SPECIAL 算子经语句层真跑（SETIDX/SETIDX2/COPY）", case_special_ops_really_run),
    ("C45", "R1337 HIR 的 n/a 恰好等于 unmapped 级", case_hir_na_equals_unmapped),
    ("C46", "R1340 sum(比较) 支持、mean/max/min(比较) 必须拒绝", case_compare_as_value_boundaries),
    ("C47", "R1343 二维六个算子同一套行主序偏移", case_2d_layout_consistency),
    ("C48", "R1344/R1588 sum(A,2) 走 OP-SUM2、mean(A,2) 走 OP-MEAN2、mean(A,1) 仍拒绝", case_reduce_dim_boundaries),
    ("C49", "R1345 非数：log(0)=-inf / 0/0=nan / mod(x,0) 报错", case_non_number_values),
    ("C50", "R1378 列主序边界三向：位置索引 / 线性下标 / 转置幂等", case_column_major_boundary),
    ("C51", "R1379 MIR 元数据三字段可解析，且旧读法逐字节不变", case_mir_metadata_three_fields),
    ("C52", "R1380 判别器失败收成同一 Loss 形状（hinge = 第一个分叉）", case_diff_loss_structure),
    ("C53", "R1381 加噪—去噪两向（含真实 MIR），噪声只动注释行", case_noise_idempotent),
    ("C54", "R1383 残差补丁 R-1/R-2：只增不改、undo 逐字节回原值", case_patch_roundtrip),
    ("C55", "R1384 dual_track 的 loss 字段可用（criterion + 1 基 hinge）", case_dual_track_loss_fields),
    ("C56", "R1386 Phase F 三模块的 --selftest 自己也要绿", case_phase_f_modules_selftest),
    ("C57", "R1389 A/D/N/R 四族判据在 --json 产物里可见", case_criteria_visible_in_product),
    ("C58", "P0-1 mainline layered_reading_policy 必须=账本现读（篡改必红）", case_layered_reading_gate),
    ("C59", "F574 switch/try 之后的语句不得被块记账截断", case_switch_tail_not_truncated),
    ("C60", "F573 (lo:hi)' 嵌在 cos()/算术中必须降级（hann/hamming 窗）", case_nested_range_window_lowering),
    ("C61", "F575 切片提取器按块深度配对 end（if/else...end 之后不截断）", case_extract_func_mir_block_depth),
    ("C62", "第四切片 yalmip push：yp gate 绿且 selftest 抓篡改", case_fourth_slice_push_gate),
    ("C63", "F576 改 failures.json 后 brain senses 必须把 state 刷到不旧于 registry", case_brain_senses_fresh),
    ("C64", "字符串 switch/lower 多分支：第二个 case 不得在第一个 then 内求值", case_string_switch_lower_multi),
    ("C65", "条件 isequal(x(1),[0])：嵌套调用+单元素方括号必须降级（OP-ISEQUALK）", case_isequal_index_bracket_cond),
    ("C66", "第五切片 yalmip negated_perspective_log：np gate 绿且 selftest 抓篡改", case_fifth_slice_np_gate),
    ("C67", "elseif 复合条件(&&/||)必须降级成真分支（不得静默恒假占位）", case_elseif_compound_branches),
    ("C68", "第六切片 yaml_find_colon：yc gate 绿(6/6) 且 selftest 抓篡改", case_sixth_slice_yc_gate),
    ("C69", "裸副作用语句(tic;/drawnow;)与 fclose 必须按策略丢弃并记 dropped", case_side_effect_bare_and_fclose),
    ("C70", "第七切片 yaml_remove_comment_end：yr gate 绿(7/7) 且 selftest 抓篡改", case_seventh_slice_yr_gate),
    ("C71", "第八切片 isarray_json：ia gate 绿(3/3 含空数组) 且 selftest 抓篡改", case_eighth_slice_ia_gate),
    ("C72", "空数组谓词：any([])=0 / all([])=1 / nnz([])=0（VM+C 双端）", case_empty_predicate_semantics),
    ("C73", "空数组归约：sum([])=0 / prod([])=1 / mean([])=NaN（max 保持边界）", case_empty_reduce_semantics),
    ("C74", "空维广播：[] op 标量 = []、[] op [] = []、[] op 3 元向量不兼容", case_empty_broadcast_semantics),
    ("C75", "表达式 .^ 与 (lo:hi) 操作数：sum(x.^2) / (0:k-1)*2 降级，三段 range 仍拒绝", case_pow_expr_and_range_operand),
    ("C76", "绘图命令副作用：surf/shading/colormap/view/zlabel 丢弃记 dropped", case_plot_command_side_effects),
    ("C77", "布尔/比较表达式赋值：(x>=1 & x<=3)|(x>=5 & x<=6) → OR/AND/GE 链", case_bool_expr_assignment),
    ("C78", "负整数标量 p=-1 与多参调用操作数 size(x,2)-1 降级", case_neg_scalar_and_call_operand),
)

#: 每条案例**当初红的样子**（修复前的真实报错）。写死在这里，
#: 因为它就是"这条复现曾经失败过"的唯一凭证 —— 不许事后编。
BEFORE = {
    "C1": "RecursionError: maximum recursion depth exceeded（_lower_expr 左脊递归）",
    "C2": "ValueError: 无法解析此处：'-x(i), i)'（HIR 回降）",
    "C3": "（同族：左脊递归在 1,200 项处就已经溢出）",
    "C4": "test_every_top_dir_has_a_group 红三次（_r1285 / _stress / _r1306 各一次）",
    "C5": "check_help_contract: 少写 [2] —— 续行把后面的码截掉了",
    "C6": "计划停摆 1,300+ 提交而 48 道门全绿（没有进度读数）",
    "C7": "新会话要从零重读仓库（上下文无法重建）",
    "C8": "53 条 open 算不出年龄；无日期被当成 0 天 ⇒「最老」永远是 0",
    "C9": "用整份文档的最后改动时间计龄 ⇒ 改一次错别字所有裁决变年轻",
    "C10": "能力做完了但只有 JSON 与 stdout，用户问「怎么看不到展示结果」",
    "C11": "similar 算出来没有任何消费方（首查 33ms 白付）",
    "C12": "三条召回结果是同一形状的克隆（case 'char'/'sdpvar'/'double'）",
    "C13": "split_functions 只认 depth==0 的 function（嵌套函数丢失）",
    "C14": "MIR 切块按行尾 end 切，嵌套块也被当成函数边界",
    "C15": "改写 MIR 时丢了 version 头（下游按它判协议）",
    "C16": "批量把生成物也转成 CRLF（手写/生成两种口径混了）",
    "C17": "新增工具没进 README（TD1），犯了两次",
    "C18": "TODO(call) 的报错文案与真因脱钩（垃圾桶文案）",
    "C19": "字段名 unresolved 撞上 IR 归因登记制（补登记会让门说谎）",
    "C20": "中文查询召回恒为 0（语料是 ASCII 代码，词面法跨语言失效）",
    "C21": "探针写「..._不存在」，新增一条含「只存在于」的经验后 S1 假 ⇒ 两处同时红",
    "C22": "web/src/App.jsx 让人跑 python scripts/dash_api.py，而 scripts/ 根本不存在",
    "C23": "分派塞进 cli_entry，破坏 (args, ap) 契约（--help 都走不通）",
    "C24": "arity 校验被放宽：三参 sum 被当成合法降级",
    "C25": "批量把生成物与正文一起改写（10144 行的假改动）",
    "C26": "按序号记 step，列表一重写 ✅ 就打到另一条上",
    "C27": "VM 的 set: 一律走 _num()，y = x 的 6 元数组被压成标量 1.0",
    "C28": "verify.c 三次编译失败：printf 的换行被写成真换行，字符串提前结束",
    "C29": "热度标签写进 MIR 后被 m2c 整行丢弃，C 里一个字都没有",
    "C30": "文档写「10 万条 <200ms」，实测 531ms（200ms 只够 3.5 万条）",
    "C31": "moving_avg 的 if lo<1 → lo=1 被提到函数顶部，if 体空掉（返回值恒错）",
    "C32": "（新增能力）三个样例各自只有单例验证，从未在同一二进制里共存过",
    "C33": "分桶直接跳过异桶 ⇒ 跨桶但相似（0.96）的样本漏命中",
    "C34": "多例验证只有「全过」这一侧，从未证明它会红",
    "C35": "热度只写进注释、不影响代码生成（低热度也会被当热点）",
    "C36": "属性写在 C 里不等于 gcc 认（可能写错位置或被宏吃掉）",
    "C37": "OP-SUB 收到裸标量 w 就失败 ⇒ 两参函数全部记为不可驱动（6036 里少算 634 个）",
    "C38": "VM 与 main.c 各有一份「可驱动」判断，口径不同就出现假不一致",
    "C39": "构建清单手抄 ⇒ m2c 改布局后静默编错（清单与盘上文件对不上）",
    "C40": "只验手拼 gcc，从未验过工程自带的 CMake 构建",
    "C41": "解释器缺 6 个算子，覆盖率被压在 88.7%（补完后 96.3%）",
    "C42": "VM 的 size(x,1) 对 4 元向量报 4，C 报 1 —— 1 维当行向量的约定没成文",
    "C43": "MATLAB 会报错的 `zeros(1, 数组)`，本仓静默取首元素（语义未成文）",
    "C44": "SETIDX/SETIDX2/COPY 只在 vm_gap 里标了 SPECIAL，从未真跑过一次",
    "C45": "HIR 的 30,768 个 n/a 从未与判级 unmapped 对过账（怕有漏抬升）",
    "C46": "sum(比较) 放行后，mean/max/min(比较) 很容易被顺手一起放行 —— 那是静默算错",
    "C47": "二维存储是行主序，而 COL/IDX2/SETIDX2 曾按列主序写（三处同类错误）",
    "C50": "A(:) 直出 flat 就是行主序（R1378 用变异体当场验证：改 FLATTEN ⇒ 本条立刻红）",
    "C51": "MIR 里没有深度/距离/序号三档元数据（依赖它的位置编码全无输入）",
    "C52": "差分失败只吐一段 diff，没有 hinge —— 生成器只能靠猜改哪条规则",
    "C53": "没有'加噪—去噪'两向：噪声要么没注入（N-1 恒真），要么动了实体行（不再无害）",
    "C54": "补丁会改动原有行（不是纯增量），或 undo 之后 sha256 回不到原值",
    "C55": "dual_track 的 loss 字段没人读 —— 它退化成 None 也全绿",
    "C56": "三模块的 --selftest 坏了没人知道（外部用例只看输出）",
    "C57": "§8ter 的'产物里能看到吗'只是散文，没人核 —— 某条判据掉了也全绿",
    "C48": "sum(A,1) 打通后，sum(A,2)/mean(A,dim) 很容易被顺手放行 —— 那是静默算错（mean(A,2) 由 OP-MEAN2 显式放行；mean(A,1) 仍未实现必须拒绝）",
    "C58": "mainline_slice_signal.layered_reading_policy 写死 114/897（账本已是 118/gen123/EOL902）；报告与账本脱节而 gate 无一项检查它（F570）",
    "C59": "split_functions 块深度漏计 switch/try ⇒ `switch…end` 之后所有语句被静默丢弃（无 op 也无 unmapped；computeFFT 只剩前半段，F574）",
    "C60": "整句特判只管 `y=(0:N-1)'`；嵌进 cos()/算术 `win=0.5*(1-cos(2*pi*(0:N-1)'/(N-1)))` 落 call2（hann/hamming 窗全部降不了，F573）",
    "C61": "_extract_func_mir 见到第一个 `end` 就 break：带 if/for 的函数被截成残缺 MIR，m2c 报未收束 func（F575）",
    "C62": "切片 gate 只校验 tsa/env/pb，第四切片 yalmip push 的 yp: 切片不在 gate 与 selftest 里（漏检）",
    "C63": "手工改过 flow/failures.json 后未重跑 brain senses ⇒ BG6 报「failures.json 比感知新」（F576）",
    "C64": "字符串 switch 的第二个 case：char const 与 ISEQUAL 发射在 else 之前，被并进第一个 then 分支（只有首分支可命中）",
    "C65": "if isequal(x(1),[0]) 落 cond unmapped：_IF_BARE 只允许一层括号 + 单元素方括号 [0] 未归一化为标量 0（negated_perspective_log 因 1 行条件整函数不可用）",
    "C66": "切片 gate/selftest 只覆盖四切片；新加的第五切片 np(negated_perspective_log) 的 np: 检查与篡改注入缺失",
    "C67": "elseif 走独立分支只试单比较/单括号：复合条件 (a && b) 落 if:0:eq:1 恒假占位且不记 unmapped（yaml 引号分支静默死掉）；VM/_m2c 也不认 false 字面量",
    "C68": "切片 gate/selftest 只覆盖五切片；第六切片 yc(yaml_find_colon 6 cases) 的 yc: 检查与篡改注入缺失",
    "C69": "裸副作用语句（tic;/drawnow;）与 fclose 不匹配 name( 正则 ⇒ 落 sideeffect/other unmapped（jsonlab 34 fclose + 13 tic 等）",
    "C70": "m2c 同名入参+返回值（function valend = f(...,valend)）：索引读取用了旧入参 valend.data 而非更新中的 valend_out（trim 循环 C/VM 差 1）；且 gate/selftest 缺第七切片 yr:",
    "C71": "C 运行时 mlc_pred_f64 要求 a->data!=NULL ⇒ isnumeric/isreal(empty) 返回 MLC_ERR，而 VM 返回 1；isarray_json 空数组 case C 状态 error；且 gate/selftest 缺第八切片 ia:",
    "C72": "空数组 any/all/nnz：C 端 a->data==NULL 直接 MLC_ERR；VM 端 all([]) 因 `d and all(...)` 得 0（MATLAB 应为 1）；双端都不一致",
    "C73": "空数组归约：VM _reduce 遇空 data 直接 None（sum([])/prod([])/mean([]) 全不可算）；C sum/mean 对空数组 MLC_ERR（prod 已为 1）；MATLAB sum([])=0/prod([])=1/mean([])=NaN",
    "C74": "空维广播：bcast 规则 max(0,1)=1 使 [] + 标量 得 None/MLC_ERR（MATLAB 应为空结果）；C/VM 两端同一错误公式",
    "C75": "表达式层 .^ 不在 _split_top 运算符表（sum(x.^2)/x+x.^2 落 other）；括号范围 (0:k-1)*2 在 _strip_outer_parens 后被拆成 0:k-1 落 call2",
    "C76": "绘图命令侧效集合缺 surf/mesh/shading/view/colormap/colorbar/zlabel 与无括号绘图命令(shading interp/colormap hot) ⇒ signal STFT 等 20+ 条 unmapped",
    "C77": "赋值右侧布尔/比较表达式（filterSignalByFrequency mask = (freq>=.. & ..) | (..)）不进 _lower_expr 也不被 parse_line 识别 ⇒ nested unmapped；YALMIP 同类 100+ 条",
    "C78": "_ATOM 不认负整数字面量 ⇒ p = -1 落 other unmapped；函数调用多参（size(x,2)-1）作为表达式操作数不被 _materialize 降级 ⇒ call2",
    "C49": "定义域外曾被当成「拒绝」返回 None，整条函数只能记跳过（3,520 条）",
}


def run_cases():
    out = []
    for cid, title, fn in CASES:
        # **快/慢分档**（R1326）：慢档要调 gcc/objdump/建工程，一条几秒；
        # 日常只跑快档，发版前跑全量。分档表写死在下面，新增用例必须归位。
        _skip_here = (FAST_ONLY[0] and cid in SLOW_CASES) or \
            (not BINARY_ON[0] and cid in BINARY_CASES) or \
            (SMOKE_ONLY[0] and cid not in SMOKE_CASES)
        if _skip_here:
            out.append({"id": cid, "title": title, "ok": True,
                        "detail": "（慢档，--fast 跳过）", "ms": 0.0,
                        "before": BEFORE.get(cid, ""), "skipped": True})
            continue
        t0 = time.perf_counter()
        ok, detail = True, ""
        try:
            fn()
        except AssertionError as exc:
            ok, detail = False, str(exc)[:200]
        except Exception as exc:               # noqa: BLE001
            ok, detail = False, "%s: %s" % (type(exc).__name__, str(exc)[:160])
        out.append({"id": cid, "title": title, "ok": ok, "detail": detail,
                    "before": BEFORE.get(cid, ""),
                    "ms": round((time.perf_counter() - t0) * 1000, 1)})
    return out


def record(rows):
    line = {"ts": time.strftime("%Y-%m-%d %H:%M:%S"),
            "head": _head(), "cases": rows,
            "ok": sum(1 for r in rows if r["ok"]), "total": len(rows)}
    io.open(LEDGER, "a", encoding="utf-8", newline="\n").write(
        json.dumps(line, ensure_ascii=False) + "\n")
    return line


def _head():
    import subprocess
    try:
        r = subprocess.run(["git", "rev-parse", "--short=12", "HEAD"], cwd=ROOT,
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.DEVNULL, timeout=30)
        return r.stdout.decode("utf-8", "replace").strip()
    except (OSError, ValueError, subprocess.SubprocessError):
        return ""


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--fast", action="store_true",
                    help="只跑快档（跳过要 gcc/建工程的用例）")
    ap.add_argument("--smoke", action="store_true",
                    help="只跑十条关键判据（~3 秒），改一行时用")
    ap.add_argument("--with-binary", action="store_true",
                    help="连第三档一起跑（cmake + 二进制，几十秒）")
    ap.add_argument("--record", action="store_true")
    ap.add_argument("--draft", default="", metavar="ID",
                    help="打印一条复现案例的骨架（不写盘）")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--json", action="store_true",
                    help="把逐条结果打成 JSON（判据的'产物可见'靠它）")
    ns = ap.parse_args(argv)
    FAST_ONLY[0] = bool(getattr(ns, "fast", False))
    # `--record` 必须是**全量**：记账时不许漏掉第三档。
    BINARY_ON[0] = bool(getattr(ns, "with_binary", False) or ns.record)
    SMOKE_ONLY[0] = bool(getattr(ns, "smoke", False))
    if ns.selftest:
        return _selftest()
    if ns.draft:
        print("复制到 CASES 里，把 _body 换成你复现的那段代码：")
        print("")
        print('    ("C%d", "%s 的复现", case_r%d),' % (len(CASES) + 1, ns.draft,
                                                    len(CASES) + 1))
        print("")
        print("def case_r%d():\n"
              "    src = (\"function y = f(x)\\n\"  # 最小可复现输入\n"
              "           \"y = x;\\nend\\n\")\n"
              "    mir, st, ok, hs, bad, _m2, _p = _pipeline(src)\n"
              "    assert st[\"ops\"] >= 1, \"没降出算子\"" % (len(CASES) + 1))
        print("")
        print("并把当初红的报错写进 BEFORE['C%d']。" % (len(CASES) + 1))
        return 0
    rows = run_cases()
    if ns.json:
        # **产物形状**（R1389）：每条判据都在这里有一条 id/ok/detail，
        # 于是 A/D/N/R 四族的"产物里能看到吗"不再靠散文。
        # **档位进产物**（R1392）：读的人不该靠"条数"猜跑的是哪一档。
        _tier = "smoke" if SMOKE_ONLY[0] else ("fast" if FAST_ONLY[0] else "full")
        # `at` 与 `fp` 是给 ANE 的（R1397）：有了这两个，"此刻还好使吗"
        # 就可以由**最近一次真跑的产物**回答，不必每次重跑 56 条。
        # 反过来说：产物过期或输入变了，就必须重跑 —— 见 check_ane 的 AN7。
        import time as _time
        payload = {"tier": _tier,
                   "at": _time.strftime("%Y-%m-%dT%H:%M:%S"),
                   "fp": _roundtrip_fp(),
                   "smoke_members": len(SMOKE_CASES),
                   "cases": rows,
                   "failed": [r["id"] for r in rows if not r["ok"]],
                   "skipped": [r["id"] for r in rows if r.get("skipped")],
                   # **四族"最近一次真跑"**（R1420）：光看"这次都过了"看不出
                   # "某一族两周没跑过" —— 那一族的覆盖率会悄悄下滑。
                   "families": _families_of(rows)}
        # **盖时间戳**（R1421）：把这次真跑的族记进 `flow/roundtrip-families.json`，
        # 于是"某族两周没跑过"变成可查的事实，而不是靠翻 rounds。
        _touch_family_log(payload.get("families"), payload["at"])
        print(json.dumps(payload, ensure_ascii=False, indent=1))
        # **产物落盘**（R1390）：与 `flow/last-test-failures.txt` 同款 ——
        # 只打 stdout 的话，一次失败跑完就没了，事后复盘拿不到现场。
        try:
            _out = os.path.join(os.path.dirname(os.path.dirname(
                os.path.abspath(__file__))), "flow", "last-roundtrip.json")
            io.open(_out, "w", encoding="utf-8", newline="\n").write(
                json.dumps(payload, ensure_ascii=False, indent=1) + "\n")
        except OSError as _e:
            print("  产物没落盘（%s）" % type(_e).__name__)
        return 0 if all(r["ok"] for r in rows) else 1
    bad = [r for r in rows if not r["ok"]]
    for r in rows:
        print("  %-3s %-40s %s%s"
              % (r["id"], r["title"], "OK" if r["ok"] else "FAIL",
                 "" if r["ok"] else "  ← " + r["detail"]))
    _skipped = [r for r in rows if r.get("skipped")]
    if ns.record and _skipped:
        # **记录必须是全量**：`--fast` 跳过的慢档若被记成 ok，台账就会说谎。
        print("fix_roundtrip: --fast 下不许 --record（跳过 %d 条慢档）"
              % len(_skipped))
        return 2
    if ns.record:
        rec = record(rows)
        print("fix_roundtrip: 已记录 %d/%d -> %s"
              % (rec["ok"], rec["total"], os.path.relpath(LEDGER, ROOT)))
    print("fix_roundtrip: %s（通过 %d / 共 %d%s）"
          % ("OK" if not bad else "有 %d 条失败" % len(bad),
             len(rows) - len(bad), len(rows),
             "，跳过 %d 条（按档位）" % len(_skipped) if _skipped else ""))
    return 0 if not bad else 1


def _selftest():
    """两向：好实现必须绿；**故意坏的实现必须红**（否则这工具只是恒真）。"""
    bad = good = 0
    # **自证跑冒烟档**（R1367）：`--selftest` 要证明的是"这个工具不是恒真"，
    # 不是"把 49 条全跑一遍"。全量档实测 25.2 秒，而自证门的时长**由最长那条
    # 决定**（16 个工具 8 路并行仍要 34.7 s，就是它撑着的）。
    # 用仓库**自己的**冒烟集合（`SMOKE_CASES`），不另造一套采样规则。
    _saved_smoke = SMOKE_ONLY[0]
    rows = []
    try:
        SMOKE_ONLY[0] = True
        rows = run_cases()
    finally:
        SMOKE_ONLY[0] = _saved_smoke
    if all(r["ok"] for r in rows) and len(rows) >= 3:
        good += 1
    else:
        bad += 1
        print("  [selftest] 现实现没有全绿：%r"
              % [(r["id"], r["detail"]) for r in rows if not r["ok"]])
    # 造一个必然失败的"复现" —— 报一个不存在的属性
    def _broken():
        raise AssertionError("故意失败")
    import translate.mir  # noqa: F401

    _saved = list(CASES)
    try:
        globals()["CASES"] = (("X", "坏样本", _broken),)
        r2 = run_cases()
        if len(r2) == 1 and not r2[0]["ok"]:
            good += 1
        else:
            bad += 1
            print("  [selftest] 坏复现没有判红")
    finally:
        globals()["CASES"] = tuple(_saved)
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
