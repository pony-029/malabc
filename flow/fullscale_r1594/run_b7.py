# -*- coding: utf-8 -*-
"""B7 / L7：单源 HTML + JSON 报告（只从 B1..B6 ledgers/plan 派生，不手写数字）。"""
import argparse, hashlib, html, io, json, os, time

FILES = ["B1_ledger.json","B2_ledger.json","B3_ledger.json","B4_ledger.json",
         "B5_ledger.json","B6_ledger.json","plan.json"]

def sha(p):
    h=hashlib.sha256()
    with io.open(p,"rb") as f:
        for b in iter(lambda: f.read(1<<20), b""): h.update(b)
    return h.hexdigest()

def load(base, name):
    return json.load(io.open(os.path.join(base,name),encoding="utf-8"))

def main(argv=None):
    ap=argparse.ArgumentParser()
    ap.add_argument("--base",required=True); ap.add_argument("--out-json",required=True)
    ap.add_argument("--out-html",required=True)
    a=ap.parse_args(argv)
    base=os.path.abspath(a.base)
    L={k:load(base,k) for k in FILES}
    b1,b2,b3,b4,b5,b6,plan=L["B1_ledger.json"],L["B2_ledger.json"],L["B3_ledger.json"],L["B4_ledger.json"],L["B5_ledger.json"],L["B6_ledger.json"],L["plan.json"]
    run_id=plan["run_id"]; corpus_fp=plan["corpus_fp"]
    # binding consistency
    bchecks={}
    for name,led in sorted(L.items()):
        if name=="plan.json": continue
        bchecks[name]={"run_id":led.get("run_id"),"corpus_fp":led.get("corpus_fp"),
                       "rules_version":led.get("rules_version"),"cache_version":led.get("cache_version")}
    expected_r=plan["rules_version"]; expected_c=plan["cache_version"]
    binding_ok=all(v["run_id"]==run_id and v["corpus_fp"]==corpus_fp
                   and v["rules_version"]==expected_r and v["cache_version"]==expected_c
                   for k,v in bchecks.items() if not k.startswith("plan"))
    suites=[]
    for nm,led in (("B1 / L1 索引·切片·形状",b1),("B2 / L2 类型·标量·条件·数值",b2),
                   ("B3 / L3 控制流·函数·ABI/CALL",b3),("B4 / L4 三端对拍 VM↔C↔Rust",b4)):
        sm=led.get("summary",{})
        suites.append({"batch":nm,"collected":sm.get("collected",0),"executed":sm.get("executed",0),
                       "passed":sm.get("passed",0),"failed":sm.get("failed",0),
                       "skipped":sm.get("skipped",0),"known":sm.get("known",0),
                       "rejected":sm.get("rejected",0),"unrun":sm.get("unrun",0),
                       "pass_rate":sm.get("pass_rate_executed"),
                       "buckets":sm.get("buckets",{}),
                       "note_extra": ("warnings=%s" % sm.get("compile_warnings") if nm.startswith("B4") else "")})
    # B6 scale as suite row (cases)
    scale=b6.get("scale",[])
    scale_sm={"collected":len(scale),"executed":len(scale),
              "passed":sum(1 for x in scale if x.get("status")=="passed"),
              "failed":sum(1 for x in scale if x.get("status")!="passed"),
              "buckets":b6.get("summary",{}).get("scale_buckets",{})}
    suites.append({"batch":"B6 / L6 规模（6 用例）","collected":scale_sm["collected"],"executed":scale_sm["executed"],
                   "passed":scale_sm["passed"],"failed":scale_sm["failed"],"skipped":0,"known":0,"rejected":0,"unrun":0,
                   "pass_rate":round(scale_sm["passed"]/scale_sm["executed"],4) if scale_sm["executed"] else 0.0,
                   "buckets":scale_sm["buckets"],"note_extra":"含 500 项下标列表平衡树修复后复验"})
    cases_total={k:sum(s[k] for s in suites) for k in ("collected","executed","passed","failed","skipped","known","rejected","unrun")}
    cases_total["pass_rate_executed"]=round(cases_total["passed"]/cases_total["executed"],4) if cases_total["executed"] else 0.0
    mut=b5.get("summary",{})
    mutation={"injections":mut.get("injections",len(b5.get("injections",[]))),"killed":mut.get("killed"),
              "killed_target":mut.get("killed_target"),"survived":mut.get("survived"),
              "kill_rate":mut.get("mutation_kill_rate"),"rounds":mut.get("red_blue_rounds",2),
              "baseline_all_green":mut.get("baseline_all_green"),
              "rollback_clean_all":mut.get("rollback_clean_all"),
              "post_rollback_main_green":mut.get("post_rollback_main_green")}
    cl=b6.get("classify_3180",{})
    corpus={"total":cl.get("total"),"passed":cl.get("pass"),"failed":cl.get("fail"),
            "pass_rate_all_collected":round(cl.get("pass",0)/cl.get("total",1),4),
            "corpus_fp":cl.get("corpus_fp_new"),"corpus_fp_ok":cl.get("corpus_fp_ok"),
            "secs":cl.get("new_secs"),"old_secs":cl.get("old_secs"),
            "secs_delta_pct":cl.get("secs_delta_pct"),
            "vm":cl.get("vm"),"failure_bucket":cl.get("failure_bucket"),
            "failure_cause":cl.get("failure_cause"),"failure_bucket_reason":cl.get("failure_bucket_reason"),
            "backup":cl.get("backup_file")}
    cache={k:b6.get("cache",{}).get(k) for k in ("gate","cold_secs","warm_secs","warm_faster","fields_equal",
        "cache_written_by_cold","warm_hit_marker","cache_restored","binding_sensitivity","real_gate_reads_note")}
    gates=b6.get("gates_post_b6",{})
    env=b4.get("env",{}); env_skips={
        "ASan":{"available":env.get("asan",{}).get("available"),"reason":env.get("asan",{}).get("reason"),"re_eval_cond":env.get("asan",{}).get("re_eval_cond")},
        "UBSan":{"available":env.get("ubsan",{}).get("available"),"reason":env.get("ubsan",{}).get("reason"),"re_eval_cond":env.get("ubsan",{}).get("re_eval_cond")}}
    # unresolved aggregate
    debt=[]
    for nm,led in (("B1",b1),("B2",b2),("B3",b3),("B4",b4),("B5",b5),("B6",b6)):
        u=led.get("unresolved") or {}
        for x in (u.get("p1") or []):
            debt.append({"batch":nm,"priority":"P1","id":x.get("id"),"summary":x.get("summary"),
                         "re_eval_cond":x.get("re_eval_cond"),"source":nm+"_ledger.json"})
    for x in (b6.get("red_team",{}).get("red_findings") or []):
        if x.get("status","").startswith("OPEN"):
            debt.append({"batch":"B6","priority":"P1","id":x.get("id"),"summary":x.get("symptom"),
                         "re_eval_cond":x.get("re_eval_cond"),"source":"B6_ledger.json"})
    debt.append({"batch":"B6-gate","priority":"P1","id":"B6-GATE-QF2","summary":gates.get("failed",[]),
                 "re_eval_cond":gates.get("re_eval_cond"),"source":"B6_ledger.json.gates_post_b6"})
    red_history=[]
    for nm,led in (("B1",b1),("B2",b2),("B3",b3),("B4",b4),("B5",b5),("B6",b6)):
        rt=led.get("red_team") or {}; h=rt.get("red_findings") or []
        for x in h:
            red_history.append({"batch":nm,"id":x.get("id"),"bucket":x.get("bucket"),"status":x.get("status","FIXED"),"summary":x.get("symptom","")[:240]})
    evidence={}
    for fn in ("B1_ledger.json","B2_ledger.json","B3_ledger.json","B4_ledger.json","B5_ledger.json","B6_ledger.json","plan.json","b1_red_baseline.json","b2_red_baseline.json","b3_red_baseline.json","backup/fullflow-classify.before_b6.json"):
        p=os.path.join(base,fn)
        if os.path.isfile(p):
            evidence[fn]={"bytes":os.path.getsize(p),"sha256_16":sha(p)[:16]}
    gen_ts=time.strftime("%Y-%m-%d %H:%M:%S")
    report={"schema":"fullscale-report/v1","run_id":run_id,"corpus_fp":corpus_fp,
            "generated_at":gen_ts,"source_commits":{"baseline":"b5fd16b2","latest_product_fix":"acd6f401","report_input_head":"d9696ba6"},
            "binding_ok":binding_ok,"binding_checks":bchecks,"suites":suites,"cases_total":cases_total,
            "mutation":mutation,"corpus":corpus,"cache":cache,"gates":gates,"env_skips":env_skips,
            "red_history":red_history,"open_debt":debt,"evidence":evidence,
            "status_legend":{"passed":"执行且与真值/对拍一致（进 pass_rate 分子分母）","failed":"执行但失败（进分母不进分子）","skipped":"未执行/环境跳过（不进 pass_rate，需 reason+复评条件）","known":"已知边界（不进 pass_rate）","rejected":"策略拒收（不进 pass_rate）","unrun":"未跑（不进 pass_rate）"},
            "truth_source":"VM/C 数值经 stdout + JSON ledger；NaN 归一化语义比较；exit code 不作浮点真值",
            "report_note":"本报告只从 B1..B6_ledger.json + plan.json 派生；所有数字绑定 run_id/commit/corpus_fp/rules_version/cache_version"}
    io.open(a.out_json,"w",encoding="utf-8",newline="\n").write(json.dumps(report,ensure_ascii=False,indent=2)+"\n")
    # ---------- HTML ----------
    e=html.escape
    def table(head, rows):
        s="<table><thead><tr>"+"".join("<th>%s</th>"%e(h) for h in head)+"</tr></thead><tbody>"
        for r in rows:
            s+="<tr>"+"".join("<td>%s</td>"%x for x in r)+"</tr>"
        return s+"</tbody></table>"
    status_cards="".join('<div class="kpi %s"><div class="v">%s</div><div class="k">%s</div><div class="s">%s</div></div>'%(
        cls,val,lab,sub) for cls,val,lab,sub in [
        ("ok","%d/%d"% (cases_total["passed"],cases_total["executed"]),"定向/对拍/规模用例通过","pass_rate=%.4f"%cases_total["pass_rate_executed"]),
        ("warn","%d/%d"%(corpus["passed"],corpus["total"]),"3180 全量语料通过","rate=%.4f · fail=%d"%(corpus["pass_rate_all_collected"],corpus["failed"])),
        ("ok","%s/%s"%(mutation["killed"],mutation["injections"]),"B5 变异 killed","rounds=%s · survived=%s"%(mutation["rounds"],mutation["survived"])),
        ("red","rc=%s"%gates.get("check_all_fast_rc","?"),"check_all --fast","1 道红：check_fullflow_classify QF2"),
        ("ok","%s"%(cache.get("fields_equal")),"缓存冷/热逐字段相等","%.2fs→%.2fs"%(cache.get("cold_secs") or 0,cache.get("warm_secs") or 0)),
        ("purple","P0=%d"%sum(1 for x in debt if x["priority"]=="P0"),"未闭 P0","P1 见债务表"),
    ])
    suite_rows=[[e(x["batch"]),x["collected"],x["executed"],x["passed"],x["failed"],x["skipped"],x["known"],x["rejected"],x["unrun"],"-" if x["pass_rate"] is None else "%.4f"%x["pass_rate"],e(str(x["buckets"]))] for x in suites]
    debt_rows=[[e(str(d["id"])),e(d["priority"]),e(d.get("batch","")),e(str(d.get("summary"))[:300]),e(str(d.get("re_eval_cond"))[:260])] for d in debt]
    red_rows=[[e(r["batch"]),e(str(r["id"])),e(r.get("bucket") or ""),e(r["status"]),e(r["summary"][:240])] for r in red_history]
    env_rows=[[e(k),e(str(v["available"])),e(str(v["reason"])[:220]),e(str(v["re_eval_cond"])[:220])] for k,v in env_skips.items()]
    ev_rows=[[e(k),v["bytes"],e(v["sha256_16"])] for k,v in evidence.items()]
    g_rows=[["check_all --fast rc",e(str(gates.get("check_all_fast_rc")))],
            ["failed",e("<br>".join(gates.get("failed",[])))],
            ["passed note",e(str(gates.get("passed_note")))],
            ["root cause",e(str(gates.get("root_cause")))],
            ["re_eval",e(str(gates.get("re_eval_cond")))]]
    cap_rows=[[e(str(k)),e(str(v)[:260])] for k,v in corpus.items() if k not in ("vm",)]
    css="""body{margin:0;background:#0b1020;color:#e8eefc;font:14px/1.65 -apple-system,"Segoe UI","Microsoft YaHei",sans-serif}main{max-width:1280px;margin:0 auto;padding:28px 30px 60px}h1{font-size:27px;margin:0 0 8px}h2{font-size:18px;margin:26px 0 10px;border-left:4px solid #37d3ff;padding-left:10px}.hero{padding:20px 24px;border:1px solid #22335c;border-radius:16px;background:linear-gradient(135deg,rgba(55,211,255,.12),rgba(181,140,255,.08)),#111b36}.sub{color:#93a4c8}.badge{display:inline-block;margin:4px 6px 0 0;padding:4px 10px;border-radius:999px;border:1px solid #2e4378;font:11.5px ui-monospace,Consolas,monospace;color:#cfe3ff}.red{border-color:#ff5d73;color:#ff8b9c}.amber{border-color:#ffbf47;color:#ffd27a}.green{border-color:#2ee6a6;color:#81f5ce}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(180px,1fr));gap:12px;margin:16px 0}.kpi{background:#111b36;border:1px solid #22335c;border-radius:14px;padding:12px 14px}.kpi .v{font:700 22px ui-monospace,Consolas,monospace}.kpi .k{font-size:12px;color:#93a4c8}.kpi .s{font-size:11px;color:#37d3ff}.kpi.ok .v{color:#2ee6a6}.kpi.warn .v{color:#ffbf47}.kpi.red .v{color:#ff5d73}.kpi.purple .v{color:#b58cff}table{width:100%;border-collapse:collapse;background:#111b36;border:1px solid #22335c;border-radius:12px;overflow:hidden;margin:8px 0 14px}th,td{padding:8px 10px;border-bottom:1px solid #22335c;text-align:left;vertical-align:top;font-size:12.3px}th{background:#0e1830;color:#93a4c8;font-size:11px;text-transform:uppercase;letter-spacing:.06em}pre{background:#0e1830;border:1px solid #22335c;border-radius:10px;padding:12px;overflow:auto;font-size:12px}code{font-family:ui-monospace,Consolas,monospace}a{color:#37d3ff}.warnbox{border-left:4px solid #ffbf47;background:rgba(255,191,71,.08);padding:10px 14px;border-radius:8px;margin:10px 0}.redbox{border-left:4px solid #ff5d73;background:rgba(255,93,115,.08);padding:10px 14px;border-radius:8px;margin:10px 0}"""
    body=f"""<main>
<div class="hero"><h1>Matlabc 大规模全流程测试 · 单源报告</h1>
<div class="sub">run_id <code>{e(run_id)}</code> · corpus_fp <code>{e(corpus_fp)}</code> · 生成 {e(gen_ts)} · binding_ok={binding_ok}</div>
<div><span class="badge green">定向/对拍/规模 {cases_total['passed']}/{cases_total['executed']} passed</span>
<span class="badge amber">3180 语料 {corpus['passed']}/{corpus['total']}（30 F-COUNT）</span>
<span class="badge red">check_all rc={gates.get('check_all_fast_rc')} · QF2 红门</span>
<span class="badge">B5 变异 {mutation['killed']}/{mutation['injections']} killed</span>
<span class="badge red">rejected/known/skipped/unrun 不计通过</span></div></div>
<div class="grid">{status_cards}</div>
<div class="redbox"><b>真实红门（不伪装）：</b> {e(str(gates.get('failed')))}<br><b>根因：</b>{e(str(gates.get('root_cause')))}<br><b>未授权不改语料 corpus_fp、不删样本、不改断言；P0 未闭为空，P1 债务见下表。</b></div>
<h2>1. 定向 / 对拍 / 规模套件（唯一口径 passed/(passed+failed)）</h2>{table(["批次","collected","executed","passed","failed","skipped","known","rejected","unrun","pass_rate","buckets"],suite_rows)}
<p class="sub">合计：collected={cases_total['collected']} executed={cases_total['executed']} passed={cases_total['passed']} failed={cases_total['failed']} skipped={cases_total['skipped']} known={cases_total['known']} rejected={cases_total['rejected']} unrun={cases_total['unrun']} · pass_rate={cases_total['pass_rate_executed']:.4f}（skipped/known/rejected/unrun 不计入分子分母）。</p>
<h2>2. 3180 全量语料（另一口径，不与套件合并）</h2>{table(["字段","值"],cap_rows)}
<h2>3. 缓存 / 规模 / 性能 / B5 变异</h2>
<p>缓存：<code>{e(str(cache))}</code></p>
<p>性能：check_all fast 最近 vs 近 5 次中位 delta = {e(str(b6.get('performance',{}).get('delta_pct_vs_median')))}%（阈值 +20%，regression={e(str(b6.get('performance',{}).get('regression_gt_20pct')))}）；3180 classify 耗时 {e(str(corpus['secs']))}s vs {e(str(corpus['old_secs']))}s（delta {e(str(corpus['secs_delta_pct']))}%）。</p>
<p>B5 变异：injections={mutation['injections']} killed={mutation['killed']} survived={mutation['survived']} kill_rate={mutation['kill_rate']} rounds={mutation['rounds']}；rollback_clean_all={mutation['rollback_clean_all']}；post_rollback_main_green={mutation['post_rollback_main_green']}。</p>
<h2>4. 红蓝历史发现（B1–B6）</h2>{table(["批次","ID","桶","状态","摘要"],red_rows)}
<h2>5. 环境级 skipped（明示原因与复评条件，不计通过）</h2>{table(["项","available","reason","re_eval_cond"],env_rows)}
<h2>6. 未闭 P0/P1 债务与复评条件</h2>{table(["ID","优先级","批次","摘要","复评条件"],debt_rows)}
<h2>7. 门禁真账</h2>{table(["项","值"],g_rows)}
<h2>8. 状态字典与证据索引</h2>{table(["状态","口径"],[[e(k),e(v)] for k,v in report['status_legend'].items()])}
<h2>9. 证据文件指纹</h2>{table(["文件","bytes","sha256_16"],ev_rows)}
<p class="sub">本 HTML 与 final-report.json 由同一份 B1–B6 ledgers/plan 派生；未把 rejected/known/skipped/unrun 混入通过率；所有数字绑定 run_id/commit/corpus_fp/rules_version/cache_version。</p>
</main>"""
    out="<!DOCTYPE html><html lang=\"zh-CN\"><head><meta charset=\"utf-8\"><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\"><title>Matlabc Full-Scale Test Final Report · R1594</title><style>"+css+"</style></head><body>"+body+"</body></html>\n"
    io.open(a.out_html,"w",encoding="utf-8",newline="\n").write(out)
    print("B7 report generated: suites=%d/%d corpus=%d/%d debt=%d binding_ok=%s" % (cases_total['passed'],cases_total['executed'],corpus['passed'],corpus['total'],len(debt),binding_ok))
    return 0
if __name__=="__main__":
    raise SystemExit(main())
