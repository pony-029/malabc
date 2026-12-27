# -*- coding: utf-8 -*-
"""多返回 `[a,b] = f(x)` 必须**跑出正确的数**，而不仅是能编译。

为什么单独一条：GX1 只做 `-fsyntax-only`，它证明不了 `m2c_twoout(x, &lo, &hi)`
真的把两个值写进了两个不同的对象（写反、只写一个、写成同一个，都能过编译）。
"""
import io
import os
import shutil
import subprocess
import sys
import tempfile

import pytest

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
M2C = os.path.join(ROOT, "rust", "m2c", "target", "release",
                   "m2c.exe" if os.name == "nt" else "m2c")
SRC = os.path.join(ROOT, "translate", "examples", "multi")


def _cc():
    return shutil.which("gcc") or shutil.which("clang")


@pytest.mark.skipif(_cc() is None, reason="没有 C 编译器")
def test_multi_return_values():
    d = tempfile.mkdtemp(prefix="m2c_multi_")
    mir = os.path.join(d, "m.mir")
    gen = os.path.join(d, "gen")
    r = subprocess.run([sys.executable, os.path.join(ROOT, "translate", "mir.py"),
                        SRC, "-o", mir],
                       stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, timeout=300)
    assert r.returncode == 0, r.stdout.decode("utf-8", "replace")[-400:]

    r = subprocess.run([M2C, "build", "--mir", mir, "--out", gen, "--name", "m"],
                       stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, timeout=300)
    assert r.returncode == 0, r.stdout.decode("utf-8", "replace")[-400:]

    exe = os.path.join(gen, "m.exe")
    r = subprocess.run([_cc(), "-std=c99", "-O1",
                        "-I", os.path.join(gen, "include"),
                        "-I", os.path.join(ROOT, "c_runtime", "include"),
                        os.path.join(gen, "src", "gen.c"),
                        os.path.join(gen, "src", "main.c"),
                        os.path.join(ROOT, "c_runtime", "src", "mlc_runtime.c"),
                        os.path.join(ROOT, "c_runtime", "src", "mlc_ops.c"),
                        "-o", exe],
                       stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, timeout=600)
    assert r.returncode == 0, r.stdout.decode("utf-8", "replace")[-800:]

    out = subprocess.run([exe], stdin=subprocess.DEVNULL,
                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         timeout=300).stdout.decode("utf-8", "replace")
    assert "twoout: 1 | 4" in out, out
    assert "userange: 3" in out, out

@pytest.mark.skipif(_cc() is None, reason="没有 C 编译器")
def test_multi_return_is_parity_checked():
    """参考实现（解释器）也要能跑多返回 —— 否则它永远只有 C 侧验证。

    这正是 `call2:` 加入 `mir_eval` 的判据：PA1 必须覆盖到，PA2 必须为 0。
    """
    d = tempfile.mkdtemp(prefix="m2c_multi_p_")
    mir = os.path.join(d, "m.mir")
    r = subprocess.run([sys.executable, os.path.join(ROOT, "translate", "mir.py"),
                        SRC, "-o", mir],
                       stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, timeout=300)
    assert r.returncode == 0, r.stdout.decode("utf-8", "replace")[-400:]

    r = subprocess.run([sys.executable,
                        os.path.join(ROOT, "tools", "parity_report.py"),
                        "--mir", mir],
                       stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, timeout=600)
    out = r.stdout.decode("utf-8", "replace")
    assert "PA1 已对拍 2" in out, out[-600:]
    assert "PA2 未对拍 0" in out, out[-600:]


@pytest.mark.skipif(_cc() is None, reason="没有 C 编译器")
def test_call2_char_literal_argument_is_ascii_array():
    """Call/Call2 字符字面量实参在 f64-only C 切片中物化为 1xN ASCII mlc_array。"""
    d = tempfile.mkdtemp(prefix="m2c_chararg_")
    try:
        mir = os.path.join(d, "c.mir")
        gen = os.path.join(d, "gen")
        io.open(mir, "w", encoding="utf-8", newline="\n").write(
            "version 3\nfunc:main\nret:y:f64:2\nret:z:f64:2\n"
            "call2:y,z:pair:'ab'\nend\nfunc:pair\narg:s:f64:1,2\n"
            "ret:y:f64:2\nret:z:f64:2\nop:OP-ABS:y:s\nop:OP-ABS:z:s\nend\n")
        r = subprocess.run([M2C, "build", "--mir", mir, "--out", gen, "--name", "m"],
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, timeout=300)
        assert r.returncode == 0, r.stdout.decode("utf-8", "replace")[-600:]
        exe = os.path.join(gen, "m.exe")
        r = subprocess.run([_cc(), "-std=c99", "-O1",
                            "-I", os.path.join(gen, "include"),
                            "-I", os.path.join(ROOT, "c_runtime", "include"),
                            os.path.join(gen, "src", "gen.c"),
                            os.path.join(gen, "src", "main.c"),
                            os.path.join(ROOT, "c_runtime", "src", "mlc_runtime.c"),
                            os.path.join(ROOT, "c_runtime", "src", "mlc_ops.c"),
                            "-lm", "-o", exe],
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, timeout=600)
        assert r.returncode == 0, r.stdout.decode("utf-8", "replace")[-800:]
        out = subprocess.run([exe], stdin=subprocess.DEVNULL,
                             stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                             timeout=300).stdout.decode("utf-8", "replace")
        assert "main: 97 98 | 97 98" in out, out
    finally:
        shutil.rmtree(d, ignore_errors=True)
