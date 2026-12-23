"""Static initializers with many trace infos (genstaticmulti variant for functions whose literal pools are split): the calls, arguments and group sizes come from the instruction stream. genstaticmulti4.py <out.cc> <address file or comma list>; keeps functions that match. Run from the repo root in nix develop."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void strInit(const CHBTraceInfo *obj, const char *s) __asm__("FUN_08078040");
void strFini(const CHBTraceInfo *obj) __asm__("FUN_08077774");

"""


INITS = {0x80795a8, 0x8078040}
FINIS = {0x8079644, 0x8077774}


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    first = re.search(r"\.short 0x[0-9a-f]{4}\t! ([0-9a-f]{8}) (.*)", t)
    lab = a if first.group(2).startswith("mov.l r8,@-r15") else "%08x" % (int(a, 16) - 4)
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) if False else l.split("\t! ", 1)[1] for l in t.split("\n") if l.startswith("\t.short")]
    ins = [re.sub(r"^[0-9a-f]{8} ", "", x) for x in ins]
    names = {}
    for m in re.finditer(r"\.(?:u)?a?long (\S+)\t! ([0-9a-f]{8})", t):
        pass
    pool = {}
    for m in re.finditer(r"\.(?:u)?a?long (\S+)\t", t):
        tok = m.group(1)
        if tok.startswith("0x"):
            v = int(tok[2:], 16)
            pool[v] = "d_%08x" % v
        elif tok.startswith(("s_", "d_")):
            pool[int(tok[2:], 16)] = tok
    r = {}
    last = None
    calls = []
    sizes = []
    cur = 0
    for i, l in enumerate(ins):
        m = re.match(r"mov\.l 0x[0-9a-f]+,r([145]) ! ([0-9a-f]+)$", l)
        if m:
            r[m.group(1)] = int(m.group(2), 16)
            continue
        if l in ("jsr @r1", "jmp @r1"):
            fn = r.get("1")
            if fn not in INITS | FINIS:
                return None
            info = r.get("4")
            st = r.get("5") if fn in INITS else None
            if info is None or (fn in INITS and st is None):
                return None
            nm = lambda v: ("s_%08x" if v < 0x09a00000 else "d_%08x") % v
            calls.append((fn, nm(info), nm(st) if st is not None else None))
            cur += 1
            nx = i + 2 if i + 1 < len(ins) and ins[i + 1] == "nop" else i + 1
            if nx >= len(ins) or ins[nx] != "tst r8,r8":
                sizes.append(cur)
                cur = 0
            r = {}
    if cur or not calls:
        return None
    return lab, calls, sizes


items = []
for a in addrs:
    try:
        rr = parse(a)
    except OSError:
        continue
    if not rr:
        continue
    lab, calls, sizes = rr
    s = ""
    infos = {}
    strs = {}
    for fn, info, st in calls:
        if info not in infos:
            infos[info] = "t%s_%d" % (a, len(infos))
            s += 'extern const CHBTraceInfo %s __asm__("%s");\n' % (infos[info], info)
        if st and st not in strs:
            strs[st] = "n%s_%d" % (a, len(strs))
            s += 'extern const char %s[] __asm__("%s");\n' % (strs[st], st)
    s += 'void f%s(int initialize, int priority) __asm__("FUN_%s");\n\nvoid f%s(int initialize, int priority)\n{\n    int k = 0xffff;\n    int g;\n' % (a, lab, a)
    pos = 0
    for sz in sizes:
        kd = calls[pos][0]
        s += "    g = priority == k && initialize == %s;\n" % ("1" if kd in INITS else "0")
        for j in range(sz):
            fn, info, st = calls[pos]
            if fn in INITS:
                s += "    if (int c = g)\n        %s(&%s, %s);\n" % ("traceInfoInit" if fn == 0x80795a8 else "strInit", infos[info], strs[st])
            else:
                s += "    if (int c = g)\n        %s(&%s);\n" % ("traceInfoFini" if fn == 0x8079644 else "strFini", infos[info])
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
