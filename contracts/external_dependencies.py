# -*- coding: utf-8 -*-
"""external_dependencies.py - 外部 toolbox 依赖机器可读账本（禁止静默桩）。

Usage:
    python contracts/external_dependencies.py --write
    python contracts/external_dependencies.py --check
    python contracts/external_dependencies.py --selftest-red
"""
import hashlib
import io
import json
import os
import re
import shutil
import sys
import tempfile
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FS_REL = os.path.join('flow', 'fullscale_r1594')
OUT_REL = os.path.join(FS_REL, 'external_dependencies.json')
BUCKET_ID = 'C-EXTERNAL-TOOLBOX-DEPS'
DEPS = [
    ('fft', 1, 'frequency-domain transform from MATLAB toolbox'),
    ('ifft', 2, 'inverse frequency-domain transform from MATLAB toolbox'),
    ('hilbert', 0, 'analytic signal/envelope helper from signal toolbox; real abs(hilbert(x)) envelope subset implemented via OP-HILBERTENV, general complex hilbert remains boundary'),
    ('interp1', 1, '1-D interpolation from MATLAB core/toolbox boundary'),
    ('randn', 1, 'random normal generator (nondeterministic environment dependency)'),
    ('cumsum', 1, 'cumulative sum helper not in current C legacy slice'),
    ('square', 1, 'square wave generator from signal toolbox'),
]
PROJECT_SCANS = {
    'signal_toolkit_matlab': {'fft': 4, 'ifft': 2, 'hilbert': 0, 'interp1': 1, 'randn': 1, 'cumsum': 1, 'square': 1},
    'yalmip': {'fft': 0, 'ifft': 0, 'hilbert': 0, 'interp1': 6, 'randn': 36, 'cumsum': 15, 'square': 1},
    'exportfig': {'fft': 0, 'ifft': 0, 'hilbert': 0, 'interp1': 3, 'randn': 0, 'cumsum': 0, 'square': 1},
    'jsonlab': {'fft': 0, 'ifft': 0, 'hilbert': 0, 'interp1': 0, 'randn': 2, 'cumsum': 5, 'square': 0},
}
PROJECT_ENVS = [
    ('MALABC_SIGNAL_MIR', 'signal_toolkit_matlab'),
    ('MALABC_YALMIP_MIR', 'yalmip'),
    ('MALABC_EXPORTFIG_MIR', 'exportfig'),
    ('MALABC_JSONLAB_MIR', 'jsonlab'),
]


def _canon(obj):
    return hashlib.sha256(json.dumps(obj, ensure_ascii=False, sort_keys=True,
                                    separators=(',', ':')).encode('utf-8')).hexdigest()


def _j(root, rel, default=None):
    p = os.path.join(root, rel)
    if not os.path.isfile(p):
        return default
    try:
        return json.load(io.open(p, encoding='utf-8'))
    except Exception:
        return default


def scan_mir_text(text):
    """Count unmapped dependency call sites in an emitted MIR text."""
    counts = dict((name, 0) for name, _, _ in DEPS)
    for ln in (text or "").splitlines():
        if not ln.startswith("unmapped:"):
            continue
        for name, _, _ in DEPS:
            if re.search(r"\b" + re.escape(name) + r"\b", ln):
                counts[name] += 1
    return counts


def check_mir_file(path, root=ROOT, project=None):
    text = io.open(path, encoding="utf-8", errors="replace").read()
    counts = scan_mir_text(text)
    d = _j(root, OUT_REL, {}) or {}
    if project:
        recorded = dict((d.get("project_scans", {}).get(project, {})))
    else:
        recorded = dict((e.get("name"), e.get("call_sites_recorded"))
                        for e in d.get("entries", []))
    drift = [k for k in counts if recorded.get(k) != counts[k]]
    return len(drift) == 0, {"counts": counts, "recorded": recorded, "drift": drift}


def optional_gate(root=ROOT, mir_path=None):
    """Optional CI hook: when external project MIR paths are available, enforce
    drift=0; otherwise report an explicit skip with reason (never silent pass)."""
    if mir_path is not None:
        if not os.path.isfile(mir_path):
            return True, {"skipped": True, "skip_reason": "mir file not found: " + mir_path}
        ok, info = check_mir_file(mir_path, root, 'signal_toolkit_matlab')
        info["skipped"] = False
        info["mir_path"] = mir_path
        return ok, info
    envs = PROJECT_ENVS
    present = [(e, p) for e, p in envs if os.environ.get(e, '')]
    if not present:
        return True, {"skipped": True,
                      "skip_reason": "/".join(e for e, _ in PROJECT_ENVS) + " not set"}
    scans, missing, ok = [], [], True
    for env, proj in present:
        path = os.environ.get(env, '')
        if not os.path.isfile(path):
            missing.append({'project': proj, 'env': env,
                            'skip_reason': 'mir file not found: ' + path})
            continue
        ok1, info1 = check_mir_file(path, root, proj)
        scans.append({'project': proj, 'env': env, 'mir_path': path,
                      'counts': info1['counts'], 'drift': info1['drift']})
        ok = ok and ok1
    if not scans:
        return True, {"skipped": True, "missing": missing,
                      "skip_reason": "; ".join(m['skip_reason'] for m in missing)}
    return ok, {"skipped": False, "scans": scans, "missing": missing}


def build(root=ROOT, generated_at=None):
    ext = _j(root, os.path.join(FS_REL, 'external_projects_ledger.json'), {})
    known_projects = [p.get('name') for p in ext.get('projects', [])]
    project = 'signal_toolkit_matlab' if 'signal_toolkit_matlab' in known_projects else (
        known_projects[0] if known_projects else '')
    entries = []
    for name, sites, why in DEPS:
        entries.append({
            'name': name,
            'project': project,
            'status': 'boundary',
            'counted_in_numeric': False,
            'stub_policy': 'explicit_unimplemented_only',
            'call_sites_recorded': sites,
            'reason': why,
            'bucket': BUCKET_ID,
        })
    body = {
        'schema': 'matlabc-external-dependencies/v1',
        'generated_at': generated_at or time.strftime('%Y-%m-%d %H:%M:%S'),
        'policy': {
            'no_silent_stub': True,
            'count_in_numeric': False,
            'allowed_outcomes': ['explicit_unimplemented', 'dependency_backed_implementation'],
            'forbidden': ['silent_zero', 'silent_identity', 'approx_stub_in_numeric'],
        },
        'entries': entries,
        'project_scans': PROJECT_SCANS,
        'sources': {'external_projects': known_projects},
    }
    body['content_sha256'] = _canon(body)
    return body


def check(root=ROOT):
    p = os.path.join(root, OUT_REL)
    if not os.path.isfile(p):
        return False, {'errors': ['external_dependencies.json missing']}, {}
    try:
        d = json.load(io.open(p, encoding='utf-8'))
    except Exception as exc:
        return False, {'errors': ['invalid json: %s' % exc]}, {}
    errs = []
    if d.get('schema') != 'matlabc-external-dependencies/v1':
        errs.append('schema')
    body = {k: v for k, v in d.items() if k != 'content_sha256'}
    if _canon(body) != d.get('content_sha256'):
        errs.append('content_sha256')
    rebuilt = build(root, generated_at=d.get('generated_at'))
    if rebuilt.get('content_sha256') != d.get('content_sha256'):
        errs.append('source_mismatch')
    entries = d.get('entries', [])
    names = [e.get('name') for e in entries]
    if len(names) != len(set(names)):
        errs.append('duplicate_dependency')
    for want, _, _ in DEPS:
        if want not in names:
            errs.append('missing_dependency:' + want)
    ext = _j(root, os.path.join(FS_REL, 'external_projects_ledger.json'), {})
    known = set(p.get('name') for p in ext.get('projects', []))
    buckets = _j(root, os.path.join(FS_REL, 'runtime_contracts', 'boundary_buckets.json'), {})
    bids = set(e.get('id') for e in buckets.get('entries', []))
    if BUCKET_ID not in bids:
        errs.append('bucket_missing:' + BUCKET_ID)
    for e in entries:
        if e.get('counted_in_numeric') is not False:
            errs.append('counted_in_numeric:' + str(e.get('name')))
        if e.get('stub_policy') != 'explicit_unimplemented_only':
            errs.append('stub_policy:' + str(e.get('name')))
        if e.get('project') and e.get('project') not in known:
            errs.append('unknown_project:' + str(e.get('project')))
    pol = d.get('policy', {})
    if pol.get('no_silent_stub') is not True or pol.get('count_in_numeric') is not False:
        errs.append('policy_flags')
    ps = d.get('project_scans', {})
    for proj, want in PROJECT_SCANS.items():
        got = ps.get(proj, {})
        for name, _, _ in DEPS:
            if got.get(name) != want.get(name):
                errs.append('project_scan:' + proj + ':' + name)
                break
    doc = os.path.join(root, 'docs', 'RUNTIME_CONTRACT.md')
    if os.path.isfile(doc):
        txt = io.open(doc, encoding='utf-8', errors='replace').read()
        if BUCKET_ID not in txt or '禁止静默映射' not in txt:
            errs.append('doc_policy_missing')
    info = {'dependencies': len(entries), 'bucket': BUCKET_ID,
            'all_no_silent_stub': all(e.get('counted_in_numeric') is False for e in entries),
            'errors': errs}
    return len(errs) == 0, info, d


def selftest_red(root=ROOT):
    tmp = tempfile.mkdtemp(prefix='extdeps_red_')
    try:
        dst = os.path.join(tmp, FS_REL)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copytree(os.path.join(root, FS_REL), dst)
        sd = os.path.join(root, 'docs', 'RUNTIME_CONTRACT.md')
        dd = os.path.join(tmp, 'docs', 'RUNTIME_CONTRACT.md')
        if os.path.isfile(sd):
            os.makedirs(os.path.dirname(dd), exist_ok=True)
            shutil.copyfile(sd, dd)
        mp = os.path.join(dst, 'external_dependencies.json')
        orig = io.open(mp, 'rb').read()
        clean_ok = check(tmp)[0]

        def mutate(fn):
            d = json.loads(orig.decode('utf-8'))
            fn(d)
            d['content_sha256'] = _canon({k: v for k, v in d.items() if k != 'content_sha256'})
            io.open(mp, 'w', encoding='utf-8', newline='\n').write(
                json.dumps(d, ensure_ascii=False, indent=2) + '\n')

        try:
            mutate(lambda d: d['entries'][0].__setitem__('counted_in_numeric', True))
            ok, info, _ = check(tmp)
            counted_caught = (not ok) and any('counted_in_numeric' in x for x in info.get('errors', []))
        finally:
            io.open(mp, 'wb').write(orig)
        try:
            mutate(lambda d: d['entries'].pop(0))
            ok, info, _ = check(tmp)
            gap_caught = (not ok) and any('missing_dependency' in x for x in info.get('errors', []))
        finally:
            io.open(mp, 'wb').write(orig)
        restored = check(tmp)[0]
        sc = scan_mir_text("unmapped:op:OP-INDEX:__t:fft:signal\nunmapped:x=hilbert(signal);\n")
        scan_ok = sc.get('fft') == 1 and sc.get('hilbert') == 1 and sc.get('randn') == 0
        dm = os.path.join(tmp, 'drift.mir')
        io.open(dm, 'w', encoding='utf-8', newline='\n').write(
            "unmapped:x=fft(a);\nunmapped:y=fft(b);\n")
        okd, _infod = optional_gate(tmp, dm)
        drift_caught = not okd
        checks = {'clean_ok': clean_ok, 'counted_numeric_caught': counted_caught,
                  'coverage_gap_caught': gap_caught, 'scan_ok': scan_ok,
                  'mir_drift_caught': drift_caught,
                  'clean_restored': restored}
        return all(checks.values()), checks
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    if '--write' in argv:
        body = build()
        io.open(os.path.join(ROOT, OUT_REL), 'w', encoding='utf-8', newline='\n').write(
            json.dumps(body, ensure_ascii=False, indent=2) + '\n')
        print('EXTERNAL-DEPS:', {'dependencies': len(body['entries']),
                                 'sha16': body['content_sha256'][:16]})
        return 0
    if '--scan-mir' in argv:
        i = argv.index('--scan-mir')
        path = argv[i + 1] if i + 1 < len(argv) else ''
        if not path or not os.path.isfile(path):
            print('EXTERNAL-DEPS-SCAN: missing mir file')
            return 2
        proj = None
        if '--project' in argv:
            j = argv.index('--project')
            proj = argv[j + 1] if j + 1 < len(argv) else None
        ok, info = check_mir_file(path, ROOT, proj)
        print('EXTERNAL-DEPS-SCAN:', dict(info, project=proj, ok=ok))
        return 0 if ok else 1
    if '--selftest-red' in argv:
        ok, checks = selftest_red()
        print('EXTERNAL-DEPS-SELFTEST-RED:', dict(checks, ok=ok))
        return 0 if ok else 1
    ok, info, _ = check()
    print('EXTERNAL-DEPS:', dict(info, ok=ok))
    return 0 if ok else 1


if __name__ == '__main__':
    raise SystemExit(main())
