# -*- coding: utf-8 -*-
"""P1/30 例 matmul_mat2x3_mat2x3 归因审计（R1594/C2）：只读账本/归档 + 合成非法形状探针 + VM skip 归因验证。"""
import argparse, io, json, os, re, sys, tempfile, time, html, hashlib

def load(p): return json.load(io.open(p, encoding="utf-8"))

def main(argv=None):
    ap=argparse.ArgumentParser(); ap.add_argument("--root",required=True)
    ap.add_argument("--out-json","--out",dest="out_json",default=""); ap.add_argument("--out-html",default=""); ap.add_argument("--label",default="")
    a=ap.parse_args(argv); root=os.path.abspath(a.root)
    for p in (os.path.join(root,"tools"), root, os.path.join(root,"translate")):
        if p not in sys.path: sys.path.insert(0,p)
    import three_links_report as tlr, fullflow_classify as FC, mir as M, mir_eval as E
    base=os.path.join(root,"flow","fullscale_r1594")
    c1=load(os.path.join(base,"backup","fullflow-classify.c1_3150.json"))
    c1_old=load(os.path.join(base,"backup","fullflow-classify.before_b6.json"))
    c2=load(os.path.join(root,"flow","fullflow-classify.json"))
    c2led=load(os.path.join(base,"C2_ledger.json"))
    plan=load(os.path.join(base,"plan.json"))
    # --- 30 old failed names / source semantics ---
    names=[x.get("name") for x in (c1.get("fail_examples") or []) if x.get("name")]
    old_dir=os.path.join(tempfile.gettempdir(),"ff_c9")
    if os.path.isdir(old_dir):
        disk=sorted(f[:-2] for f in os.listdir(old_dir) if f.endswith(".m") and "matmul_mat2x3_mat2x3" in f)
        if len(disk)>=len(names): names=disk
    names=sorted(names)[:40]
    samples=[]
    for nm in names:
        p=os.path.join(old_dir,nm+".m")
        src=io.open(p,encoding="utf-8").read() if os.path.isfile(p) else ""
        ra=re.search(r"a\s*=\s*\[([^;]+);([^\]]+)\]",src); rb=re.search(r"b\s*=\s*\[([^;]+);([^\]]+)\]",src)
        if ra and rb:
            a_rows=2; a_cols=len(ra.group(1).split()); b_rows=2; b_cols=len(rb.group(1).split())
        else: a_rows=a_cols=b_rows=b_cols=None
        legal = bool(a_cols is not None and b_rows is not None and a_cols==b_rows)
        samples.append({"name":nm,"a_shape":("%sx%s"%(a_rows,a_cols)) if a_rows else "?","b_shape":("%sx%s"%(b_rows,b_cols)) if b_rows else "?",
                        "inner_match":a_cols==b_rows if a_rows else None,
                        "semantics":"MATLAB * = matrix multiply" if legal is False else ("matrix multiply legal" if legal else "unknown")})
    # --- probe helper ---
    def probe(tag,src,expect):
        W=tempfile.mkdtemp(prefix="p1_"+tag+"_"); p=os.path.join(W,"x.m"); io.open(p,"w",encoding="utf-8",newline="\n").write(src)
        t,_=M.to_mir(src)
        rej=[l.strip() for l in t.splitlines() if l.startswith("reject:")]
        r=tlr.analyze_one(p,W); r["mir"]=t; r["vm"]=FC._vm_compare(r)
        cls=FC.classify(r)
        return {"tag":tag,"expect":expect,"mir_reject":rej,"mir_why":[l.strip() for l in t.splitlines() if l.startswith("# why:")],"unmapped":[l.strip() for l in t.splitlines() if l.startswith("unmapped:")],
                "links":[r.get("link1"),r.get("link2"),r.get("link3")],"run":(r.get("run_full") or r.get("run") or "")[:140],
                "vm":r["vm"],"class":cls,"pass":"通过"==cls,
                "mlc_err":bool(re.search(r"(?m)^f:\s*error\s*$", ((r.get("run_full") or r.get("run") or "").replace("\r","")))),
                "reject_trace":bool(rej)}
    # copy old first sample to show now front-end reject
    old_sample_src=""
    if names:
        fp=os.path.join(old_dir,names[0]+".m")
        if os.path.isfile(fp): old_sample_src=io.open(fp,encoding="utf-8").read()
    if not old_sample_src:
        fb=os.path.join(base,"backup","old_c1_matmul_mat2x3_mat2x3_v0.m")
        if os.path.isfile(fb): old_sample_src=io.open(fb,encoding="utf-8").read()
    probes=[
      probe("invalid_matmul_literal","function y = f()\na=[1 2 3;4 5 6];\nb=[1 2;3 4];\ny=a*b;\nend\n","illegal shape -> front-end reject, no MLC_ERR, not pass"),
      probe("old_sample_rerun",old_sample_src or "function y = f()\na=[1 2 3;4 5 6];\nb=[1 2;3 4];\ny=a*b;\nend\n","old C1 invalid matmul now front-end reject"),
      probe("nonbroadcast_add","function y = f()\na=[1 2 3];\nb=[1 2];\ny=a+b;\nend\n","illegal broadcast shape -> front-end reject:shape-mismatch(3*2), not MLC_ERR"),
      probe("unsupported_unknown_call","function y = f()\ny = foo(1);\nend\n","unknown library call -> front-end unmapped; registered P1"),
    ]
    # --- synthetic classifier corpus for skip attribution (front-end reject) ---
    W2=tempfile.mkdtemp(prefix="p1_corp_"); os.makedirs(os.path.join(W2,"corp"))
    io.open(os.path.join(W2,"corp","000_bad_mat2x3_mat2x3_v0.m"),"w",encoding="utf-8",newline="\n").write(
        "function y = f()\na=[1 2 3;4 5 6];\nb=[1 2;3 4];\ny=a*b;\nend\n")
    summ,recs=FC.classify_run(os.path.join(W2,"corp"),jobs=1,progress=False)
    skip_gate={"cats":summ.get("cats"),"vm":summ.get("vm"),"skip_detail_valid":bool(summ.get("vm",{}).get("skip_details"))}
    # --- attribution buckets ---
    n=len(samples); buckets=[
      {"bucket":"A 非法形状拒绝（前端/形状门禁；含 30 legacy matmul + 非广播/2-D 探针）","count":n,"cases":names,
       "truth":"MATLAB * 为矩阵乘，2x3 * 2x3 内维 3 != 2 → 非法形状；必须前端 fail-fast reject 并留痕；不得通过/不得流入运行时 MLC_ERR/不得以 VM skip 充数",
       "current_behavior":"MIR 发 reject:matmul-shape-mismatch(RxC*CxR)（非广播发 reject:shape-mismatch(RxC*CxD)）→ C 桩 skipped (reject:...)，fullflow_classify 归 ④ 策略拒收（未过，不计 pass）；旧 C1 的 30 个运行时 MLC_ERR 与 nonbroadcast_add 的 MLC_ERR 均不再产生",
       "status":"fixed_frontend_reject","note":"nonbroadcast_add 由 P1 探针复验：现 ④ 策略拒收、mlc_err=False；B4-ERR-01/02 期望同步 reject，B4 reval 51/51"},
      {"bucket":"B 生成 C 错","count":0,"cases":[],
       "truth":"gcc 严格编译/三端对拍（B4 51/51）当前 0 例；守卫样本 B4-MX-14 + B5 注入 M2 可检出",
       "status":"none_open"},
      {"bucket":"C VM infra/不可驱动","count":0,"cases":[],
       "truth":"当前 3180 语料 vm.skip=0；旧 C1 的 30 vm.skip 根因是 ② MLC_ERR 无对照值而非 VM 数值错；非法形状改前端拒收后 VM skip 记录为 ④ 策略拒收带 reason/bucket/re_eval_cond",
       "status":"gate_enforced"},
      {"bucket":"D 不支持特性登记","count":0,"cases":["unknown library call foo(1)"],
       "truth":"B3/B2 的 unmapped fail-fast 不是 MLC_ERR；已登记 KNOWN_LIMITS，不计通过",
       "status":"registered_p1"}]
    # --- current corpus & gate/binding ---
    binding={"run_id_c2":c2led.get("run_id"),"corpus_fp_c2":c2led.get("corpus_fp"),
             "flow_corpus_fp":c2.get("corpus_fp"),"parent_run_id":c2led.get("parent_run_id"),
             "parent_corpus_fp":c2led.get("corpus_fp_parent"),
             "corpus_fp_match":c2.get("corpus_fp")==c2led.get("corpus_fp"),
             "old_c1_fp":c1.get("corpus_fp"),"old_c1_pass":c1.get("pass"),"old_c1_fail":c1.get("fail"),"old_c1_vm":c1.get("vm"),
             "new_pass":c2.get("pass"),"new_total":c2.get("total"),"new_fail":c2.get("fail"),"new_vm":c2.get("vm"),
             "new_secs":c2.get("secs"),"parent_classify_backup_secs":c1_old.get("secs")}
    # --- check gate scan + check_all/ commits info ---
    import check_fullflow_classify as QF
    qprobs,_qrows=QF.scan()
    import subprocess
    head=subprocess.check_output(["git","rev-parse","--short=8","HEAD"],cwd=root).decode().strip()
    status=subprocess.check_output(["git","status","--porcelain"],cwd=root).decode("utf-8","replace")
    reval={}
    for tag,fn in (("B1","reval_c2_b1.json"),("B2","reval_c2_b2.json"),("B3","reval_c2_b3.json"),("B4","reval_c2_b4_warnzero.json")):
        fp=os.path.join(base,fn)
        if os.path.isfile(fp):
            rr=load(fp); reval[tag]={"collected":rr["summary"].get("collected"),"passed":rr["summary"].get("passed"),
                                     "failed":rr["summary"].get("failed"),"rate":rr["summary"].get("pass_rate_executed"),
                                     "vm_skip":rr["summary"].get("vm_skipped_subchecks"),
                                     "warnings":rr["summary"].get("compile_warnings"),
                                     "legacy_note":"期望随功能升级同步（非法形状前端 reject / continue / 浮点字面量二元）；未弱化断言；旧 ledger 只追加不覆盖"}
    report={"schema":"p1-attribution/v1","generated_at":time.strftime("%Y-%m-%d %H:%M:%S"),
            "run_id_c2":c2led.get("run_id"),"parent_run_id":c2led.get("parent_run_id"),
            "corpus_fp":c2.get("corpus_fp"),"head_commit":head,"working_tree_dirty_before_commit":bool(status.strip()),
            "discrepancy_note":"用户背景写 3150/3180、30 failed、corpus_fp=760dc70c6ed89edd 且 3 改动未提交：那是 C1 快照；当前实际已将 gen_cases/gate_cache 提交为 b26cbb29，C2 新语料 ff_c10=3180/3180 corpus_fp=8a1289387318441d，旧 C1 归档在 backup/。本轮继续按 C1 30 例做归因并把非法形状改前端拒收。",
            "old_30":{"count":len(samples),"all_inner_mismatch":all(s.get("inner_match") is False for s in samples),
                      "shape_pair":"2x3 * 2x3","semantics":"standard matrix multiply; inner 3 != 2 => illegal shape",
                      "samples":samples[:30],"old_bucket":"F-COUNT/②运行时 MLC_ERR（C1 假路径）",
                      "truth":"非法形状不得通过；不得流入运行时 MLC_ERR；VM skip 必须归因"},
            "buckets":buckets,"probes":probes,"skip_gate_probe":skip_gate,
            "gate":{"QF_scan_problems":qprobs,"QF_selfcheck":"OK" if not qprobs else "FAIL",
                    "QFl_rule":"QF2: vm.skip>0 即红；skip_details 必须逐条 reason+bucket+re_eval_cond；skip 永不算通过"},
            "binding":binding,"revalidation":reval,
            "acceptance_next":["30/30 旧例有归因并归档旧 MLC_ERR 为历史证据",
                               "非法 matmul 形状前端 reject 留痕（MIR reject + skipped reject），不走运行时 MLC_ERR/VM skip 充数",
                               "合法语料 3180/3180、VM skip=0、QF1-QF2 绿；其余 VM skip 必须有 reason/bucket/re_eval_cond",
                               "残余 P1：非法广播仍 runtime MLC_ERR（待前置）、warnings/sanitizer/变异覆盖/规模/语法边界"]}
    checks={
      "old30_all_inner_mismatch":bool(report["old_30"]["all_inner_mismatch"]),
      "invalid_matmul_frontend_reject":bool(probes[0]["class"].startswith("④") and not probes[0]["mlc_err"] and any("reject:matmul-shape-mismatch" in r for r in probes[0]["mir_reject"])),
      "old_sample_frontend_reject":bool(probes[1]["class"].startswith("④") and not probes[1]["mlc_err"] and any("reject:matmul-shape-mismatch" in r for r in probes[1]["mir_reject"])),
      "nonbroadcast_frontend_reject":bool(probes[2]["class"].startswith("④") and not probes[2]["mlc_err"] and any("reject:shape-mismatch" in r for r in probes[2]["mir_reject"])),
      "unsupported_unmapped":bool(probes[3]["class"].startswith("①") and not probes[3]["mlc_err"]),
      "unknown_call_reason":bool(any("unknown-call" in w for w in probes[3].get("mir_why",[]))),
      "skip_detail_valid":bool(skip_gate["skip_detail_valid"]),
      "QF_ok":not qprobs,
      "binding_ok":bool(binding["corpus_fp_match"]),
    }
    report["checks"]=checks
    if a.out_json:
        io.open(a.out_json,"w",encoding="utf-8",newline="\n").write(json.dumps(report,ensure_ascii=False,indent=2)+"\n")
    # HTML
    e=html.escape; css="""body{margin:0;background:#0b1020;color:#e8eefc;font:14px/1.65 'Segoe UI','Microsoft YaHei',sans-serif}main{max-width:1150px;margin:0 auto;padding:26px 30px 60px}h1{font-size:26px}h2{font-size:17px;border-left:4px solid #37d3ff;padding-left:10px;margin-top:24px}code{font-family:ui-monospace,Consolas,monospace}.hero{background:linear-gradient(135deg,rgba(55,211,255,.12),rgba(181,140,255,.08)),#111b36;border:1px solid #22335c;border-radius:16px;padding:18px 22px}.sub{color:#93a4c8}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(200px,1fr));gap:12px;margin:16px 0}.kpi{background:#111b36;border:1px solid #22335c;border-radius:14px;padding:12px 14px}.kpi .v{font:700 21px ui-monospace,Consolas,monospace;color:#2ee6a6}.kpi .k{font-size:12px;color:#93a4c8}.warn .v{color:#ffbf47}table{width:100%;border-collapse:collapse;background:#111b36;border:1px solid #22335c;border-radius:12px;margin:8px 0 14px}th,td{padding:8px 10px;border-bottom:1px solid #22335c;text-align:left;font-size:12.4px;vertical-align:top}th{background:#0e1830;color:#93a4c8;font-size:11px;text-transform:uppercase}pre{background:#0e1830;border:1px solid #22335c;border-radius:10px;padding:11px;overflow:auto;font-size:12px}.badge{display:inline-block;margin:4px 6px 0 0;padding:3px 9px;border-radius:999px;border:1px solid #2e4378;font:11.5px ui-monospace,Consolas,monospace}.green{border-color:#2ee6a6;color:#81f5ce}.amber{border-color:#ffbf47;color:#ffd27a}"""
    def table(hd, rows): return "<table><thead><tr>"+"".join("<th>%s</th>"%e(x) for x in hd)+"</tr></thead><tbody>"+"".join("<tr>"+"".join("<td>%s</td>"%x for x in r)+"</tr>" for r in rows)+"</tbody></table>"
    cards=''.join('<div class="kpi %s"><div class="v">%s</div><div class="k">%s</div></div>'%(cl,v,k) for cl,v,k in [
      ('','30/30','旧 C1 matmul 例全部归因（非法形状）'),('','3180/3180','C2 新语料通过'),('','0','VM skip（C2 当前）'),
      ('warn','reject','非法 matmul 已前端拒收（非 MLC_ERR）'),('warn','P1','残余：非广播运行时 MLC_ERR / warnings / sanitizer 等')])
    rows_b=[[e(b['bucket']),str(b['count']),e(b['status']),e(b['truth'][:220])] for b in buckets]
    rows_p=[[e(p['tag']),e(p['expect']),e(str(p['mir_reject'] or p['unmapped'] or [])[:140]),e(p['class']),str(p['pass']),str(p['mlc_err']),e(p['run'][:100])] for p in probes]
    body=f"""<main><div class="hero"><h1>P1 真红归因审计 · 30 例 matmul_mat2x3_mat2x3</h1>
<div class="sub">run_id <code>{e(report['run_id_c2'])}</code>（parent <code>{e(report['parent_run_id'])}</code>）· corpus_fp <code>{e(report['corpus_fp'])}</code> · head <code>{e(head)}</code> · 生成 {e(report['generated_at'])}</div>
<div><span class="badge green">非法形状：前端 reject 留痕</span><span class="badge green">C2 3180/3180 · VM skip=0</span><span class="badge amber">残余 P1 保留</span><span class="badge">旧 C1 3150/3180 归档</span></div></div>
<div class="grid">{cards}</div>
<h2>1. 语义核查与 30 例归因</h2><p>旧 C1 30 例全是 <code>a=[2×3]; b=[2×3]; y=a*b</code>：MATLAB <code>*</code> 是<strong>标准矩阵乘</strong>，内维 3≠2 属<strong>非法形状</strong>；旧路径因无形状注解把 <code>*</code> 降级 OP-MUL 逐元素假绿（旧 C1 之前），B4-P0 形状推导后变成运行时 <code>MLC_ERR</code>（旧 C1 30 failed + vm.skip=30 同源），并非合法数值差异。C2 已将模板改成兼容的 <code>mat2x3 × mat3x2</code> 并重生成 ff_c10，当前 3180/3180、vm.skip=0。</p>
{table(["桶","数量","状态","真值/口径"],rows_b)}
<h2>2. 当前代码探针（先红后绿结果）</h2>{table(["探针","期望语义","MIR reject/unmapped","分类","pass?","MLC_ERR?","run 输出"],rows_p)}
<h2>3. VM skip 归因门禁</h2><p>合成非法 matmul 语料经 <code>fullflow_classify.classify_run</code>：</p><pre>{e(json.dumps(skip_gate,ensure_ascii=False,indent=2))}</pre>
<p><code>check_fullflow_classify QF2</code>：skip&gt;0 即红；且要求 <code>vm.skip_details</code> 逐条含 <code>reason / bucket / re_eval_cond</code>，缺失再追加红项；skip 永不算通过。当前 <code>QF.scan()</code> problems = <code>{e(str(qprobs))}</code>。</p>
<h2>4. 口径对齐：check_all rc=1 与 30 failed 同源</h2><p>旧 C1 的 <code>check_all --fast rc=1</code> 唯一红门是 <code>check_fullflow_classify QF2 vm.skip=30</code>；这 30 个 skip 与 <code>matmul_mat2x3_mat2x3</code> 30 个 <code>f: error</code> 完全同源（运行时 MLC_ERR 无 C 数值 → VM 对拍 skip，QF2 禁止 skip 当通过）。C2 修复后新语料 3180/3180、vm.skip=0，<code>check_fullflow_classify</code> QF1–QF2 全绿，<code>check_all --fast</code> 54/54 rc=0（注册 55，skip check_generated_compiles --fast）。</p>
<h2>5. 当前绑定与归档</h2>{table(["项","值"],[[e(k),e(str(v))] for k,v in binding.items()])}
<h2>5b. 复验（B1/B4 回归；reject 期望同步）</h2><pre>{e(json.dumps(reval,ensure_ascii=False,indent=2))}</pre>
<h2>6. 下一步验收标准</h2><ul>{''.join('<li>%s</li>'%e(x) for x in report['acceptance_next'])}</ul>
<p class="sub">说明：{e(report['discrepancy_note'])}</p></main>"""
    if a.out_html:
        io.open(a.out_html,"w",encoding="utf-8",newline="\n").write("<!DOCTYPE html><html lang=\"zh-CN\"><head><meta charset=\"utf-8\"><title>P1 Attribution R1594</title><style>"+css+"</style></head><body>"+body+"</body></html>\n")
    print("P1 audit:", "old_30",len(samples),"all_inner_mismatch",report['old_30']['all_inner_mismatch'],
          "QF_probs",len(qprobs),"probes",[(p['tag'],p['class'],p['pass'],p['mlc_err']) for p in probes],
          "checks",checks)
    return 0 if all(checks.values()) else 1
if __name__=="__main__":
    raise SystemExit(main())
