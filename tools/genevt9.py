#!/usr/bin/env python3
"""genevt9.py <out.cc> <addresses file or comma list>: event builders `e = mk(self, K); e[B] = *a; e[B+1] = *b; e[B+1+D] = c; post(self, e)`
with a by-value third byte argument bound to a const reference. Keeps functions that match."""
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
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n")
items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    pool = re.findall(r"\.u?a?long (\S+)", t)
    ins = re.findall(r"! [0-9a-f]{8} (.*)", t)
    if len(pool) < 2 or pool[1] != "FUN_08093164" or not pool[0].startswith("FUN_"):
        continue
    k = [re.match(r"mov #(\d+),r5$", i) for i in ins]
    k = [int(x.group(1)) for x in k if x]
    if len(k) == 1 and "mov r7,r11" in ins and "add #56,r3" in ins and "add #57,r2" in ins:
        d = [re.match(r"mov\.l r1,@\((\d+),r3\)$", i) for i in ins]
        d = [int(x.group(1)) for x in d if x]
        if len(d) == 1:
            items.append((a, ('char *mk%s(char *, int) __asm__("%s");\nvoid post%s(char *, char *) __asm__("FUN_08093164");\n'
                'void f%s(char *self, const char *a, const char *b, const int *c) __asm__("FUN_%s");\n'
                'void f%s(char *self, const char *a, const char *b, const int *c)\n{\n    char *e = mk%s(self, %d);\n'
                '    char *q = e + 56;\n    *q = *a;\n    e[57] = *b;\n    *(int *)(q + %d) = *c;\n    post%s(self, e);\n}\n\n') % (
                a, pool[0], a, a, a, a, a, k[0], d[0], a)))
        continue
    if len(k) == 1 and len(ins) < 33 and "mov r6,r10" in ins and "add #56,r2" in ins and "add #1,r2" in ins and "mov.b @r10,r1" in ins:
        items.append((a, ('char *mk%s(char *, int) __asm__("%s");\nvoid post%s(char *, char *) __asm__("FUN_08093164");\n'
            'void f%s(char *self, const char *a, const char *b) __asm__("FUN_%s");\n'
            'void f%s(char *self, const char *a, const char *b)\n{\n    char *e = mk%s(self, %d);\n'
            '    e[56] = *a;\n    e[57] = *b;\n    post%s(self, e);\n}\n\n') % (a, pool[0], a, a, a, a, a, k[0], a)))
        continue
    if "mov.b r7,@r14" not in ins:
        continue
    k = [re.match(r"mov #(\d+),r5$", i) for i in ins]
    k = [int(x.group(1)) for x in k if x]
    adds = [int(x.group(1)) for x in (re.match(r"add #(\d+),r2$", i) for i in ins) if x]
    if len(k) != 1 or len(adds) != 3 or adds[1] != 1:
        continue
    b, d = adds[0], adds[2]
    s = ('char *mk%s(char *, int) __asm__("%s");\nvoid post%s(char *, char *) __asm__("FUN_08093164");\n'
         'void f%s(char *self, const char *a, const char *b, char c) __asm__("FUN_%s");\n'
         'void f%s(char *self, const char *a, const char *b, char c)\n{\n    const char &cr = c;\n'
         '    char *e = mk%s(self, %d);\n    e[%d] = *a;\n    e[%d] = *b;\n    e[%d] = cr;\n    post%s(self, e);\n}\n\n') % (
        a, pool[0], a, a, a, a, a, k[0], b, b + 1, b + 1 + d, a)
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
