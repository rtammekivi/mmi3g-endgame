#!/usr/bin/env python3
"""Compile a C source and compare every function named FUN_<addr> (or FUN_<addr>__<n>) with the firmware binary:
funcheck.py [-b binary] [--dis FUN_x]... [--first] <source.c>... Run in nix develop. The cflags come from the source's
`cflags:` head comment. A function matches when its bytes (relocations masked) equal the firmware and its size fills
the slot up to the next function in layout/<binary>.bodies, or leaves a two-byte pad there."""
import argparse
import bisect
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import objmatch as om

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
QD = ["-D__LANGUAGE_C", "-D_LANGUAGE_C", "-D__QNX__", "-D__QNXNTO__", "-D__unix__", "-D__unix", "-D__ELF__", "-D__SH__",
      "-D__SH4__", "-D__sh__", "-D__LITTLEENDIAN__"]
DEFAULT = ["-gcc=3.4", "-Os", "-fno-gcse", "-fno-omit-frame-pointer"]


class Binary:
    def __init__(self, name):
        orig = None
        for mk in os.listdir(ROOT + "/src"):
            p = "%s/src/%s/build.mk" % (ROOT, mk)
            if os.path.exists(p):
                m = re.search(r"^%s\.orig := (\S+)" % re.escape(name), open(p).read(), re.M)
                if m:
                    orig = m.group(1)
        tree = re.search(r"^FW_TREE=(\S+)", open(ROOT + "/layout/hnav.fw").read(), re.M).group(1)
        self.data = open(ROOT + "/firmware/" + tree + orig, "rb").read()
        bodies = "%s/layout/%s.hnav.bodies" % (ROOT, name)
        if not os.path.exists(bodies):
            bodies = "%s/layout/%s.bodies" % (ROOT, name)
        self.starts = sorted(int(l.split()[1], 16) for l in open(bodies)
                             if l.startswith("F "))

    def off(self, a):
        return om.v2o(self.data, a)

    def slot(self, a, size):
        k = bisect.bisect_right(self.starts, a)
        return (self.starts[k] if k < len(self.starts) else a + size) - a


_bins = {}


def binary(name):
    if name not in _bins:
        _bins[name] = Binary(name)
    return _bins[name]


def compile_(src, tmp):
    t = open(src).read()
    m = re.search(r"^/\* (?:asmtree-)?cflags: (.*) \*/$", t, re.M)
    fl = m.group(1).split() if m else DEFAULT
    g = os.environ["GCC_3_3_5"] + "/gcc"
    if fl and fl[0] == "-gcc=3.4":
        g = os.environ["GCC_3_4_4"] + "/gcc"
    fl = [f for f in fl if not f.startswith("-gcc=") and f != "-nopad"]
    r = subprocess.run([g + "/xgcc", "-B" + g + "/", "-m4", "-ml", "-fno-leading-underscore", "-nostdinc",
                        "-I" + os.environ["QNX_INCLUDE"], "-I" + os.path.dirname(os.path.abspath(src))] + QD +
                       ["-fdelayed-branch"] + fl + ["-ffunction-sections", "-S", "-o", tmp + "/f.s", src],
                       capture_output=True, text=True)
    if r.returncode:
        return r.stderr
    subprocess.run([os.environ["BINUTILS_2_16_1"] + "/gas/as-new", "--isa=sh4", "-little", "-o", tmp + "/f.o",
                    tmp + "/f.s"], check=True)
    return None


def norm(t):
    t = t.split("\t", 1)[-1] if "\t" in t else t
    t = re.sub(r"^([0-9a-f]{2} )+\s*", "", t.strip())
    t = re.sub(r"(bra|bsr|bt|bf)(\.s)?\s+0x[0-9a-f]+", r"\1 B", t)
    t = re.sub(r"(mov\.[lw])\s+0x[0-9a-f]+,(r\d+)\s*!\s*(\w+)", r"\1 P,\2", t)
    return re.sub(r"\s+", " ", t.split("!")[0]).strip()


def show(x, y, first):
    k = 0
    if first:
        nx, ny = [norm(t) for t in x], [norm(t) for t in y]
        k = next((i for i in range(min(len(nx), len(ny))) if nx[i] != ny[i]), None)
        if k is None:
            return
        rng = range(max(0, k - 3), min(max(len(x), len(y)), k + 6))
    else:
        rng = range(max(len(x), len(y)))
    for i in rng:
        p = x[i] if i < len(x) else ""
        q = y[i] if i < len(y) else ""
        print("%s %-44s | %s" % ("*" if (first and i >= k) or (not first and p != q) else " ", p, q))


def check(src, dis=(), quiet=False, first=False, bin_="SSSProcess"):
    b = binary(bin_)
    d = b.data
    res = {}
    with tempfile.TemporaryDirectory() as tmp:
        err = compile_(src, tmp)
        if err:
            if not quiet:
                print(err[:3000])
            return None
        o = open(tmp + "/f.o", "rb").read()
        secs = om.sections(o)
        syms = list(om.symbols(o, secs))
        relocs = {}
        for s in secs:
            if s[2] == 4:
                for i in range(s[6] // 12):
                    off, info, _ = struct.unpack_from("<IIi", o, s[5] + 12 * i)
                    relocs.setdefault(s[8], []).append((off, info & 0xff))
        for idx, s in enumerate(secs):
            name, _, typ, flags, _, off, size = s[:7]
            if typ != 1 or not flags & 4 or size == 0:
                continue
            fn = [n for _, n, v, sz, info, sh in syms
                  if sh == idx and info & 0xf == 2 and re.match(r"FUN_[0-9a-f]{8}(__\d+)?$", n)]
            if not fn:
                continue
            a = int(fn[0][4:12], 16)
            ours = bytearray(o[off:off + size])
            fo = b.off(a)
            orig = bytearray(d[fo:fo + size])
            for roff, rt in relocs.get(idx, []):
                for i in range(roff, min(roff + (4 if rt in (1, 2, 160, 161, 166, 167) else 2), size)):
                    ours[i] = orig[i] = 0
            diff = sum(1 for i in range(0, size, 2) if ours[i:i + 2] != orig[i:i + 2])
            want = b.slot(a, size)
            okl = size == want or (size + 2 == want and d[fo + size:fo + size + 2] in (b"\0\0", b"\x09\x00"))
            res[fn[0]] = (diff, size, want, okl)
            if not quiet:
                print("%s %s %d/%d halfwords differ, size %d want %d" %
                      (fn[0], "OK" if diff == 0 and okl else "--", diff, size // 2, size, want))
            if fn[0] in dis:
                show(om.disasm(bytes(orig) + d[fo + size:fo + want], a), om.disasm(bytes(ours), a), first)
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-b", "--binary", default="SSSProcess")
    ap.add_argument("--dis", action="append", default=[])
    ap.add_argument("--first", action="store_true")
    ap.add_argument("src", nargs="+")
    a = ap.parse_args()
    for f in a.src:
        check(f, a.dis, first=a.first, bin_=a.binary)


if __name__ == "__main__":
    main()
