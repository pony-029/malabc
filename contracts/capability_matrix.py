# -*- coding: utf-8 -*-
"""capability_matrix.py - 双主线能力矩阵：MATLAB-Core / Superset 扩展 / Unsupported Registry。

Usage:
    python contracts/capability_matrix.py --write
    python contracts/capability_matrix.py --check
    python contracts/capability_matrix.py --selftest-red
"""
import datetime
import hashlib
import io
import json
import os
import shutil
import sys
import tempfile
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FS_REL = os.path.join('flow', 'fullscale_r1594')
OUT_REL = os.path.join(FS_REL, 'capability_matrix.json')


def _p(root, rel):
    return os.path.join(root, rel)


def _j(root, rel, default=None):
    p = _p(root, rel)
    if not os.path.isfile(p):
        return default
    try:
        return json.load(io.open(p, encoding='utf-8'))
    except Exception:
        return default


def _canon(obj):
    return hashlib.sha256(json.dumps(obj, ensure_ascii=False, sort_keys=True,
                                    separators=(',', ':')).encode('utf-8')).hexdigest()


def build(root=ROOT, generated_at=None):
    reg = _j(root, os.path.join(FS_REL, 'runtime_contracts', 'unsupported.registry.json'), {})
    buckets = _j(root, os.path.join(FS_REL, 'runtime_contracts', 'boundary_buckets.json'), {})
    vb = _j(root, os.path.join(FS_REL, 'runtime_contracts', 'value_boundary.json'), {})
    fs = _j(root, os.path.join(FS_REL, 'runtime_contracts', 'failure_samples.json'), {})
    ws = _j(root, os.path.join(FS_REL, 'workspace_pilot_ledger.json'), {})
    mp = _j(root, os.path.join(FS_REL, 'mapping_pilot_ledger.json'), {})
    cc = _j(root, os.path.join(FS_REL, 'contracts_consistency_ledger.json'), {})
    rl = _j(root, os.path.join(FS_REL, 'rust_language_runtime_ledger.json'), {})
    hist = []
    hp = _p(root, os.path.join(FS_REL, 'verify_chain_history.jsonl'))
    if os.path.isfile(hp):
        hist = [json.loads(x) for x in io.open(hp, encoding='utf-8').read().splitlines() if x.strip()]
    chain = hist[-1] if hist else {}
    ext = _j(root, os.path.join(FS_REL, 'external_projects_ledger.json'), {})

    items = []
    seen = set()
    for b in buckets.get('entries', []):
        iid = b.get('id')
        if not iid or iid in seen:
            continue
        seen.add(iid)
        items.append({
            'id': iid,
            'layer': 'unsupported_registry',
            'status': b.get('bucket'),
            'owner': b.get('owner'),
            'reason': b.get('reason'),
            're_eval_date': b.get('re_eval_date'),
            'refs': b.get('refs', []),
            'source': 'boundary_buckets.entries',
        })
    for e in vb.get('entries', []):
        eid = e.get('id')
        if not eid or eid in seen:
            continue
        seen.add(eid)
        st = e.get('status')
        layer = 'matlab_core' if st in ('value_migrated', 'md_core') else (
            'implementation_detail' if st == 'implementation_detail' else 'unsupported_registry')
        items.append({
            'id': eid,
            'layer': layer,
            'status': st,
            'owner': e.get('owner', 'M4'),
            'reason': e.get('note') or e.get('description') or st,
            're_eval_date': '2027-01-25',
            'refs': e.get('evidence_samples', []),
            'registry_id': e.get('registry_id'),
            'source': 'value_boundary.entries',
        })

    ws_red = ws.get('red_samples', [])
    ws_list = ws.get('workspaces', [])
    bugs = [x for x in ws_red if x.get('caught')]
    superset_items = [
        {
            'id': 'SUP-WORKSPACE-EMBEDDED',
            'layer': 'superset_extension',
            'status': 'verified' if (ws.get('all_green') and bugs) else 'gap',
            'evidence': 'flow/fullscale_r1594/workspace_pilot_ledger.json',
            'metrics': {
                'workspaces': len(ws_list),
                'red_samples': len(ws_red),
                'red_caught': len(bugs),
                'same_source_ok': all(w.get('same_source_ok') is True for w in ws_list),
                'nested_cell_struct_peak': ws.get('constraint_selftest', {}).get('nested_cell_struct_peak_sample'),
            },
        },
        {
            'id': 'SUP-CONTRACT-DETERMINISM',
            'layer': 'superset_extension',
            'status': 'verified' if (cc.get('all_green') and rl.get('rust_contracts', {}).get('schema_hash_matches_python')) else 'gap',
            'evidence': 'flow/fullscale_r1594/contracts_consistency_ledger.json',
            'metrics': {
                'consistency_all_green': bool(cc.get('all_green')),
                'contracts_tests': rl.get('rust_contracts', {}).get('tests_passed'),
                'schema_hash': rl.get('rust_contracts', {}).get('schema_hash'),
                'schema_hash_matches_python': rl.get('rust_contracts', {}).get('schema_hash_matches_python'),
            },
        },
        {
            'id': 'SUP-SIGNED-AUDIT-CHAIN',
            'layer': 'superset_extension',
            'status': 'verified' if (chain.get('all_green') and chain.get('chain_sha256')) else 'gap',
            'evidence': 'flow/fullscale_r1594/verify_chain_history.jsonl',
            'metrics': {
                'all_green': bool(chain.get('all_green')),
                'generation_present': bool(chain.get('generation')),
            },
        },
    ]

    layers = {
        'matlab_core': 'MATLAB-Core 一致子集：value_migrated/md_core 样本与实现一致；不宣称完整 MATLAB 100%',
        'superset_extension': '本项目超集：确定性契约/签名验收链/嵌入式 workspace 约束/审计',
        'unsupported_registry': 'UNKNOWN/UNSUPPORTED/known 显式边界：design_boundary/capability_gap/deferred/known，带 owner/reason/re_eval_date，不永久豁免',
    }
    counts = {}
    for it in items + superset_items:
        counts[it['layer']] = counts.get(it['layer'], 0) + 1
    body = {
        'schema': 'matlabc-capability-matrix/v1',
        'generated_at': generated_at or time.strftime('%Y-%m-%d %H:%M:%S'),
        'layers': layers,
        'layer_counts': counts,
        'items': items,
        'superset_items': superset_items,
        'sources': {
            'registry_entries': len(reg.get('entries', [])),
            'boundary_buckets_entries': len(buckets.get('entries', [])),
            'value_boundary_entries': len(vb.get('entries', [])),
            'failure_samples_total': len(fs.get('cases', [])),
            'external_projects': [(p.get('name'), p.get('status')) for p in ext.get('projects', [])],
        },
        'policy': 'no permanent waiver; skip/unsupported do not count as pass',
    }
    body['content_sha256'] = _canon(body)
    return body


def check(root=ROOT):
    rel = os.path.join(root, OUT_REL)
    if not os.path.isfile(rel):
        return False, {'errors': ['capability_matrix.json missing']}, {}
    try:
        d = json.load(io.open(rel, encoding='utf-8'))
    except Exception as exc:
        return False, {'errors': ['capability_matrix.json invalid: %s' % exc]}, {}
    errs = []
    if d.get('schema') != 'matlabc-capability-matrix/v1':
        errs.append('schema')
    claimed = d.get('content_sha256')
    body = {k: v for k, v in d.items() if k != 'content_sha256'}
    if _canon(body) != claimed:
        errs.append('content_sha256')
    rebuilt = build(root, generated_at=d.get('generated_at'))
    if rebuilt.get('content_sha256') != claimed:
        errs.append('source_mismatch')
    ids = [x.get('id') for x in d.get('items', [])]
    if len(ids) != len(set(ids)):
        errs.append('duplicate_id')
    idset = set(ids)
    reg = _j(root, os.path.join(FS_REL, 'runtime_contracts', 'unsupported.registry.json'), {})
    buckets = _j(root, os.path.join(FS_REL, 'runtime_contracts', 'boundary_buckets.json'), {})
    vb = _j(root, os.path.join(FS_REL, 'runtime_contracts', 'value_boundary.json'), {})
    for rid in [e.get('id') for e in reg.get('entries', [])]:
        if rid not in idset:
            errs.append('registry_uncovered:' + str(rid))
    for bid in [e.get('id') for e in buckets.get('entries', [])]:
        if bid not in idset:
            errs.append('bucket_uncovered:' + str(bid))
    for vid in [e.get('id') for e in vb.get('entries', [])]:
        if vid not in idset:
            errs.append('value_boundary_uncovered:' + str(vid))
    for it in d.get('items', []):
        if it.get('layer') == 'unsupported_registry':
            for k in ('owner', 'reason', 're_eval_date'):
                if not it.get(k):
                    errs.append('missing_%s:%s' % (k, it.get('id')))
    info = {
        'items': len(ids),
        'layer_counts': d.get('layer_counts', {}),
        'superset_items': len(d.get('superset_items', [])),
        'errors': errs,
    }
    return len(errs) == 0, info, d


def selftest_red(root=ROOT):
    tmp = tempfile.mkdtemp(prefix='capability_matrix_red_')
    try:
        src = os.path.join(root, FS_REL)
        dst = os.path.join(tmp, FS_REL)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copytree(src, dst)
        mp = os.path.join(dst, 'capability_matrix.json')
        clean_ok = check(tmp)[0]
        orig = io.open(mp, 'rb').read()
        def mutate(fn):
            d = json.loads(orig.decode('utf-8'))
            fn(d)
            d['content_sha256'] = _canon({k: v for k, v in d.items() if k != 'content_sha256'})
            io.open(mp, 'w', encoding='utf-8', newline='\n').write(
                json.dumps(d, ensure_ascii=False, indent=2) + '\n')
        try:
            mutate(lambda d: d['items'][0].__setitem__('layer', 'matlab_core'))
            ok, info, _ = check(tmp)
            layer_caught = (not ok) and any('source_mismatch' in x or 'content_sha256' in x for x in info.get('errors', []))
        finally:
            io.open(mp, 'wb').write(orig)
        try:
            mutate(lambda d: d['items'].pop(0))
            ok, info, _ = check(tmp)
            gap_caught = (not ok) and any('uncovered' in x or 'content_sha256' in x for x in info.get('errors', []))
        finally:
            io.open(mp, 'wb').write(orig)
        restored = check(tmp)[0]
        checks = {
            'clean_ok': clean_ok,
            'layer_tamper_caught': layer_caught,
            'coverage_gap_caught': gap_caught,
            'clean_restored': restored,
        }
        return all(checks.values()), checks
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    if '--write' in argv:
        body = build()
        p = os.path.join(ROOT, OUT_REL)
        io.open(p, 'w', encoding='utf-8', newline='\n').write(
            json.dumps(body, ensure_ascii=False, indent=2) + '\n')
        print('CAPABILITY-MATRIX:', {'items': len(body['items']), 'layer_counts': body['layer_counts'],
                                     'sha16': body['content_sha256'][:16]})
        return 0
    if '--selftest-red' in argv:
        ok, checks = selftest_red()
        print('CAPABILITY-MATRIX-SELFTEST-RED:', dict(checks, ok=ok))
        return 0 if ok else 1
    ok, info, _ = check()
    print('CAPABILITY-MATRIX:', dict(info, ok=ok))
    return 0 if ok else 1


if __name__ == '__main__':
    raise SystemExit(main())
