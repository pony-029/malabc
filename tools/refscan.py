# -*- coding: utf-8 -*-
"""跨模块引用扫描（R1453）：`<模块>.<属性>` 里的属性必须真实存在。

为什么单独一个模块
==================
`test_r1442` 一开始只盯 `defense_*` 两个模块，因为一扩到全仓就冒 6 条假阳性：

    brain = d.get("brain") or {}      # 局部变量叫 brain
    brain.get(...)                    # 这是 dict.get，不是 tools/brain.py 的属性

**模块名与同名局部变量在 AST 里长得一样**（都是 `Name`），要区分只能做
"这个名字在本文件里有没有被重新绑定"的分析 —— 也就是**作用域分析**。
它足够小，但足够容易写错；所以单独成模块，配 3 条微型用例（见
`tests/test_matlabc.py::test_r1453_shadow_analysis`），再谈"扩到全仓"。
"""
from __future__ import print_function

import ast
import io
import os


def shadowed_names(tree):
    """本文件里**被绑定过**的名字（绑定了就不再是模块）。

    收录：赋值 / for / with / except as / 推导式目标 / 函数与 lambda 的形参。
    刻意**不**收录 `import X`（那正是模块绑定的来源）。
    """
    out = set()
    for node in ast.walk(tree):
        if isinstance(node, ast.Assign):
            for t in node.targets:
                out |= _names_in_target(t)
        elif isinstance(node, (ast.AugAssign, ast.AnnAssign)):
            out |= _names_in_target(node.target)
        elif isinstance(node, (ast.For, ast.AsyncFor, ast.comprehension)):
            out |= _names_in_target(node.target)
        elif isinstance(node, ast.withitem):
            if node.optional_vars is not None:
                out |= _names_in_target(node.optional_vars)
        elif isinstance(node, ast.ExceptHandler):
            if node.name:
                out.add(node.name)
        elif isinstance(node, (ast.FunctionDef, ast.AsyncFunctionDef, ast.Lambda)):
            for a in list(getattr(node.args, "args", [])) + \
                     list(getattr(node.args, "kwonlyargs", [])) + \
                     ([node.args.vararg] if getattr(node.args, "vararg", None) else []) + \
                     ([node.args.kwarg] if getattr(node.args, "kwarg", None) else []):
                if a is not None and getattr(a, "arg", None):
                    out.add(a.arg)
    return out


def _names_in_target(t):
    if isinstance(t, ast.Name):
        return {t.id}
    if isinstance(t, (ast.Tuple, ast.List)):
        s = set()
        for e in t.elts:
            s |= _names_in_target(e)
        return s
    if isinstance(t, ast.Starred):
        return _names_in_target(t.value)
    return set()


def missing_refs(paths, modules, skip_files=()):
    """扫一组 `.py`，返回 [(文件, `模块.属性`)] —— 属性不存在的那种。

    `modules` 是 {名字: 已导入的模块}；`skip_files` 是文件 basename 的集合
    （模块文件自身不算"引用"）。
    """
    bad = []
    for path in paths:
        fn = os.path.basename(path)
        if fn in skip_files or fn[:-3] in modules:
            continue
        try:
            tree = ast.parse(io.open(path, encoding="utf-8",
                                     errors="replace").read())
        except SyntaxError:
            bad.append((fn, "（语法错，无法解析）"))
            continue
        shadow = shadowed_names(tree)
        for node in ast.walk(tree):
            if not isinstance(node, ast.Attribute):
                continue
            base = node.value
            if not isinstance(base, ast.Name) or base.id not in modules:
                continue
            if base.id in shadow:
                continue          # 被局部变量遮蔽：不是模块属性
            attrs = modules[base.id]
            if isinstance(attrs, (set, frozenset, list, tuple)):
                ok = node.attr in attrs
            else:
                ok = hasattr(attrs, node.attr)
            if not ok:
                bad.append((fn, base.id + "." + node.attr))
    return bad


def module_attrs(path):
    """不 import，只看源码里**顶层**定义了哪些名字（R1453 的安全版）。

    为什么要这么做：`import tools/build_vsix.py` 会**真的构建 vsix 并尝试安装**（实测）。
    跨模块引用扫描只需要"这个名字存在吗"，不需要副作用 —— 所以用 AST 取
    顶层 `def` / `class` / 赋值 / `import as` 的名字。
    """
    try:
        tree = ast.parse(io.open(path, encoding="utf-8", errors="replace").read())
    except (SyntaxError, IOError, OSError):
        return set()
    names = set()
    for node in tree.body:
        if isinstance(node, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)):
            names.add(node.name)
        elif isinstance(node, ast.Assign):
            for t in node.targets:
                names |= _names_in_target(t)
        elif isinstance(node, ast.AnnAssign) and isinstance(node.target, ast.Name):
            names.add(node.target.id)
        elif isinstance(node, (ast.Import, ast.ImportFrom)):
            for a in node.names:
                names.add(a.asname or (a.name.split(".")[0]))
        elif isinstance(node, ast.If):          # `if __name__ == "__main__"` 之外的条件定义
            for sub in node.body:
                if isinstance(sub, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)):
                    names.add(sub.name)
    return names


class _ModSet(object):
    """把"名字 → 属性集合"伪装成模块，给 `missing_refs` 用（不 import）。"""

    def __init__(self, attrs):
        self._attrs = attrs

    def __hasattr__(self, name):                # pragma: no cover - 不用
        return name in self._attrs


def modules_from_tools(tools_dir):
    """扫 `tools/*.py`，返回 {名字: 属性集合}（**不执行任何模块**）。"""
    out = {}
    for fn in sorted(os.listdir(tools_dir)):
        if not fn.endswith(".py"):
            continue
        name = fn[:-3]
        if not name.isidentifier():
            continue
        out[name] = module_attrs(os.path.join(tools_dir, fn))
    return out


def _target_file(pkg_dir, mod):
    """`pkg_dir` 下的模块名 → 文件路径（模块或包）。"""
    if not mod:
        init = os.path.join(pkg_dir, "__init__.py")
        return init if os.path.isfile(init) else None
    base = os.path.join(pkg_dir, *mod.split("."))
    for cand in (base + ".py", os.path.join(base, "__init__.py")):
        if os.path.isfile(cand):
            return cand
    return None


def missing_imports(paths, pkg_dirs):
    """核对 `from .x import y` / `from pkg.x import y` —— y 必须在目标模块里真实存在（R1468）。

    `pkg_dirs` 形如 {"translate": "translate"}：包名 → 目录。

    为什么只查"顶层名字"：`from .mir import MIR` 里的 MIR 必须出现在 `mir.py`
    的顶层（def/class/赋值/import-as）；**不追**二次导入的星号与动态 getattr。
    这一层已经能抓住"改名后忘了改 import"——那是搬家最常见的伤。
    """
    bad = []
    for path in paths:
        pkg = None
        for name, d in pkg_dirs.items():
            if os.path.abspath(path).startswith(os.path.abspath(d) + os.sep):
                pkg = name
                break
        if pkg is None:
            continue
        try:
            tree = ast.parse(io.open(path, encoding="utf-8",
                                     errors="replace").read())
        except (SyntaxError, IOError, OSError):
            bad.append((os.path.basename(path), "（无法解析）"))
            continue
        pkg_dir = pkg_dirs[pkg]
        for node in ast.walk(tree):
            if not isinstance(node, ast.ImportFrom):
                continue
            if node.level:
                target = _target_file(pkg_dir, node.module or "")
            elif node.module and node.module.split(".")[0] == pkg:
                sub = node.module.split(".")[1:]
                target = _target_file(pkg_dir, ".".join(sub))
            else:
                continue
            if target is None:
                bad.append((os.path.basename(path), node.module or "（相对）"))
                continue
            have = module_attrs(target)
            # 目标若是包，名字也可能是子模块
            for a in node.names:
                if a.name == "*":
                    continue
                if a.name in have:
                    continue
                if os.path.isdir(os.path.join(os.path.dirname(target), a.name)):
                    continue
                if os.path.isfile(os.path.join(os.path.dirname(target),
                                               a.name + ".py")):
                    continue
                bad.append((os.path.basename(path),
                            "%s.%s" % (node.module or ".", a.name)))
    return bad
