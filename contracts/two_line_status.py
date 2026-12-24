# -*- coding: utf-8 -*-
"""two_line_status.py - 双主线完成度/计划实现度现算（MATLAB→C 工程转换 + MATLAB 运行时超集）。

用法：
    python tools/two_line_status.py            # 打印关键读数
    python tools/two_line_status.py --json     # 机器可读
    python tools/two_line_status.py --write    # 同时写 flow/fullscale_r1594/two_line_status.json

口径：只读盘上产物的实测读数；推不出来的字段标 unknown/pending，不猜。
"""
import argparse
import io
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FS = os.path.join(ROOT, "flow", "fullscale_r1594")


def _load(rel, default=None):
    p = rel if os.path.isabs(rel) else os.path.join(ROOT, rel)
    if not os.path.isfile(p):
        return default
    try:
        return json.load(io.open(p, encoding="utf-8"))
    except (ValueError, OSError):
        return default


def _lines(rel):
    p = os.path.join(ROOT, rel)
    if not os.path.isfile(p):
        return []
    return [x for x in io.open(p, encoding="utf-8").read().splitlines() if x.strip()]


def _tests(rel):
    p = os.path.join(ROOT, rel)
    if not os.path.isfile(p):
        return None
    return len(re.findall(r"^\s*#\[test\]", io.open(p, encoding="utf-8").read(), re.M))


def _degree(statuses):
    done = sum(1 for s in statuses if str(s).startswith("done"))
    part = sum(1 for s in statuses if str(s).startswith("partial"))
    total = len(statuses)
    return {
        "total": total,
        "done": done,
        "partial": part,
        "planned": total - done - part,
        "degree": round((done + 0.5 * part) * 100.0 / total, 1) if total else None,
    }


def collect():
    ff = _load("flow/fullflow-classify.json", {})
    bt = _load("flow/bigtest.json", {})
    pl = _load("port_ledger.json", {"entries": []})
    gc = _load("flow/gate-count.json", {})
    hist = _lines("flow/check-all-history.jsonl")
    last = json.loads(hist[-1]) if hist else {}
    full = [json.loads(x) for x in hist if '"full"' in x]
    plan = _load(os.path.join("flow", "fullscale_r1594", "plan.json"), {})
    ws = _load(os.path.join("flow", "fullscale_r1594", "workspace_pilot_ledger.json"), {})
    mp = _load(os.path.join("flow", "fullscale_r1594", "mapping_pilot_ledger.json"), {})
    rp = _load(os.path.join("flow", "fullscale_r1594", "rust_language_runtime_plan.json"), {})
    rl = _load(os.path.join("flow", "fullscale_r1594", "rust_language_runtime_ledger.json"), {})
    par = _load(os.path.join("flow", "fullscale_r1594", "corevm_parity_ledger.json"), {})
    fs = _load(os.path.join(FS, "runtime_contracts", "failure_samples.json"), {})
    vb = _load(os.path.join(FS, "runtime_contracts", "value_boundary.json"), {})
    bb = _load(os.path.join(FS, "runtime_contracts", "boundary_buckets.json"), {})
    reg = _load(os.path.join(FS, "runtime_contracts", "unsupported.registry.json"), {})
    chain = _load(os.path.join(FS, "verify_chain_ledger.json"), {})
    hist_chain = _lines(os.path.join("flow", "fullscale_r1594", "verify_chain_history.jsonl"))
    chain_gen = json.loads(hist_chain[-1]).get("generation") if hist_chain else chain.get("generation")
    ext = _load(os.path.join(FS, "external_projects_ledger.json"), {})

    batches = plan.get("batches", [])
    bdone = sum(1 for b in batches if str(b.get("status", "")).startswith("done"))
    cases = fs.get("cases", [])
    classified = sum(1 for c in cases if c.get("implemented")
                     and c.get("check_kind") in ("tool_suite", "runtime_unit",
                                                 "registry_behavior", "integration_test",
                                                 "corevm_executable"))
    statuses = {}
    for e in vb.get("entries", []):
        statuses[e.get("status")] = statuses.get(e.get("status"), 0) + 1
    entries = pl.get("entries", [])
    wsc = ws.get("red_samples", [])
    mcs = mp.get("conflict_samples", [])
    cgs = mp.get("call_graph_samples", [])
    mile = _degree([m.get("status") for m in rp.get("milestones_m0_m8", [])])
    r_tests = _tests("rust/matlabc-runtime/src/lib.rs")
    k_tests = _tests("rust/matlabc-rt/src/lib.rs")

    line_a = {
        "name": "MATLAB→C 工程转换",
        "plan_batches": {"done": bdone, "total": len(batches),
                         "degree": round(100.0 * bdone / len(batches), 1) if batches else None},
        "c2_corpus": {"total": ff.get("total"), "pass": ff.get("pass"),
                      "rate": ff.get("rate"), "corpus_fp": ff.get("corpus_fp"),
                      "vm": ff.get("vm", {})},
        "mir_frontend": {"files": bt.get("files"), "parsed_ok": bt.get("parsed_ok"),
                         "parse_fail": bt.get("parse_fail")},
        "operators_ledger": {"verified": sum(1 for x in entries if x.get("status") == "verified"),
                             "total": len(entries)},
        "gates": {"registered": gc.get("gates"),
                  "last_full_ok": bool(full and full[-1].get("ok") == 1),
                  "last_full_gates": ("%s/%s" % (full[-1].get("gates_run"), full[-1].get("gates_total"))) if full else None,
                  "last_run_scope": last.get("scope"), "last_run_ok": last.get("ok")},
        "workspace_contract": {"red_caught": sum(1 for x in wsc if x.get("caught")),
                               "red_total": len(wsc),
                               "conflicts_caught": sum(1 for x in mcs if x.get("caught")),
                               "conflicts_total": len(mcs),
                               "callgraph_samples": len(cgs),
                               "same_source_ok": all(w.get("same_source_ok") is True for w in ws.get("workspaces", []))},
        "external_projects": ext or {"status": "not_recorded"},
    }
    line_b = {
        "name": "MATLAB 运行时超集",
        "plan_milestones": mile,
        "runtime_tests_source": r_tests,
        "kernel_tests_source": k_tests,
        "rust_contracts_tests": rl.get("rust_contracts", {}).get("tests_passed"),
        "corevm_parity": {"compared": par.get("compared"), "passed": par.get("passed"),
                          "failed": par.get("failed"), "unsupported": par.get("unsupported"),
                          "mismatch": par.get("mismatch"),
                          "sample_set_fp": par.get("sample_set_fp")},
        "behavior_samples": {"total": len(cases), "classified_cases": classified},
        "value_boundary": {"total": len(vb.get("entries", [])), "statuses": statuses,
                           "registry_total": len(reg.get("entries", []))},
        "boundary_buckets": {"entries": len(bb.get("entries", [])), "counts": bb.get("counts", {})},
        "verify_chain": {"generation": chain_gen, "all_green": chain.get("all_green")},
    }
    return {"schema": "two-line-status/v1", "line_a": line_a, "line_b": line_b}


def render(d):
    a, b = d["line_a"], d["line_b"]
    out = []
    out.append("TWO-LINE-STATUS:")
    out.append("LINE-A MATLAB->C: plan_batches %s/%s degree=%s%%" % (
        a["plan_batches"]["done"], a["plan_batches"]["total"], a["plan_batches"]["degree"]))
    c = a["c2_corpus"]
    out.append("  c2_corpus %s/%s rate=%s%% vm_mismatch=%s vm_skip=%s fp=%s" % (
        c["pass"], c["total"], c["rate"], c["vm"].get("mismatch"),
        c["vm"].get("skip"), c["corpus_fp"]))
    out.append("  mir_frontend files=%s parsed_ok=%s parse_fail=%s" % (
        a["mir_frontend"]["files"], a["mir_frontend"]["parsed_ok"], a["mir_frontend"]["parse_fail"]))
    out.append("  operators_ledger verified=%s/%s gates=%s last_full_ok=%s (%s)" % (
        a["operators_ledger"]["verified"], a["operators_ledger"]["total"],
        a["gates"]["registered"], a["gates"]["last_full_ok"], a["gates"]["last_full_gates"]))
    w = a["workspace_contract"]
    out.append("  workspace_contract red=%s/%s conflicts=%s/%s callgraph=%s same_source=%s" % (
        w["red_caught"], w["red_total"], w["conflicts_caught"], w["conflicts_total"],
        w["callgraph_samples"], w["same_source_ok"]))
    ep = a["external_projects"]
    if isinstance(ep, dict) and ep.get("projects"):
        for pr in ep["projects"]:
            if pr.get("status") == "measured":
                out.append("  external %s: driveable=%s numeric=%s reject=%s shape=%s impl=%s" % (
                    pr.get("name"), pr.get("driveable_functions"), pr.get("numeric"),
                    pr.get("skipped_reject"), pr.get("skipped_shape"), pr.get("unimplemented")))
            else:
                out.append("  external %s: %s" % (pr.get("name"), pr.get("status")))
    else:
        out.append("  external_projects %s" % json.dumps(ep, ensure_ascii=False)[:300])
    m = b["plan_milestones"]
    out.append("LINE-B RUNTIME-SUPERSET: milestones degree=%s%% (done=%s partial=%s planned=%s of %s)" % (
        m["degree"], m["done"], m["partial"], m["planned"], m["total"]))
    out.append("  tests runtime_source=%s kernel_source=%s rust_contracts=%s" % (
        b["runtime_tests_source"], b["kernel_tests_source"], b["rust_contracts_tests"]))
    p = b["corevm_parity"]
    out.append("  corevm_parity %s/%s mismatch=%s unsupported=%s fp=%s" % (
        p["passed"], p["compared"], p["mismatch"], p["unsupported"], p["sample_set_fp"]))
    s = b["behavior_samples"]
    out.append("  behavior_samples total=%s classified=%s" % (s["total"], s["classified_cases"]))
    out.append("  value_boundary total=%s statuses=%s registry=%s" % (
        b["value_boundary"]["total"], json.dumps(b["value_boundary"]["statuses"], ensure_ascii=False),
        b["value_boundary"]["registry_total"]))
    out.append("  boundary_buckets entries=%s counts=%s chain_gen=%s all_green=%s" % (
        b["boundary_buckets"]["entries"], json.dumps(b["boundary_buckets"]["counts"], ensure_ascii=False),
        b["verify_chain"]["generation"], b["verify_chain"]["all_green"]))
    return "\n".join(out)


def main(argv=None):
    ap = argparse.ArgumentParser(description="双主线完成度/计划实现度现算")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--write", action="store_true")
    ns = ap.parse_args(argv)
    d = collect()
    if ns.json:
        print(json.dumps(d, ensure_ascii=False, indent=2))
    else:
        print(render(d))
    if ns.write:
        p = os.path.join(FS, "two_line_status.json")
        io.open(p, "w", encoding="utf-8", newline="\n").write(
            json.dumps(d, ensure_ascii=False, indent=2) + "\n")
        print("WROTE:", p)
    return 0


if __name__ == "__main__":
    sys.exit(main())
