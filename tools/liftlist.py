#!/usr/bin/env python3
"""Lift the checked CHBList<T>::operator[] instances (hbListCheckIndex, FUN_080849dc, then the element or the default
member at +12) to C++, one function per element size and line number, and keep those whose bytes match; matches go
to <outdir>/list_index.cc (and list_index_nofp.cc)."""
import argparse
import os
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from liftstraight import VARIANTS, flags_for, functions, same, sections  # noqa: E402

HEAD = ("template <int N> struct E { char d[N]; };\n"
        "template <int N> struct L { int c; int cap; E<N> *d; E<N> dflt; };\n"
        'extern "C" {\n'
        'int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");\n')


def candidates(ins, base, data, pool):
    if "FUN_080849dc" not in pool.values() or len(ins) > 40:
        return []
    lines, sizes = set(), set()
    for k, i in enumerate(ins):
        m = re.fullmatch(r"mov\.w 0x([0-9a-f]+),r(\d+)", i)
        if m:
            off = int(m.group(1), 16) - base
            if 0 <= off < len(data) - 1:
                v = int.from_bytes(data[off:off + 2], "little")
                (lines if m.group(2) == "6" else sizes).add(v)
            continue
        m = re.fullmatch(r"mov #(\d+),r1", i)
        if m and 0 < int(m.group(1)):
            nxt = ins[k + 1:k + 6]
            if any(x.startswith("shld") for x in nxt):
                sizes.add(1 << int(m.group(1)))
            else:
                sizes.add(int(m.group(1)))
        elif i.startswith("shll2 "):
            sizes.add(4)
        elif i.startswith("shll "):
            sizes.add(2)
        elif i.startswith("shll8 "):
            sizes.add(256)
        elif i.startswith("shll16 "):
            sizes.add(65536)
    lines = lines or {851, 872}
    return [(n, ln) for ln in sorted(lines) for n in sorted(sizes | {1})]


def source(name, n, line):
    return "E<%d> *%s(L<%d> *l, int i) { if (hbListCheckIndex(l, i, %d)) return &l->d[i]; return &l->dflt; }" % (
        n, name, n, line)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("asm")
    ap.add_argument("outdir")
    ap.add_argument("--cc", required=True)
    ap.add_argument("--as", dest="asm_bin", required=True)
    ap.add_argument("--objdump", default="sh4-unknown-linux-gnu-objdump")
    args = ap.parse_args()
    skip = set()
    for f in os.listdir(args.outdir):
        if f.endswith(".cc"):
            skip.update(re.findall(r"[ *](FUN_[0-9a-f]{8})\([^)]*\) \{", open(os.path.join(args.outdir, f)).read()))
    cands = {}
    for seg in sorted(os.listdir(args.asm)):
        d = os.path.join(args.asm, seg)
        if not os.path.isdir(d):
            continue
        for f in sorted(os.listdir(d)):
            for name, base, ins, data, pool in functions(os.path.join(d, f)):
                if name in skip:
                    continue
                c = candidates(ins, base, data, pool)
                if c:
                    cands[name] = (data, [source(name, n, ln) for n, ln in c])
    found = {}
    with tempfile.TemporaryDirectory() as tmp:
        for suffix in ("", "_nofp"):
            for v in range(max((len(c[1]) for c in cands.values()), default=0)):
                todo = [(n, c) for n, c in cands.items() if n not in found and len(c[1]) > v]
                for k in range(0, len(todo), 2000):
                    chunk = todo[k:k + 2000]
                    src = os.path.join(tmp, "v%s%d_%d.cc" % (suffix, v, k))
                    with open(src, "w") as f:
                        f.write(HEAD + "\n".join(c[1][v] for _, c in chunk) + "\n}\n")
                    s, o = src[:-3] + ".s", src[:-3] + ".o"
                    subprocess.run([args.cc + "/xgcc", "-B" + args.cc + "/", "-m4", "-ml", "-fno-leading-underscore"]
                                   + VARIANTS[suffix].split() + ["-ffunction-sections", "-S", "-o", s, src], check=True)
                    subprocess.run([args.asm_bin, "-little", "--isa=sh4", "-o", o, s], check=True)
                    got = sections(o, args.objdump)
                    for n, c in chunk:
                        if same(got.get(n), c[0]):
                            found[n] = ("list_index" + suffix, c[1][v])
    byfile = {}
    for n, (kind, src) in found.items():
        byfile.setdefault(kind, []).append(src)
    for kind, funcs in sorted(byfile.items()):
        path = os.path.join(args.outdir, kind + ".cc")
        old = []
        if os.path.exists(path):
            text = open(path).read()
            old = [l for l in text.splitlines() if re.search(r"[ *]FUN_[0-9a-f]{8}\(", l)]
        lines = sorted(set(old) | set(funcs), key=lambda l: re.findall(r"[ *](FUN_[0-9a-f]{8})\(", l)[-1])
        with open(path, "w") as f:
            f.write("/* asmtree-cflags: -gcc=3.4 %s */\n" % flags_for(kind) + HEAD + "\n".join(lines) + "\n}\n")
        print(path, len(funcs))
    print("%d candidates, %d match" % (len(cands), len(found)))


if __name__ == "__main__":
    main()
