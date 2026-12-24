# -*- coding: utf-8 -*-
"""UNKNOWN/UNSUPPORTED/known boundary buckets (builder + checker).

Usage:
    python contracts/boundary_buckets.py --write
    python contracts/boundary_buckets.py --check
"""
import datetime, hashlib, io, json, os, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REG = os.path.join(ROOT, 'flow', 'fullscale_r1594', 'runtime_contracts', 'unsupported.registry.json')
FAIL = os.path.join(ROOT, 'flow', 'fullscale_r1594', 'runtime_contracts', 'failure_samples.json')
OUT = os.path.join(ROOT, 'flow', 'fullscale_r1594', 'runtime_contracts', 'boundary_buckets.json')
BUCKETS = ('design_boundary', 'capability_gap', 'deferred', 'known')
EXTRA = [
 {'id':'STRUCT-SINGLE-CSLIST','bucket':'deferred','owner':'M4','reason':'single-output brace range cs-list semantics need MATLAB truth oracle before implementing','re_eval_date':'2026-12-26','refs':['STRUCT-29','docs/STRUCT_SEMANTICS_DECISIONS.md']},
 {'id':'STRUCT-BRACE-RANGE-ASSIGN','bucket':'deferred','owner':'M4','reason':'brace range assignment differs from paren assignment; keep explicit boundary until oracle samples exist','re_eval_date':'2026-12-26','refs':['STRUCT-30','docs/STRUCT_SEMANTICS_DECISIONS.md']},
 {'id':'STRUCT-ARRAY-OBJECT','bucket':'capability_gap','owner':'M4','reason':'struct array creation/indexing requires struct-array object model; explicit UnsupportedSyntax currently','re_eval_date':'2026-12-26','refs':['STRUCT-01','STRUCT-31','STRUCT-37','docs/STRUCT_SEMANTICS_DECISIONS.md']},
 {'id':'COREVM-STRUCT-HANDLE','bucket':'design_boundary','owner':'M2/M3','reason':'CoreVM keeps MdArray stack; Struct/cellfun/handle boundaries explicit by design','re_eval_date':'2026-12-26','refs':['STRUCT-37','STRUCT-38','STRUCT-39','CELLFUN-37','CELLFUN-38','U-M2-BYTECODE']},
 {'id':'CELLFUN-MULTI-EDGE','bucket':'deferred','owner':'M4','reason':'anonymous/builtin-handle multi-output and over-request semantics kept explicit TooManyOutputs boundary','re_eval_date':'2026-12-26','refs':['CELLFUN-48','CELLFUN-49']},
 {'id':'LEGACY-C-BASELINE','bucket':'known','owner':'M2','reason':'legacy C baseline tracked separately and never merged into runtime/parity denominators','re_eval_date':'2026-12-26','refs':['docs/RUNTIME_CONTRACT.md']},
 {'id':'UIR-VERILOOM-DRAFT','bucket':'deferred','owner':'M4','reason':'interface draft_only_reviewed_20261224; not joint until preconditions satisfied','re_eval_date':'2026-12-26','refs':['docs/UIR_VERILOOM_INTERFACE_DRAFT.md']},
]
def build():
    reg = json.load(io.open(REG, encoding='utf-8'))
    entries = []
    for e in reg.get('entries', []):
        bucket = 'capability_gap' if e.get('id') in ('U-STRUCT', 'U-CELLFUN') else 'design_boundary'
        entries.append({'id': e['id'], 'bucket': bucket, 'owner': e.get('owner','M4'), 'reason': e.get('reason',''), 're_eval_date': e.get('re_eval_date',''), 'refs': [e['id']]})
    ids = {x['id'] for x in entries}
    for x in EXTRA:
        if x['id'] not in ids:
            entries.append(dict(x)); ids.add(x['id'])
    counts = {}
    for x in entries:
        counts[x['bucket']] = counts.get(x['bucket'], 0) + 1
    body = {'schema': 'matlabc-boundary-buckets/v1', 'generated_at': time.strftime('%Y-%m-%d %H:%M:%S'),
            'expiry_policy': 'verify_all fails any entry with re_eval_date < today; no permanent waiver',
            'buckets': list(BUCKETS), 'counts': counts, 'entries': entries}
    canon = json.dumps(body, ensure_ascii=False, sort_keys=True, separators=(',', ':'))
    body['content_sha256'] = hashlib.sha256(canon.encode('utf-8')).hexdigest()
    io.open(OUT, 'w', encoding='utf-8', newline='\n').write(json.dumps(body, ensure_ascii=False, indent=2) + '\n')
    return body
def check(root=ROOT):
    p = os.path.join(root, 'flow', 'fullscale_r1594', 'runtime_contracts', 'boundary_buckets.json')
    errs = []
    if not os.path.isfile(p):
        return False, {'errors': ['boundary_buckets.json missing']}, {}
    try:
        d = json.load(io.open(p, encoding='utf-8'))
    except Exception as e:
        return False, {'errors': ['boundary_buckets.json invalid: ' + str(e)]}, {}
    if d.get('schema') != 'matlabc-boundary-buckets/v1': errs.append('schema')
    body = {k: v for k, v in d.items() if k != 'content_sha256'}
    want = hashlib.sha256(json.dumps(body, ensure_ascii=False, sort_keys=True, separators=(',', ':')).encode('utf-8')).hexdigest()
    if d.get('content_sha256') != want: errs.append('content_sha256')
    entries = d.get('entries', [])
    ids = set(); counts = {}
    today = datetime.date.today().isoformat()
    reg = json.load(io.open(os.path.join(root, 'flow', 'fullscale_r1594', 'runtime_contracts', 'unsupported.registry.json'), encoding='utf-8'))
    regids = {e.get('id') for e in reg.get('entries', [])}
    try:
        cases = {c.get('id') for c in json.load(io.open(os.path.join(root, 'flow', 'fullscale_r1594', 'runtime_contracts', 'failure_samples.json'), encoding='utf-8')).get('cases', [])}
    except Exception:
        cases = set()
    for x in entries:
        xid = x.get('id')
        if not xid or xid in ids: errs.append('id:' + str(xid))
        ids.add(xid)
        b = x.get('bucket')
        if b not in BUCKETS: errs.append('bucket:' + str(xid))
        else: counts[b] = counts.get(b, 0) + 1
        for k in ('owner', 'reason', 're_eval_date'):
            if not x.get(k): errs.append('missing_' + k + ':' + str(xid))
        rd = x.get('re_eval_date', '')
        if rd and rd < today: errs.append('overdue:' + str(xid) + ':' + rd)
        refs = x.get('refs', [])
        if not isinstance(refs, list) or not refs: errs.append('refs:' + str(xid))
        else:
            for ref in refs:
                if ref in cases or ref in regids or os.path.exists(os.path.join(root, ref)) or ref.startswith('STRUCT-') or ref.startswith('CELLFUN-'):
                    pass
                else:
                    errs.append('missing_ref:' + str(xid) + ':' + str(ref))
    missing_reg = sorted(r for r in regids if r not in ids)
    if missing_reg: errs.append('registry_not_bucketed:' + ','.join(missing_reg))
    if d.get('counts') != counts: errs.append('counts_mismatch')
    info = {'entries': len(entries), 'buckets': counts, 'registry_covered': len(regids & ids), 'registry_total': len(regids), 'errors': errs}
    return len(errs) == 0, info, d
if __name__ == '__main__':
    if '--write' in sys.argv:
        b = build(); print('BOUNDARY-BUCKETS:', {'entries': len(b['entries']), 'counts': b['counts'], 'sha16': b['content_sha256'][:16]})
    else:
        ok, info, _ = check(); print('BOUNDARY-BUCKETS:', dict(info, ok=ok)); raise SystemExit(0 if ok else 1)
