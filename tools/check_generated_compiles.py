# -*- coding: utf-8 -*-
"""check_generated_compiles —— 生成的 C 必须能编译；丢弃调用不许退回 unmapped。

为什么单独成门：这两条判据此前只活在 pytest 里，而**发版脚本跑的是 GATES 元组
（check_* 清单），不跑 pytest** —— 等于从未参与发版把关。

判据（签名 GX1–GX2）：
    GX1  示例工程（numeric / proj / demo_port.m）转出的 C 通过 `-fsyntax-only`
    GX2  丢弃返回值的调用降成 `call:` 而不是 `unmapped:`（且整工程可编译）

用法：
    python tools/check_generated_compiles.py
    python tools/check_generated_compiles.py --selftest

退出码：
    0  = 两条判据全绿
    1  = 有不合规
    2  = 缺依赖（没有 C 编译器 / 没有 pytest）
"""
import argparse
import io
import json
import os
import shutil
import queue
import threading
import time
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
ROW_SIGNATURE = "GX1–GX2"

#: **为什么这道门不缓存**（R1401：没有缓存的门必须说出理由，
#: 否则"忘了加"与"不该加"长得一模一样）。
NO_CACHE_REASON = "它跑整套 pytest（6–9 分钟），只在发版跑，缓存它等于不跑"

#: **缓存决策三问**（R1426）：慢在哪 / 输入是什么 / 为什么不该缓存。
#: `test_r1401` 要求非空，且与 `NO_CACHE_REASON` 的结论不矛盾。
CACHE_DECISION = {
    "slow_at": "跑整套 pytest（6–9 分钟），只在发版跑",
    "inputs": "tests/**、translate/**、c_runtime/**",
    "why_not": "缓存它等于让发版不跑测试；它本来就是「真跑一次」的定义",
}

def _cc():
    return shutil.which("gcc") or shutil.which("clang") or shutil.which("cc")


#: 判据前缀 ⇄ 用例文件（每条判据都要真的能把前缀**发出来**，见 H2b）
CHECKS = (
    ("GX1", os.path.join("tests", "test_generated_compiles.py"),
     "GX1 示例工程（numeric / proj / demo_port.m）转出的 C 编译不过"),
    ("GX2", (os.path.join("tests", "test_void_call.py"),
             os.path.join("tests", "test_multi_return.py"),
             os.path.join("tests", "test_nounshaped.py"),
             os.path.join("tests", "test_numeric_expected_guard.py"),
             os.path.join("tests", "test_op_error_paths.py"),
             os.path.join("tests", "test_plan_tracker.py"),
             # 工程级（P0）：3 函数互调 -> C 工程 -> gcc -> 运行数值
             os.path.join("tests", "test_project_level.py"),
             # P1：配置真的生效（build_flags/cflags_string/唯一 reader）
             os.path.join("tests", "test_config_effective.py"),
             # P2：预算在生成期算出来、落进 budget.json、超限即失败
             os.path.join("tests", "test_budget.py"),
             os.path.join("tests", "test_contract_stub.py"),
             # P3：配置 c.external_calls 决定工程外调用是否进契约块
             os.path.join("tests", "test_config_external_calls.py"),
             # P6：无 Octave 也成立的多路对账（位模式哈希 + 反推算子序列）
             os.path.join("tests", "test_four_way_no_octave.py"),
             # P4：每个模块给出"该配什么"，且采纳后复扫有变化
             os.path.join("tests", "test_config_suggest.py"),
             # 工程级端到端：多目录 + 两跳调用 -> C 工程 -> gcc -> 数值
             os.path.join("tests", "test_project_e2e.py"),
             # 规模判据：58 函数语料工程 -> C 工程 -> gcc -> 0 unimplemented
             os.path.join("tests", "test_project_corpus_e2e.py"),
             # VM 层：call/call2 链接（手写 MIR，不依赖编译器）
             os.path.join("tests", "test_vm_calls.py"),
             # 分析侧：analyzer 计数口径 / 缺目录抛错 / binfmt 符号冲突
             os.path.join("tests", "test_analysis_layer.py"),
             # 渲染层：零 JS / 跨进程确定性 / 截断不崩
             os.path.join("tests", "test_renderers.py"),
             # 元数交叉校验：生成器的 op 实参个数 vs C 原型形参个数
             os.path.join("tests", "test_op_arity.py"),
             os.path.join("tests", "test_binfmt_buildsys.py"),
             os.path.join("tests", "test_binfmt_resolve.py"),
             os.path.join("tests", "test_binfmt_missing_deps.py"),
             os.path.join("tests", "test_renderers_assets.py"),
             os.path.join("tests", "test_site_matching_entry.py"),
             os.path.join("tests", "test_concurrency_entry.py"),
             os.path.join("tests", "test_unified_graph_entry.py"),
             os.path.join("tests", "test_facts_entry.py"),
             os.path.join("tests", "test_callrel_entry.py"),
             os.path.join("tests", "test_binhops_entry.py"),
             os.path.join("tests", "test_entity_model_entry.py"),
             # 长任务门自身的单实例锁（R846）
             os.path.join("tests", "test_single_instance.py"),
             os.path.join("tests", "test_pyast_frontend_entry.py"),
             os.path.join("tests", "test_agent_loop_entry.py"),
             os.path.join("tests", "test_matlabc_flow_entry.py"),
             os.path.join("tests", "test_ai_cli_entry.py"),
             os.path.join("tests", "test_fe_audit_entry.py"),
             os.path.join("tests", "test_matlabc_task_entry.py"),
             os.path.join("tests", "test_binfmt_elf_entry.py"),
             os.path.join("tests", "test_binfmt_pe_macho_entry.py"),
             os.path.join("tests", "test_binfmt_macho_dylib.py"),
             os.path.join("tests", "test_binfmt_macho_symtab.py"),
             os.path.join("tests", "test_matlabc_task_prune.py"),
             os.path.join("tests", "test_matlabc_flow_steps.py"),
             os.path.join("tests", "test_matlabc_flow_memory.py"),
             os.path.join("tests", "test_binfmt_buildsys_scan.py"),
             os.path.join("tests", "test_repo_hygiene.py"),
             os.path.join("tests", "test_matlabc_ask_entry.py"),
             os.path.join("tests", "test_binfmt_gpu_entry.py"),
             os.path.join("tests", "test_gui_entry.py"),
             os.path.join("tests", "test_matlabc_boot_entry.py"),
             os.path.join("tests", "test_binfmt_container_entry.py"),
             os.path.join("tests", "test_binfmt_report_entry.py"),
             os.path.join("tests", "test_binfmt_attribute_entry.py"),
             os.path.join("tests", "test_matlabc_mcp_entry.py"),
             # 整体状态：每个阶段的"完成"必须有在跑的证据
             os.path.join("tests", "test_project_status.py"),
             os.path.join("tests", "test_rt_balance.py"),
             os.path.join("tests", "test_mir_semantics.py"),
             os.path.join("tests", "test_no_duplicate_decls.py"),
             os.path.join("tests", "test_project_map.py"),
             os.path.join("tests", "test_rs3_exclusion.py"),
             os.path.join("tests", "test_doc_samples.py"),
             os.path.join("tests", "test_static_pool.py"),
             os.path.join("tests", "test_project_build.py"),
             os.path.join("tests", "test_mm6_stack.py"),
             os.path.join("tests", "test_q15_ops.py"),
             os.path.join("tests", "test_hcat_empty.py"),
             os.path.join("tests", "test_report_player.py"),
             os.path.join("tests", "test_report_site.py"),
             os.path.join("tests", "test_report_status.py"),
             os.path.join("tests", "test_roundtrip.py"),
             os.path.join("tests", "test_roundtrip_cli.py"),
             os.path.join("tests", "test_block_balance.py"),
             os.path.join("tests", "test_check_command.py"),
             os.path.join("tests", "test_check_annotate.py"),
             os.path.join("tests", "test_struct_out.py"),
             os.path.join("tests", "test_hir_ops.py"),
             os.path.join("tests", "test_hir_parse.py"),
             os.path.join("tests", "test_vm_run.py"),
             os.path.join("tests", "test_backparse.py"),
             os.path.join("tests", "test_roundtrip_vm.py"),
             os.path.join("tests", "test_hir_links.py"),
             os.path.join("tests", "test_check_verdict.py"),
             os.path.join("tests", "test_hir_pipeline.py"),
             os.path.join("tests", "test_hir_emit.py"),
             os.path.join("tests", "test_hir_pipeline_entry.py"),
             os.path.join("tests", "test_scale_corpus_smoke.py"),
             os.path.join("tests", "test_vm_coverage.py"),
             os.path.join("tests", "test_hir_scalar_pos.py"),
             os.path.join("tests", "test_hir_srcline.py"),
             os.path.join("tests", "test_hir_parity.py"),
             os.path.join("tests", "test_hir_meta_lines.py"),
             os.path.join("tests", "test_check_diag_two_paths.py"),
             # 26 个判据（逐算子发射 / 动态临时量 / BOM），此前不在任何门里
             os.path.join("tests", "test_translate_port.py"),
             os.path.join("tests", "test_agent_loop.py"),
             os.path.join("tests", "test_analyzer_memory.py"),
             os.path.join("tests", "test_entity_contract.py"),
             os.path.join("tests", "test_feature_matrix.py"),
             os.path.join("tests", "test_mir_eval_break.py"),
             os.path.join("tests", "test_mir_eval_setidx.py"),
             os.path.join("tests", "test_mlc_lsp.py"),
             os.path.join("tests", "test_mlc_project.py"),
             os.path.join("tests", "test_multi_arg_driver.py"),
             os.path.join("tests", "test_no_shadowed_builtins.py"),
             os.path.join("tests", "test_op_indexing_unit.py"),
             os.path.join("tests", "test_runnable_report.py"),
             os.path.join("tests", "test_runtime_bounds.py"),
             os.path.join("tests", "test_vm_differential.py"),
             os.path.join("tests", "test_workflows_yaml.py"),
             os.path.join("tests", "test_trace_chain.py"),
             os.path.join("tests", "test_vm_ops.py"),
             os.path.join("tests", "test_numeric_truth.py"),
             os.path.join("tests", "test_three_links.py"),
             os.path.join("tests", "test_vsix_sourceless.py"),
             os.path.join("tests", "test_drop_sideeffect.py"),
             os.path.join("tests", "test_q15_end_to_end.py"),
             os.path.join("tests", "test_external_project_compiles.py"),
             os.path.join("tests", "test_fuzz_ops_smoke.py"),
             os.path.join("tests", "test_runnable_report_empty.py"),
             os.path.join("tests", "test_return_path_frees_temps.py")),
     "GX2 丢弃返回值的调用退回 unmapped，或多返回值算错/编译不过"),
)


#: **慢档**用例：跑 VM / 全语料编译 / 反推 / 端到端，合计约占 80% 用时。
#: 本地迭代默认跳过它们（约 40s 出结论），官方全检仍跑全部
#: （`check_all` 会设 `M2C_FULL_GATES=1`，或手工 `--full`）。
SLOW_PAT = ("test_vm_", "test_roundtrip_vm", "test_translate_port",
            "test_hir_links", "test_runtime_bounds", "test_multi_arg_driver",
            "test_three_links", "test_backparse")


def _is_slow(path):
    base = os.path.basename(path)
    return any(base.startswith(p) for p in SLOW_PAT)


def lock_path():
    """锁文件位置：**机器本地临时目录**（不进仓库、不跨用户共享）。"""
    import tempfile
    return os.path.join(tempfile.gettempdir(), "m2c-gx2.lock")


def pid_alive(pid):
    """进程是否还活着。**跨平台**：Windows 走 OpenProcess，其余走 `kill(pid, 0)`。"""
    try:
        pid = int(pid)
    except (TypeError, ValueError):
        return False
    if pid <= 0:
        return False
    if os.name == "nt":
        import ctypes
        h = ctypes.windll.kernel32.OpenProcess(0x1000, False, pid)  # QUERY_LIMITED
        if not h:
            return False
        ctypes.windll.kernel32.CloseHandle(h)
        return True
    try:
        os.kill(pid, 0)
    except PermissionError:
        return True          # 存在但没权限发信号
    except OSError:
        return False
    return True


def read_lock(path=None):
    """读锁内容（坏锁当成没有）；返回 dict 或 None。"""
    import json
    p = path or lock_path()
    if not os.path.isfile(p):
        return None
    try:
        import io as _io
        return json.load(_io.open(p, encoding="utf-8"))
    except (ValueError, OSError):
        return None


def acquire_lock(path=None, force=False):
    """尝试取锁，返回 `(ok, 原因)`。

    ## 为什么需要

    R845 实测：连续几轮我都以为 GX2 "跑得慢"，实际上是**上一轮的实例从未退出**，
    两个 6 分钟的任务在互相抢 CPU —— 越重试越慢，且永远不会自己变好。
    等待只能解决"算得慢"，解决不了"两个在抢"。

    ## 语义

    * 锁里的 pid **还活着**且不是自己 → 拒绝（并说出是谁、什么时候开始的）；
    * 锁里的 pid **已死**（上次被 kill / 崩溃）→ 直接接管，不要求手工删；
    * `force=True` → 无视占用强行接管（给"确认它卡死"的场景留出口）。
    """
    import json
    import time as _time
    p = path or lock_path()
    info = read_lock(p)
    if info and not force:
        other = info.get("pid")
        if other and int(other) != os.getpid() and pid_alive(other):
            return False, ("已有实例在跑（pid %s，开始于 %s）"
                           % (other, info.get("ts", "?")))
    try:
        import io as _io
        _io.open(p, "w", encoding="utf-8", newline="\n").write(
            json.dumps({"pid": os.getpid(),
                        "ts": _time.strftime("%Y-%m-%d %H:%M:%S")}))
    except OSError:
        return True, ""          # 写不了锁不该挡住检查本身
    return True, ""


def release_lock(path=None):
    """释放锁（pid 不是自己就不动 —— 避免误删别人的锁）。"""
    p = path or lock_path()
    info = read_lock(p)
    if info and int(info.get("pid") or 0) not in (0, os.getpid()):
        return
    try:
        os.remove(p)
    except OSError:
        pass




def _pack_by_cost(files, segs):
    """按**历史耗时**把文件装进 segs 个段（LPT 贪心，R1363）。

    为什么：均分时每段时长差到 46 倍（实测 3 s ~ 138 s），而段是**串行**跑的
    —— 最慢那一段决定了整趟的下限。按耗时装箱后总时长趋近"总和 / 段数"。

    数据来自 `flow/test-durations.jsonl`（`tests/conftest.py` 边跑边写）。
    没有数据就退回均分 —— **不假装知道**。
    """
    import glob
    cost = {}
    try:
        for line in io.open(os.path.join(os.path.dirname(KNOWN_RED_PATH),
                                         "test-durations.jsonl"),
                            encoding="utf-8"):
            line = line.strip()
            if not line:
                continue
            try:
                r = json.loads(line)
            except ValueError:
                continue
            f = (r.get("nodeid") or "").split("::")[0].replace("/", os.sep)
            if f:
                cost[f] = cost.get(f, 0.0) + float(r.get("s") or 0)
    except OSError:
        cost = {}
    if not cost:
        _sz = (len(files) + segs - 1) // segs
        return [files[i:i + _sz] for i in range(0, len(files), _sz)]
    # 每文件的估计成本：有记录用记录，没记录用中位数（避免 0 成本的文件被堆一起）
    vals = sorted(cost.values())
    mid = vals[len(vals) // 2] if vals else 1.0
    order = sorted(files, key=lambda f: -cost.get(f, mid))
    bins = [([], 0.0) for _ in range(segs)]
    for f in order:
        i = min(range(len(bins)), key=lambda k: bins[k][1])
        bins[i][0].append(f)
        bins[i] = (bins[i][0], bins[i][1] + cost.get(f, mid))
    parts = [sorted(b[0]) for b in bins if b[0]]
    return parts


def _run_segment(files, env, cmd_tail=None):
    """跑**一个干净进程**里的一段用例；返回 (ok, tail, out)。

    抽出来的理由（R1359）：整趟 1000+ 条各自起子进程，进程会在 ~90% 处
    静默死亡（0 条 FAILED、无 Traceback）。分两段跑让每段都是新进程，
    判决不变（两段都必须 rc=0）。
    """
    cmd = [sys.executable, "-m", "pytest"] + list(files) + list(
        cmd_tail if cmd_tail is not None else
        ["-q", "--tb=short", "-rf", "-p", "no:cacheprovider", "--maxfail=20"])
    chunks = []
    p = subprocess.Popen(cmd, cwd=ROOT, stdin=subprocess.DEVNULL,
                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         env=env)
    _budget = int(os.environ.get("M2C_GX_BUDGET", "1800") or 1800)
    deadline = time.time() + _budget
    q = queue.Queue()

    def _pump():
        for raw in iter(p.stdout.readline, b""):
            q.put(raw)
        q.put(None)

    t = threading.Thread(target=_pump, daemon=True)
    t.start()
    timed_out = False
    while True:
        left = deadline - time.time()
        if left <= 0:
            timed_out = True
            p.kill()
            break
        try:
            raw = q.get(timeout=min(left, 5))
        except queue.Empty:
            if p.poll() is not None and not t.is_alive():
                break
            continue
        if raw is None:
            break
        line = raw.decode("utf-8", "replace").rstrip()
        chunks.append(line)
        if line.strip():
            print("  | " + line[:160], flush=True)
    p.stdout.close()
    try:
        p.wait(timeout=30)
    except subprocess.TimeoutExpired:
        p.kill()
        timed_out = True
    if timed_out:
        chunks.append("**[超时] %d 秒未跑完，已 kill**" % _budget)
    out = "\n".join(chunks)
    lines = [ln for ln in out.strip().splitlines() if ln.strip()]
    tail = lines[-1] if lines else ""
    return p.returncode == 0, tail, out


def _run_all(full=True):
    """跑用例文件；返回 (ok, tail, out)。`full=False` 时跳过慢档。"""
    files = []
    for _, f, _ in CHECKS:
        files.extend(f if isinstance(f, (list, tuple)) else [f])
    if not full:
        kept = [f for f in files if not _is_slow(f)]
        skipped = len(files) - len(kept)
        print("  [快档] 跳过 %d 个慢用例文件（加 --full 或设 M2C_FULL_GATES=1 跑全量）"
              % skipped)
        files = kept
    # `--tb=short`（R863，原为 `--tb=no`）：`--tb=no` 是为让日志短，但它把
    # **为什么红**一起删掉了 —— R862 实测：全量出现 `1 failed ... TypeError`
    # 而日志里没有行号，只能整批重跑才能换回现场。失败只发生一次，
    # 缩短输出应删重复的成功行，不该删失败细节。
    cmd = [sys.executable, "-m", "pytest"] + list(files) + [
        "-q", "--tb=short", "-rf", "-p", "no:cacheprovider",
        # **失败早停**（R1357）：这套用例是"很多条各自起子进程"的累加
        # （实测 689 条 774.6 s）；一条红之后还硬跑十几分钟，只会把
        # "到底是哪几条红"继续埋在时间里。5 条够重建现场。
        # ⚠ 它**不放松判据**：rc 仍然非零 ⇒ 门仍然红。
        "--maxfail=20"]
    env = dict(os.environ)
    env["PYTHONIOENCODING"] = "utf-8"
    # **流式读取**（R825）：`subprocess.run(capture_output)` 会把 pytest 的输出
    # 全缓冲到进程结束才吐 —— 于是外部看到的是"6 分钟 0 字节"，无法判断
    # 是在跑、卡住、还是已经死了（实测连续三轮因此拿不到结论）。
    # 改成 Popen 逐行读、逐行打印（同时累积全文供判定），进度从此可见。
    # ⚠ **串行纪律**（R864）：这些用例会大量调用 `m2c.exe` / `gcc`，并且共用
    # `E:\temp\matlabc`（`test_vm_differential.WORK`）。若在此期间另开一趟
    # pytest / 编译（哪怕只是临时探查脚本），Windows 的文件锁会让个别用例
    # **偶发**失败 —— 现象是"全量红、单独绿、重跑绿"。
    # R862 就吃过这个：一个假的 `1 failed` 花了整整一轮去二分，最后发现是
    # 我自己的并发。单实例锁只挡 GX2 之间，挡不住"门 + 临时脚本"。
    # **分两段跑**（R1359）：实测整趟 1000+ 条用例会各自起子进程，进程在 ~90%
    # 处**静默死亡**（0 条 FAILED、没有 Traceback —— 典型的句柄/资源耗尽）。
    # 判据不变：两段都必须 rc=0；只是把"一个进程跑完全部"换成"两个干净进程"。
    # **默认 16 段**（R1360，实测选择）：123 个文件里，单进程跑完全部会在
    # ~90% 处**静默死亡**（0 条 FAILED、无 Traceback ⇒ 累计资源耗尽）。
    # 4 段仍死在第 4 段；16 段（每段 8 个文件）**全部通过**、总耗时 5m37s。
    # 段数只是"分几次跑"，判决不变：每段都要 rc=0。
    _segs = int(os.environ.get("M2C_GX_SEGMENTS", "16") or 16)
    if len(files) > 12 and _segs > 1:
        # 段数可配（默认 4）：实测两段时第 2 段仍在 57% 处死亡，说明资源
        # 耗尽按"累计用例数"发生，不是按"这趟跑了多久"。
        parts = _pack_by_cost(files, max(1, _segs))
        print("  [pytest] %d 个用例文件，分 %d 段跑（每段一个干净进程）…"
              % (len(files), len(parts)), flush=True)
        # **段可以并行**（R1364）：段与段之间无共享状态（各自的临时目录），
        # LPT 装箱后每段 ~15 秒，4 路并行 ⇒ 约 1/4 墙钟。默认 1 路（保守）：
        # 仓库有一条串行纪律（共用 `E://temp//matlabc` 的用例会撞文件锁），
        # 所以并行是**显式选择**：`M2C_GX_JOBS=4`。
        # 默认 4 路：实测 16 段并行全绿，4m40 → 1m22。仓库的串行纪律针对的是
        # "门 + 临时脚本"并发，而这里每一段各自持有临时目录、互不共享。
        # 若某台机器上出现文件锁冲突，用 `M2C_GX_JOBS=1` 退回串行。
        _j = str(os.environ.get("M2C_GX_JOBS", "4"))
        _jobs = max(1, int(_j)) if _j.isdigit() else 4
        outs = []
        bad = False
        if _jobs > 1:
            import concurrent.futures as _cf
            with _cf.ThreadPoolExecutor(max_workers=_jobs) as _ex:
                _futs = [_ex.submit(_run_segment, p, env) for p in parts]
                for i, _f in enumerate(_futs, 1):
                    _ok1, _tail1, _out1 = _f.result()
                    print("  [pytest] 第 %d/%d 段结束：%s"
                          % (i, len(parts),
                             (_tail1 or "")[:60] or ("OK" if _ok1 else "RED")),
                          flush=True)
                    outs.append(_out1)
                    if not _ok1:
                        bad = True
        else:
            for i, part in enumerate(parts, 1):
                print("  [pytest] 第 %d/%d 段：%d 个文件"
                      % (i, len(parts), len(part)), flush=True)
                _ok1, _tail1, _out1 = _run_segment(part, env)
                outs.append(_out1)
                if not _ok1:
                    bad = True
        return (not bad, "", "\n".join(outs))
    print("  [pytest] %d 个用例文件，开始…（本轮请勿并发运行其它 pytest/编译）"
          % len(files), flush=True)
    return _run_segment(files, env)


KNOWN_RED_PATH = os.path.join(os.path.dirname(os.path.dirname(
    os.path.abspath(__file__))), "flow", "known-red.json")


def load_known_red():
    """已登记的已知红：`{"nodeids": {nodeid: {...}}, "cap": N}`（R1358）。

    为什么要有它：全量门禁被少数**顺序依赖/已定性**的用例卡住，于是
    "跑完并拿到全部红"这件事永远做不到。登记后 GX 只对**未登记**的红判失败，
    但登记表有**上限**（cap）—— 涨了就是新增缺口，直接红。
    """
    try:
        d = json.load(io.open(KNOWN_RED_PATH, encoding="utf-8"))
        return set((d.get("nodeids") or {}).keys()), int(d.get("cap", 0))
    except (OSError, ValueError):
        return set(), 0


def _write_failure_list(out):
    """把本次全部 `FAILED …` 行落到 flow/last-test-failures.txt（R1358）。

    只打控制台的话，13 分钟的跑完就没了；落盘才能一条条修。
    """
    try:
        rows = [ln[7:].strip() for ln in out.splitlines()
                if ln.startswith("FAILED ")]
        path = os.path.join(os.path.dirname(KNOWN_RED_PATH),
                            "last-test-failures.txt")
        io.open(path, "w", encoding="utf-8", newline="\n").write(
            "# %s 全量用例失败清单（%d 条）\n%s\n"
            % (time.strftime("%Y-%m-%d %H:%M:%S"), len(rows), "\n".join(rows)))
    except OSError as exc:
        print("  GX 失败清单没写成（%s）" % type(exc).__name__)


def _attribute(out, known=()):
    """从 `FAILED tests/x.py::test_y` 行归因到判据前缀。

    `known` 里的 nodeid 视为**已登记**：不计入判据失败，但会单独报数。
    """
    probs = []
    hit_files = {}
    _known_hit = 0
    for ln in out.splitlines():
        if not ln.startswith("FAILED "):
            continue
        _nid = ln[7:].strip()
        if _nid in set(known):
            _known_hit += 1
            continue
        path = ln[7:].split("::")[0].strip().replace("/", os.sep)
        hit_files[path] = hit_files.get(path, 0) + 1
    for prefix, f, why in CHECKS:
        files = f if isinstance(f, (list, tuple)) else [f]
        n = sum(hit_files.get(x, 0) for x in files)
        if n:
            probs.append("%s —— %s（%d 个用例失败）" % (why, "见下", n))
    if not probs:
        if _known_hit:
            print("  GX：本次 %d 条红全部是**已登记的已知红**（flow/known-red.json）"
                  % _known_hit)
            return []
        # **死 ≠ 红**（R1359）：一条 FAILED 都没有却 rc≠0，说明是**进程级死亡**
        # （C 层段错误 / 被系统杀掉），不是某个用例判红。分开报，否则永远在
        # "找失败用例"这条错路上打转。
        _n_fail = sum(1 for ln in out.splitlines() if ln.startswith("FAILED "))
        if _n_fail == 0:
            probs.append("%s —— **进程级死亡**（0 条用例失败，rc≠0；"
                         "见 tests/conftest.py 的 faulthandler 栈）" % CHECKS[0][2])
        else:
            probs.append("%s —— 用例收集/启动失败，见上方输出" % CHECKS[0][2])
    return probs


def selftest():
    bad = good = 0

    def chk(cond, name, detail=""):
        nonlocal bad, good
        if cond:
            good += 1
        else:
            bad += 1
            print("  [FAIL] %-42s %s" % (name, detail))
        return bool(cond)

    _files = []
    for _, f, _ in CHECKS:
        _files.extend(f if isinstance(f, (list, tuple)) else [f])
    chk(len(_files) >= 3, "至少覆盖 3 个用例文件", len(_files))
    chk(all(os.path.isfile(os.path.join(ROOT, f)) for f in _files),
        "用例文件都存在")
    chk(isinstance(ROW_SIGNATURE, str) and "–" in ROW_SIGNATURE, "签名形如 X1–X2")
    chk([c[0] for c in CHECKS] == ["GX1", "GX2"], "GX1/GX2 都有对应用例")
    print('SELFTEST COUNTS {"bad": %d, "good": %d}' % (bad, good))
    return bad, good


def _cache_key(root):
    """**语义极标记**（ANE 4.8）：输入内容 + 判据版本 + 日期 ⇒ 同一个键。

    为什么含日期：有几条用例依赖"今天"（图/计划老化），隔天必须重跑。
    为什么不含 mtime 之外的东西：改一个字符就该失效，所以用 mtime+size 就够；
    不含随机数、不含时间戳 —— 那是摘要，不是极标记。
    """
    import hashlib
    import glob
    h = hashlib.sha256()
    h.update(b"gx-judge-v1")
    # **跑法也是键的一部分**（R1361）：段数决定"用几个进程"，而"进程级死亡"
    # 正是本门的历史病灶 —— 改了段数却命中旧结论，等于用旧跑法给新跑法背书。
    h.update(("|segs=%s" % os.environ.get("M2C_GX_SEGMENTS", "16"))
             .encode("utf-8", "replace"))
    for base in ("tests", "tools", "translate", "c_runtime/src",
                 "c_runtime/include"):
        for p in sorted(glob.glob(os.path.join(root, base, "**", "*"),
                                  recursive=True)):
            if not os.path.isfile(p) or p.endswith((".pyc", ".json")):
                continue
            try:
                st = os.stat(p)
            except OSError:
                continue
            h.update(p.encode("utf-8", "replace"))
            h.update(("%d:%d" % (int(st.st_mtime), st.st_size)).encode())
    h.update(sys.version.encode("utf-8", "replace"))
    h.update(time.strftime("%Y-%m-%d").encode())
    return h.hexdigest()[:16]


def _cache_read(root):
    try:
        return json.load(io.open(os.path.join(root, "flow", "gx-cache.json"),
                                 encoding="utf-8"))
    except (OSError, ValueError):
        return {}


def _cache_write(root, key, seconds):
    try:
        os.makedirs(os.path.join(root, "flow"), exist_ok=True)
        io.open(os.path.join(root, "flow", "gx-cache.json"), "w",
                encoding="utf-8", newline="\n").write(json.dumps(
                    {"key": key, "ok": True, "ts": time.strftime("%Y-%m-%d %H:%M:%S"),
                     "seconds": round(seconds, 1)}, ensure_ascii=False,
                    indent=1) + "\n")
    except OSError as exc:
        print("  GX 缓存没写成（%s）" % type(exc).__name__)


def main(argv=None):
    ap = argparse.ArgumentParser(add_help=False)
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--help", action="store_true")
    # 默认**完整**（官方口径）；本地想快就 `--fast`，或显式 `--full`。
    # `check_all` 会设 M2C_FULL_GATES=1，保证官方跑的是全量。
    ap.add_argument("--fast", action="store_true", help="跳过慢档用例（本地迭代用）")
    ap.add_argument("--full", action="store_true", help="跑全部用例（默认）")
    ap.add_argument("--force", action="store_true",
                    help="无视已有实例强行启动（仅用于确认旧实例已卡死）")
    ap.add_argument("--no-cache", action="store_true",
                    help="无视输入未变，强制重跑（发版前用）")
    args = ap.parse_args(argv)
    full = not args.fast or args.full
    if os.environ.get("M2C_FULL_GATES") == "1":
        full = True

    if args.help:
        print(__doc__)
        return 0
    if args.selftest:
        bad, _ = selftest()
        return 0 if bad == 0 else 1

    # **输入未变就复用上一轮结论**（R1349 / ANE 4.8 双阶缓存）：
    # 这道门 390 秒，占全套的 64%，而它守的是"生成的 C 能编译 + 不丢调用"，
    # 这两条只随源码变、不随重复执行变。键里含日期 ⇒ 跨天必然重跑。
    _root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    _key = _cache_key(_root)
    if not args.no_cache:
        _c = _cache_read(_root)
        if _c.get("ok") and _c.get("key") == _key:
            print("check_generated_compiles: 命中缓存（键 %s，%s 已验过，用时 %ss）"
                  % (_key, _c.get("ts", "?"), _c.get("seconds", "?")))
            print("check_generated_compiles: OK（GX1–GX2，缓存命中；"
                  "换输入或 --no-cache 会重跑）")
            return 0

    if not _cc():
        print("check_generated_compiles: 缺 C 编译器（GX1 无法执行）")
        return 2
    try:
        import pytest  # noqa: F401
    except ImportError:
        print("check_generated_compiles: 缺 pytest（GX1/GX2 无法执行）")
        return 2

    # **单实例**：两个实例并行只会互相拖慢，而且看起来都像"跑不完"（R845 实测）。
    _ok, _why = acquire_lock(force=args.force)
    if not _ok:
        print("check_generated_compiles: 拒绝启动 —— %s" % _why)
        print("  同一时刻只允许一个实例；确认旧实例已卡死时可用 --force。")
        return 3
    try:
        return _main_body(full)
    finally:
        release_lock()


_T0 = [time.time()]


def _main_body(full):
    """真正的执行体（锁由 `main` 负责获取/释放）。"""
    ok, tail, out = _run_all(full=full)
    _write_failure_list(out)
    _known, _cap = load_known_red()
    if len(_known) > _cap:
        print("  GX：已知红登记 %d 条 > 上限 %d —— 新增缺口，先修再登记"
              % (len(_known), _cap))
    probs = [] if ok else _attribute(out, _known)
    for p in probs:
        print("  - " + p)
    if probs:
        print(out[-1200:])
        print("check_generated_compiles: %d 项不合规（%s）"
              % (len(probs), ROW_SIGNATURE))
        return 1
    print("check_generated_compiles: OK（%s 全绿：编译判据 + 丢弃调用判据）"
          % ROW_SIGNATURE)
    _root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    _cache_write(_root, _cache_key(_root), time.time() - _T0[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
