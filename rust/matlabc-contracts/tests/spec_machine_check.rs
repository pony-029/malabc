use matlabc_runtime::Runtime;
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
    // our implemented non-error behavior samples
    let mut rt=Runtime::new(); rt.eval_str("c={1,2}; c{end+1}=3; c{4}=4; n=length(c);").unwrap();
    assert_eq!(rt.get_var("n").unwrap().scalar_value().unwrap(),4.0);
    let mut rt=Runtime::new(); let o=rt.eval_str("c={1,2,3}; z=[c{:}]; disp(c);").unwrap();
    assert_eq!(rt.get_var("z").unwrap().values(),&[1.0,2.0,3.0]); assert!(o.output.starts_with("cell(3)"));
    let mut rt=Runtime::new(); rt.eval_str("s=\"ab\"; c='ab'; a=isstring(s); b=ischar(s); d=ischar(c); e=isstring(c);").unwrap();
    assert_eq!(rt.get_var("a").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("b").unwrap().scalar_value().unwrap(),0.0);
    assert_eq!(rt.get_var("d").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("e").unwrap().scalar_value().unwrap(),0.0);
    let mut rt=Runtime::new(); let o=rt.eval_str("s=\"ab\"; disp(s);").unwrap(); assert_eq!(o.output,"ab\n");
    let mut rt=Runtime::new(); rt.eval_str("a=\"ab\"+\"cd\"; e=(a==\"abcd\"); ne=(a~=\"x\"); lt=(\"ab\"<\"b\"); c=class(a); k=class('ab'); d=class(1);").unwrap();
    assert_eq!(rt.get_var("e").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("ne").unwrap().scalar_value().unwrap(),1.0); assert_eq!(rt.get_var("lt").unwrap().scalar_value().unwrap(),1.0);
    let txt=|n:&str| -> String { rt.get_var(n).unwrap().values().iter().map(|&x| char::from_u32(x as u32).unwrap()).collect() };
    assert_eq!(txt("a"),"abcd"); assert_eq!(txt("c"),"string"); assert_eq!(txt("k"),"char"); assert_eq!(txt("d"),"double");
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
    assert_eq!(entries.len(),9);
    let e=entries.iter().find(|x| x["id"]=="U-CORE-CELL").unwrap(); assert_eq!(e["identifier"],"matlabc:UnsupportedSyntax");
    let mut vm=Runtime::new(); let err=vm.eval_core_vm("c={1}; x=c{1};").unwrap_err(); assert_eq!(err.identifier,"matlabc:UnsupportedSyntax");
    let e=entries.iter().find(|x| x["id"]=="U-STR-OP").unwrap(); assert_eq!(e["identifier"],"matlabc:TypeError");
    let err=eval("s=\"ab\"; z=s-1;").unwrap_err(); assert_eq!(err.identifier,"matlabc:TypeError");
}
