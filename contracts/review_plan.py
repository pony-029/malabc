# -*- coding: utf-8 -*-
"""review_plan.py - 到期复评清单（boundary_buckets + unsupported.registry 汇总）。"""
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
RC_REL = os.path.join(FS_REL, 'runtime_contracts')
OUT_REL = os.path.join(RC_REL, 'review_plan.json')
TRUTH_REL = os.path.join(RC_REL, 'truth_sources.json')


def _canon(obj):
    return hashlib.sha256(json.dumps(obj, ensure_ascii=False, sort_keys=True,
                                    separators=(',', ':')).encode('utf-8')).hexdigest()


def _j(path, default=None):
    if not os.path.isfile(path):
        return default
    try:
        return json.load(io.open(path, encoding='utf-8'))
    except Exception:
        return default


def _days_left(date_str):
    try:
        d = datetime.date.fromisoformat(date_str)
    except Exception:
        return None
    return (d - datetime.date.today()).days


def build(root=ROOT, generated_at=None):
    buckets = _j(os.path.join(root, RC_REL, 'boundary_buckets.json'), {}) or {}
    reg = _j(os.path.join(root, RC_REL, 'unsupported.registry.json'), {}) or {}
    by_id = dict((e.get('id'), e) for e in buckets.get('entries', []))
    entries = []
    by_review = {}
    for e in buckets.get('entries', []):
        it = {
            'id': e.get('id'), 'sources': ['bucket'],
            'bucket': e.get('bucket'), 'owner': e.get('owner'),
            're_eval_date': e.get('re_eval_date'),
            'reason': e.get('reason', ''),
            'refs': e.get('refs', []),
            'review_status': 'pending',
        }
        entries.append(it)
        by_review[e.get('id')] = it
    for e in reg.get('entries', []):
        bid = e.get('id')
        if bid in by_review:
            by_review[bid]['sources'].append('registry')
            by_review[bid]['identifier'] = e.get('identifier')
            by_review[bid]['source_pattern'] = e.get('source_pattern')
            if e.get('reason'):
                by_review[bid]['reason'] = e.get('reason')
        else:
            b = by_id.get(bid, {})
            entries.append({
                'id': bid, 'sources': ['registry'],
                'bucket': b.get('bucket', 'design_boundary'),
                'owner': e.get('owner') or b.get('owner'),
                're_eval_date': b.get('re_eval_date') or e.get('re_eval_date'),
                'reason': e.get('reason', b.get('reason', '')),
                'identifier': e.get('identifier'),
                'source_pattern': e.get('source_pattern'),
                'review_status': 'pending',
            })
    entries.sort(key=lambda x: (str(x.get('re_eval_date')), str(x.get('owner')), str(x.get('id'))))
    dates = [e.get('re_eval_date') for e in entries if e.get('re_eval_date')]
    next_date = min(dates) if dates else ''
    body = {
        'schema': 'matlabc-review-plan/v1',
        'generated_at': generated_at or datetime.datetime.now().strftime('%Y-%m-%d %H:%M:%S'),
        'next_review_date': next_date,
        'policy': {
            'no_guessing_without_truth': True,
            'all_entries_require_review_by_date': True,
            'allowed_review_status': ['pending', 'reviewed', 'deferred', 'accepted', 'closed'],
            'review_valid_days': 30,
        },
        'summary': {
            'entries': len(entries),
            'buckets': len(buckets.get('entries', [])),
            'registry': len(reg.get('entries', [])),
            'owners': sorted(set(e.get('owner') for e in entries if e.get('owner'))),
        },
        'entries': entries,
    }
    body['content_sha256'] = _canon(body)
    return body


def truth_problems(root=ROOT):
    pth = os.path.join(root, TRUTH_REL)
    if not os.path.isfile(pth):
        return ['truth_sources.json missing'], 0
    try:
        t = json.load(io.open(pth, encoding='utf-8'))
    except Exception as exc:
        return ['truth invalid json: %s' % exc], 0
    errs = []
    if t.get('schema') != 'matlabc-truth-sources/v1':
        errs.append('truth schema')
    body = dict((k, v) for k, v in t.items() if k != 'content_sha256')
    if _canon(body) != t.get('content_sha256'):
        errs.append('truth content_sha256')
    pol = t.get('policy', {})
    if pol.get('no_guessing_without_truth') is not True:
        errs.append('truth policy')
    allowed = set(pol.get('allowed_source_types', []))
    cases = set()
    fs = _j(os.path.join(root, RC_REL, 'failure_samples.json'), {}) or {}
    for c in fs.get('cases', []):
        cases.add(c.get('id'))
    srcs = t.get('sources', [])
    if not srcs:
        errs.append('truth sources empty')
    src_ids = set(s.get('id') for s in srcs)
    for c in fs.get('cases', []):
        ts = c.get('truth_source')
        if ts and ts not in src_ids:
            errs.append('truth missing case truth_source:' + str(ts))
    for s in srcs:
        if s.get('source_type') not in allowed:
            errs.append('truth bad source_type:' + str(s.get('id')))
        if s.get('case_id') not in cases:
            errs.append('truth missing case:' + str(s.get('case_id')))
        if not isinstance(s.get('expected'), dict) or not s.get('expected'):
            errs.append('truth missing expected:' + str(s.get('id')))
        if not s.get('derivation'):
            errs.append('truth missing derivation:' + str(s.get('id')))
    return ['truth:' + e for e in errs], len(srcs)


def check(root=ROOT):
    p = os.path.join(root, OUT_REL)
    if not os.path.isfile(p):
        return False, {'errors': ['review_plan.json missing']}, {}
    try:
        d = json.load(io.open(p, encoding='utf-8'))
    except Exception as exc:
        return False, {'errors': ['invalid json: %s' % exc]}, {}
    errs = []
    if d.get('schema') != 'matlabc-review-plan/v1':
        errs.append('schema')
    body = dict((k, v) for k, v in d.items() if k != 'content_sha256')
    if _canon(body) != d.get('content_sha256'):
        errs.append('content_sha256')
    rebuilt = build(root, generated_at=d.get('generated_at'))
    norm = json.loads(json.dumps(d))
    for e in norm.get('entries', []):
        if isinstance(e, dict):
            e['review_status'] = 'pending'
            e.pop('reviewed_at', None)
            e.pop('review_note', None)
    norm['content_sha256'] = _canon(dict((k, v) for k, v in norm.items()
                                         if k != 'content_sha256'))
    if rebuilt.get('content_sha256') != norm.get('content_sha256'):
        errs.append('source_mismatch')
    entries = d.get('entries', [])
    ids = [e.get('id') for e in entries]
    if len(ids) != len(set(ids)):
        errs.append('duplicate_id')
    for e in entries:
        if not e.get('owner'):
            errs.append('missing_owner:' + str(e.get('id')))
        if not e.get('re_eval_date'):
            errs.append('missing_re_eval_date:' + str(e.get('id')))
    min_days = _days_left(d.get('next_review_date')) if d.get('next_review_date') else None
    if isinstance(min_days, int) and min_days < 0:
        errs.append('overdue:%d' % min_days)
    pol = d.get('policy', {})
    if pol.get('no_guessing_without_truth') is not True:
        errs.append('truth_policy_missing')
    allowed = set(pol.get('allowed_review_status', []))
    pending = 0
    reviewed = 0
    min_expiry = None
    today = datetime.date.today()
    valid_days = pol.get('review_valid_days', 30)
    for e in entries:
        st = e.get('review_status')
        if st not in allowed:
            errs.append('bad_review_status:' + str(e.get('id')))
        if st == 'pending':
            pending += 1
        if st == 'reviewed':
            reviewed += 1
            ra = str(e.get('reviewed_at') or '')
            try:
                rd = datetime.date.fromisoformat(ra[:10])
            except Exception:
                errs.append('review_missing_at:' + str(e.get('id')))
                continue
            expiry = rd + datetime.timedelta(days=valid_days)
            if min_expiry is None or expiry < min_expiry:
                min_expiry = expiry
            if today > expiry:
                errs.append('review_expired:' + str(e.get('id')))
    if isinstance(min_days, int) and min_days < 0 and pending:
        errs.append('unreviewed_after_due:%d' % pending)
    terrs, tn = truth_problems(root)
    errs.extend(terrs)
    info = {
        'entries': len(entries),
        'buckets': d.get('summary', {}).get('buckets'),
        'registry': d.get('summary', {}).get('registry'),
        'next_review_date': d.get('next_review_date'),
        'min_days_left': min_days,
        'truth_sources': tn,
        'truth_ok': len(terrs) == 0,
        'pending': pending,
        'reviewed': reviewed,
        'review_expires_at': min_expiry.isoformat() if min_expiry else '',
        'min_review_days_left': (min_expiry - today).days if min_expiry else None,
        'errors': errs,
    }
    return len(errs) == 0, info, d


def apply_review(root=ROOT, rid='', status='', note=''):
    """Write one review transition into review_plan.json and re-seal content_sha."""
    p = os.path.join(root, OUT_REL)
    d = json.load(io.open(p, encoding='utf-8'))
    allowed = d.get('policy', {}).get('allowed_review_status', [])
    if status not in allowed:
        raise ValueError('bad review status: %r' % status)
    hit = None
    for e in d.get('entries', []):
        if e.get('id') == rid:
            hit = e
            break
    if hit is None:
        raise KeyError('review id not found: %s' % rid)
    hit['review_status'] = status
    hit['reviewed_at'] = time.strftime('%Y-%m-%d %H:%M:%S')
    if note:
        hit['review_note'] = note
    body = dict((k, v) for k, v in d.items() if k != 'content_sha256')
    d['content_sha256'] = _canon(body)
    io.open(p, 'w', encoding='utf-8', newline='\n').write(
        json.dumps(d, ensure_ascii=False, indent=2) + '\n')
    return hit


def selftest_red(root=ROOT):
    tmp = tempfile.mkdtemp(prefix='reviewplan_red_')
    try:
        dst = os.path.join(tmp, FS_REL)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copytree(os.path.join(root, FS_REL), dst)
        mp = os.path.join(dst, 'runtime_contracts', 'review_plan.json')
        orig = io.open(mp, 'rb').read()
        clean_ok = check(tmp)[0]

        def mutate(fn):
            d = json.loads(orig.decode('utf-8'))
            fn(d)
            fn_body = dict((k, v) for k, v in d.items() if k != 'content_sha256')
            d['content_sha256'] = _canon(fn_body)
            io.open(mp, 'w', encoding='utf-8', newline='\n').write(
                json.dumps(d, ensure_ascii=False, indent=2) + '\n')

        try:
            mutate(lambda d: d['entries'][1].__setitem__('re_eval_date', '2000-01-01'))
            ok, info, _ = check(tmp)
            date_caught = (not ok) and any(('source_mismatch' in x or 'overdue' in x)
                                           for x in info.get('errors', []))
        finally:
            io.open(mp, 'wb').write(orig)
        try:
            mutate(lambda d: d['entries'].pop(0))
            ok, info, _ = check(tmp)
            gap_caught = (not ok) and any('source_mismatch' in x for x in info.get('errors', []))
        finally:
            io.open(mp, 'wb').write(orig)
        tp = os.path.join(dst, 'runtime_contracts', 'truth_sources.json')
        origt = io.open(tp, 'rb').read()
        try:
            td = json.loads(origt.decode('utf-8'))
            td['sources'][0]['source_type'] = 'unverified_guess'
            td['content_sha256'] = _canon(dict((k, v) for k, v in td.items() if k != 'content_sha256'))
            io.open(tp, 'w', encoding='utf-8', newline='\n').write(
                json.dumps(td, ensure_ascii=False, indent=2) + '\n')
            ok, info, _ = check(tmp)
            truth_caught = (not ok) and any('truth bad source_type' in x for x in info.get('errors', []))
        finally:
            io.open(tp, 'wb').write(origt)
        try:
            def set_reviewed(d):
                e = d['entries'][0]
                e['review_status'] = 'reviewed'
                e['reviewed_at'] = datetime.date.today().isoformat() + ' 00:00:00'
            mutate(set_reviewed)
            reviewed_ok = check(tmp)[0]
        finally:
            io.open(mp, 'wb').write(orig)
        try:
            def set_expired(d):
                e = d['entries'][0]
                e['review_status'] = 'reviewed'
                e['reviewed_at'] = '2000-01-01 00:00:00'
            mutate(set_expired)
            ok, info, _ = check(tmp)
            expired_caught = (not ok) and any('review_expired' in x for x in info.get('errors', []))
        finally:
            io.open(mp, 'wb').write(orig)
        try:
            mutate(lambda d: d['entries'][0].__setitem__('review_status', 'bogus'))
            ok, info, _ = check(tmp)
            bad_status_caught = (not ok) and any('bad_review_status' in x for x in info.get('errors', []))
        finally:
            io.open(mp, 'wb').write(orig)
        def overdue(d):
            d['next_review_date'] = '2000-01-01'
            for e in d['entries']:
                e['review_status'] = 'pending'
        try:
            mutate(overdue)
            ok, info, _ = check(tmp)
            overdue_caught = (not ok) and any('unreviewed_after_due' in x for x in info.get('errors', []))
        finally:
            io.open(mp, 'wb').write(orig)
        try:
            apply_review(tmp, 'C-RANGE-STEP3', 'deferred', 'selftest transition')
            apply_ok = check(tmp)[0]
        finally:
            io.open(mp, 'wb').write(orig)
        restored = check(tmp)[0]
        checks = {'clean_ok': clean_ok, 'date_tamper_caught': date_caught,
                  'coverage_gap_caught': gap_caught,
                  'truth_tamper_caught': truth_caught,
                  'reviewed_transition_ok': reviewed_ok,
                  'review_expired_caught': expired_caught,
                  'bad_status_caught': bad_status_caught,
                  'overdue_pending_caught': overdue_caught,
                  'apply_review_ok': apply_ok,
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
        print('REVIEW-PLAN:', {'entries': len(body['entries']),
                              'sha16': body['content_sha256'][:16]})
        return 0
    if '--review-all' in argv:
        st = 'reviewed'
        if '--status' in argv and argv.index('--status') + 1 < len(argv):
            st = argv[argv.index('--status') + 1]
        note = ''
        if '--note' in argv and argv.index('--note') + 1 < len(argv):
            note = argv[argv.index('--note') + 1]
        d = json.load(io.open(os.path.join(ROOT, OUT_REL), encoding='utf-8'))
        try:
            for e in d.get('entries', []):
                apply_review(ROOT, e['id'], st, note)
        except Exception as exc:
            print('REVIEW-PLAN-REVIEW-ALL: error', exc)
            return 2
        ok, info, _ = check(ROOT)
        print('REVIEW-PLAN-REVIEW-ALL:', {'status': st, 'entries': len(d.get('entries', [])),
                                          'ok': ok, 'errors': info.get('errors', [])})
        return 0 if ok else 1
    if '--review' in argv and '--status' in argv:
        rid = argv[argv.index('--review') + 1] if argv.index('--review') + 1 < len(argv) else ''
        st = argv[argv.index('--status') + 1] if argv.index('--status') + 1 < len(argv) else ''
        note = ''
        if '--note' in argv:
            note = argv[argv.index('--note') + 1] if argv.index('--note') + 1 < len(argv) else ''
        try:
            hit = apply_review(ROOT, rid, st, note)
        except Exception as exc:
            print('REVIEW-PLAN-REVIEW: error', exc)
            return 2
        ok, info, _ = check(ROOT)
        print('REVIEW-PLAN-REVIEW:', {'id': rid, 'status': hit.get('review_status'),
                                      'reviewed_at': hit.get('reviewed_at'),
                                      'ok': ok, 'errors': info.get('errors', [])})
        return 0 if ok else 1
    if '--selftest-red' in argv:
        ok, checks = selftest_red()
        print('REVIEW-PLAN-SELFTEST-RED:', dict(checks, ok=ok))
        return 0 if ok else 1
    ok, info, _ = check()
    print('REVIEW-PLAN:', dict(info, ok=ok))
    return 0 if ok else 1


if __name__ == '__main__':
    raise SystemExit(main())
