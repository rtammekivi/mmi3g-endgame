"""Generate trace-info static initializers with many infos (init groups when initialize == 1, fini groups in reverse order when initialize == 0, priority 0xffff; each group recomputes the condition): genstaticmulti.py <out.cc> <address file or comma list>; group sizes come from the branch targets; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

"""


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    raw = [l for l in t.split("\n") if l.startswith("\t.short")]
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in raw]
    first = re.search(r"\.short 0x[0-9a-f]{4}\t! ([0-9a-f]{8}) (.*)", t)
    lab = a if first.group(2).startswith("mov.l r8,@-r15") else "%08x" % (int(a, 16) - 4)
    if len(pool) < 5 or pool[0] != "0x0000ffff" or pool[1] != "FUN_080795a8" or pool[-1] != "FUN_08079644":
        return None
    body = pool[2:-1]
    if len(body) % 2:
        return None
    pairs = []
    for i in range(0, len(body), 2):
        x, y = body[i], body[i + 1]
        if not y.startswith("s_"):
            return None
        pairs.append(("d_0" + x[3:] if x.startswith("0x0") else x, y))
    n = len(pairs)
    tg = []
    for i in range(len(ins) - 1):
        if ins[i] == "tst r8,r8":
            m = re.match(r"bt(?:\.s)? 0x([0-9a-f]+)$", ins[i + 1])
            if m:
                tg.append(int(m.group(1), 16))
    calls = [m.group(1) for l in ins for m in [re.match(r"mov\.l 0x[0-9a-f]+,r1 ! (80795a8|8079644)$", l)] if m]
    groups = []
    for x in tg:
        if groups and abs(groups[-1][0] - x) <= 4:
            groups[-1][1] += 1
        else:
            groups.append([x, 1])
    sizes = [g[1] for g in groups]
    if sum(sizes) != 2 * n or len(calls) != 2 * n or "80795a8" not in calls:
        return None
    return lab, pairs, sizes, calls


items = []
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if not r:
        continue
    lab, pairs, sizes, calls = r
    n = len(pairs)
    s = ""
    for i, (x, y) in enumerate(pairs):
        s += 'extern const CHBTraceInfo t%s_%d __asm__("%s");\nextern const char n%s_%d[] __asm__("%s");\n' % (a, i, x, a, i, y)
    s += 'void f%s(int initialize, int priority) __asm__("FUN_%s");\n\nvoid f%s(int initialize, int priority)\n{\n    int k = 0xffff;\n    int g;\n' % (a, lab, a)
    pos = 0
    for sz in sizes:
        kd = calls[pos]
        s += "    g = priority == k && initialize == %s;\n" % ("1" if kd == "80795a8" else "0")
        for j in range(sz):
            idx = pos if kd == "80795a8" else n - 1 - (pos - n)
            if kd == "80795a8":
                s += "    if (int c = g)\n        traceInfoInit(&t%s_%d, n%s_%d);\n" % (a, idx, a, idx)
            else:
                s += "    if (int c = g)\n        traceInfoFini(&t%s_%d);\n" % (a, idx)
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
