# -*- coding: utf-8 -*-
"""构建 14 张英文版架构 SVG（candidate 在 docs/architecture/en/candidates/）。

为什么只提交 SVG、不提交英文 HTML：
    英文 HTML 与中文 HTML 是同一套渲染器的两份产物，各约 700 KB；
    全量提交会把 10 MB 的 HTML 再翻一倍。README 需要的是**矢量图**，
    交互阅读仍走中文 `docs/architecture/index.html`。因此本工具把
    archify 渲染到临时目录，只把裁剪后的 SVG 落到 `en/svg/`。

用法：
    python tools/build_arch_svg_en.py
    python tools/build_arch_svg_en.py --only 00-overall
    python tools/build_arch_svg_en.py --check
"""
import argparse
import hashlib
import io
import json
import os
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
ARCH = os.path.join(ROOT, "docs", "architecture")
EN = os.path.join(ARCH, "en")
CAND = os.path.join(EN, "candidates")
SVG = os.path.join(EN, "svg")
INDEX = os.path.join(ARCH, "FLOW_INDEX.json")
ARCHIFY = os.environ.get("ARCHIFY_BIN",
                         r"D:/work/rea/archify/archify/bin/archify.mjs")

sys.path.insert(0, HERE)
from export_arch_svg import extract_svg  # noqa: E402


def _types():
    with io.open(INDEX, encoding="utf-8") as fh:
        data = json.load(fh)
    return dict((x["id"], x["type"]) for x in data.get("items") or [])


def _quality(iid):
    return "standard" if iid in ("12-dataflow", "13-sequence") else "showcase"


def build(only=None):
    types = _types()
    if not os.path.isdir(SVG):
        os.makedirs(SVG)
    ids = sorted(types)
    if only:
        ids = [x for x in ids if x == only]
        if not ids:
            print("unknown id: %s" % only)
            return 2
    _manifest = {}
    for iid in ids:
        cand = os.path.join(CAND, iid + ".json")
        if not os.path.isfile(cand):
            print("MISSING %s" % cand)
            continue
        typ, q = types[iid], _quality(iid)
        v = subprocess.run(
            # R1387：候选里声明了 `sources`（源码取证）时，archify 要求 `--repo-root`
            # 才能验证证据 —— 不传的话这一张会 VALIDATE_FAIL，而 `--check` 只验存在性，
            # 于是旧 SVG 会**静默留下**。这里统一传仓库根。
            ["node", ARCHIFY, "validate", typ, cand, "--quality", q,
             "--repo-root", ROOT],
            stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            universal_newlines=True, timeout=180)
        if v.returncode != 0:
            print("VALIDATE_FAIL %s %s" % (iid, (v.stdout or "")[-300:]))
            continue
        html = os.path.join(tempfile.gettempdir(), iid + ".en.html")
        r = subprocess.run(
            ["node", ARCHIFY, "render", typ, cand, html, "--quality", q,
             "--repo-root", ROOT],
            stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            universal_newlines=True, timeout=300)
        if r.returncode != 0:
            print("RENDER_FAIL %s %s" % (iid, (r.stdout or "")[-300:]))
            continue
        svg, css_len = extract_svg(html, keep_fonts=False)
        if not svg:
            print("NO_SVG %s" % iid)
            continue
        out = os.path.join(SVG, iid + ".svg")
        with io.open(out, "w", encoding="utf-8", newline="\n") as fh:
            fh.write('<?xml version="1.0" encoding="UTF-8"?>\n' + svg + "\n")
        _manifest[iid] = {
            "candidate_sha256": _sha256(cand),
            "svg_sha256": _sha256(out),
            "svg_bytes": os.path.getsize(out),
        }
        print("%-22s svg=%7d css=%5d" % (iid, os.path.getsize(out), css_len))
    if not only:
        _write_manifest(_manifest)
    else:
        _merge_manifest(_manifest)
    return 0


MANIFEST = os.path.join(SVG, "MANIFEST.json")


def _sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as fh:
        for chunk in iter(lambda: fh.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def _write_manifest(items):
    io.open(MANIFEST, "w", encoding="utf-8", newline="\n").write(
        json.dumps({"version": 1, "tool": "tools/build_arch_svg_en.py",
                    "items": items}, ensure_ascii=False, indent=2, sort_keys=True)
        + "\n")


def _merge_manifest(items):
    """单张重建时与既有清单合并，不丢其他条目。"""
    old = {}
    try:
        old = dict(json.load(io.open(MANIFEST, encoding="utf-8")).get("items") or {})
    except (OSError, ValueError):
        old = {}
    old.update(items)
    _write_manifest(old)


def check():
    """**比哈希**，不只验存在性（R1388）。

    为什么必须比哈希：R1387 实测 —— `08-fix-loop` 迁到 v3 后中文 SVG 重导了，
    英文 SVG 却还是 v2 那张，而旧的 `--check` 只验"存在且是合法 XML"，报 OK。
    与 `export_arch_svg.py --check` 同口径：**candidate 与 svg 的 sha256 都要对上**。
    """
    types = _types()
    bad = []
    try:
        man = dict(json.load(io.open(MANIFEST, encoding="utf-8")).get("items") or {})
    except (OSError, ValueError):
        return _fail(["缺英文 SVG 哈希清单：%s（先跑一次 build）" % MANIFEST])
    for iid in sorted(types):
        path = os.path.join(SVG, iid + ".svg")
        cand = os.path.join(CAND, iid + ".json")
        if not os.path.isfile(path):
            bad.append("%s 缺 SVG" % iid)
            continue
        try:
            ET.fromstring(io.open(path, "rb").read())
        except ET.ParseError as e:
            bad.append("%s SVG 不是合法 XML：%s" % (iid, e))
            continue
        item = man.get(iid)
        if not item:
            bad.append("%s 未登记进英文清单" % iid)
            continue
        if os.path.isfile(cand) and _sha256(cand) != item.get("candidate_sha256"):
            bad.append("%s 的候选已变，英文 SVG 陈旧" % iid)
        if _sha256(path) != item.get("svg_sha256"):
            bad.append("%s 的 SVG 与清单哈希不符" % iid)
    if bad:
        return _fail(bad)
    print("build_arch_svg_en: OK（%d 张英文 SVG 存在、合法且哈希与清单一致）"
          % len(types))
    return 0


def _fail(bad):
    for b in bad:
        print("  - %s" % b)
    return 1


def main(argv=None):
    ap = argparse.ArgumentParser(description="构建英文版架构 SVG")
    ap.add_argument("--only", help="只构建一张")
    ap.add_argument("--check", action="store_true", help="只校验产物")
    args = ap.parse_args(argv)
    if args.check:
        return check()
    return build(only=args.only)


if __name__ == "__main__":
    sys.exit(main())
