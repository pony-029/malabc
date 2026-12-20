use matlabc_runtime::{ReplResponse, Runtime};
use std::io::{self, BufRead, Write};
fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    let mut rt = Runtime::new();
    if args.len() == 1 && args[0] == "--emit-events" {
        let stdin=io::stdin(); let mut out=io::stdout();
        for l in stdin.lock().lines() { let l=match l { Ok(x)=>x, Err(_)=>break }; if l.trim()=="exit"||l.trim()=="quit" { break; } println!("{}", rt.repl_event_json(&l)); let _=out.flush(); }
        return;
    }
    if args.len() == 1 && (args[0] == "--help" || args[0] == "-h") { println!("matlabc-runtime [--eval CODE | --emit-events | --version | --manifest | --help | FILE]\nno args: stdin REPL (repl_submit protocol); env MATLABC_HISTORY persists history; commands: history, exit/quit"); return; }
    if args.len() == 1 && (args[0] == "--version" || args[0] == "-V") { println!("{}", rt.runtime_version()); return; }
    if args.len() == 1 && args[0] == "--manifest" { println!("{}", rt.manifest()); return; }
    if args.len() == 2 && args[0] == "--core-eval-json" {
        match rt.compile_core(&args[1], "<eval>") { Ok(m) => match rt.run_core_module(&m) { Ok(o) => println!("BYTECODE_FP={}\n---\n{}", m.bytecode_fp, o.output), Err(e) => { eprintln!("{}", e); std::process::exit(1); } }, Err(e) => { eprintln!("{}", e); std::process::exit(1); } }
        return;
    }
    if args.len() == 2 && args[0] == "--eval" {
        match rt.eval_str(&args[1]) { Ok(o) => { print!("{}", o.output); } Err(e) => { eprintln!("{}", e); std::process::exit(1); } }
        return;
    }
    if args.len() == 1 {
        match rt.eval_file(std::path::Path::new(&args[0])) { Ok(o) => { print!("{}", o.output); } Err(e) => { eprintln!("{}", e); std::process::exit(1); } }
        return;
    }
    let hist_path = std::env::var_os("MATLABC_HISTORY").map(std::path::PathBuf::from);
    if let Some(ref hp) = hist_path { let _ = rt.load_repl_history(hp); }
    let stdin = io::stdin(); let mut out = io::stdout();
    loop {
        print!(">> "); let _ = out.flush();
        let mut line = String::new(); if stdin.lock().read_line(&mut line).unwrap_or(0) == 0 { break; }
        if line.trim() == "exit" || line.trim() == "quit" { if let Some(ref hp) = hist_path { let _ = rt.save_repl_history(hp); } break; }
        if line.trim() == "history" { for h in rt.repl_history() { println!("{}", h); } continue; }
        match rt.repl_submit(&line) {
            Ok(ReplResponse::Complete(o)) => { print!("{}", o.output); if !o.output.is_empty() && !o.output.ends_with('\n') { println!(); } }
            Ok(ReplResponse::Incomplete(_)) => { println!("... (incomplete block)"); }
            Err(e) => { eprintln!("{}", e); }
        }
    }
}
