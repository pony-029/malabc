use matlabc_runtime::Runtime;
use matlabc_contracts::{sha256, hex};
use serde_json::Value;
use std::collections::HashSet;
use std::fs;

fn root() -> String { format!("{}/../..", env!("CARGO_MANIFEST_DIR")) }
fn eval(src: &str) -> Result<(), matlabc_runtime::RtError> { let mut rt=Runtime::new(); rt.eval_str(src).map(|_| ()) }

#[test]
fn failure_samples_structure_and_expect_error_behavior() {
    let raw=fs::read_to_string(format!("{}/flow/fullscale_r1594/runtime_contracts/failure_samples.json",root())).unwrap();
    let doc: Value=serde_json::from_str(&raw).unwrap();
    let cases=doc["cases"].as_array().expect("cases array");
    let vers=doc["verifiers"].as_object().expect("verifiers map");
    for (vid,v) in vers {
        let kind=v["kind"].as_str().unwrap_or_else(|| panic!("verifier {} missing kind",vid));
        match kind {
            "cargo_test" => { let m=v["manifest"].as_str().unwrap_or_else(|| panic!("verifier {} missing manifest",vid)); assert!(std::path::Path::new(&format!("{}/{}",root(),m)).is_file(),"verifier {} manifest missing {}",vid,m); }
            "ledger_all_green" => { let p=v["path"].as_str().unwrap_or_else(|| panic!("verifier {} missing path",vid)); let raw2=fs::read_to_string(format!("{}/{}",root(),p)).unwrap_or_else(|e| panic!("verifier {} ledger read: {}",vid,e)); let lj:Value=serde_json::from_str(&raw2).unwrap(); assert_eq!(lj["all_green"],Value::Bool(true),"verifier {} ledger not all_green",vid); }
            other => panic!("verifier {} unknown kind {}",vid,other),
        }
    }
    let mut ids=HashSet::new();
    for c in cases {
        let id=c["id"].as_str().expect("case id");
        assert!(ids.insert(id.to_string()), "duplicate case id {}", id);
        assert!(c["implemented"].is_boolean(), "implemented must be bool: {}", id);
        if let Some(ee)=c.get("expect_error") { assert!(ee.is_string() && !ee.as_str().unwrap().is_empty(), "expect_error must be non-empty string: {}", id); }
    }
    // executable error cases with single identifier expectations
    for (id,src) in [
        ("IDX-03","A=[1 2]; x=A(5);"),
        ("BCAST-02","a=[1 2 3]; b=[1 2]; c=a+b;"),
        ("CELL-04","c={1}; x=c{2};"),
        ("CELL-05","c={1}; x=c+1;"),
        ("STR-02","s=\"ab\"; z=s+1;"),
        ("STR-05","s=\"ab\"; z=s+'cd';"),
    ] {
        let c=cases.iter().find(|x| x["id"]==id).unwrap_or_else(|| panic!("missing case {}",id));
        let want=c["expect_error"].as_str().unwrap();
        let e=eval(src).expect_err("expected error");
        assert_eq!(e.identifier,want,"case {} source {}",id,src);
    }
    let mut checked=0usize; let mut classified=0usize;
    for c in cases {
        let id=c["id"].as_str().unwrap(); let src=c["source"].as_str().unwrap_or("");
        if c["implemented"]==Value::Bool(true) {
            let ck=c["check_kind"].as_str().unwrap_or("");
            assert!(["structured","executable","corevm_executable","runtime_unit","tool_suite","registry_behavior","integration_test"].contains(&ck), "implemented case {} invalid check_kind {:?}",id,ck);
            if ck!="structured" && ck!="executable" && ck!="corevm_executable" {
                assert!(!c["verified_by"].as_str().unwrap_or("").is_empty(),"case {} missing verified_by",id);
                let vid=c["verifier_id"].as_str().unwrap_or_else(|| panic!("case {} missing verifier_id",id));
                assert!(vers.contains_key(vid),"case {} unknown verifier_id {}",id,vid);
            }
        }
        if c["check_kind"]=="structured" {
            let mut rt=Runtime::new(); let out=rt.eval_str(src).unwrap_or_else(|e| panic!("case {} eval failed: {}",id,e));
            if let Some(m)=c["expect_vars"].as_object() {
                for (k,v) in m {
                    let got=rt.get_var(k).unwrap_or_else(|| panic!("case {} missing var {}",id,k));
                    if let Some(arr)=v.as_array() { let want:Vec<f64>=arr.iter().map(|x|x.as_f64().unwrap()).collect(); assert_eq!(got.values(),want.as_slice(),"case {} var {}",id,k); }
                    else { assert_eq!(got.scalar_value().unwrap(),v.as_f64().unwrap(),"case {} var {}",id,k); }
                }
            }
            if let Some(m)=c["expect_vars_min"].as_object() {
                for (k,v) in m {
                    let got=rt.get_var(k).unwrap_or_else(|| panic!("case {} missing var {}",id,k));
                    assert!(got.scalar_value().unwrap()>=v.as_f64().unwrap(),"case {} var {} min",id,k);
                }
            }
            if let Some(m)=c["expect_text_vars"].as_object() {
                for (k,v) in m {
                    let got=rt.get_var(k).unwrap_or_else(|| panic!("case {} missing text var {}",id,k));
                    let txt:String=got.values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect();
                    assert_eq!(&txt,v.as_str().unwrap(),"case {} text var {}",id,k);
                }
            }
            if let Some(x)=c["expect_output"].as_str() { assert_eq!(out.output,x,"case {} output",id); }
            if let Some(x)=c["expect_output_contains"].as_str() { assert!(out.output.contains(x),"case {} output {:?} lacks {}",id,out.output,x); }
            checked+=1;
        } else if c["check_kind"]=="executable" {
            let want=c["expect_error"].as_str().unwrap(); let e=eval(src).expect_err("expected executable error");
            assert_eq!(e.identifier,want,"case {} source {}",id,src); checked+=1;
        } else if c["check_kind"]=="corevm_executable" {
            let want=c["expect_error"].as_str().unwrap(); let mut vm=Runtime::new();
            let e=vm.eval_core_vm(src).err().unwrap_or_else(|| panic!("case {} expected corevm error",id));
            assert_eq!(e.identifier,want,"case {} corevm source {}",id,src);
            if let Some(sub)=c["expect_message_contains"].as_str() { assert!(e.message.contains(sub),"case {} message {} lacks {}",id,e.message,sub); }
            checked+=1;
        } else if c["implemented"]==Value::Bool(true) { classified+=1; }
    }
    assert!(checked>=16,"expected structured/executable samples, checked {}",checked);
    assert!(classified>=10,"expected classified tool/runtime cases, classified {}",classified);
    // our implemented non-error behavior samples not covered by structured fields
    let mut rt=Runtime::new(); rt.eval_str("c={1,2}; c{end+1}=3; c{4}=4; n=length(c);").unwrap();
    assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),4.0);
    let mut rt=Runtime::new(); rt.eval_str("a=\"ab\"+\"cd\"; c=class(a);").unwrap();
    let txt=rt.get_var("c").unwrap().values().iter().map(|&x|char::from_u32(x as u32).unwrap()).collect::<String>(); assert_eq!(txt,"string");
}

#[test]
fn unsupported_registry_structure_and_boundary_behaviors() {
    let raw=fs::read_to_string(format!("{}/flow/fullscale_r1594/runtime_contracts/unsupported.registry.json",root())).unwrap();
    let doc: Value=serde_json::from_str(&raw).unwrap();
    let entries=doc["entries"].as_array().expect("entries array");
    let mut ids=HashSet::new();
    for e in entries {
        let id=e["id"].as_str().expect("entry id");
        assert!(ids.insert(id.to_string()), "duplicate registry id {}", id);
        for k in ["id","kind","identifier","source_pattern","reason","owner","re_eval_date"] { assert!(e[k].is_string() && !e[k].as_str().unwrap().is_empty(), "registry {} missing {}", id, k); }
    }
    assert_eq!(entries.len(),18);
    let e=entries.iter().find(|x| x["id"]=="U-CORE-CELL").unwrap(); assert_eq!(e["identifier"],"matlabc:UnsupportedSyntax");
    let mut vm=Runtime::new(); let err=vm.eval_core_vm("c={1}; x=c{1};").unwrap_err(); assert_eq!(err.identifier,"matlabc:UnsupportedSyntax");
    let e=entries.iter().find(|x| x["id"]=="U-STR-OP").unwrap(); assert_eq!(e["identifier"],"matlabc:TypeError");
    let err=eval("s=\"ab\"; z=s-1;").unwrap_err(); assert_eq!(err.identifier,"matlabc:TypeError");
    let e=entries.iter().find(|x| x["id"]=="U-CORE-STRCELL").unwrap(); assert_eq!(e["identifier"],"matlabc:UnsupportedSyntax");
    let err=vm.eval_core_vm("p=strsplit(\"a\",\",\");").unwrap_err(); assert_eq!(err.identifier,"matlabc:UnsupportedSyntax");
    let e=entries.iter().find(|x| x["id"]=="U-NESTED-CELL").unwrap(); assert_eq!(e["identifier"],"matlabc:UnsupportedSyntax");
    assert!(eval("c={{1},2};").is_ok());
    let mut nrt=Runtime::new(); nrt.eval_str("c={{1},2}; x=c{1}; kx=iscell(x);").unwrap(); assert_eq!(nrt.get_var("kx").unwrap().scalar_value().unwrap(),1.0);
    assert!(eval("c={{1},2}; c(1)={9};").is_ok());
    assert_eq!(eval("c={{1},2}; c(1,2)={9};").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
    assert!(eval("c={}; c{1}={\"a\"};").is_ok());
    assert_eq!(vm.eval_core_vm("x=strjoin({\"a\",\"b\"},\"-\");").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
    let e=entries.iter().find(|x| x["id"]=="U-CELL-PAREN-ASSIGN").unwrap(); assert_eq!(e["identifier"],"matlabc:TypeError");
    assert_eq!(eval("c={1,2}; c(1)=9;").unwrap_err().identifier,"matlabc:TypeError");
    assert_eq!(vm.eval_core_vm("x=cellstr(\"ab\");").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
    let e=entries.iter().find(|x| x["id"]=="U-CELLFUN").unwrap(); assert_eq!(e["identifier"],"matlabc:UnsupportedSyntax");
    assert!(eval("x=cellfun('length',{1,2});").is_ok());
    assert_eq!(eval("x=cellfun('strjoin',{1,2});").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
    let e=entries.iter().find(|x| x["id"]=="U-STRUCT").unwrap(); assert_eq!(e["identifier"],"matlabc:UnsupportedSyntax");
    assert!(eval("s=struct('a',1); y=s.a;").is_ok());
    assert_eq!(eval("s=struct('a',{1,2});").unwrap_err().identifier,"matlabc:UnsupportedSyntax");
    let e=entries.iter().find(|x| x["id"]=="U-CORE-STRARRAY").unwrap(); assert_eq!(e["identifier"],"matlabc:UnsupportedSyntax");
    let cv_err=vm.eval_core_vm("x=string(['ab';'cd']);").unwrap_err(); assert_eq!(cv_err.identifier,"matlabc:UnsupportedSyntax"); assert!(cv_err.message.contains("core vm"),"corevm string array should fail at compile guard: {}",cv_err.message);
    let e=entries.iter().find(|x| x["id"]=="U-STR-ARRAY").unwrap(); assert_eq!(e["identifier"],"matlabc:TypeError");
    assert_eq!(eval("s=string(['ab';'cd']); x=s*2;").unwrap_err().identifier,"matlabc:TypeError");
    for src in ["p=strsplit(\"a\",\",\");","x=strjoin({\"a\"},\"-\");","x=cellstr(\"ab\");","x=string(['ab';'cd']);","c={1};","c={1}; x=c{1};"] {
        let e=vm.eval_core_vm(src).unwrap_err();
        assert_eq!(e.identifier,"matlabc:UnsupportedSyntax","{}",src);
        assert!(e.message.contains("core"),"{} message {} should mention core vm boundary",src,e.message);
    }
    let e=entries.iter().find(|x| x["id"]=="U-STR-JOIN-INPUT").unwrap(); assert_eq!(e["identifier"],"matlabc:TypeError");
    assert_eq!(eval("c={1,2}; x=strjoin(c,\",\");").unwrap_err().identifier,"matlabc:TypeError");
    let e=entries.iter().find(|x| x["id"]=="U-STR-SPLIT-ARGS").unwrap(); assert_eq!(e["identifier"],"matlabc:TypeError");
    assert_eq!(eval("x=strsplit(\"ab\",\"\");").unwrap_err().identifier,"matlabc:TypeError");
}

fn assert_content_sha(doc:&Value,label:&str) {
    let claimed=doc["content_sha256"].as_str().unwrap_or_else(|| panic!("{} missing content_sha256",label));
    let mut obj=doc.as_object().unwrap().clone(); obj.remove("content_sha256");
    let canon=serde_json::to_string(&Value::Object(obj)).unwrap();
    assert_eq!(hex(&sha256(canon.as_bytes())),claimed,"{} content_sha256 mismatch",label);
}
#[test]
fn value_boundary_table_consistent() {
    let raw=fs::read_to_string(format!("{}/flow/fullscale_r1594/runtime_contracts/value_boundary.json",root())).unwrap();
    let doc: Value=serde_json::from_str(&raw).unwrap();
    assert_content_sha(&doc,"value_boundary");
    assert_eq!(doc["schema"],"runtime-value-boundary/v1");
    let entries=doc["entries"].as_array().expect("boundary entries");
    assert!(entries.len()>=10,"boundary table too small");
    let fsraw=fs::read_to_string(format!("{}/flow/fullscale_r1594/runtime_contracts/failure_samples.json",root())).unwrap();
    let fsdoc: Value=serde_json::from_str(&fsraw).unwrap();
    assert_content_sha(&fsdoc,"failure_samples");
    let cases: std::collections::HashMap<String,&Value>=fsdoc["cases"].as_array().unwrap().iter().map(|c|(c["id"].as_str().unwrap().to_string(),c)).collect();
    let regraw=fs::read_to_string(format!("{}/flow/fullscale_r1594/runtime_contracts/unsupported.registry.json",root())).unwrap();
    let regdoc: Value=serde_json::from_str(&regraw).unwrap();
    assert_content_sha(&regdoc,"unsupported_registry");
    let braw=fs::read_to_string(format!("{}/flow/fullscale_r1594/runtime_contracts/content_binding.json",root())).unwrap();
    let bdoc: Value=serde_json::from_str(&braw).unwrap();
    assert_content_sha(&bdoc,"content_binding");
    assert_eq!(bdoc["schema"],"runtime-contracts-bundle/v1");
    for (k,doc) in [("failure_samples.json",&fsdoc),("value_boundary.json",&doc),("unsupported.registry.json",&regdoc)] {
        assert_eq!(bdoc["files"][k],doc["content_sha256"],"bundle hash mismatch for {}",k);
    }
    let regs: std::collections::HashMap<String,&Value>=regdoc["entries"].as_array().unwrap().iter().map(|e|(e["id"].as_str().unwrap().to_string(),e)).collect();
    let mut seen=HashSet::new();
    for e in entries {
        let id=e["id"].as_str().expect("id"); assert!(seen.insert(id.to_string()),"duplicate boundary id {}",id);
        for k in ["id","status","source_path","note"] { assert!(!e[k].as_str().unwrap_or("").is_empty(),"boundary {} missing {}",id,k); }
        let status=e["status"].as_str().unwrap();
        assert!(["value_migrated","guarded_unsupported","md_core","implementation_detail"].contains(&status),"boundary {} bad status {}",id,status);
        let ev=e["evidence_samples"].as_array().expect("evidence_samples"); assert!(!ev.is_empty(),"boundary {} no evidence",id);
        for sid in ev {
            let s=sid.as_str().unwrap(); assert!(cases.contains_key(s),"boundary {} references missing sample {}",id,s);
        }
        if status=="guarded_unsupported" {
            let rid=e["registry_id"].as_str().expect("guarded boundary needs registry_id");
            let re=regs.get(rid).unwrap_or_else(|| panic!("boundary {} unknown registry {}",id,rid));
            let ident=re["identifier"].as_str().unwrap();
            assert!(ev.iter().any(|sid| cases[sid.as_str().unwrap()]["expect_error"]==ident),"boundary {} has no evidence sample expecting {}",id,ident);
        }
    }
    assert!(entries.iter().any(|e| e["status"]=="value_migrated"));
    assert!(entries.iter().any(|e| e["status"]=="guarded_unsupported"));
    assert!(entries.iter().any(|e| e["status"]=="md_core"));
    let count=entries.iter().filter(|e|e["status"]=="value_migrated").count();
    let gcount=entries.iter().filter(|e|e["status"]=="guarded_unsupported").count();
    let mcount=entries.iter().filter(|e|e["status"]=="md_core").count();
    let icount=entries.iter().filter(|e|e["status"]=="implementation_detail").count();
    assert!(icount>=1,"expected implementation_detail storage entry");
    let sum=doc["summary"].as_object().expect("summary object");
    assert_eq!(sum["entries"].as_u64().unwrap() as usize,entries.len());
    assert_eq!(sum["value_migrated"].as_u64().unwrap() as usize,count);
    assert_eq!(sum["guarded_unsupported"].as_u64().unwrap() as usize,gcount);
    assert_eq!(sum["md_core"].as_u64().unwrap() as usize,mcount);
    assert_eq!(sum["implementation_detail"].as_u64().unwrap() as usize,icount);
    let guarded_ids: HashSet<&str>=entries.iter().filter(|e|e["status"]=="guarded_unsupported").map(|e|e["registry_id"].as_str().unwrap()).collect();
    let allow=doc["registry_allowlist"].as_object().expect("registry_allowlist");
    for (rid,item) in allow {
        let obj=item.as_object().unwrap_or_else(|| panic!("allowlist {} must be object",rid));
        let reason=obj.get("reason").and_then(|x|x.as_str()).unwrap_or("");
        assert!(!reason.is_empty(),"allowlist {} empty reason",rid);
        assert!(regs.contains_key(rid),"allowlist {} not in registry",rid);
        assert!(!guarded_ids.contains(rid.as_str()),"{} both guarded and allowlisted",rid);
        let ev=obj.get("evidence").and_then(|x|x.as_object()).unwrap_or_else(|| panic!("allowlist {} missing evidence",rid));
        let mut has=false;
        if let Some(samples)=ev.get("samples").and_then(|x|x.as_array()) {
            assert!(!samples.is_empty(),"allowlist {} empty samples evidence",rid);
            has=true;
            for sid in samples { let s=sid.as_str().unwrap(); assert!(cases.contains_key(s),"allowlist {} missing evidence sample {}",rid,s); }
        }
        if let Some(ledger)=ev.get("ledger").and_then(|x|x.as_str()) {
            has=true; let lp=format!("{}/{}",root(),ledger); assert!(std::path::Path::new(&lp).is_file(),"allowlist {} missing ledger {}",rid,ledger);
            let lraw=fs::read_to_string(&lp).unwrap(); let lj:Value=serde_json::from_str(&lraw).unwrap();
            let lc=ev.get("ledger_checks").and_then(|x|x.as_object()).unwrap_or_else(|| panic!("allowlist {} ledger evidence needs ledger_checks",rid));
            assert_eq!(lc["all_green"],Value::Bool(true),"allowlist {} ledger_checks.all_green required",rid);
            assert_eq!(lc["match_current_digests"],Value::Bool(true),"allowlist {} ledger_checks.match_current_digests required",rid);
            assert_eq!(lj["all_green"],Value::Bool(true),"allowlist {} ledger not all_green",rid);
            let pmin=lc["passed_min"].as_u64().expect("passed_min");
            assert!(lj["passed"].as_u64().unwrap()>=pmin,"allowlist {} ledger passed below threshold",rid);
            let umax=lc["unsupported_max"].as_u64().expect("unsupported_max");
            assert!(lj["unsupported"].as_u64().unwrap()<=umax,"allowlist {} ledger unsupported above threshold",rid);
            let cmin=lc["compared_min"].as_u64().expect("compared_min");
            assert!(lj["compared"].as_u64().unwrap()>=cmin,"allowlist {} ledger compared below threshold",rid);
            let fmax=lc["failed_max"].as_u64().expect("failed_max");
            assert!(lj["failed"].as_u64().unwrap()<=fmax,"allowlist {} ledger failed above threshold",rid);
            let mmax=lc["mismatch_max"].as_u64().expect("mismatch_max");
            assert!(lj["mismatch"].as_u64().unwrap()<=mmax,"allowlist {} ledger mismatch above threshold",rid);
            let cf=lc["canonical_fields"].as_array().expect("canonical_fields");
            let mut map=serde_json::Map::new();
            for k in cf { let ks=k.as_str().expect("field name"); assert!(lj.get(ks).is_some(),"allowlist {} ledger missing canonical field {}",rid,ks); map.insert(ks.to_string(), lj[ks].clone()); }
            let cj=serde_json::to_string(&Value::Object(map)).unwrap();
            assert_eq!(hex(&sha256(cj.as_bytes())),lc["canonical_digest"].as_str().expect("canonical_digest"),"allowlist {} canonical ledger digest mismatch",rid);
        }
        if let Some(cycle)=ev.get("registry_cycle").and_then(|x|x.as_str()) {
            has=true; let re=regs.get(rid).unwrap();
            assert!(re["owner"].as_str().unwrap_or("").contains(cycle),"allowlist {} registry owner mismatch cycle {}",rid,cycle);
            assert!(!re["re_eval_date"].as_str().unwrap_or("").is_empty(),"allowlist {} registry missing re_eval_date",rid);
        }
        assert!(has,"allowlist {} has no verifiable evidence",rid);
    }
    for rid in regs.keys() {
        assert!(guarded_ids.contains(rid.as_str()) || allow.contains_key(rid),"registry {} neither guarded nor allowlisted",rid);
    }
    assert_eq!(sum["registry_total"].as_u64().unwrap() as usize,regs.len());
    assert_eq!(sum["registry_guarded"].as_u64().unwrap() as usize,guarded_ids.len());
    assert_eq!(sum["registry_allowlisted"].as_u64().unwrap() as usize,allow.len());
    assert_eq!(regs.len(),guarded_ids.len()+allow.len());
    let des=doc["string_array_design"].as_object().expect("string_array_design");
    for k in ["status","registry_id","sample_id","rationale","candidate_variant"] { assert!(!des[k].as_str().unwrap_or("").is_empty(),"string_array_design missing {}",k); }
    assert!(["implemented_minimal_rows","designed_not_implemented"].contains(&des["status"].as_str().unwrap()));
    assert!(regs.contains_key(des["registry_id"].as_str().unwrap()),"string_array_design unknown registry");
    assert!(cases.contains_key(des["sample_id"].as_str().unwrap()),"string_array_design missing sample");
    let nd=doc["nested_cell_design"].as_object().expect("nested_cell_design");
    for k in ["status","registry_id","rationale","candidate_variant","staged_plan"] { assert!(!nd[k].as_str().unwrap_or("").is_empty(),"nested_cell_design missing {}",k); }
    assert!(["designed_not_implemented","stage1_value_tree_implemented","stage2_nested_literal_eval_implemented","stage3_nested_assignment_env_implemented","stage3b_nested_read_disp_implemented","stage3c_nested_mutation_implemented","stage4_canonical_tree_adapter_implemented","stage4_env_celltree_unified_implemented","stage5_cell_literal_celltree_implemented"].contains(&nd["status"].as_str().unwrap()));
    if nd["status"]=="stage1_value_tree_implemented" || nd["status"]=="stage2_nested_literal_eval_implemented" {
        for k in ["stage1_type","stage1_evidence","stage1_scope"] { assert!(!nd[k].as_str().unwrap_or("").is_empty(),"nested_cell_design stage1 missing {}",k); }
    }
    if nd["status"]=="stage2_nested_literal_eval_implemented" || nd["status"]=="stage3_nested_assignment_env_implemented" {
        for k in ["stage2_type","stage2_evidence","stage2_scope"] { assert!(!nd[k].as_str().unwrap_or("").is_empty(),"nested_cell_design stage2 missing {}",k); }
    }
    if nd["status"]=="stage3_nested_assignment_env_implemented" || nd["status"]=="stage3b_nested_read_disp_implemented" {
        for k in ["stage3_type","stage3_evidence","stage3_scope"] { assert!(!nd[k].as_str().unwrap_or("").is_empty(),"nested_cell_design stage3 missing {}",k); }
    }
    if nd["status"]=="stage3b_nested_read_disp_implemented" || nd["status"]=="stage3c_nested_mutation_implemented" {
        for k in ["stage3b_type","stage3b_evidence","stage3b_scope"] { assert!(!nd[k].as_str().unwrap_or("").is_empty(),"nested_cell_design stage3b missing {}",k); }
    }
    if nd["status"]=="stage3c_nested_mutation_implemented" || nd["status"]=="stage4_canonical_tree_adapter_implemented" {
        for k in ["stage3c_type","stage3c_evidence","stage3c_scope"] { assert!(!nd[k].as_str().unwrap_or("").is_empty(),"nested_cell_design stage3c missing {}",k); }
    }
    if nd["status"]=="stage4_canonical_tree_adapter_implemented" || nd["status"]=="stage4_env_celltree_unified_implemented" {
        for k in ["stage4_type","stage4_evidence","stage4_scope"] { assert!(!nd[k].as_str().unwrap_or("").is_empty(),"nested_cell_design stage4 missing {}",k); }
    }
    if nd["status"]=="stage4_env_celltree_unified_implemented" || nd["status"]=="stage5_cell_literal_celltree_implemented" {
        for k in ["stage4_unify_type","stage4_unify_evidence","stage4_unify_scope"] { assert!(!nd[k].as_str().unwrap_or("").is_empty(),"nested_cell_design stage4 unify missing {}",k); }
    }
    if nd["status"]=="stage5_cell_literal_celltree_implemented" {
        for k in ["stage5_type","stage5_evidence","stage5_scope"] { assert!(!nd[k].as_str().unwrap_or("").is_empty(),"nested_cell_design stage5 missing {}",k); }
    }
    assert!(regs.contains_key(nd["registry_id"].as_str().unwrap()),"nested_cell_design unknown registry");
    let ns=nd["sample_ids"].as_array().expect("nested_cell_design sample_ids"); assert!(!ns.is_empty());
    for sid in ns { assert!(cases.contains_key(sid.as_str().unwrap()),"nested_cell_design missing sample {}",sid); }
}
