#!/usr/bin/env python3
"""genwrap9.py <out.cc> <addresses file or comma list>: `CHBTrace trace(&info); trace.info(msg); callee(self + K, 0);` wrappers
(callee through jsr @r0, declared int). Keeps functions that match."""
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
    if "FUN_08079758" in pool:
        pool = pool[pool.index("FUN_08079758"):]
    ins = re.findall(r"! [0-9a-f]{8} (.*)", t)
    m = [re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)", i) for i in ins]
    m = [x for x in m if x]
    if len(pool) < 6 or pool[0] != "FUN_08079758" or pool[2] != "FUN_08079ddc" or pool[5] != "FUN_0807970c" \
            or not pool[3].startswith("s_") or not pool[4].startswith("FUN_") or not pool[1].startswith("0x") or len(m) != 1:
        continue
    k = int(m[0].group(1), 16)
    hdr = ('extern const CHBTraceInfo t%s __asm__("d_0%s");\nextern const char m%s[] __asm__("%s");\n') % (a, pool[1][3:], a, pool[3])
    if "mov r5,r8" in ins and "add #17,r6" in ins:
        proto, params, call, info = "(char *, char **, int)", "char *self, char **a", "self + %d, a, 0", ", *a + 17"
    elif "mov r4,r8" in ins and "mov r10,r6" in ins and "mov r9,r5" in ins:
        proto, params, call, info = "(char *, int, int, int)", "char *self, int a, int b", "self + %d, a, b, 0", ""
    elif "mov r5,r8" in ins and "mov r4,r9" in ins and "mov.l @r8,r6" in ins and "mov r9,r4" in ins and "mov #0,r6" in ins:
        proto, params, call, info = "(char *, int *, int)", "char *self, int *a", "self + %d, a, 0", ", *a"
    elif "mov r5,r8" in ins and "mov.l @r8,r6" in ins:
        proto, params, call, info = "(char *, int *, int *, int)", "char *self, int *a, int *b", "self + %d, a, b, 0", ", *a, *b"
    elif "mov r4,r8" in ins and "mov r9,r5" not in ins:
        proto, params, call, info = "(char *, int)", "char *self", "self + %d, 0", ""
    else:
        continue
    s = hdr + ('int c%s%s __asm__("%s");\nvoid f%s(%s) __asm__("FUN_%s");\n'
               'void f%s(%s)\n{\n    CHBTrace trace(&t%s);\n    trace.info(m%s%s);\n    c%s(%s);\n}\n\n') % (
        a, proto, pool[4], a, params, a, a, params, a, a, info, a, call % k)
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
