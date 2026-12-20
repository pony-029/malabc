# -*- coding: utf-8 -*-
"""Single entry for contracts verification: validate -> mappings -> workspaces -> wiki -> consistency.
Optional --with-runtime also runs cargo tests and CoreVM parity, printing all key readings."""
import argparse, io, json, os, subprocess, sys
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def load(p):
    fp=os.path.join(ROOT,p)
    return json.load(io.open(fp,encoding='utf-8'))
def main():
    ap=argparse.ArgumentParser(); ap.add_argument('--with-runtime',action='store_true'); a=ap.parse_args()
    r=subprocess.run([sys.executable,os.path.join(ROOT,'contracts','export_wiki.py')])
    if r.returncode!=0: print('VERIFY-ALL: contracts pipeline FAILED'); return r.returncode
    ledgers=[('mapping_workspace_pilot_ledger.json',None),('mapping_pilot_ledger.json',None),('workspace_pilot_ledger.json',None),('wiki_compile_pilot_ledger.json',None),('contracts_consistency_ledger.json',None)]
    good=True; summary={}
    for fn,_ in ledgers:
        d=load('flow/fullscale_r1594/'+fn)
        ok=bool(d.get('all_green')); good=good and ok
        summary[fn]=ok
    ws=load('flow/fullscale_r1594/workspace_pilot_ledger.json')
    cc=load('flow/fullscale_r1594/contracts_consistency_ledger.json')
    counts=cc.get('counts',{})
    red=sum(1 for x in ws.get('red_samples',[]) if x.get('caught'))
    print('VERIFY-ALL:',{'ledgers':summary,'workspaces':counts.get('workspaces'),'mappings':counts.get('mappings'),'allocations':counts.get('allocations'),'red_caught':str(red)+'/'+str(len(ws.get('red_samples',[]))),'consistency':cc.get('all_green'),'all_green':good})
    if a.with_runtime:
        t=subprocess.run(['cargo','test','--manifest-path',os.path.join(ROOT,'rust','matlabc-runtime','Cargo.toml'),'--quiet'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
        out=t.stdout.decode('utf-8','replace')
        import re
        m=re.search(r'test result: ok\. (\d+) passed; (\d+) failed',out)
        rt_ok=t.returncode==0 and m is not None and m.group(2)=='0'
        pr=subprocess.run([sys.executable,os.path.join(ROOT,'flow','fullscale_r1594','run_corevm_parity.py')],stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
        pout=pr.stdout.decode('utf-8','replace').strip().splitlines()
        print('VERIFY-ALL-RUNTIME:',{'runtime_tests':m.group(0) if m else 'none','runtime_ok':rt_ok,'parity_ok':pr.returncode==0,'parity':pout[-1] if pout else ''})
        good=good and rt_ok and pr.returncode==0
    print('VERIFY-ALL-RESULT:',{'all_green':good})
    return 0 if good else 1
if __name__=='__main__': raise SystemExit(main())
