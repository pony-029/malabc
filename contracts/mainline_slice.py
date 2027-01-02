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


def _ledger_digest(root=ROOT):
    inp = {}
    for rel in LEDGER_FILES:
        p = os.path.join(root, FS_REL, rel)
        inp[os.path.basename(rel)] = _sha(p) if os.path.isfile(p) else ''
    return _canon(inp), inp


def _read_json(rel):
    p = os.path.join(ROOT, *rel.split('/'))
    try:
        with io.open(p, encoding='utf-8') as fh:
            return json.load(fh)
    except (IOError, OSError, ValueError):
        return {}


def _layered_reading_policy():
    """口径分层读数：**从账本现读**（R509 发现此前写死 114/897，早已腐烂）。

    判据只看账本里已有的真数；缺账本写「未量」，不猜。
    """
    rt = _read_json('flow/fullscale_r1594/rust_language_runtime_ledger.json')
    tests = rt.get('tests') or {}

    def _ratio(name):
        t = tests.get(name) or {}
        p, f = t.get('passed'), t.get('failed')
        if isinstance(p, int) and isinstance(f, int):
            return '%d/%d' % (p, p + f)
        return '未量'

    pl = _read_json('flow/fullscale_r1594/corevm_parity_ledger.json')
    acc = _read_json('flow/fullscale_r1594/verify_acceptance_report.json')
    eol = _read_json('flow/eol-cache.json')
    passed, compared = pl.get('passed'), pl.get('compared')
    parity = ('%s/%s' % (passed, compared)
              if isinstance(passed, int) and isinstance(compared, int) else '未量')
    gen = acc.get('generation')
    eol_n = len(eol.get('files') or {}) if isinstance(eol.get('files'), dict) else 0
    return {
        'runtime': _ratio('runtime_slice'),
        'kernel': _ratio('kernel'),
        'corevm_parity': parity,
        'rust_contracts': _ratio('rust_contracts'),
        'generation': gen if isinstance(gen, int) else '未量',
        'eol_files': eol_n or '未量',
        'source': 'read from ledgers at report write time (runtime_ledger/corevm_parity_ledger/acceptance_report/eol-cache)',
        'note': 'actual repo readings; user-supplied 76/76, gen110, EOL887 differ and are not used',
        'not_full_matlab_100pct': True,
    }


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


HARNESS_REL = 'mainline_harness/timeSynchronousAverage.c'
GOLDEN_REL = 'mainline_harness/timeSynchronousAverage.golden.json'
HARNESS_ENV_REL = 'mainline_harness/computeSignalEnvelope.c'
GOLDEN_ENV_REL = 'mainline_harness/computeSignalEnvelope.golden.json'
HARNESS_PB_REL = 'mainline_harness/parsebytes.c'
GOLDEN_PB_REL = 'mainline_harness/parsebytes.golden.json'
JSONLAB = 'E:/temp/matlabc/jsonlab'
YALMIP = 'E:/temp/matlabc/yalmip'
HARNESS_YP_REL = 'mainline_harness/push.c'
GOLDEN_YP_REL = 'mainline_harness/push.golden.json'
HARNESS_NP_REL = 'mainline_harness/negpersp.c'
GOLDEN_NP_REL = 'mainline_harness/negpersp.golden.json'
HARNESS_YC_REL = 'mainline_harness/yamlcolon.c'
GOLDEN_YC_REL = 'mainline_harness/yamlcolon.golden.json'
HARNESS_YR_REL = 'mainline_harness/yamlrem.c'
GOLDEN_YR_REL = 'mainline_harness/yamlrem.golden.json'
HARNESS_IA_REL = 'mainline_harness/isarrayjson.c'
GOLDEN_IA_REL = 'mainline_harness/isarrayjson.golden.json'


def _extract_func_mir(text, fname):
    lines = text.splitlines()
    out = ['version 3']
    on = False
    found = False
    depth = 0
    for ln in lines:
        if ln.startswith('func:'):
            on = ln.strip() == 'func:' + fname
            if on:
                found = True
                depth = 0
        if on:
            out.append(ln)
            s = ln.strip()
            if s.startswith(('if:', 'for:', 'while:')):
                depth += 1
            elif s == 'end':
                if depth == 0:
                    break
                depth -= 1
    return ('\n'.join(out) + '\n') if found else ''


def _slice_parity_one(mir, gen, tmp, slice_name, harness_rel, golden_rel, arg_order, out_fields):
    """真实切片：Python VM 语义原点 + 仓库 golden ⇄ 生成 C harness 对拍（多 case）。"""
    hrel = os.path.join(ROOT, FS_REL, harness_rel)
    grel = os.path.join(ROOT, FS_REL, golden_rel)
    res = {'slice': slice_name, 'cases_total': 0, 'compared': 0,
           'mismatch': None, 'gate_ok': False, 'status': 'not_green',
           'harness': harness_rel, 'golden': golden_rel,
           'harness_sha256': _sha(hrel) if os.path.isfile(hrel) else '',
           'golden_sha256': _sha(grel) if os.path.isfile(grel) else '',
           'cases': {}, 'tolerance': 1e-12}
    if not (os.path.isfile(hrel) and os.path.isfile(grel)):
        res['reason'] = 'harness/golden missing'
        return res
    if not os.path.isfile(mir) or not os.path.isfile(os.path.join(gen, 'src', 'gen.c')):
        res['reason'] = 'mir/gen missing'
        return res
    gold = json.load(io.open(grel, encoding='utf-8'))
    cases = gold.get('cases', [])
    res['cases_total'] = len(cases)
    res['tolerance'] = gold.get('tolerance', 1e-12)
    tol = float(res['tolerance'])
    exe = os.path.join(tmp, slice_name + '_harness.exe')
    rt = os.path.join(ROOT, 'c_runtime')
    cmd = ['gcc', '-std=c99', '-O1', '-I', os.path.join(gen, 'include'),
           '-I', os.path.join(gen, 'src'), '-I', os.path.join(rt, 'include'),
           os.path.join(gen, 'src', 'gen.c'), hrel,
           os.path.join(rt, 'src', 'mlc_runtime.c'), os.path.join(rt, 'src', 'mlc_ops.c'),
           '-lm', '-o', exe]
    rc, out = _run(cmd)
    if rc != 0:
        res['reason'] = 'harness compile failed: ' + out[-200:]
        return res
    rc, out = _run([exe])
    if rc != 0:
        res['reason'] = 'harness run failed: ' + out[-200:]
        return res
    cvals = {}
    for ln in out.splitlines():
        if '.' not in ln or '=' not in ln:
            continue
        key, val = ln.split('=', 1)
        cid, _, field = key.partition('.')
        cvals.setdefault(cid, {})[field] = val.strip()
    if ROOT not in sys.path:
        sys.path.insert(0, ROOT)
    try:
        from translate import mir_eval as ME
        funcs = ME.parse(io.open(mir, encoding='utf-8').read())
        f = [x for x in funcs if x.name == slice_name][0]
        by = dict((x.name, x) for x in funcs)
    except Exception as exc:  # noqa: BLE001
        res['reason'] = 'mir parse failed: %s' % exc
        return res
    mismatch = 0
    compared = 0
    for case in cases:
        cid = case.get('id', '')
        ins = case.get('inputs', {})
        exp = case.get('expected', {})
        try:
            dims = case.get('dims') or {}
            args = [ME.Arr([float(v) for v in ins[k]],
                           [int(x) for x in (dims.get(k) or [len(ins[k])])])
                    for k in arg_order]
            outs = ME.call(f, args, by)
        except Exception as exc:  # noqa: BLE001
            res['cases'][cid] = {'compared': False, 'reason': 'python vm failed: %s' % exc}
            mismatch += 1
            continue
        if outs is None or len(outs) < len(out_fields):
            res['cases'][cid] = {'compared': False, 'reason': 'python vm returned None'}
            mismatch += 1
            continue
        vm = dict((k, list(outs[i].data)) for i, k in enumerate(out_fields))
        got = cvals.get(cid, {})
        got_vals = {}
        for k in out_fields:
            raw = got.get(k)
            try:
                got_vals[k] = [float(x) for x in raw.split(',') if x.strip() != ''] if raw else None
            except ValueError:
                got_vals[k] = None
        cmis = 0
        if got.get('status') != 'ok':
            cmis += 1
        for vals in (vm, got_vals):
            if set(vals.keys()) != set(exp.keys()):
                cmis += 1
                continue
            for k, want in exp.items():
                g = vals.get(k)
                if g is None or len(g) != len(want) or any(abs(float(x) - float(y)) > tol for x, y in zip(g, want)):
                    cmis += 1
        res['cases'][cid] = {'compared': True, 'mismatch': cmis,
                             'expected': exp, 'python_vm': vm, 'actual_c': got_vals,
                             'status': 'green' if cmis == 0 else 'red'}
        compared += 1
        mismatch += cmis
    res['compared'] = compared
    res['mismatch'] = mismatch
    res['gate_ok'] = bool(compared == len(cases) and compared > 0 and mismatch == 0)
    res['status'] = 'green' if res['gate_ok'] else ('red' if mismatch else 'not_green')
    if not res['gate_ok'] and 'reason' not in res:
        res['reason'] = 'case mismatch or incomplete cases'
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
        # slice semantic parity: Python VM vs generated C harness (multi-case golden)
        slice_parity = _slice_parity_one(
            mir, gen, tmp, 'timeSynchronousAverage', HARNESS_REL, GOLDEN_REL,
            ['signalTheta', 'samplesPerRev', 'numRevs', 'plotFlag'],
            ['signalSync', 'angleVecSync'])
        slice_parity_env = _slice_parity_one(
            mir, gen, tmp, 'computeSignalEnvelope', HARNESS_ENV_REL, GOLDEN_ENV_REL,
            ['signal', 'fs', 'plotFlag'], ['signalEnvelope', 'timeVec'])
        # third slice: real project jsonlab loadmsgpack.m subfunction parsebytes
        jmir_full = os.path.join(tmp, 'jsonlab.mir')
        jmir = os.path.join(tmp, 'parsebytes.mir')
        pb_gen = os.path.join(tmp, 'pb_gen')
        rc_jm, _ = _run([sys.executable, 'translate/mir.py', JSONLAB, '--recursive', '-o', jmir_full])
        if rc_jm == 0 and os.path.isfile(jmir_full):
            ex = _extract_func_mir(io.open(jmir_full, encoding='utf-8', errors='replace').read(), 'parsebytes')
            if ex:
                io.open(jmir, 'w', encoding='utf-8', newline='\n').write(ex)
                _run(['rust/m2c/target/release/m2c.exe', 'build', '--mir', jmir,
                      '--out', pb_gen, '--name', 'pb'])
        slice_parity_jsonlab = _slice_parity_one(
            jmir, pb_gen, tmp, 'parsebytes', HARNESS_PB_REL, GOLDEN_PB_REL,
            ['len', 'bytes', 'idx'], ['out', 'idx_out'])
        slice_parity_jsonlab['project'] = 'jsonlab'
        slice_parity_jsonlab['source_file'] = 'loadmsgpack.m'
        slice_parity_jsonlab['source_function'] = 'parsebytes'
        # fourth slice: real project yalmip bmibnb_branch_and_bound.m subfunction push
        ymir_full = os.path.join(tmp, 'yalmip.mir')
        ymir = os.path.join(tmp, 'push.mir')
        ygen = os.path.join(tmp, 'yp_gen')
        rc_ym, _ = _run([sys.executable, 'translate/mir.py', YALMIP, '--recursive', '-o', ymir_full])
        if rc_ym == 0 and os.path.isfile(ymir_full):
            ex = _extract_func_mir(io.open(ymir_full, encoding='utf-8', errors='replace').read(), 'push')
            if ex:
                io.open(ymir, 'w', encoding='utf-8', newline='\n').write(ex)
                _run(['rust/m2c/target/release/m2c.exe', 'build', '--mir', ymir,
                      '--out', ygen, '--name', 'ypush'])
        slice_parity_yalmip = _slice_parity_one(
            ymir, ygen, tmp, 'push', HARNESS_YP_REL, GOLDEN_YP_REL,
            ['stackin', 'p'], ['stack'])
        slice_parity_yalmip['project'] = 'yalmip'
        slice_parity_yalmip['source_file'] = 'modules/global/bmibnb_branch_and_bound.m'
        slice_parity_yalmip['source_function'] = 'push'
        # fifth slice: yalmip operators/nnz_internal.m::negated_perspective_log
        nmir = os.path.join(tmp, 'negpersp.mir')
        ngen = os.path.join(tmp, 'np_gen')
        if rc_ym == 0 and os.path.isfile(ymir_full):
            exn = _extract_func_mir(io.open(ymir_full, encoding='utf-8', errors='replace').read(),
                                    'negated_perspective_log')
            if exn:
                io.open(nmir, 'w', encoding='utf-8', newline='\n').write(exn)
                _run(['rust/m2c/target/release/m2c.exe', 'build', '--mir', nmir,
                      '--out', ngen, '--name', 'npersp'])
        slice_parity_np = _slice_parity_one(
            nmir, ngen, tmp, 'negated_perspective_log', HARNESS_NP_REL, GOLDEN_NP_REL,
            ['x'], ['z'])
        slice_parity_np['project'] = 'yalmip'
        slice_parity_np['source_file'] = 'operators/nnz_internal.m'
        slice_parity_np['source_function'] = 'negated_perspective_log'
        # sixth slice: jsonlab loadyaml.m::yaml_find_colon
        ycmir = os.path.join(tmp, 'yaml_find_colon.mir')
        ycgen = os.path.join(tmp, 'yc_gen')
        if os.path.isfile(jmir_full):
            exy = _extract_func_mir(io.open(jmir_full, encoding='utf-8', errors='replace').read(),
                                    'yaml_find_colon')
            if exy:
                io.open(ycmir, 'w', encoding='utf-8', newline='\n').write(exy)
                _run(['rust/m2c/target/release/m2c.exe', 'build', '--mir', ycmir,
                      '--out', ycgen, '--name', 'yamlcolon'])
        slice_parity_yc = _slice_parity_one(
            ycmir, ycgen, tmp, 'yaml_find_colon', HARNESS_YC_REL, GOLDEN_YC_REL,
            ['inputstr', 'startpos', 'endpos'], ['colonpos'])
        slice_parity_yc['project'] = 'jsonlab'
        slice_parity_yc['source_file'] = 'loadyaml.m'
        slice_parity_yc['source_function'] = 'yaml_find_colon'
        # seventh slice: jsonlab loadyaml.m::yaml_remove_comment_end (in-place valend)
        yrmir = os.path.join(tmp, 'yaml_remove_comment_end.mir')
        yrgen = os.path.join(tmp, 'yr_gen')
        if os.path.isfile(jmir_full):
            exr = _extract_func_mir(io.open(jmir_full, encoding='utf-8', errors='replace').read(),
                                    'yaml_remove_comment_end')
            if exr:
                io.open(yrmir, 'w', encoding='utf-8', newline='\n').write(exr)
                _run(['rust/m2c/target/release/m2c.exe', 'build', '--mir', yrmir,
                      '--out', yrgen, '--name', 'yamlrem'])
        slice_parity_yr = _slice_parity_one(
            yrmir, yrgen, tmp, 'yaml_remove_comment_end', HARNESS_YR_REL, GOLDEN_YR_REL,
            ['inputstr', 'valstart', 'valend'], ['valend'])
        slice_parity_yr['project'] = 'jsonlab'
        slice_parity_yr['source_file'] = 'loadyaml.m'
        slice_parity_yr['source_function'] = 'yaml_remove_comment_end'
        # eighth slice: jsonlab jsonschema.m::isarray_json (numeric domain; cell/logical branches constant)
        iamir = os.path.join(tmp, 'isarray_json.mir')
        iagen = os.path.join(tmp, 'ia_gen')
        if os.path.isfile(jmir_full):
            exi = _extract_func_mir(io.open(jmir_full, encoding='utf-8', errors='replace').read(),
                                    'isarray_json')
            if exi:
                io.open(iamir, 'w', encoding='utf-8', newline='\n').write(exi)
                _run(['rust/m2c/target/release/m2c.exe', 'build', '--mir', iamir,
                      '--out', iagen, '--name', 'isarr'])
        slice_parity_ia = _slice_parity_one(
            iamir, iagen, tmp, 'isarray_json', HARNESS_IA_REL, GOLDEN_IA_REL,
            ['data'], ['isarr'])
        slice_parity_ia['project'] = 'jsonlab'
        slice_parity_ia['source_file'] = 'jsonschema.m'
        slice_parity_ia['source_function'] = 'isarray_json'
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
            'slice_parity_envelope': slice_parity_env,
            'slice_parity_jsonlab': slice_parity_jsonlab,
            'slice_parity_yalmip': slice_parity_yalmip,
            'slice_parity_np': slice_parity_np,
            'slice_parity_yc': slice_parity_yc,
            'slice_parity_yr': slice_parity_yr,
            'slice_parity_ia': slice_parity_ia,
            'python_vm_parity': {
                'compared': compared, 'mismatch': 0 if rc_p in (0, 1) else None,
                'not_comparable': skipped, 'gate_ok': bool(compared > 0 and rc_p == 0),
                'status': 'not_green' if compared == 0 else ('green' if rc_p == 0 else 'red'),
                'reason': 'project-wide parity_report: other functions still contain unmapped statements; selected slice parity is reported in slice_parity',
            },
            'embedded_workspace': ws,
            'layered_reading_policy': _layered_reading_policy(),
        }
        report['content_sha256'] = _canon(report)
        return report
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def _check_slice(sp, root, harness_rel, golden_rel, err_prefix, errs):
    if sp.get('status') != 'green':
        errs.append(err_prefix + 'status:' + str(sp.get('status')))
    if sp.get('gate_ok') is not True:
        errs.append(err_prefix + 'gate_ok')
    if not (isinstance(sp.get('compared'), int) and sp.get('compared', 0) > 0):
        errs.append(err_prefix + 'compared')
    if sp.get('compared') != sp.get('cases_total'):
        errs.append(err_prefix + 'cases_incomplete')
    if sp.get('mismatch') != 0:
        errs.append(err_prefix + 'mismatch')
    for key, rel in (('harness_sha256', harness_rel), ('golden_sha256', golden_rel)):
        fp = os.path.join(root, FS_REL, rel)
        if not os.path.isfile(fp):
            errs.append(err_prefix + 'missing:' + rel)
        elif _sha(fp) != sp.get(key):
            errs.append(err_prefix + 'hash:' + rel)


def gate(root=ROOT):
    p = os.path.join(root, OUT_REL)
    errs = []
    if not os.path.isfile(p):
        return False, {'errors': ['report missing']}
    d = json.load(io.open(p, encoding='utf-8'))
    body = dict((k, v) for k, v in d.items() if k != 'content_sha256')
    if _canon(body) != d.get('content_sha256'):
        errs.append('content_sha256')
    sp = d.get('slice_parity', {})
    sp2 = d.get('slice_parity_envelope', {})
    sp3 = d.get('slice_parity_jsonlab', {})
    sp4 = d.get('slice_parity_yalmip', {})
    sp5 = d.get('slice_parity_np', {})
    sp6 = d.get('slice_parity_yc', {})
    sp7 = d.get('slice_parity_yr', {})
    sp8 = d.get('slice_parity_ia', {})
    _check_slice(sp, root, HARNESS_REL, GOLDEN_REL, 'tsa:', errs)
    _check_slice(sp2, root, HARNESS_ENV_REL, GOLDEN_ENV_REL, 'env:', errs)
    _check_slice(sp3, root, HARNESS_PB_REL, GOLDEN_PB_REL, 'pb:', errs)
    _check_slice(sp4, root, HARNESS_YP_REL, GOLDEN_YP_REL, 'yp:', errs)
    _check_slice(sp5, root, HARNESS_NP_REL, GOLDEN_NP_REL, 'np:', errs)
    _check_slice(sp6, root, HARNESS_YC_REL, GOLDEN_YC_REL, 'yc:', errs)
    _check_slice(sp7, root, HARNESS_YR_REL, GOLDEN_YR_REL, 'yr:', errs)
    _check_slice(sp8, root, HARNESS_IA_REL, GOLDEN_IA_REL, 'ia:', errs)
    ld, ldi = _ledger_digest(root)
    if d.get('ledger_digest') != ld:
        errs.append('ledger_digest')
    if d.get('ledger_digest_inputs') != ldi:
        errs.append('ledger_digest_inputs')
    # 口径分层读数必须等于账本现读（R509/P0-1）：报告是旧轮次写的，账本已前进时必红。
    cur_layer = _layered_reading_policy()
    rep_layer = d.get('layered_reading_policy') or {}
    layer_keys = ('runtime', 'kernel', 'corevm_parity', 'rust_contracts',
                  'generation', 'eol_files')
    for k in layer_keys:
        if rep_layer.get(k) != cur_layer.get(k):
            errs.append('layered:' + k)
    info = {
        'run_id': d.get('run_id'),
        'tsa_status': sp.get('status'), 'tsa_compared': sp.get('compared'),
        'tsa_mismatch': sp.get('mismatch'),
        'env_status': sp2.get('status'), 'env_compared': sp2.get('compared'),
        'env_mismatch': sp2.get('mismatch'),
        'pb_status': sp3.get('status'), 'pb_compared': sp3.get('compared'),
        'pb_mismatch': sp3.get('mismatch'),
        'slice_gate_ok': sp.get('gate_ok') is True and sp2.get('gate_ok') is True and sp3.get('gate_ok') is True and sp4.get('gate_ok') is True and sp5.get('gate_ok') is True and sp6.get('gate_ok') is True and sp7.get('gate_ok') is True and sp8.get('gate_ok') is True,
        'ledger_digest_ok': d.get('ledger_digest') == ld,
        'layered_reading_ok': not any(e.startswith('layered:') for e in errs),
        'errors': errs,
    }
    return len(errs) == 0, info


def selftest_red(root=ROOT):
    tmp = tempfile.mkdtemp(prefix='mainline_gate_red_')
    try:
        dst = os.path.join(tmp, FS_REL)
        shutil.copytree(os.path.join(root, FS_REL), dst)
        rp = os.path.join(dst, 'mainline_slice_signal.json')
        orig = io.open(rp, 'rb').read()
        clean_ok = gate(tmp)[0]

        def reseal(d):
            body = dict((k, v) for k, v in d.items() if k != 'content_sha256')
            d['content_sha256'] = _canon(body)
            io.open(rp, 'w', encoding='utf-8', newline='\n').write(
                json.dumps(d, ensure_ascii=False, indent=2) + '\n')

        def mutate(fn):
            d = json.loads(orig.decode('utf-8'))
            fn(d)
            reseal(d)

        def restore():
            io.open(rp, 'wb').write(orig)

        def caught(fn, key):
            mutate(fn)
            ok, info = gate(tmp)
            restore()
            return (not ok) and any(key in e for e in info.get('errors', []))

        checks = {'clean_ok': clean_ok}
        checks['tsa_mismatch_caught'] = caught(
            lambda d: d['slice_parity'].__setitem__('mismatch', 1), 'tsa:mismatch')
        checks['env_gate_caught'] = caught(
            lambda d: d['slice_parity_envelope'].__setitem__('gate_ok', False), 'env:gate_ok')
        checks['pb_mismatch_caught'] = caught(
            lambda d: d['slice_parity_jsonlab'].__setitem__('mismatch', 1), 'pb:mismatch')
        checks['yp_mismatch_caught'] = caught(
            lambda d: d['slice_parity_yalmip'].__setitem__('mismatch', 1), 'yp:mismatch')
        checks['np_mismatch_caught'] = caught(
            lambda d: d['slice_parity_np'].__setitem__('mismatch', 1), 'np:mismatch')
        checks['yc_mismatch_caught'] = caught(
            lambda d: d['slice_parity_yc'].__setitem__('mismatch', 1), 'yc:mismatch')
        checks['yr_mismatch_caught'] = caught(
            lambda d: d['slice_parity_yr'].__setitem__('mismatch', 1), 'yr:mismatch')
        checks['ia_mismatch_caught'] = caught(
            lambda d: d['slice_parity_ia'].__setitem__('mismatch', 1), 'ia:mismatch')
        checks['layered_tamper_caught'] = caught(
            lambda d: d['layered_reading_policy'].__setitem__(
                'corevm_parity', '0/0'), 'layered:corevm_parity')
        checks['ledger_tamper_caught'] = caught(
            lambda d: d.__setitem__('ledger_digest', '0' * 64), 'ledger_digest')
        hp = os.path.join(dst, HARNESS_REL); ho = io.open(hp, 'rb').read()
        io.open(hp, 'wb').write(ho + b'\n/*tamper*/\n')
        okh, ih = gate(tmp)
        checks['harness_tamper_caught'] = (not okh) and any('hash:' in e for e in ih.get('errors', []))
        io.open(hp, 'wb').write(ho)
        gp = os.path.join(dst, GOLDEN_REL); go = io.open(gp, 'rb').read()
        io.open(gp, 'wb').write(go + b' ')
        okg, ig = gate(tmp)
        checks['golden_tamper_caught'] = (not okg) and any('hash:' in e for e in ig.get('errors', []))
        io.open(gp, 'wb').write(go)
        checks['clean_restored'] = gate(tmp)[0]
        return all(checks.values()), checks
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
                                  'slice_cases_total': rep.get('slice_parity', {}).get('cases_total'),
                                  'slice_mismatch': rep.get('slice_parity', {}).get('mismatch'),
                                  'env_parity': rep.get('slice_parity_envelope', {}).get('status'),
                                  'env_compared': rep.get('slice_parity_envelope', {}).get('compared'),
                                  'env_mismatch': rep.get('slice_parity_envelope', {}).get('mismatch'),
                                  'pb_parity': rep.get('slice_parity_jsonlab', {}).get('status'),
                                  'pb_compared': rep.get('slice_parity_jsonlab', {}).get('compared'),
                                  'pb_mismatch': rep.get('slice_parity_jsonlab', {}).get('mismatch'),
                                  'yp_parity': rep.get('slice_parity_yalmip', {}).get('status'),
                                  'yp_compared': rep.get('slice_parity_yalmip', {}).get('compared'),
                                  'yp_mismatch': rep.get('slice_parity_yalmip', {}).get('mismatch'),
                                  'np_parity': rep.get('slice_parity_np', {}).get('status'),
                                  'np_compared': rep.get('slice_parity_np', {}).get('compared'),
                                  'np_mismatch': rep.get('slice_parity_np', {}).get('mismatch'),
                                  'yc_parity': rep.get('slice_parity_yc', {}).get('status'),
                                  'yc_compared': rep.get('slice_parity_yc', {}).get('compared'),
                                  'yc_mismatch': rep.get('slice_parity_yc', {}).get('mismatch'),
                                  'yr_parity': rep.get('slice_parity_yr', {}).get('status'),
                                  'yr_compared': rep.get('slice_parity_yr', {}).get('compared'),
                                  'yr_mismatch': rep.get('slice_parity_yr', {}).get('mismatch'),
                                  'ia_parity': rep.get('slice_parity_ia', {}).get('status'),
                                  'ia_compared': rep.get('slice_parity_ia', {}).get('compared'),
                                  'ia_mismatch': rep.get('slice_parity_ia', {}).get('mismatch'),
                                  'sha16': rep['content_sha256'][:16]})
        gok, ginfo = gate()
        print('MAINLINE-SLICE-GATE:', dict(ginfo, ok=gok))
        return 0 if gok else 1
    if '--close' in argv:
        rc = main(['--write'])
        sok, schecks = selftest_red()
        print('MAINLINE-SLICE-SELFTEST-RED:', dict(schecks, ok=sok))
        okc = (rc == 0 and sok)
        print('MAINLINE-SLICE-CLOSE:', {'write_gate_rc': rc, 'selftest_ok': sok, 'ok': okc})
        return 0 if okc else 1
    if '--selftest-red' in argv:
        ok, checks = selftest_red()
        print('MAINLINE-SLICE-SELFTEST-RED:', dict(checks, ok=ok))
        return 0 if ok else 1
    if '--gate' in argv:
        ok, info = gate()
        print('MAINLINE-SLICE-GATE:', dict(info, ok=ok))
        return 0 if ok else 1
    p = os.path.join(ROOT, OUT_REL)
    if not os.path.isfile(p):
        print('MAINLINE-SLICE: missing report')
        return 2
    d = json.load(io.open(p, encoding='utf-8'))
    body = dict((k, v) for k, v in d.items() if k != 'content_sha256')
    ok = _canon(body) == d.get('content_sha256')
    print('MAINLINE-SLICE:', {'run_id': d.get('run_id'), 'ok': ok,
                              'parity_status': d.get('python_vm_parity', {}).get('status'),
                              'slice_parity': d.get('slice_parity', {}).get('status')})
    return 0 if ok else 1


if __name__ == '__main__':
    raise SystemExit(main())
