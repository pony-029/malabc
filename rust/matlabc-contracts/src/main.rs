use matlabc_contracts::*;
use std::env;
use std::process::exit;

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 { eprintln!("usage: matlabc-contracts <schema-hash|verify-manifest|roundtrip-manifest|encode-manifest|validate-target|validate-workspace|validate-functions|selftest> [path] [out]"); exit(2); }
    match args[1].as_str() {
        "schema-hash" => println!("{}", schema_hash()),
        "verify-manifest" => {
            if args.len() < 3 { eprintln!("path required"); exit(2); }
            match verify_manifest_file(&args[2]) {
                Ok(m) => println!("MANIFEST-OK {} schema={} hash={} sha={}", m.workspace_id, m.schema_version, &m.schema_hash[..16], serde_json::to_string(&m.payload).map(|s| hex(&sha256(s.as_bytes()))[..16].to_string()).unwrap_or_default()),
                Err(e) => { eprintln!("{}", e); exit(1); }
            }
        }
        "roundtrip-manifest" => {
            if args.len() < 3 { eprintln!("path required"); exit(2); }
            match roundtrip_manifest_file(&args[2]) {
                Ok((m, n)) => println!("MANIFEST-ROUNDTRIP-OK {} bytes={}", m.workspace_id, n),
                Err(e) => { eprintln!("{}", e); exit(1); }
            }
        }
        "encode-manifest" => {
            if args.len() < 4 { eprintln!("usage: encode-manifest <decoded-source.mcbc> <out.mcbc>"); exit(2); }
            match std::fs::read(&args[2]).map_err(|e| e.to_string()).and_then(|b| decode_manifest(&b)).and_then(|m| encode_manifest(&m).map(|out| (m, out))) {
                Ok((m, out)) => { if let Err(e) = std::fs::write(&args[3], &out) { eprintln!("{}", e); exit(1); } println!("MANIFEST-ENCODED {} bytes={} sha={}", m.workspace_id, out.len(), &hex(&sha256(&out))[..16]); }
                Err(e) => { eprintln!("{}", e); exit(1); }
            }
        }
        "generate-manifest" => {
            if args.len() < 7 { eprintln!("usage: generate-manifest <workspace.toml> <generated_dir> <rule_set_hash> <evidence_root> <out.mcbc> [c_rc] [rust_rc]"); exit(2); }
            let cc=args.get(7).and_then(|s|s.parse::<i64>().ok()).unwrap_or(0); let rr=args.get(8).and_then(|s|s.parse::<i64>().ok()).unwrap_or(0);
            match generate_manifest(&args[2],&args[3],&args[4],&args[5],cc,rr).and_then(|m| encode_manifest(&m).map(|b|(m,b))) {
                Ok((m,b)) => { if let Err(e)=std::fs::write(&args[6],&b){eprintln!("{}",e);exit(1);} println!("MANIFEST-GENERATED {} bytes={} sha={}", m.workspace_id, b.len(), &hex(&sha256(&b))[..16]); }
                Err(e)=>{eprintln!("{}",e);exit(1);}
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
