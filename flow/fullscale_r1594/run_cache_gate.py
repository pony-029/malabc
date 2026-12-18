# -*- coding: utf-8 -*-
"""缓存绑定门禁（B5/CACHE suite）：校验 gate_cache 指纹绑定 rules 与 corpus_fp，且 ts 不影响。"""
import argparse, io, json, os, sys, tempfile, time

def main(argv=None):
    ap=argparse.ArgumentParser(); ap.add_argument("--root",required=True); ap.add_argument("--out",required=True); ap.add_argument("--label",default="")
    a=ap.parse_args(argv); root=os.path.abspath(a.root)
    sys.path.insert(0, os.path.join(root,"tools"))
    import gate_cache as gc
    t=tempfile.mkdtemp(prefix="cachegate_"); os.makedirs(os.path.join(t,"flow"))
    def w(name,txt): io.open(os.path.join(t,"flow",name),"w",encoding="utf-8",newline="\n").write(txt)
    w("failures.json","r1"); w("fullflow-classify.json",'{"corpus_fp":"C1","ts":"t1"}')
    fp0,_=gc.fingerprint(t,["*.none"],None)
    w("fullflow-classify.json",'{"corpus_fp":"C2","ts":"t1"}'); fp_c,_=gc.fingerprint(t,["*.none"],None)
    w("fullflow-classify.json",'{"corpus_fp":"C1","ts":"t2"}'); fp_ts,_=gc.fingerprint(t,["*.none"],None)
    w("failures.json","r2"); fp_r,_=gc.fingerprint(t,["*.none"],None)
    cases=[
      {"id":"CACHE_BIND_CORPUS","status":"passed" if fp_c!=fp0 else "failed","changed":fp_c!=fp0},
      {"id":"CACHE_BIND_RULES","status":"passed" if fp_r!=fp_ts else "failed","changed":fp_r!=fp_ts},
      {"id":"CACHE_TS_STABLE","status":"passed" if fp_ts==fp0 else "failed","stable":fp_ts==fp0},
    ]
    failed=[c for c in cases if c["status"]!="passed"]
    led={"schema":"fullscale-ledger/v1","batch_id":"B5-extra","label":a.label,"seed":1594,
         "started_at":time.strftime("%Y-%m-%d %H:%M:%S"),
         "summary":{"collected":len(cases),"passed":len(cases)-len(failed),"failed":len(failed),
                    "executed":len(cases),"skipped":0,"known":0,"rejected":0,"unrun":0,
                    "buckets":{"F-COUNT":len(failed)} if failed else {},"cache_version":gc.CACHE_VERSION},
         "cases":cases}
    io.open(a.out,"w",encoding="utf-8",newline="\n").write(json.dumps(led,ensure_ascii=False,indent=2)+"\n")
    for c in cases:
        print("%s: %s" % (c["id"],c["status"]))
    return 0 if not failed else 1
if __name__=="__main__":
    raise SystemExit(main())
