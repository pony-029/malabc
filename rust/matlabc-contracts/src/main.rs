use matlabc_contracts::*;
use std::env;
use std::process::exit;

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 { eprintln!("usage: matlabc-contracts <schema-hash|verify-manifest|validate-target|validate-workspace|validate-functions|selftest> [path]"); exit(2); }
    match args[1].as_str() {
        "schema-hash" => println!("{}", schema_hash()),
        "verify-manifest" => {
            if args.len() < 3 { eprintln!("path required"); exit(2); }
            match verify_manifest_file(&args[2]) {
                Ok(m) => println!("MANIFEST-OK {} schema={} hash={} sha={}", m.workspace_id, m.schema_version, &m.schema_hash[..16], serde_json::to_string(&m.payload).map(|s| hex(&sha256(s.as_bytes()))[..16].to_string()).unwrap_or_default()),
                Err(e) => { eprintln!("{}", e); exit(1); }
            }
        }
        "validate-target" => { if args.len()<3 { exit(2); } match load_target(&args[2]) { Ok(x) => println!("TARGET-OK {} sections={}", x.name, x.sections.len()), Err(e) => { eprintln!("{}",e); exit(1); } } }
        "validate-workspace" => { if args.len()<3 { exit(2); } match load_workspace(&args[2]) { Ok(x) => println!("WORKSPACE-OK {} allocs={}", x.id, x.allocations.len()), Err(e) => { eprintln!("{}",e); exit(1); } } }
        "validate-functions" => { if args.len()<3 { exit(2); } match load_functions(&args[2]) { Ok(x) => println!("FUNCTIONS-OK {} funcs={}", x.group, x.functions.len()), Err(e) => { eprintln!("{}",e); exit(1); } } }
        "selftest" => {
            let h = schema_hash(); let h_ok = h == EXPECTED_SCHEMA_HASH;
            let v = hex(&sha256(b"abc")) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad";
            println!("RUST-CONTRACTS-SELFTEST: schema_version={} schema_hash={} hash_match={} sha_ok={}", SCHEMA_VERSION, &h[..16], h_ok, v);
            if !(h_ok && v) { exit(1); }
        }
        other => { eprintln!("unknown command {}", other); exit(2); }
    }
}
