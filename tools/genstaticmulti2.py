"""Generate multi-info trace static initializers whose groups call different registration functions (FUN_080795a8/FUN_08079644 and FUN_08084e20/FUN_08084e30): genstaticmulti2.py <out.cc> <address file or comma list>; the groups come from the tst/bt branch targets, the calls and their info/name literals from the code order; keeps functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void traceInfoInitB(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void traceInfoFiniB(const CHBTraceInfo *info) __asm__("FUN_08084e30");

"""
KIND = {"80795a8": ("traceInfoInit", 1), "8079644": ("traceInfoFini", 0), "8084e20": ("traceInfoInitB", 1),
        "8084e30": ("traceInfoFiniB", 0)}
LIT = re.compile(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$")


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    raw = [l for l in t.split("\n") if l.startswith("\t.short")]
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in raw]
    first = re.search(r"\.short 0x[0-9a-f]{4}\t! ([0-9a-f]{8}) (.*)", t)
    lab = a if first.group(2).startswith("mov.l r8,@-r15") else "%08x" % (int(a, 16) - 4)
    tg = []
    for i in range(len(ins) - 1):
        if ins[i] == "tst r8,r8":
            m = re.match(r"bt(?:\.s)? 0x([0-9a-f]+)$", ins[i + 1])
            if m:
                tg.append(int(m.group(1), 16))
    calls = []
    for i, l in enumerate(ins):
        if l.startswith("jsr @r1"):
            win = ins[max(0, i - 4):i]
            callee = info = name = None
            for w in win:
                m = LIT.match(w)
                if not m:
                    continue
                reg, v = m.groups()
                if reg == "1" and v in KIND:
                    callee = v
                elif reg == "4":
                    info = v
                elif reg == "5":
                    name = v
            if callee is None or info is None:
                continue
            calls.append((callee, info, name))
    for i, l in enumerate(ins):
        if l.startswith("jmp @r1"):
            win = ins[max(0, i - 14):i]
            callee = info = None
            for w in win:
                m = LIT.match(w)
                if not m:
                    continue
                reg, v = m.groups()
                if reg == "1" and v in KIND:
                    callee = v
                elif reg == "4":
                    info = v
            if callee and info:
                calls.append((callee, info, None))
    groups = []
    for x in tg:
        if groups and abs(groups[-1][0] - x) <= 4:
            groups[-1][1] += 1
        else:
            groups.append([x, 1])
    sizes = [g[1] for g in groups]
    if sum(sizes) != len(calls) or not calls:
        return None
    return lab, sizes, calls


def z(h):
    return h.zfill(8)


items = []
for a in addrs:
    try:
        r = parse(a)
    except (OSError, AttributeError):
        continue
    if not r:
        continue
    lab, sizes, calls = r
    infos = []
    names = []
    s = ""
    for c, info, name in calls:
        if info not in infos:
            infos.append(info)
            s += 'extern const CHBTraceInfo t%s_%s __asm__("d_%s");\n' % (a, info, z(info))
        if name and name not in names:
            names.append(name)
            s += 'extern const char n%s_%s[] __asm__("s_%s");\n' % (a, name, z(name))
    s += 'void f%s(int initialize, int priority) __asm__("FUN_%s");\n\nvoid f%s(int initialize, int priority)\n{\n    int k = 0xffff;\n    int g;\n' % (a, lab, a)
    pos = 0
    for sz in sizes:
        fn, kind = KIND[calls[pos][0]]
        s += "    g = priority == k && initialize == %d;\n" % kind
        for j in range(sz):
            c, info, name = calls[pos]
            fn, kind = KIND[c]
            if name:
                s += "    if (int c = g)\n        %s(&t%s_%s, n%s_%s);\n" % (fn, a, info, a, name)
            else:
                s += "    if (int c = g)\n        %s(&t%s_%s);\n" % (fn, a, info)
            pos += 1
    s += "}\n\n"
    items.append((a, lab, s))
open(out, "w").write(HEAD + "".join(b for _, _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[1] not in bad]
open(out, "w").write(HEAD + "".join(b for _, _, b in good))
print("matched", len(good), "of", len(items), "bad", sorted(bad)[:20])
