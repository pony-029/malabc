# -*- coding: utf-8 -*-
"""stage6_freeze.py - Stage6 冻结清单：确定性重建 + 字段反向注入自证。"""
import copy
import hashlib
import io
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FS_REL = os.path.join('flow', 'fullscale_r1594')
MANIFEST_REL = os.path.join(FS_REL, 'stage6_frozen_manifest.json')
SNAPSHOT_REL = os.path.join(FS_REL, 'stage6_closure44_snapshot.json')
TAG = 'r1594-stage6-closure-44'
LEDGER_FILES = ['workspace_pilot_ledger.json', 'mapping_pilot_ledger.json',
                'corevm_parity_ledger.json', 'contracts_consistency_ledger.json',
                'verify_chain_ledger.json', 'runtime_contracts/boundary_buckets.json']


def _canon(obj):
    return hashlib.sha256(json.dumps(obj, ensure_ascii=False, sort_keys=True,
                                    separators=(',', ':')).encode('utf-8')).hexdigest()


def _sha_file(p):
    return hashlib.sha256(io.open(p, 'rb').read()).hexdigest()


def _j(path, default=None):
    if not os.path.isfile(path):
        return default
    return json.load(io.open(path, encoding='utf-8'))


def _git_bytes(root, *args):
    r = subprocess.run(['git'] + list(args), cwd=root, stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, timeout=30)
    return r.stdout if r.returncode == 0 else b''


def _git(root, *args):
    r = subprocess.run(['git'] + list(args), cwd=root, stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, timeout=30)
    if r.returncode != 0:
        return None
    return r.stdout.decode('utf-8', 'replace').strip()


def _schema_hash(root):
    cdir = os.path.join(root, 'contracts')
    if cdir not in sys.path:
        sys.path.insert(0, cdir)
    import typed_schema as TS
    return TS.SCHEMA_HASH


def build(root=ROOT):
    tag_commit = _git(root, 'rev-list', '-n', '1', TAG) or ''
    ref = tag_commit or TAG
    snap_bytes = _git_bytes(root, 'show', ref + ':' + SNAPSHOT_REL.replace('\\', '/'))
    snap = json.loads(snap_bytes.decode('utf-8')) if snap_bytes else {}
    inp = {}
    for rel in LEDGER_FILES:
        b = _git_bytes(root, 'show', ref + ':' + os.path.join(FS_REL, rel).replace('\\', '/'))
        inp[os.path.basename(rel)] = hashlib.sha256(b).hexdigest() if b else ''
    ld = _canon(inp)
    hist = []
    hb = _git_bytes(root, 'show', ref + ':' + os.path.join(FS_REL, 'verify_chain_history.jsonl').replace('\\', '/'))
    if hb:
        hist = [json.loads(x) for x in hb.decode('utf-8').splitlines() if x.strip()]
    last = hist[-1] if hist else {}
    body = {
        'schema': 'matlabc-stage6-freeze/v1',
        'stage': 'Stage6',
        'frozen': True,
        'locked_tag': TAG,
        'locked_commit': tag_commit,
        'implementation_commit': snap.get('commit', ''),
        'run_id': snap.get('run_id', ''),
        'corpus_fp': snap.get('corpus_fp', ''),
        'schema_hash': snap.get('schema_hash', ''),
        'snapshot_sha256': hashlib.sha256(snap_bytes).hexdigest() if snap_bytes else '',
        'ledger_digest': ld,
        'ledger_digest_inputs': inp,
        'verify_chain': {
            'generation': last.get('generation'),
            'chain_sha256': last.get('chain_sha256'),
            'all_green': last.get('all_green'),
        },
    }
    body['manifest_sha256'] = _canon(body)
    return body


def verify(man, expected):
    errs = []
    for k in ('schema', 'stage', 'frozen', 'locked_tag', 'locked_commit',
              'implementation_commit', 'run_id', 'corpus_fp', 'schema_hash',
              'snapshot_sha256', 'ledger_digest', 'ledger_digest_inputs'):
        if man.get(k) != expected.get(k):
            errs.append('mismatch:' + k)
    if man.get('manifest_sha256') != _canon(dict((k, v) for k, v in expected.items()
                                                 if k != 'manifest_sha256')):
        # expected's own manifest hash: recompute from man-like body excluding hash
        pass
    want = _canon(dict((k, v) for k, v in man.items() if k != 'manifest_sha256'))
    if man.get('manifest_sha256') != want:
        errs.append('manifest_sha256')
    return errs


def check(root=ROOT):
    p = os.path.join(root, MANIFEST_REL)
    if not os.path.isfile(p):
        return False, {'errors': ['manifest missing']}, {}
    try:
        man = json.load(io.open(p, encoding='utf-8'))
    except Exception as exc:
        return False, {'errors': ['invalid json: %s' % exc]}, {}
    exp = build(root)
    errs = verify(man, exp)
    # git binding: tag points to locked commit; impl commit is ancestor of tag commit
    tag_commit = _git(root, 'rev-list', '-n', '1', TAG)
    if not tag_commit:
        errs.append('tag_missing:' + TAG)
    elif man.get('locked_commit') != tag_commit:
        errs.append('tag_commit_mismatch')
    impl = man.get('implementation_commit', '')
    if impl and tag_commit:
        r = subprocess.run(['git', 'merge-base', '--is-ancestor', impl, tag_commit],
                           cwd=root, stdin=subprocess.DEVNULL,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=30)
        if r.returncode != 0:
            errs.append('impl_not_ancestor')
    info = {'tag': TAG, 'locked_commit': man.get('locked_commit'),
            'implementation_commit': impl,
            'schema_hash16': str(man.get('schema_hash', ''))[:16],
            'ledger_digest16': str(man.get('ledger_digest', ''))[:16],
            'errors': errs}
    return len(errs) == 0, info, man


def _flip_hex(s):
    s = str(s)
    for i, ch in enumerate(s):
        if ch in '0123456789abcdef':
            return s[:i] + ('0' if ch != '0' else '1') + s[i + 1:]
    return s + '0'


def selftest_red(root=ROOT):
    p = os.path.join(root, MANIFEST_REL)
    base = json.load(io.open(p, encoding='utf-8'))
    exp = build(root)

    def reseal(d):
        d['manifest_sha256'] = _canon(dict((k, v) for k, v in d.items()
                                          if k != 'manifest_sha256'))

    def caught(mut, key):
        d = copy.deepcopy(base)
        mut(d)
        reseal(d)
        errs = verify(d, exp)
        return any(e == 'mismatch:' + key or e.startswith('mismatch:' + key)
                   for e in errs)

    checks = {
        'clean_ok': verify(base, exp) == [],
        'schema_hash_tamper_caught': caught(
            lambda d: d.__setitem__('schema_hash', _flip_hex(d['schema_hash'])), 'schema_hash'),
        'ledger_digest_tamper_caught': caught(
            lambda d: d.__setitem__('ledger_digest', _flip_hex(d['ledger_digest'])), 'ledger_digest'),
        'snapshot_sha_tamper_caught': caught(
            lambda d: d.__setitem__('snapshot_sha256', _flip_hex(d['snapshot_sha256'])), 'snapshot_sha256'),
        'ledger_input_tamper_caught': caught(
            lambda d: d['ledger_digest_inputs'].__setitem__(
                'boundary_buckets.json', _flip_hex(d['ledger_digest_inputs']['boundary_buckets.json'])),
            'ledger_digest_inputs'),
        'locked_commit_tamper_caught': caught(
            lambda d: d.__setitem__('locked_commit', _flip_hex(d['locked_commit'])), 'locked_commit'),
    }
    d = copy.deepcopy(base)
    d['schema_hash'] = _flip_hex(d['schema_hash'])  # do not re-seal manifest_sha
    checks['unsealed_tamper_caught'] = 'manifest_sha256' in verify(d, exp)
    return all(checks.values()), checks


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    if '--write' in argv:
        body = build()
        io.open(os.path.join(ROOT, MANIFEST_REL), 'w', encoding='utf-8', newline='\n').write(
            json.dumps(body, ensure_ascii=False, indent=2) + '\n')
        print('STAGE6-FREEZE:', {'locked_tag': body['locked_tag'],
                                 'locked_commit': body['locked_commit'][:12],
                                 'implementation_commit': body['implementation_commit'][:12],
                                 'schema_hash16': body['schema_hash'][:16],
                                 'ledger_digest16': body['ledger_digest'][:16],
                                 'manifest_sha16': body['manifest_sha256'][:16]})
        return 0
    if '--selftest-red' in argv:
        ok, checks = selftest_red()
        print('STAGE6-FREEZE-SELFTEST-RED:', dict(checks, ok=ok))
        return 0 if ok else 1
    ok, info, _ = check()
    print('STAGE6-FREEZE:', dict(info, ok=ok))
    return 0 if ok else 1


if __name__ == '__main__':
    raise SystemExit(main())
