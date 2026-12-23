import os
"""Generate static CEvTime-style objects' initializers (08084d62 constructor, 08084da2 destructor):
genstaticevtime.py <out.cc> <comma separated addresses> (the C label is the asm address minus 4)."""
import re, sys, os
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
body = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CEvTime;

void evTimeInit(CEvTime *t, int a, int b) __asm__("FUN_08084d62");
void evTimeFini(CEvTime *t) __asm__("FUN_08084da2");

"""
items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)

    def val(p):
        m = re.match(r"(?:d_|s_|0x)0?([0-9a-f]{7})$", p)
        return int(m.group(1), 16) if m else None

    ob = next((p for p in pool if val(p) is not None and val(p) >= 0x09a2acd4), None)
    ins = re.findall(r"! [0-9a-f]+ (.*)", t)
    k = next((int(m.group(1)) for m in (re.match(r"mov #(-?\d+),r6$", i) for i in ins) if m), None)
    k5 = next((int(m.group(1)) for m in (re.match(r"mov #(-?\d+),r5$", i) for i in ins) if m), None)
    if ob is None or k is None or k5 is None:
        continue
    obs = ob if ob.startswith(("d_", "s_")) else "d_0" + ob[3:]
    lab = "%08x" % (int(a, 16) - 4)
    b = 'extern CEvTime time%s __asm__("%s");\n' % (a, obs)
    b += 'void staticInit%s(int initialize, int priority) __asm__("FUN_%s");\n\n' % (a, lab)
    b += "void staticInit%s(int initialize, int priority)\n{\n    int k = 0xffff;\n    int g = priority == k && initialize == 1;\n    if (int c = g)\n        evTimeInit(&time%s, %d, %d);\n    g = priority == k && initialize == 0;\n    if (int c = g)\n        evTimeFini(&time%s);\n}\n\n" % (a, a, k5, k, a)
    items.append((a, lab, b))
import io, contextlib
open(out, "w").write(body + "".join(b for _, _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[1] not in bad]
open(out, "w").write(body + "".join(b for _, _, b in good))
print("matched", len(good), "of", len(items))
