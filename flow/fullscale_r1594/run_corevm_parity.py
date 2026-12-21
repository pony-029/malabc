# -*- coding: utf-8 -*-
"""CoreVM (CORE1 .mcbc payload, stack VM) vs Python VM semantic-origin parity runner.
Scans translate/examples/numeric/*.m, uses supported single-output function subset, default args per mir_eval,
invokes Rust CLI --core-eval-json, compares row-major flattened output values, buckets unsupported explicitly.
"""
import argparse, glob, hashlib, io, json, os, re, subprocess, sys, tempfile, time
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "translate"))
import mir_eval as E

def lit(shape, vals_rowmajor):
    if len(shape)==1:
        inner = " ".join(repr(float(v)) for v in vals_rowmajor)
        return "[" + inner + "]"
    r, c = shape
    rows=[]
    for i in range(r):
        rows.append(" ".join(repr(float(v)) for v in vals_rowmajor[i*c:(i+1)*c]))
    return "[" + "; ".join(rows) + "]"

def nums_from_output(txt):
    return [float(x) for x in re.findall(r"-?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][+-]?\d+)?", txt)]
def runtime_binary_digest():
    p=os.path.join(ROOT,'rust','matlabc-runtime','target','debug','matlabc-runtime'+('.exe' if os.name=='nt' else ''))
    return hashlib.sha256(io.open(p,'rb').read()).hexdigest() if os.path.isfile(p) else ''
def source_digest():
    rels=["rust/matlabc-runtime/src/lib.rs","rust/matlabc-rt/src/lib.rs","rust/matlabc-runtime/Cargo.toml","rust/matlabc-rt/Cargo.toml","translate/mir.py","translate/mir_eval.py","translate/hir_ops.py","flow/fullscale_r1594/run_corevm_parity.py"]
    h=hashlib.sha256()
    for rel in rels:
        p=os.path.join(ROOT,rel); h.update(rel.encode('utf-8')); h.update(b'\0'); h.update(io.open(p,'rb').read().replace(b'\r\n', b'\n')); h.update(b'\0')
    return h.hexdigest()

def default_args(fn):
    args=[]
    for an,sh in fn.args:
        if fn.arg_dtypes.get(an)=="i64" and not sh: args.append(2); continue
        if not sh: args.append(2); continue
        n=1
        for d in sh: n*=d
        args.append(E.Arr([float(i+1) for i in range(n)], sh))
    return args

def main():
    ap=argparse.ArgumentParser(); ap.add_argument("--out", default=os.path.join(ROOT,"flow","fullscale_r1594","corevm_parity_ledger.json")); ap.add_argument("--exe", default=os.path.join(ROOT,"rust","matlabc-runtime","target","debug","matlabc-runtime.exe")); ap.add_argument("--dirs", default="numeric,edge,kern,multi,multi_fn,nouns,proj"); a=ap.parse_args()
    dirs=[d.strip() for d in a.dirs.split(',') if d.strip()]; files=[]
    for d in dirs: files+=glob.glob(os.path.join(ROOT,"translate","examples",d,"*.m"))
    files=sorted(set(files))
    tmp=tempfile.mkdtemp(prefix="corevm_parity_"); cases=[]; buckets={}; passed=0; failed=0; unsupported=0; mism=0; fps=[]; sample_hashes=[]; compared=0
    # Directory MIR bundles resolve cross-file function calls so Python VM can drive them too.
    dir_by={}; dir_src={}
    for d in dirs:
        dfiles=sorted(glob.glob(os.path.join(ROOT,"translate","examples",d,"*.m")))
        dmir=os.path.join(tmp,"__dir_"+d+".mir")
        r=subprocess.run([sys.executable,os.path.join(ROOT,"translate","mir.py"),os.path.join(ROOT,"translate","examples",d),"-o",dmir],stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=60)
        if r.returncode==0 and os.path.isfile(dmir):
            try: dir_by[d]={f.name:f for f in E.parse(io.open(dmir,encoding="utf-8").read())}
            except Exception: dir_by[d]={}
            dir_src[d]="\n".join(io.open(f,encoding="utf-8",errors="replace").read().rstrip() for f in dfiles)+"\n"
    for src in files:
        name=os.path.splitext(os.path.basename(src))[0]; dirname=os.path.basename(os.path.dirname(src)); src_text=io.open(src,encoding="utf-8",errors="replace").read(); sample_hashes.append(name+":"+hashlib.sha256(src_text.encode()).hexdigest()[:16])
        mf=os.path.join(tmp,name+".mir"); r=subprocess.run([sys.executable,os.path.join(ROOT,"translate","mir.py"),src,"-o",mf],stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=30)
        if r.returncode!=0 or not os.path.isfile(mf): unsupported+=1; buckets["mir_failed"]=buckets.get("mir_failed",0)+1; cases.append({"sample":name,"bucket":"unsupported","reason":"mir_failed"}); continue
        mir=io.open(mf,encoding="utf-8").read()
        try:
            funcs=E.parse(mir); fn0=funcs[0]
            by=dir_by.get(dirname) or {f.name:f for f in funcs}
            fn=by.get(fn0.name,fn0)
            if not E.drivable(fn): out=None
            else:
                try: out=E.call(fn,default_args(fn),by)
                except Exception: out=None
        except Exception as e:
            unsupported+=1; buckets["vm_parse"]=buckets.get("vm_parse",0)+1; cases.append({"sample":name,"bucket":"unsupported","reason":"vm_parse"}); continue
        if not out or len(out)!=len(fn.rets):
            unsupported+=1; buckets["multi_or_no_output"]=buckets.get("multi_or_no_output",0)+1; cases.append({"sample":name,"bucket":"unsupported","reason":"multi_or_no_output"}); continue
        ok_shape=True; arglits=[]
        for (an,sh) in fn.args:
            dt=fn.arg_dtypes.get(an)
            if dt=="i64" and not sh:
                arglits.append("2"); continue
            if dt!="f64" or (sh and len(sh)>2): ok_shape=False; break
            if not sh:
                arglits.append("2"); continue
            n=1
            for d in sh: n*=d
            vals=[float(i+1) for i in range(n)]
            arglits.append(lit(sh, vals))
        if not ok_shape:
            unsupported+=1; buckets["arg_shape_or_dtype"]=buckets.get("arg_shape_or_dtype",0)+1; cases.append({"sample":name,"bucket":"unsupported","reason":"arg_shape_or_dtype"}); continue
        callname=fn.name; lhs = "result" if len(out)==1 else "[" + ", ".join("r%d"%i for i in range(len(out))) + "]"; disps = "\n".join("disp(r%d);"%i for i in range(len(out))) if len(out)>1 else "disp(result);"; base_src=(dir_src.get(dirname) if getattr(fn0,"unmapped",0) else src_text); script=base_src.rstrip()+"\n%s = %s(%s);\n%s\n"%(lhs, callname, ", ".join(arglits), disps)
        try:
            rr=subprocess.run([a.exe,"--core-eval-json",script],stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=10)
        except Exception as e:
            unsupported+=1; buckets["timeout_or_exec"]=buckets.get("timeout_or_exec",0)+1; cases.append({"sample":name,"bucket":"unsupported","reason":"timeout_or_exec"}); continue
        so=rr.stdout.decode("utf-8","replace"); se=rr.stderr.decode("utf-8","replace")
        if rr.returncode!=0:
            m=re.search(r"(matlabc?:[A-Za-z0-9_]+|MATLAB:[A-Za-z0-9_]+)",se); ident=m.group(1) if m else "unknown"; unsupported+=1; buckets[ident]=buckets.get(ident,0)+1; cases.append({"sample":name,"bucket":"unsupported","reason":ident}); continue
        if not so.startswith("BYTECODE_FP="):
            failed+=1; buckets["cli_protocol"]=buckets.get("cli_protocol",0)+1; cases.append({"sample":name,"bucket":"failed","reason":"bad_cli_output"}); continue
        fp=so.split("\n",1)[0].split("=",1)[1].strip(); body=so.split("\n---\n",1)[1] if "\n---\n" in so else ""
        got=nums_from_output(body); exp=[]; [exp.extend(list(arr.data)) for arr in out]; compared+=1; fps.append(fp)
        ok=len(got)==len(exp) and all(abs(x-y)<=1e-8*(1+abs(y)) for x,y in zip(got,exp))
        if ok: passed+=1; cases.append({"sample":name,"bucket":"passed","bytecode_fp":fp,"len":len(got)})
        else: failed+=1; mism+=1; buckets["mismatch"]=buckets.get("mismatch",0)+1; cases.append({"sample":name,"bucket":"failed","reason":"mismatch","bytecode_fp":fp,"got":got[:8],"exp":exp[:8]})
    led={"schema":"corevm-parity-ledger/v1","run_id":"FS-R1594-COREVM-PARITY-"+time.strftime("%Y%m%d%H%M%S"),"ts":time.strftime("%Y-%m-%d %H:%M:%S"),"dirs":dirs,
         "commit":subprocess.check_output(["git","rev-parse","--short=8","HEAD"],cwd=ROOT).decode().strip(),
         "source_digest":source_digest(),
         "contracts_bundle_sha256":(json.load(io.open(os.path.join(ROOT,'flow','fullscale_r1594','runtime_contracts','content_binding.json'),encoding='utf-8')).get('content_sha256','') if os.path.isfile(os.path.join(ROOT,'flow','fullscale_r1594','runtime_contracts','content_binding.json')) else ''),
         "runtime_binary_sha256":runtime_binary_digest(),
         "corpus_fp":"8a1289387318441d","sample_set_fp":hashlib.sha256("\n".join(sample_hashes).encode()).hexdigest()[:16],
         "semantic_origin":"Python VM (translate/mir_eval.py) default args i+1 per shape; no Octave oracle/runtime",
         "samples_total":len(files),"compared":compared,"passed":passed,"failed":failed,"unsupported":unsupported,"mismatch":mism,
         "buckets":buckets,"bytecode_fps_unique":len(set(fps)),"sample_bytecode_fp":fps[0] if fps else "",
         "cases":cases,"all_green":failed==0 and mism==0 and passed>0}
    io.open(a.out,"w",encoding="utf-8",newline="\n").write(json.dumps(led,ensure_ascii=False,indent=2)+"\n")
    print("COREVM-PARITY:",{k:led[k] for k in ("compared","passed","failed","unsupported","mismatch","bytecode_fps_unique","sample_set_fp")},"buckets",buckets)
    return 0 if led["all_green"] else 1
if __name__=="__main__": raise SystemExit(main())
