# -*- coding: utf-8 -*-
# MATLAB(MIR) -> Rust Cargo project generator MVP (S2).
import argparse, hashlib, io, json, math, os, sys, time

def _prod(vals):
    n = 1
    for v in vals:
        n *= v
    return n
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT)
GEN_VERSION = "rustgen-mvp/0.2"
CMP = {"eq":"==","ne":"!=","lt":"<","le":"<=","gt":">","ge":">="}
UNARY = {"OP-ABS":"abs","OP-SQRT":"sqrt","OP-EXP":"exp","OP-LOG":"log","OP-SIN":"sin","OP-COS":"cos","OP-FLOOR":"floor","OP-CEIL":"ceil","OP-ROUND":"round"}
BIN = {"OP-ADD":"add","OP-SUB":"sub","OP-MUL":"mul","OP-DIV":"div","OP-POW":"pow","OP-GT":"gt","OP-GE":"ge","OP-LT":"lt","OP-LE":"le","OP-EQ":"eq","OP-NE":"ne","OP-AND":"and","OP-OR":"or","OP-HCAT":"hcat","OP-VCAT":"vcat","OP-MATMUL":"matmul"}
ZERO_OK = {"OP-SUM":"sum_auto","OP-MEAN":"mean_auto","OP-MAX":"max_auto","OP-MIN":"min_auto","OP-ANY":"any_all","OP-ALL":"all_all","OP-ISEMPTY":"is_empty_scalar","OP-ISVECTOR":"is_vector_scalar","OP-NUMEL":"numel_scalar","OP-LENGTH":"length_scalar","OP-FLATTEN":"flatten"}
ZERO_ERR = {"OP-SUM2":"sum_dim2","OP-TRANSPOSE":"transpose","OP-DIFF":"diff"}
def isnum(t):
    try: float(t); return True
    except Exception: return False
def rnum(t):
    x=float(t)
    return ("%d.0"%int(x)) if x==int(x) and abs(x)<1e15 else repr(x)
def shape(txt):
    if not txt or not txt.strip(): return None
    try: return [int(x) for x in txt.strip().split(",")]
    except Exception: return None
def sarr(sh): return "&[%s]" % ", ".join(str(x) for x in sh)
def col_major(vals, sh):
    if not sh or len(sh) <= 1: return list(vals)
    if len(sh) == 2:
        r, c = sh
        return [vals[rr * c + cc] for cc in range(c) for rr in range(r)]
    return list(vals)
def gen_function(name, lines, fp):
    args, rets, body = [], [], []
    for raw in lines:
        ln = raw.strip()
        if not ln or ln.startswith("#") or ln.startswith("version ") or ln.startswith("func:"): continue
        if ln.startswith("arg:"):
            p=ln.split(":"); args.append((p[1],p[2],shape(p[3] if len(p)>3 else "")))
        elif ln.startswith("ret:"):
            p=ln.split(":"); rets.append((p[1],p[2],shape(p[3] if len(p)>3 else "")))
        else: body.append(ln)
    if len(rets)!=1: raise ValueError("multi-output tuple 暂未进入 MVP（显式跳过）")
    if any(dt!="f64" for _,dt,_ in args): raise ValueError("非 f64 实参暂未进入 MVP（显式跳过）")
    declared=set(n for n,_,_ in args); i64s=set(); out=[]; ind=1
    def pad(): return "    "*ind
    def decl_arr(n,expr):
        if n in declared: out.append("%s%s = %s;"%(pad(),n,expr))
        else: out.append("%slet mut %s = %s;"%(pad(),n,expr)); declared.add(n)
    def decl_i64(n):
        if n not in declared: out.append("%slet mut %s: i64 = 0;"%(pad(),n)); declared.add(n)
        i64s.add(n)
    def recv(t):
        if isnum(t): return "MdArray::scalar(%s)"%rnum(t)
        return t
    def opnd(t):
        if t in i64s: return t
        if isnum(t): return "MdArray::scalar(%s)"%rnum(t)
        return "&"+t
    for rn0, _, _ in rets:
        if rn0 not in declared:
            out.append("    let mut %s = MdArray::scalar(0.0);" % rn0); declared.add(rn0)
    for ln in body:
        if ln.startswith("var:"):
            p=ln.split(":")
            if len(p)>2 and p[2]=="i64": decl_i64(p[1])
            continue
        if ln.startswith("const:"):
            p=ln.split(":",2); n,v=p[1],p[2]
            if n in i64s: out.append("%s%s = %s as i64;"%(pad(),n,rnum(v) if isnum(v) else v))
            elif isnum(v): decl_arr(n,"MdArray::scalar(%s)"%rnum(v))
            else: decl_arr(n,"MdArray::from_vec(&[0], vec![])?")
            continue
        if ln.startswith("fill:"):
            p=ln.split(":"); n=p[1]; dims=[x for x in p[2].split(",") if x]; val=rnum(p[3]) if isnum(p[3]) else "0.0"
            decl_arr(n,"MdArray::filled(&[%s], %s)"%(", ".join(dims),val)); continue
        if ln.startswith("setb:"):
            p=ln.split(":")
            if len(p)!=5: raise ValueError("bad setb")
            _,lhs,op,a,b=p; decl_i64(lhs)
            out.append("%s%s = %s %s %s;"%(pad(),lhs,a,{"add":"+","sub":"-","mul":"*","div":"/"}.get(op,"+"),b)); continue
        if ln.startswith("set:"):
            p=ln.split(":"); lhs,rhs=p[1],p[2]
            if lhs in i64s: out.append("%s%s = %s;"%(pad(),lhs,rhs)); continue
            decl_arr(lhs,"%s.clone()"%("MdArray::scalar(%s)"%rnum(rhs) if isnum(rhs) else rhs)); continue
        if ln.startswith("op:"):
            p=ln.split(":"); oid,dst,a=p[1],p[2],p[3:]
            if oid in BIN and len(a)>=2: expr="%s.%s(%s)?"%(recv(a[0]),BIN[oid],opnd(a[1]))
            elif oid in UNARY and len(a)>=1: expr="%s.%s()?"%(recv(a[0]),UNARY[oid])
            elif oid in ZERO_OK and len(a)>=1: expr="%s.%s()"%(recv(a[0]),ZERO_OK[oid])
            elif oid in ZERO_ERR and len(a)>=1: expr="%s.%s()?"%(recv(a[0]),ZERO_ERR[oid])
            elif oid=="OP-SIZE" and len(a)>=2: expr="%s.size_dim(%s as usize)?"%(recv(a[0]),a[1])
            elif oid in ("OP-COPY","OP-SCALAR") and len(a)>=1: expr="%s.clone()"%recv(a[0])
            elif oid=="OP-INDEX" and len(a)>=2:
                expr=("%s.get_linear_i64(%s)?"%(recv(a[0]),a[1])) if a[1] in i64s else ("%s.get_linear1(%s)?"%(recv(a[0]),a[1]))
            elif oid=="OP-IDX2" and len(a)>=3: expr="%s.get1(&[%s, %s])?"%(recv(a[0]),a[1],a[2])
            elif oid=="OP-SLICE" and len(a)>=3: expr="%s.slice_linear(%s, %s)?"%(recv(a[0]),a[1],a[2])
            elif oid=="OP-RANGE" and len(a)>=2: expr="MdArray::range(%s, %s)?"%(rnum(a[0]) if isnum(a[0]) else a[0],rnum(a[1]) if isnum(a[1]) else a[1])
            else: raise ValueError("unsupported op %s"%oid)
            decl_arr(dst,expr); continue
        if ln.startswith("if:"):
            p=ln.split(":"); v,c,r=p[1],p[2],p[3]
            cond=("%s %s %s"%(v,CMP[c],r)) if v in i64s else ("%s.scalar_value()? %s %s"%(v,CMP[c],rnum(r) if isnum(r) else r))
            out.append("%sif %s {"%(pad(),cond)); ind+=1; continue
        if ln=="else": ind-=1; out.append("%s} else {"%pad()); ind+=1; continue
        if ln.startswith("for:"):
            p=ln.split(":"); v,lo,hi=p[1],p[2],p[3]; decl_i64(v)
            out.append("%sfor %s in %s..=%s {"%(pad(),v,lo,hi)); ind+=1; continue
        if ln.startswith("while:"):
            p=ln.split(":"); v,c,r=p[1],p[2],p[3]
            cond=("%s %s %s"%(v,CMP[c],r)) if v in i64s else ("%s.scalar_value()? %s %s"%(v,CMP[c],rnum(r) if isnum(r) else r))
            out.append("%swhile %s {"%(pad(),cond)); ind+=1; continue
        if ln=="end":
            if ind>1: ind-=1; out.append("%s}"%pad())
            continue
        if ln=="break": out.append("%sbreak;"%pad()); continue
        if ln=="continue": out.append("%scontinue;"%pad()); continue
        if ln=="return": raise ValueError("early return 暂未进入 MVP")
        if ln.startswith("unmapped:"): raise ValueError("MIR unmapped: %s"%ln[:60])
        if ln.startswith("#") or ln.startswith("call"): continue
        raise ValueError("unsupported MIR line %s"%ln[:60])
    if ind!=1: raise ValueError("unbalanced blocks")
    rn,_,rshape=rets[0]
    lines_out=["// generated from MIR; corpus_fp=%s; source=%s"%(fp,name), "use matlabc_rt::{MdArray, MResult};", "",
               "pub fn %s(%s) -> MResult<MdArray> {"%(name,", ".join("%s: MdArray"%n for n,_,_ in args))]
    for n,_,sh in args:
        if sh: lines_out.append("    %s.assert_shape(%s)?;"%(n,sarr(sh)))
    lines_out+=out
    if rn not in declared: raise ValueError("return var %s not produced"%rn)
    if rshape: lines_out.append("    %s.assert_shape(%s)?;"%(rn,sarr(rshape)))
    lines_out.append("    Ok(%s)"%rn); lines_out.append("}")
    return "\n".join(lines_out)+"\n", {"args":args,"rets":rets}
def generate(mir_text,out_dir,runtime_path,corpus_fp="",source_name="",source_sha=""):
    funcs={}; cur=None; order=[]
    for ln in mir_text.splitlines():
        if ln.startswith("func:"): cur=ln[5:].strip(); order.append(cur); funcs[cur]=[ln]
        elif cur is not None: funcs[cur].append(ln)
    os.makedirs(os.path.join(out_dir,"src","matlab"),exist_ok=True); os.makedirs(os.path.join(out_dir,"tests"),exist_ok=True)
    supported=[]; skipped=[]; tests=[]; modlines=[]; main_calls=[]; fmeta=[]
    try:
        from translate import mir_eval as E
        funcs_vm=E.parse(mir_text); by_nm={f.name:f for f in funcs_vm}; vmout=E.run_all(funcs_vm,shapeless=E.Arr([1.0,2.0,3.0,4.0],[4]))
    except Exception: by_nm={}; vmout={}
    for name in order:
        try: src,meta=gen_function(name,funcs[name],corpus_fp)
        except Exception as e: skipped.append({"function":name,"reason":str(e)[:180]}); continue
        io.open(os.path.join(out_dir,"src","matlab",name+".rs"),"w",encoding="utf-8",newline="\n").write(src)
        modlines.append("pub mod %s;"%name); supported.append(name)
        fv=by_nm.get(name); out=vmout.get(name)
        parts=[]
        for _,_,sh in meta["args"]:
            raw=[float(i+1) for i in range(_prod(sh) if sh else 1)]
            lits=[rnum(v) for v in col_major(raw, sh)]
            parts.append("MdArray::from_vec(%s, vec![%s])?"%(sarr(sh) if sh else "&[1]",", ".join(lits)))
        if parts:
            main_calls.append('    { let out = matlabc_generated::matlab::%s::%s(%s)?; println!("%s: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }' % (name,name,", ".join(parts),name))
        else:
            main_calls.append('    { let out = matlabc_generated::matlab::%s::%s()?; println!("%s: {}", out.values().iter().map(|x| format!("{}", x)).collect::<Vec<_>>().join(" ")); }' % (name,name,name))
        fmeta.append({"name":name,"args":[{"name":an,"shape":ash} for an,_,ash in meta["args"]],"rets":[{"name":rn,"shape":rsh} for rn,_,rsh in meta["rets"]]})
        if fv is not None and out:
            vals=[x for arr in out for x in arr.data]
            # VM Arr stores row-major flat; runtime is column-major: compare by coordinates
            _osh = meta["rets"][0][2] or ([len(vals)] if len(out)==1 and len(out[0].shape)<=1 else out[0].shape)
            exp=", ".join(rnum(v) for v in col_major(vals, _osh))
            tests.append('''#[test]
fn truth_%s() -> MResult<()> {
    let out = matlabc_generated::matlab::%s::%s(%s)?;
    let exp: Vec<f64> = vec![%s];
    assert_eq!(out.values().len(), exp.len(), "corpus_fp=%s len");
    for (i, (a, b)) in out.values().iter().zip(exp.iter()).enumerate() {
        assert!((a - b).abs() <= 1e-9 * (1.0 + b.abs()), "corpus_fp=%s idx {}: {} != {}", i, a, b);
    }
    Ok(())
}
''' % (name,name,name,", ".join(parts),exp,corpus_fp,corpus_fp))
    io.open(os.path.join(out_dir,"src","matlab","mod.rs"),"w",encoding="utf-8",newline="\n").write("\n".join(modlines)+"\n")
    io.open(os.path.join(out_dir,"src","lib.rs"),"w",encoding="utf-8",newline="\n").write("pub mod matlab;\n")
    cargo='[package]\nname = "matlabc_generated"\nversion = "0.1.0"\nedition = "2021"\n\n[dependencies]\nmatlabc-rt = { path = %s }\n'%json.dumps(os.path.abspath(runtime_path).replace("\\","/"))
    io.open(os.path.join(out_dir,"Cargo.toml"),"w",encoding="utf-8",newline="\n").write(cargo)
    io.open(os.path.join(out_dir,"tests","truth.rs"),"w",encoding="utf-8",newline="\n").write("use matlabc_rt::{MdArray, MResult};\n\n"+"\n".join(tests))
    main_rs="use matlabc_rt::{MdArray, MResult};\n\nfn main() -> MResult<()> {\n"+"\n".join(main_calls)+"\n    Ok(())\n}\n"
    io.open(os.path.join(out_dir,"src","main.rs"),"w",encoding="utf-8",newline="\n").write(main_rs)
    man={"schema":"matlabc-rust-project/v1","generator":GEN_VERSION,"runtime":"matlabc-rt 0.1.0","runtime_path":os.path.abspath(runtime_path),"corpus_fp":corpus_fp,"source":source_name,"source_sha256":source_sha,"supported":supported,"skipped":skipped,"supported_count":len(supported),"skipped_count":len(skipped),"function_meta":fmeta,"policy":{"error_model":"Result<MatlabError>","indexing":"1-based + end","layout":"column-major","cow":"Arc::make_mut","strict":True},"generated_at":time.strftime("%Y-%m-%d %H:%M:%S")}
    io.open(os.path.join(out_dir,"matlabc-manifest.json"),"w",encoding="utf-8",newline="\n").write(json.dumps(man,ensure_ascii=False,indent=2)+"\n")
    return man
def main(argv=None):
    ap=argparse.ArgumentParser(); ap.add_argument("mir"); ap.add_argument("--out",required=True); ap.add_argument("--runtime-path",default=os.path.join(ROOT,"rust","matlabc-rt")); ap.add_argument("--corpus-fp",default="")
    a=ap.parse_args(argv); txt=io.open(a.mir,encoding="utf-8",errors="replace").read()
    man=generate(txt,a.out,a.runtime_path,a.corpus_fp,os.path.basename(a.mir),hashlib.sha256(txt.encode()).hexdigest())
    print("rustgen: supported %d skipped %d -> %s"%(man["supported_count"],man["skipped_count"],a.out))
    for s in man["skipped"]: print("  skipped",s["function"],":",s["reason"])
    return 0 if man["supported_count"]>0 else 1
if __name__=="__main__": raise SystemExit(main())
