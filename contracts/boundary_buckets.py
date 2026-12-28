# -*- coding: utf-8 -*-
"""UNKNOWN/UNSUPPORTED/known boundary buckets (builder + checker).

Usage:
    python contracts/boundary_buckets.py --write
    python contracts/boundary_buckets.py --check
"""
import datetime, hashlib, io, json, os, re, shutil, sys, tempfile, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REG = os.path.join(ROOT, 'flow', 'fullscale_r1594', 'runtime_contracts', 'unsupported.registry.json')
FAIL = os.path.join(ROOT, 'flow', 'fullscale_r1594', 'runtime_contracts', 'failure_samples.json')
OUT = os.path.join(ROOT, 'flow', 'fullscale_r1594', 'runtime_contracts', 'boundary_buckets.json')
BUCKETS = ('design_boundary', 'capability_gap', 'deferred', 'known')
EXTRA = [
 {'id':'STRUCT-SINGLE-CSLIST','bucket':'deferred','owner':'M4','reason':'single-output brace range cs-list semantics need MATLAB truth oracle before implementing','re_eval_date':'2027-01-25','refs':['STRUCT-29','docs/STRUCT_SEMANTICS_DECISIONS.md']},
 {'id':'STRUCT-BRACE-RANGE-ASSIGN','bucket':'deferred','owner':'M4','reason':'brace range assignment differs from paren assignment; keep explicit boundary until oracle samples exist','re_eval_date':'2027-01-25','refs':['STRUCT-30','docs/STRUCT_SEMANTICS_DECISIONS.md']},
 {'id':'STRUCT-ARRAY-OBJECT','bucket':'capability_gap','owner':'M4','reason':'struct array creation/indexing requires struct-array object model; explicit UnsupportedSyntax currently','re_eval_date':'2027-01-25','refs':['STRUCT-01','STRUCT-31','STRUCT-37','docs/STRUCT_SEMANTICS_DECISIONS.md']},
 {'id':'COREVM-STRUCT-HANDLE','bucket':'design_boundary','owner':'M2/M3','reason':'CoreVM keeps MdArray stack; Struct/cellfun/handle boundaries explicit by design','re_eval_date':'2027-01-25','refs':['STRUCT-37','STRUCT-38','STRUCT-39','CELLFUN-37','CELLFUN-38','U-M2-BYTECODE']},
 {'id':'CELLFUN-MULTI-EDGE','bucket':'deferred','owner':'M4','reason':'anonymous/builtin-handle multi-output and over-request semantics kept explicit TooManyOutputs boundary','re_eval_date':'2027-01-25','refs':['CELLFUN-48','CELLFUN-49']},
 {'id':'LEGACY-C-BASELINE','bucket':'known','owner':'M2','reason':'legacy C baseline tracked separately and never merged into runtime/parity denominators','re_eval_date':'2027-01-25','refs':['docs/RUNTIME_CONTRACT.md']},
 {'id':'UIR-VERILOOM-DRAFT','bucket':'deferred','owner':'M4','reason':'interface draft_only_reviewed_20261224; not joint until preconditions satisfied','re_eval_date':'2027-01-25','refs':['docs/UIR_VERILOOM_INTERFACE_DRAFT.md']},
 {'id':'STRUCT-NESTED-REMAINING','bucket':'capability_gap','owner':'M4','reason':'nested struct/cell field read-write partly implemented; remaining nested depth/struct-array interactions need MATLAB truth samples; explicit boundary until then','re_eval_date':'2027-01-25','refs':['STRUCT-29','STRUCT-30','STRUCT-31','STRUCT-37','U-STRUCT']},
 {'id':'CELLFUN-RECURSION-MULTIARG','bucket':'design_boundary','owner':'M4','reason':'cellfun recursive user functions and mixed multi-arg ErrorHandler compositions need dedicated samples before widening; current multi-output/arity boundaries explicit','re_eval_date':'2027-01-25','refs':['CELLFUN-27','CELLFUN-45','CELLFUN-47','U-CELLFUN']},
 {'id':'CELLFUN-ERROR-WRAP','bucket':'deferred','owner':'M4','reason':'ErrorHandler returned error object wrapper/value-class depth beyond identifier/message/line/col needs MATLAB truth; keep explicit TooManyOutputs/Unsupported boundary','re_eval_date':'2027-01-25','refs':['CELLFUN-45','CELLFUN-46','CELLFUN-47','U-CELLFUN']},
 {'id':'CLOSURE-NESTED-FUNCTION','bucket':'design_boundary','owner':'M4','reason':'nested function/closure definitions beyond anonymous handles and captured handle vars are not in runtime slice; explicit unsupported boundary','re_eval_date':'2027-01-25','refs':['U-SYN-NESTED','CELLFUN-33','CELLFUN-34']},
 {'id':'UNKNOWN-UNSUPPORTED-TRIAGE','bucket':'deferred','owner':'M4','reason':'residual UNKNOWN/UNSUPPORTED registry entries require periodic capability-matrix triage; no permanent waiver','re_eval_date':'2027-01-25','refs':['U-M2-BYTECODE','U-SYN-CLASSDEF','docs/RUNTIME_CONTRACT.md']},
 {'id':'C-VARARGIN-NARGOUT-SIGNATURE','bucket':'deferred','owner':'M2','reason':'legacy C conversion fixed signatures cannot express varargin/varargout/nargout without adaptive-signature design; keep explicit boundary; YALMIP has 269 varargin / 194 varargout / 56 nargout files in external ledger','re_eval_date':'2027-01-25','refs':['VARARG-01','U-M2-BYTECODE']},
 {'id':'C-EXTERNAL-TOOLBOX-DEPS','bucket':'deferred','owner':'M2','reason':'external MATLAB toolbox calls in real projects (fft/ifft/hilbert/interp1/randn/cumsum/square) are environment dependencies, not language edges; require explicit dependency boundary or library-backed implementation, never silent numeric stubs','re_eval_date':'2027-01-25','refs':['U-M2-BYTECODE','docs/RUNTIME_CONTRACT.md']},
 {'id':'C-RANGE-STEP3','bucket':'deferred','owner':'M2','reason':'start:step:stop three-part colon range (e.g. 0:1/fs:T-1/fs) cannot be represented by step-1 OP-RANGE; needs explicit step semantics or explicit rejection; not silently approximated as contiguous range','re_eval_date':'2027-01-25','refs':['U-M2-BYTECODE','docs/RUNTIME_CONTRACT.md']},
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
    min_days = None; next_date = ''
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
        if rd:
            try:
                dl = (datetime.date.fromisoformat(rd) - datetime.date.today()).days
                if min_days is None or dl < min_days: min_days = dl; next_date = rd
            except ValueError:
                errs.append('bad_date:' + str(xid) + ':' + rd)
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
    doc_claim = '%d 条（design_boundary %d / capability_gap %d / deferred %d / known %d）；registry %d/%d 覆盖' % (
        len(entries), counts.get('design_boundary', 0), counts.get('capability_gap', 0), counts.get('deferred', 0), counts.get('known', 0),
        len(regids & ids), len(regids))
    try:
        doc = io.open(os.path.join(root, 'docs', 'RUNTIME_CONTRACT.md'), encoding='utf-8').read()
    except Exception:
        doc = ''
    doc_ok = bool(doc) and doc_claim in doc
    if not doc_ok: errs.append('doc_counts_mismatch:' + doc_claim)
    info = {'entries': len(entries), 'buckets': counts, 'registry_covered': len(regids & ids), 'registry_total': len(regids), 'doc_counts_ok': doc_ok, 'next_review_date': next_date, 'min_days_left': min_days, 'errors': errs}
    return len(errs) == 0, info, d
def _canon(obj):
    return hashlib.sha256(json.dumps(obj, ensure_ascii=False, sort_keys=True, separators=(',', ':')).encode('utf-8')).hexdigest()
def _tamper(path, fn):
    d = json.load(io.open(path, encoding='utf-8'))
    fn(d)
    d['content_sha256'] = _canon(d)
    io.open(path, 'w', encoding='utf-8', newline='\n').write(json.dumps(d, ensure_ascii=False, indent=2) + '\n')
def selftest_red(root=ROOT):
    """反向证明：过期日期/非法 bucket/registry 覆盖缺口/重复 id 各自必须让 check 变红。"""
    tmp = tempfile.mkdtemp(prefix='boundary_buckets_red_')
    try:
        src = os.path.join(root, 'flow', 'fullscale_r1594', 'runtime_contracts')
        dst = os.path.join(tmp, 'flow', 'fullscale_r1594', 'runtime_contracts')
        shutil.copytree(src, dst)
        for rel in ('docs/STRUCT_SEMANTICS_DECISIONS.md', 'docs/RUNTIME_CONTRACT.md', 'docs/UIR_VERILOOM_INTERFACE_DRAFT.md'):
            sp = os.path.join(root, rel)
            if os.path.isfile(sp):
                dp = os.path.join(tmp, rel); os.makedirs(os.path.dirname(dp), exist_ok=True); shutil.copyfile(sp, dp)
        bp = os.path.join(dst, 'boundary_buckets.json')
        clean_ok, clean_info, _ = check(tmp)
        def tamper_and_check(fn, label):
            orig = io.open(bp, 'rb').read()
            try:
                _tamper(bp, fn)
                ok, info, _ = check(tmp)
                return (not ok) and any(label in str(x) for x in info.get('errors', []))
            finally:
                io.open(bp, 'wb').write(orig)
        reg = json.load(io.open(os.path.join(dst, 'unsupported.registry.json'), encoding='utf-8'))
        regids = [e.get('id') for e in reg.get('entries', [])]
        def drop_one(d):
            rid = regids[0]
            d['entries'] = [x for x in d['entries'] if x.get('id') != rid]
        def sha_tamper():
            orig = io.open(bp, 'rb').read()
            try:
                d = json.loads(orig.decode('utf-8'))
                d['entries'][0]['reason'] = d['entries'][0].get('reason', '') + ' tampered'
                io.open(bp, 'w', encoding='utf-8', newline='\n').write(json.dumps(d, ensure_ascii=False, indent=2) + '\n')
                ok, info, _ = check(tmp)
                return (not ok) and any('content_sha256' in str(x) for x in info.get('errors', []))
            finally:
                io.open(bp, 'wb').write(orig)
        def doc_tamper():
            dp = os.path.join(tmp, 'docs', 'RUNTIME_CONTRACT.md')
            orig = io.open(dp, 'rb').read()
            try:
                txt = orig.decode('utf-8')
                bad = re.sub(r'design_boundary \d+', 'design_boundary 99', txt, count=1)
                if bad == txt:
                    return False
                io.open(dp, 'wb').write(bad.encode('utf-8'))
                ok, info, _ = check(tmp)
                return (not ok) and any('doc_counts_mismatch' in str(x) for x in info.get('errors', []))
            finally:
                io.open(dp, 'wb').write(orig)
        checks = {
            'clean_ok': clean_ok,
            'overdue_caught': tamper_and_check(lambda d: d['entries'][0].__setitem__('re_eval_date', '2000-01-01'), 'overdue:'),
            'bad_bucket_caught': tamper_and_check(lambda d: d['entries'][0].__setitem__('bucket', 'bogus'), 'bucket:'),
            'missing_meta_caught': tamper_and_check(lambda d: d['entries'][0].__setitem__('owner', ''), 'missing_owner:'),
            'registry_gap_caught': tamper_and_check(drop_one, 'registry_not_bucketed:'),
            'duplicate_id_caught': tamper_and_check(lambda d: d['entries'].append(dict(d['entries'][0])), 'id:'),
            'content_sha_caught': sha_tamper(),
            'doc_counts_caught': doc_tamper(),
            'days_left_reported': isinstance(clean_info.get('min_days_left'), int) and bool(clean_info.get('next_review_date')),
            'clean_restored': check(tmp)[0],
        }
        return all(checks.values()), checks
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
if __name__ == '__main__':
    if '--write' in sys.argv:
        b = build(); print('BOUNDARY-BUCKETS:', {'entries': len(b['entries']), 'counts': b['counts'], 'sha16': b['content_sha256'][:16]})
    elif '--selftest-red' in sys.argv:
        ok, checks = selftest_red(); print('BOUNDARY-BUCKETS-SELFTEST-RED:', dict(checks, ok=ok)); raise SystemExit(0 if ok else 1)
    else:
        ok, info, _ = check(); print('BOUNDARY-BUCKETS:', dict(info, ok=ok)); raise SystemExit(0 if ok else 1)
