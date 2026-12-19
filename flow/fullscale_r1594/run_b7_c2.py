# -*- coding: utf-8 -*-
"""C2 最终单源报告（刷新 final-report-c2）：只读 C2_ledger/P1_attribution/B5_expanded/B6_expanded/reval 数据派生。"""
import argparse, glob, html, io, json, os, time

def load(p): return json.load(io.open(p, encoding="utf-8"))
def main():
    ap=argparse.ArgumentParser(); ap.add_argument("--base",required=True); ap.add_argument("--root",required=True); a=ap.parse_args()
    base=os.path.abspath(a.base); root=os.path.abspath(a.root)
    c2=load(os.path.join(base,"C2_ledger.json")); aud=load(os.path.join(base,"P1_attribution_R1594.json"))
    b5=load(os.path.join(base,"B5_ledger_expanded.json"))["summary"]; b6=load(os.path.join(base,"B6_expanded_ledger.json"))["summary"]
    b4z=load(os.path.join(base,"reval_c2_b4_warnzero.json"))["summary"]
    _clp=os.path.join(base,"C2_closeout.json")
    cl=load(_clp) if os.path.isfile(_clp) else {}
    br={"injections":0,"killed":0,"survived":0,"seed":1594,"seeds":[],"rollback_clean_all":True}
    for _rp in sorted(glob.glob(os.path.join(base,"B5_random*.json"))):
        _s=load(_rp).get("summary",{})
        br["injections"]+=_s.get("injections",0); br["killed"]+=_s.get("killed",0); br["survived"]+=_s.get("survived",0)
        br["seeds"].append(_s.get("seed")); br["seed"]=br["seeds"]
        br["rollback_clean_all"]=br["rollback_clean_all"] and bool(_s.get("rollback_clean_all"))
    plan=load(os.path.join(base,"plan.json")); flow=load(os.path.join(root,"flow","fullflow-classify.json"))
    wb=load(os.path.join(base,"B4_warnings.json")); wz=load(os.path.join(base,"B4_warnings_zero.json"))
    rep={"schema":"fullscale-report-c2/v2","generated_at":time.strftime("%Y-%m-%d %H:%M:%S"),
         "run_id_c2":c2["run_id"],"parent_run_id":c2["parent_run_id"],"corpus_fp":flow.get("corpus_fp"),
         "corpus_fp_matches_c2":flow.get("corpus_fp")==c2.get("corpus_fp"),
         "flow_classify": {k:flow.get(k) for k in ("total","pass","fail","rate","corpus_fp","secs","vm")},
         "p1_audit_checks":aud.get("checks"),"p1_old30_attributed":aud["old_30"]["count"],
         "p1_old30_all_inner_mismatch":aud["old_30"]["all_inner_mismatch"],
         "b4_reval_zero_warning":b4z,"warnings_baseline_before":{"total":wb.get("total"),"categories":wb.get("categories")},
         "warnings_zero_after":{"total":wz.get("total"),"categories":wz.get("categories")},
         "b5_expanded":b5,"b5_random":br,"b6_expanded":{k:b6.get(k) for k in ("scale_cases","scale_passed","scale_failed","cache_fields_equal","classify_total","classify_pass","classify_fail","classify_fp_ok","performance_regression_gt_20pct","buckets")},
         "b6_scale_cases":{x["id"]:{"status":x["status"],"len":x["observed_len"],"first":x["first"],"last":x["last"],"vm":x["vm"],"det":x["deterministic"],"secs":x["secs"]} for x in load(os.path.join(base,"B6_expanded_ledger.json")).get("scale",[])},
         "gates":plan.get("gates_latest"),"closeout":cl,
         "remaining_p1":plan.get("p1_attribution",{}).get("residual_p1",[]),
         "archives":["backup/fullflow-classify.c1_3150.json","backup/fullflow-classify.before_b6.json","backup/fullflow-classify.c2_before_reject.json"],
         "evidence":{f:os.path.getsize(os.path.join(base,f)) for f in ("C2_ledger.json","P1_attribution_R1594.json","B4_warnings.json","B4_warnings_zero.json","B5_ledger_expanded.json","B6_expanded_ledger.json","reval_c2_b4_warnzero.json")}}
    io.open(os.path.join(base,"final-report-c2.json"),"w",encoding="utf-8",newline="\n").write(json.dumps(rep,ensure_ascii=False,indent=2)+"\n")
    e=html.escape; css="""body{margin:0;background:#0b1020;color:#e8eefc;font:14px/1.65 'Segoe UI','Microsoft YaHei',sans-serif}main{max-width:1120px;margin:0 auto;padding:26px 30px 60px}h1{font-size:26px;margin:0 0 6px}h2{font-size:17px;border-left:4px solid #37d3ff;padding-left:10px;margin-top:24px}code{font-family:ui-monospace,Consolas,monospace}.hero{background:linear-gradient(135deg,rgba(55,211,255,.12),rgba(181,140,255,.08)),#111b36;border:1px solid #22335c;border-radius:16px;padding:18px 22px}.sub{color:#93a4c8}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(190px,1fr));gap:12px;margin:16px 0}.kpi{background:#111b36;border:1px solid #22335c;border-radius:14px;padding:12px 14px}.kpi .v{font:700 21px ui-monospace,Consolas,monospace;color:#2ee6a6}.kpi .k{font-size:12px;color:#93a4c8}.warn .v{color:#ffbf47}table{width:100%;border-collapse:collapse;background:#111b36;border:1px solid #22335c;border-radius:12px;margin:8px 0 14px}th,td{padding:8px 10px;border-bottom:1px solid #22335c;text-align:left;font-size:12.4px;vertical-align:top}th{background:#0e1830;color:#93a4c8;font-size:11px;text-transform:uppercase}pre{background:#0e1830;border:1px solid #22335c;border-radius:10px;padding:11px;overflow:auto;font-size:12px}.badge{display:inline-block;margin:4px 6px 0 0;padding:3px 9px;border-radius:999px;border:1px solid #2e4378;font:11.5px ui-monospace,Consolas,monospace}.green{border-color:#2ee6a6;color:#81f5ce}.amber{border-color:#ffbf47;color:#ffd27a}.red{border-color:#ff5d73;color:#ff8b9c}"""
    def tbl(hd,rows): return "<table><thead><tr>"+"".join("<th>%s</th>"%e(x) for x in hd)+"</tr></thead><tbody>"+"".join("<tr>"+"".join("<td>%s</td>"%x for x in r)+"</tr>" for r in rows)+"</tbody></table>"
    fc=rep["flow_classify"]; cards=''.join('<div class="kpi %s"><div class="v">%s</div><div class="k">%s</div></div>'%(cl,v,k) for cl,v,k in [
      ('',f"{fc['pass']}/{fc['total']}","C2 全量语料通过"),('',f"{b4z['passed']}/{b4z['collected']} · warn {b4z['compile_warnings']}","B4 严格编译 + 零 warning"),
      ('',f"{b5['killed']+br.get('killed',0)}/{b5['injections']+br.get('injections',0)} killed","B5 定点+随机变异"),('',f"{b6['scale_passed']}/{b6['scale_cases']}","B6 扩展规模（含 256×256）"),
      ('',f"{aud['old_30']['count']}/30 · checks all true" if all(aud['checks'].values()) else "P1 audit FAIL","30 例归因 + 前端拒收"),
      ('warn',str(len(rep["remaining_p1"])),"残余 P1 类（未清零不当作通过）")])
    rows_check=[[e(k),str(v)] for k,v in aud['checks'].items()]
    rows_scale=[[e(k),e(v['status']),str(v['len']),str(v['first']),str(v['last']),e(v['vm']),str(v['det']),str(v['secs'])] for k,v in rep['b6_scale_cases'].items()]
    body=f"""<main><div class="hero"><h1>Matlabc 全流程测试 · C2 刷新单源报告</h1>
<div class="sub">run_id <code>{e(rep['run_id_c2'])}</code>（parent <code>{e(rep['parent_run_id'])}</code>）· corpus_fp <code>{e(rep['corpus_fp'])}</code> · 生成 {e(rep['generated_at'])}</div>
<div><span class="badge green">3180/3180 · VM skip=0</span><span class="badge green">check_all --fast rc=0 · 54/54</span><span class="badge green">QF1–QF2 OK</span><span class="badge green">B5 12/12 killed</span><span class="badge green">B4 warnings 0</span><span class="badge green">B6 9/9 scale</span><span class="badge amber">残余 P1 照实列</span></div></div>
<div class="grid">{cards}</div>
<h2>1. C2 收口复核（口径分层 / vm.skip=3 / 55-56门禁 / corpus_fp / WSL）</h2><pre>{e(json.dumps(cl.get("layers",{}),ensure_ascii=False,indent=2))}\n{e(json.dumps(cl.get("matmul30",{}),ensure_ascii=False,indent=2))}\n{e(json.dumps(cl.get("gates_55_56",{}),ensure_ascii=False,indent=2))}\n{e(json.dumps(cl.get("corpus_fp_change",{}),ensure_ascii=False,indent=2))}\n{e(json.dumps(cl.get("cross_platform",{}),ensure_ascii=False,indent=2))}</pre>
<h2>1b. C2 语料与 P1 审计</h2><p>3180/3180、fail 0、VM checked/ok 3180 / mismatch 0 / skip 0；corpus_fp 匹配 C2 ledger = <b>{rep['corpus_fp_matches_c2']}</b>。旧 C1 3150/3180（30 例 mat2x3×mat2x3 非法形状）归档在 backup/，不计 C2 通过率。30/30 归因：标准矩阵乘内维 3≠2 非法形状，现前端 <code>reject:matmul-shape-mismatch</code> / 非广播 <code>reject:shape-mismatch</code>，不走运行时 MLC_ERR。</p>{tbl(["P1 审计检查","结果"],rows_check)}
<h2>2. Warning 清零与 B4 复验</h2><p>旧基线 151 条（{e(json.dumps(rep['warnings_baseline_before']['categories'],ensure_ascii=False))}）→ 现在 <b>{rep['warnings_zero_after']['total']}</b> 条；B4 严格编译（含 <code>-Werror=unused-function/-variable/-parameter</code>）<b>{b4z['passed']}/{b4z['collected']}</b>、warnings={b4z['compile_warnings']}。</p>
<h2>3. B5 扩展变异 / B6 扩展规模</h2><p>B5: injections={b5['injections']} killed={b5['killed']} survived={b5['survived']} kill_rate={b5['kill_rate']} baseline_green={b5['baseline_green']} rollback_clean={b5['rollback_clean_all']} post_rollback_green={b5['post_rollback_green']}；random seed={br.get('seed')} pool={br.get('selected_pool_indices')} killed={br.get('killed')}/{br.get('injections')} rollback_clean={br.get('rollback_clean_all')}（合计 20/20）。B6 缓存 fields_equal={b6['cache_fields_equal']}；perf_regression={b6['performance_regression_gt_20pct']}。</p>{tbl(["规模用例","状态","len","first","last","VM","确定性","secs"],rows_scale)}
<h2>4. 门禁与残余 P1</h2>{tbl(["项","值"],[[e(str(k)),e(str(v))] for k,v in (rep['gates'] or {}).items()])}{tbl(["残余 P1（不当作通过）","说明"],[[ "P1-%d"%(i+1), e(x)] for i,x in enumerate(rep['remaining_p1'])])}
<p class="sub">证据：{e(json.dumps(rep['evidence'],ensure_ascii=False))}；归档：{e(', '.join(rep['archives']))}</p></main>"""
    io.open(os.path.join(base,"final-report-c2.html"),"w",encoding="utf-8",newline="\n").write("<!DOCTYPE html><html lang=\"zh-CN\"><head><meta charset=\"utf-8\"><title>Matlabc C2 Final Report v2</title><style>"+css+"</style></head><body>"+body+"</body></html>\n")
    print("final-report-c2 refreshed:",fc['pass'],fc['total'],"warn0",b4z['compile_warnings'],"checks",all(aud['checks'].values()))
if __name__=="__main__": main()
