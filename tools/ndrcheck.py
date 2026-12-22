#!/usr/bin/env python3
"""Compile an ndr (or --bin <name>: another ndr-layout binary) source with -ffunction-sections (flags from its cflags comment or the ndr defaults, names from its
asmtree-syms comment) and compare every FUN_xxxxxxxx function with the firmware at its address. Pool words that
name an address (FUN_/d_/s_, local labels) must hold that address; words naming anything else are masked.
Prints one line per function; --dis FUN prints both disassemblies side by side."""
import argparse
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from objmatch import sections, symbols, disasm, v2o

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAME = "ndr"
BIN = None
RODATA = None
FLAGS = ("-O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing "
         "-fno-zero-initialized-in-bss").split()
HBFLAGS = "-Os -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop".split()
BINFLAGS = {"srv_drivehandler": HBFLAGS, "dev-irc": HBFLAGS, "dev-mv2trace": HBFLAGS}
QNXDEFS = "-D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__".split()
ADDR = re.compile(r"^(?:FUN|d|s)_([0-9a-f]{8})$")


def setup(name):
    global NAME, BIN, RODATA
    NAME = name
    for line in open(os.path.join(ROOT, "src/%s/build.mk" % name)):
        if line.startswith(name + ".orig :="):
            tree = re.search(r"^FW_TREE=(\S+)", open(os.path.join(ROOT, "layout/hnav.fw")).read(), re.M).group(1)
            BIN = os.path.join(ROOT, "firmware", tree + line.split(":=", 1)[1].strip())
    for line in open(os.path.join(ROOT, "layout/%s.link" % name)):
        p = line.split()
        if p[:2] == ["section", ".rodata"]:
            RODATA = int(p[2], 16)


def imports():
    out = {}
    for line in open(os.path.join(ROOT, "layout/%s.link" % NAME)):
        p = line.split("#", 1)[0].split()
        if len(p) >= 3 and p[0] in ("import", "export"):
            out.setdefault(p[1], int(p[2], 16))
    return out


def bodies():
    ends = {}
    starts = []
    cur = None
    for line in open(os.path.join(ROOT, "layout/%s.bodies" % NAME)):
        p = line.split()
        if p[0] == "F":
            cur = int(p[1], 16)
            starts.append(cur)
        elif p[0] == "R":
            ends[cur] = max(ends.get(cur, 0), int(p[2], 16))
    return ends


def symmap(text):
    syms = {}
    for m in re.finditer(r"/\* asmtree-syms: (.*?) \*/", text, re.S):
        for kv in m.group(1).split():
            k, v = kv.split("=")
            a = int(v, 16)
            syms[k] = ("FUN_%08x" if a < RODATA else "d_%08x") % a
    return syms


def compile_src(src, tmp, extra=()):
    text = open(src).read()
    m = re.search(r"^/\* cflags: (.*) \*/$", text, re.M)
    flags = [f for f in m.group(1).split() if f != "-gcc=3.4"] if m else BINFLAGS.get(NAME, FLAGS) + (["-fno-exceptions", "-fno-rtti", "-fno-builtin"] if src.endswith(".cc") else [])
    inc = os.environ["QNX_INCLUDE"]
    if src.endswith(".cc"):
        incs = ["-nostdinc", "-nostdinc++", "-I" + inc + "/cpp/c", "-I" + inc + "/cpp", "-I" + inc]
    else:
        incs = ["-nostdinc", "-I" + inc, "-D__LANGUAGE_C", "-D_LANGUAGE_C"]
    g = os.environ["GCC_3_4_4"] + "/gcc"
    res = subprocess.run([g + "/xgcc", "-B" + g + "/", "-m4", "-ml", "-fno-leading-underscore"] + QNXDEFS +
                         ["-I" + os.path.dirname(os.path.abspath(src))] + incs + flags + list(extra) +
                         ["-ffunction-sections", "-S", "-o", tmp + "/c.s", src], capture_output=True, text=True)
    if res.returncode:
        sys.stderr.write(res.stderr[:4000])
        return None
    s = open(tmp + "/c.s").read().replace(".gnu.linkonce.t.", ".text.")
    syms = symmap(text)
    if syms:
        s = re.sub(r"(?<![\w$])(" + "|".join(map(re.escape, syms)) + r")\b", lambda r: syms[r.group(1)], s)
        s = re.sub(r"^\t\.(?:local|comm)\t(?:" + "|".join(sorted(set(syms.values()))) + r")\b.*\n", "", s, flags=re.M)
    s = re.sub(r"^\t\.set\t(\.LTHUNK\d+),.*\n", "", s, flags=re.M)
    open(tmp + "/r.s", "w").write(s)
    res = subprocess.run(["sh4-unknown-linux-gnu-as", "-little", "--isa=sh4", "-o", tmp + "/r.o", tmp + "/r.s"],
                         capture_output=True, text=True)
    if res.returncode:
        sys.stderr.write(res.stderr[:4000])
        return None
    return open(tmp + "/r.o", "rb").read()


UNRESOLVED = set()
SUGGEST = []
REAL = {"slogf", "vslogf", "__sdivsi3_i4", "__udivsi3_i4", "__divdi3_i4", "__udivdi3_i4", "__movstr_i4_even",
        "__movstr_i4_odd", "__movstrSI12_i4", "__set_fpscr"}


def functions(o, named):
    secs = sections(o)
    syms = list(symbols(o, secs))
    out = {}
    for i, s in enumerate(secs):
        m = re.match(r"\.text\.(FUN_[0-9a-f]{8})$", s[0])
        if not m:
            continue
        data = bytearray(o[s[5]:s[5] + s[6]])
        want = {}
        for r in secs:
            if r[2] == 4 and r[8] == i:
                for k in range(r[6] // 12):
                    roff, info, add = struct.unpack_from("<IIi", o, r[5] + 12 * k)
                    _, name, value, _, _, shndx = syms[info >> 8]
                    add += struct.unpack_from("<i", data, roff)[0]
                    a = ADDR.match(name)
                    if a:
                        want[roff] = int(a.group(1), 16) + add
                    elif name in named and named[name]:
                        want[roff] = named[name] + add
                    elif 0 < shndx < len(secs) and re.match(r"\.text\.FUN_[0-9a-f]{8}$", secs[shndx][0]):
                        want[roff] = int(secs[shndx][0][10:], 16) + value + add
                    elif 0 < shndx < len(secs) and secs[shndx][0].startswith(".rodata"):
                        rs = secs[shndx]
                        lit = o[rs[5] + value + add:rs[5] + rs[6]]
                        want[roff] = lit[:lit.index(b"\0") + 1] if b"\0" in lit else lit[:4]
                    else:
                        want[roff] = None
                        if name not in REAL and (shndx == 0 or secs[shndx][0].startswith(".text.")):
                            UNRESOLVED.add(name)
        out[m.group(1)] = (bytes(data), want)
    return out


def off(fw, a):
    ph = struct.unpack_from("<I", fw, 0x1C)[0]
    for k in range(struct.unpack_from("<H", fw, 0x2C)[0]):
        t, o, va, _, fs, _, _, _ = struct.unpack_from("<8I", fw, ph + 32 * k)
        if t == 1 and va <= a < va + fs:
            return o + a - va
    return None


def compare(fw, name, data, want, ends):
    a = int(name[4:], 16)
    end = ends.get(a, a + len(data))
    n = max(len(data), end - a)
    orig = fw[v2o(fw, a):v2o(fw, a) + n]
    diff = 0
    i = 0
    while i < n:
        if i in want:
            ov = struct.unpack_from("<I", orig, i)[0] if i + 4 <= len(orig) else -1
            if isinstance(want[i], bytes):
                o = off(fw, ov)
                if o is None or fw[o:o + len(want[i])] != want[i]:
                    diff += 2
            elif want[i] is not None and ov != want[i]:
                diff += 2
                SUGGEST.append((want[i], ov))
            i += 4
            continue
        if i + 2 > len(data) or data[i:i + 2] != orig[i:i + 2]:
            diff += 1
        i += 2
    return diff, n // 2, orig


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("src")
    ap.add_argument("--dis", action="append", default=[])
    ap.add_argument("-q", action="store_true", help="only differing functions and the total")
    ap.add_argument("-f", action="append", default=[], help="extra compiler flag")
    ap.add_argument("--bin", default="ndr")
    ap.add_argument("--suggest", action="store_true", help="print the firmware word for each mismatched named pool word")
    a = ap.parse_args()
    setup(a.bin)
    fw = open(BIN, "rb").read()
    ends = bodies()
    with tempfile.TemporaryDirectory() as tmp:
        o = compile_src(a.src, tmp, a.f)
        if o is None:
            sys.exit(2)
        funcs = functions(o, imports())
    good = 0
    for name in sorted(funcs):
        data, want = funcs[name]
        try:
            diff, n, orig = compare(fw, name, data, want, ends)
        except (Exception, SystemExit):
            print("%s absent" % name)
            continue
        good += diff == 0
        if diff or not a.q:
            print("%s %s %d/%d" % (name, "ok" if diff == 0 else "DIFF", diff, n))
        if name in a.dis or "all" in a.dis and diff:
            addr = int(name[4:], 16)
            x = disasm(data, addr)
            y = disasm(orig, addr)
            for k in range(max(len(x), len(y))):
                l = x[k] if k < len(x) else ""
                r = y[k] if k < len(y) else ""
                print("%s %-44s %s" % (" " if l.split("\t")[1:] == r.split("\t")[1:] else "*", l[:44], r))
    if a.suggest:
        for w, o in sorted(set(SUGGEST)):
            print("suggest %08x %08x" % (w, o))
    for name in sorted(UNRESOLVED):
        print("unresolved:", name)
    print("%d of %d match" % (good, len(funcs)))
    sys.exit(0 if good == len(funcs) and not UNRESOLVED else 1)


if __name__ == "__main__":
    main()
