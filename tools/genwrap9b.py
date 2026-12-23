#!/usr/bin/env python3
"""genwrap9b.py <out.cc> <addresses file or comma list>: CSGTelDev trace wrappers with a flag argument:
`trace.info(msg, *a, c); if (!c) vcall(self + 20, a)` (slot 4) and the 0x144-slot form with `else trace.error(msg2)`.
Keeps functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
        "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */\n"
        '#include "CHBTrace.h"\n\n')
items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    pool = re.findall(r"\.u?a?long (\S+)", t)
    if "FUN_08079758" not in pool:
        continue
    pool = pool[pool.index("FUN_08079758"):]
    ins = re.findall(r"! [0-9a-f]{8} (.*)", t)
    if len(pool) < 5 or pool[2] != "FUN_08079ddc" or not pool[3].startswith("s_") or not pool[1].startswith("0x"):
        continue
    hdr = ('extern const CHBTraceInfo t%s __asm__("d_0%s");\nextern const char m%s[] __asm__("%s");\n') % (a, pool[1][3:], a, pool[3])
    sl = [re.match(r"mov\.l @\((\d+),r1\),r1$", i) for i in ins]
    sl = [int(x.group(1)) for x in sl if x]
    if "add #64,r1" in ins and len(sl) == 1:
        sl = [64 + sl[0]]
    if "mov r6,r8" in ins and len(sl) == 1 and pool[4] == "FUN_0807970c":
        s = hdr + ('void f%s(char *self, int *a, int c) __asm__("FUN_%s");\nvoid f%s(char *self, int *a, int c)\n{\n'
                   '    CHBTrace trace(&t%s);\n    trace.info(m%s, *a, c);\n    if (!c) {\n        char *s = self + 20;\n'
                   '        (*(void (**)(char *, int *))(*(char **)s + %s))(s, a);\n    }\n}\n\n') % (a, a, a, a, a, ("64 + %d" % (sl[0] - 64)) if sl[0] >= 64 else sl[0])
    elif "mov r6,r8" in ins and pool[4] == "FUN_08079c54" and pool[5].startswith("s_"):
        k = [re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)", i) for i in ins]
        k = [int(x.group(1), 16) for x in k if x]
        if len(k) != 1:
            continue
        s = hdr + ('extern const char e%s[] __asm__("%s");\nvoid f%s(char *self, int *a, int c) __asm__("FUN_%s");\n'
                   'void f%s(char *self, int *a, int c)\n{\n    CHBTrace trace(&t%s);\n    trace.info(m%s);\n'
                   '    if (!c) {\n        char *s = self + 20;\n'
                   '        (*(void (**)(char *, int *))(*(char **)s + %d))(s, a);\n    } else\n        trace.error(e%s);\n}\n\n') % (
            a, pool[5], a, a, a, a, a, k[0], a)
    else:
        continue
    items.append((a, s))
open(out, "w").write(HEAD + "".join(s for _, s in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:2500])
    sys.exit(1)
if not os.environ.get("ALL"):
    open(out, "w").write(HEAD + "".join(s for a, s in items if a not in bad))
print("items", len(items), "bad", sorted(bad))
