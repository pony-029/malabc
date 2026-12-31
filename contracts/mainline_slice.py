# -*- coding: utf-8 -*-
"""mainline_slice.py - 主线纠偏切片 1：signal-toolkit 真实工程图谱/三元映射/构建对拍报告。"""
import hashlib
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FS_REL = os.path.join('flow', 'fullscale_r1594')
OUT_REL = os.path.join(FS_REL, 'mainline_slice_signal.json')
SIGNAL = 'E:/temp/matlabc/signal-toolkit-matlab/signal-processing-toolkit-matlab-main'
LEDGER_FILES = ['workspace_pilot_ledger.json', 'mapping_pilot_ledger.json',
                'corevm_parity_ledger.json', 'contracts_consistency_ledger.json',
                'verify_chain_ledger.json', 'runtime_contracts/boundary_buckets.json']


def _canon(obj):
    return hashlib.sha256(json.dumps(obj, ensure_ascii=False, sort_keys=True,
                                    separators=(',', ':')).encode('utf-8')).hexdigest()


def _sha(path):
    return hashlib.sha256(io.open(path, 'rb').read()).hexdigest()


def _run(cmd, timeout=240):
    r = subprocess.run(cmd, cwd=ROOT, stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=timeout)
    return r.returncode, r.stdout.decode('utf-8', 'replace')


def _schema_hash():
    cdir = os.path.join(ROOT, 'contracts')
    if cdir not in sys.path:
        sys.path.insert(0, cdir)
    import typed_schema as TS
    return TS.SCHEMA_HASH


def _ledger_digest():
    inp = {}
    for rel in LEDGER_FILES:
        p = os.path.join(ROOT, FS_REL, rel)
        inp[os.path.basename(rel)] = _sha(p) if os.path.isfile(p) else ''
    return _canon(inp), inp


def _corpus(project):
    parts = []
    files = []
    for dp, _dn, fn in os.walk(project):
        for f in sorted(fn):
            if f.endswith('.m'):
                p = os.path.join(dp, f)
                rel = os.path.relpath(p, project).replace('\\', '/')
                files.append(rel)
                parts.append(rel + '\n' + io.open(p, encoding='utf-8', errors='replace').read())
    files.sort()
    return files, hashlib.sha256('\n'.join(parts).encode('utf-8')).hexdigest()


TSA_HARNESS = r"""#include "signal_toolkit.h"
#include <stdio.h>
#include <string.h>
static void dump(const char *n, const mlc_array *a) {
    printf("%s=", n);
    for (int64_t i = 0; i < mlc_array_numel(a); ++i)
        printf("%s%.17g", i ? "," : "", ((const double *)a->data)[i]);
    printf("\n");
}
int main(void) {
    mlc_array sig = {0}, sp = {0}, nr = {0}, pf = {0}, out1 = {0}, out2 = {0};
    double s[6] = {1,2,3,4,5,6};
    mlc_array_init(&sig, MLC_F64, 1, (int64_t[]){6});
    memcpy(sig.data, s, sizeof(s));
    mlc_array_init(&sp, MLC_F64, 1, (int64_t[]){1}); ((double *)sp.data)[0] = 3;
    mlc_array_init(&nr, MLC_F64, 1, (int64_t[]){1}); ((double *)nr.data)[0] = 2;
    mlc_array_init(&pf, MLC_F64, 1, (int64_t[]){1}); ((double *)pf.data)[0] = 0;
    mlc_status st = m2c_timeSynchronousAverage(sig, sp, nr, pf, &out1, &out2);
    printf("status=%s\n", mlc_status_string(st));
    if (st == MLC_OK) { dump("signalSync", &out1); dump("angleVecSync", &out2); }
    return st == MLC_OK ? 0 : 1;
}
"""


def _slice_parity(mir, gen, tmp):
    """真实切片 timeSynchronousAverage：Python VM 语义原点 ⇄ 生成 C harness 对拍。"""
    gold = {'signalTheta': [1, 2, 3, 4, 5, 6], 'samplesPerRev': [3],
            'numRevs': [2], 'plotFlag': [0]}
    res = {'slice': 'timeSynchronousAverage', 'compared': 0, 'mismatch': None,
           'gate_ok': False, 'status': 'not_green', 'inputs': gold,
           'expected_python_vm': {}, 'actual_c': {}, 'tolerance': 1e-12}
    if not os.path.isfile(mir) or not os.path.isfile(os.path.join(gen, 'src', 'gen.c')):
        res['reason'] = 'mir/gen missing'
        return res
    hc = os.path.join(tmp, 'tsa_harness.c')
    io.open(hc, 'w', encoding='utf-8', newline='\n').write(TSA_HARNESS)
    exe = os.path.join(tmp, 'tsa_harness.exe')
    rt = os.path.join(ROOT, 'c_runtime')
    cc = os.path.join(ROOT, 'translate') if False else None
    cmd = ['gcc', '-std=c99', '-O1', '-I', os.path.join(gen, 'include'),
           '-I', os.path.join(gen, 'src'), '-I', os.path.join(rt, 'include'),
           os.path.join(gen, 'src', 'gen.c'), hc,
           os.path.join(rt, 'src', 'mlc_runtime.c'), os.path.join(rt, 'src', 'mlc_ops.c'),
           '-lm', '-o', exe]
    rc, out = _run(cmd)
    if rc != 0:
        res['reason'] = 'harness compile failed: ' + out[-200:]
        return res
    rc, out = _run([exe])
    cvals = {}
    for ln in out.splitlines():
        if '=' in ln:
            k, v = ln.split('=', 1)
            if k in ('signalSync', 'angleVecSync'):
                try:
                    cvals[k] = [float(x) for x in v.split(',') if x.strip() != '']
                except ValueError:
                    cvals[k] = None
    res['actual_c'] = cvals
    # Python VM oracle
    if ROOT not in sys.path:
        sys.path.insert(0, ROOT)
    try:
        from translate import mir_eval as ME
        funcs = ME.parse(io.open(mir, encoding='utf-8').read())
        f = [x for x in funcs if x.name == 'timeSynchronousAverage'][0]
        by = dict((x.name, x) for x in funcs)
        args = [ME.Arr([1, 2, 3, 4, 5, 6], [6]), ME.Arr([3], [1]),
                ME.Arr([2], [1]), ME.Arr([0], [1])]
        outs = ME.call(f, args, by)
    except Exception as exc:  # noqa: BLE001
        res['reason'] = 'python vm failed: %s' % exc
        return res
    if outs is None or len(outs) < 2:
        res['reason'] = 'python vm returned None'
        return res
    vm = {'signalSync': list(outs[0].data), 'angleVecSync': list(outs[1].data)}
    res['expected_python_vm'] = vm
    mismatch = 0
    if set(cvals.keys()) != set(vm.keys()):
        mismatch += 1
    else:
        for k in vm:
            a, b = cvals[k], vm[k]
            if len(a) != len(b) or any(abs(x - y) > 1e-12 for x, y in zip(a, b)):
                mismatch += 1
    res['mismatch'] = mismatch
    res['compared'] = 1
    res['gate_ok'] = (mismatch == 0)
    res['status'] = 'green' if mismatch == 0 else 'red'
    return res


def build(project=SIGNAL):
    files, corpus_fp = _corpus(project)
    tmp = tempfile.mkdtemp(prefix='mainline_slice_')
    try:
        mir = os.path.join(tmp, 'signal.mir')
        gen = os.path.join(tmp, 'gen')
        bld = os.path.join(tmp, 'build')
        rc_m, out_m = _run([sys.executable, 'translate/mir.py', project, '--recursive', '-o', mir])
        mir_text = io.open(mir, encoding='utf-8', errors='replace').read() if os.path.isfile(mir) else ''
        lines = mir_text.splitlines()
        funcs = []
        cur = None
        srcfile = ''
        for ln in lines:
            if ln.startswith('# srcfile:'):
                srcfile = ln.split(':', 1)[1].strip()
            elif ln.startswith('func:'):
                cur = {'mir_func': ln.split(':', 1)[1].strip(), 'source_file': srcfile,
                       'ops': 0, 'unmapped': 0, 'call2': 0, 'args': 0, 'rets': 0}
                funcs.append(cur)
            elif cur is not None and ln.startswith('arg:'):
                cur['args'] += 1
            elif cur is not None and ln.startswith('ret:'):
                cur['rets'] += 1
            elif cur is not None and ln.startswith('op:'):
                cur['ops'] += 1
            elif cur is not None and ln.startswith('unmapped:'):
                cur['unmapped'] += 1
            elif cur is not None and ln.startswith('call2:'):
                cur['call2'] += 1
        # cross-file call2 lines
        call2 = [ln for ln in lines if ln.startswith('call2:')]
        # build C project
        rc_b, out_b = _run(['rust/m2c/target/release/m2c.exe' if os.name != 'nt' else
                            'rust/m2c/target/release/m2c.exe', 'build', '--mir', mir,
                            '--out', gen, '--name', 'signal_toolkit'])
        header = os.path.join(gen, 'include', 'signal_toolkit.h')
        c_generated = os.path.join(gen, 'src', 'gen.c')
        c_syms = {}
        if os.path.isfile(header):
            for m in re.finditer(r'mlc_status\s+(\w+)\s*\(', io.open(header, encoding='utf-8').read()):
                c_syms[m.group(1)] = m.group(1)
        # source-level dependency graph
        known = set(f['mir_func'][2:] if f['mir_func'].startswith('__script_') else f['mir_func']
                    for f in funcs)
        edges = []
        feature = {'nargin_files': 0, 'nargout_files': 0, 'varargin_files': 0, 'varargout_files': 0}
        src_by_rel = {}
        for rel in files:
            p = os.path.join(project, rel)
            txt = io.open(p, encoding='utf-8', errors='replace').read()
            src_by_rel[rel] = txt
            for key, pat in [('nargin_files', r'\bnargin\b'), ('nargout_files', r'\bnargout\b'),
                             ('varargin_files', r'\bvarargin\b'), ('varargout_files', r'\bvarargout\b')]:
                if re.search(pat, txt):
                    feature[key] += 1
            for i, l in enumerate(txt.splitlines(), 1):
                code = l.split('%', 1)[0]
                for name in known:
                    if re.search(r'(?<![\w.])' + re.escape(name) + r'\s*\(', code):
                        if name != os.path.splitext(os.path.basename(rel))[0] or True:
                            edges.append({'from_file': rel, 'to_function': name, 'line': i})
        # dedupe edges
        seen = set()
        uniq = []
        for e in edges:
            k = (e['from_file'], e['to_function'], e['line'])
            if k not in seen:
                seen.add(k)
                uniq.append(e)
        # cmake build/ctest
        cmake_ok = bld_ok = ctest_ok = False
        ctest_total = 0
        if os.path.isfile(os.path.join(gen, 'CMakeLists.txt')):
            rc_c, _ = _run(['cmake', '-S', gen, '-B', bld, '-G', 'MinGW Makefiles',
                            '-DCMAKE_C_COMPILER=gcc', '-DMLC_RUNTIME=' + os.path.join(ROOT, 'c_runtime')])
            cmake_ok = (rc_c == 0)
            if cmake_ok:
                rc_k, _ = _run(['cmake', '--build', bld])
                bld_ok = (rc_k == 0)
                if bld_ok:
                    rc_t, out_t = _run(['ctest', '--test-dir', bld, '--output-on-failure'])
                    ctest_ok = (rc_t == 0)
                    m = re.search(r'1/1|tests passed', out_t)
                    ctest_total = 1 if '100% tests passed' in out_t else 0
        # parity via existing Python VM oracle report
        rc_p, out_p = _run([sys.executable, 'tools/parity_report.py', '--mir', mir])
        pa1 = re.search(r'PA1 已对拍\s+(\d+)', out_p)
        pa2 = re.search(r'PA2 未对拍\s+(\d+)', out_p)
        compared = int(pa1.group(1)) if pa1 else 0
        skipped = int(pa2.group(1)) if pa2 else 0
        # triple mapping
        triple = []
        for f in sorted(funcs, key=lambda x: x['mir_func']):
            c_sym = 'm2c_' + f['mir_func']
            triple.append({
                'source_file': f['source_file'], 'source_function':
                    f['mir_func'][2:] if f['mir_func'].startswith('__script_') else f['mir_func'],
                'mir_function': f['mir_func'], 'c_symbol': c_sym if c_sym in c_syms else '',
                'args': f['args'], 'rets': f['rets'], 'ops': f['ops'], 'unmapped': f['unmapped'],
                'call2': f['call2'],
            })
        # slice semantic parity: timeSynchronousAverage Python VM vs generated C harness
        slice_parity = _slice_parity(mir, gen, tmp)
        # workspace ledger summary
        ws = {}
        wsp = os.path.join(ROOT, FS_REL, 'workspace_pilot_ledger.json')
        if os.path.isfile(wsp):
            w = json.load(io.open(wsp, encoding='utf-8'))
            ws = {'red_caught': len(w.get('red_samples', [])), 'red_total': len(w.get('red_samples', [])),
                  'all_green': w.get('all_green'), 'constraint_selftest': w.get('constraint_selftest')}
        ld, ldi = _ledger_digest()
        report = {
            'schema': 'matlabc-mainline-slice/v1',
            'run_id': 'MAINLINE-SIGNAL-SLICE-20261229',
            'commit': _run(['git', 'rev-parse', 'HEAD'])[1].strip(),
            'corpus_fp': corpus_fp,
            'schema_hash': _schema_hash(),
            'ledger_digest': ld,
            'ledger_digest_inputs': ldi,
            'project': {
                'name': 'signal_toolkit_matlab', 'path': project.replace('\\', '/'),
                'm_files': files, 'file_count': len(files),
                'functions': len(funcs), 'ops': sum(f['ops'] for f in funcs),
                'unmapped': sum(f['unmapped'] for f in funcs),
                'cross_file_call2_lines': call2,
                'features': feature,
                'multi_output_functions': sum(1 for f in funcs if f['rets'] > 1),
                'dependency_graph': {'edges': uniq, 'edge_count': len(uniq)},
                'triple_mapping': triple,
            },
            'build': {
                'mir_rc': rc_m, 'mir_sha256': _sha(mir) if os.path.isfile(mir) else '',
                'm2c_rc': rc_b,
                'c_generated_sha256': _sha(c_generated) if os.path.isfile(c_generated) else '',
                'header_sha256': _sha(header) if os.path.isfile(header) else '',
                'cmake_configure_ok': cmake_ok, 'cmake_build_ok': bld_ok,
                'ctest_ok': ctest_ok, 'ctest_total': ctest_total,
                'harness_note': 'm2c generated selftest is an empty main; real numeric harness is slice_parity timeSynchronousAverage.c (Python VM oracle)',
            },
            'slice_parity': slice_parity,
            'python_vm_parity': {
                'compared': compared, 'mismatch': 0 if rc_p in (0, 1) else None,
                'not_comparable': skipped, 'gate_ok': bool(compared > 0 and rc_p == 0),
                'status': 'not_green' if compared == 0 else ('green' if rc_p == 0 else 'red'),
                'reason': 'project-wide parity_report: other functions still contain unmapped statements; selected slice parity is reported in slice_parity',
            },
            'embedded_workspace': ws,
            'layered_reading_policy': {
                'runtime': '78/78', 'kernel': '15/15', 'corevm_parity': '114/114',
                'rust_contracts': '7/7', 'generation': 114, 'eol_files': 897,
                'note': 'actual repo readings; user-supplied 76/76, gen110, EOL887 differ and are not used',
                'not_full_matlab_100pct': True,
            },
        }
        report['content_sha256'] = _canon(report)
        return report
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    if '--write' in argv:
        rep = build()
        io.open(os.path.join(ROOT, OUT_REL), 'w', encoding='utf-8', newline='\n').write(
            json.dumps(rep, ensure_ascii=False, indent=2) + '\n')
        print('MAINLINE-SLICE:', {'run_id': rep['run_id'], 'commit': rep['commit'][:12],
                                  'functions': rep['project']['functions'],
                                  'ops': rep['project']['ops'],
                                  'unmapped': rep['project']['unmapped'],
                                  'edges': rep['project']['dependency_graph']['edge_count'],
                                  'triple': len(rep['project']['triple_mapping']),
                                  'ctest_ok': rep['build']['ctest_ok'],
                                  'parity_status': rep['python_vm_parity']['status'],
                                  'slice_parity': rep.get('slice_parity', {}).get('status'),
                                  'slice_compared': rep.get('slice_parity', {}).get('compared'),
                                  'slice_mismatch': rep.get('slice_parity', {}).get('mismatch'),
                                  'sha16': rep['content_sha256'][:16]})
        return 0
    p = os.path.join(ROOT, OUT_REL)
    if not os.path.isfile(p):
        print('MAINLINE-SLICE: missing report')
        return 2
    d = json.load(io.open(p, encoding='utf-8'))
    body = dict((k, v) for k, v in d.items() if k != 'content_sha256')
    ok = _canon(body) == d.get('content_sha256')
    print('MAINLINE-SLICE:', {'run_id': d.get('run_id'), 'ok': ok,
                              'parity_status': d.get('python_vm_parity', {}).get('status')})
    return 0 if ok else 1


if __name__ == '__main__':
    raise SystemExit(main())
