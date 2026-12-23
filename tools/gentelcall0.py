#!/usr/bin/env python3
"""gentelcall0.py <out.cc> <addresses file or comma list>: Call_X(int b) requests of the CSGTelDev*Api classes without argument
checks (trace, message object, lookup, send). Keeps functions that match."""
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
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */\n")
SHAPE = ["FUN_08079758", None, "FUN_08079ddc", None, None, "FUN_", "FUN_08f71c00", None, "FUN_08f735c8", "FUN_0807970c"]


def nm(s):
    return s if s.startswith(("s_", "d_")) else "d_" + s[2:]


def snm(s):
    return s if s.startswith(("s_", "d_")) else "s_" + s[2:]


items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    pool = re.findall(r"\.u?a?long (\S+)", t)
    if len(pool) != 10:
        continue
    ok = all(s is None or p.startswith(s) for s, p in zip(SHAPE, pool))
    if not ok or not pool[3].startswith("s_"):
        continue
    items.append(dict(a=a, trace=nm(pool[1]), msg=pool[3], id=snm(pool[4]) if pool[4].startswith("0x") else pool[4],
                      ctor=pool[5][4:], name=pool[7]))
ctors = sorted({i["ctor"] for i in items})
text = HEAD + "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c %s */\n" % " ".join(
    "_ZN13CMsg_%sC1EPv13CBSSMessageId=0x%s" % (c, c) for c in ctors)
text += '#include "CHBTrace.h"\n#include "CTelDevApi.h"\n\n'
for c in ctors:
    text += "class CMsg_%s {\npublic:\n    CMsg_%s(void *api, CBSSMessageId id);\n\nprivate:\n    int m_0[4];\n};\n\n" % (c, c)
for c in ctors:
    mem = [i for i in items if i["ctor"] == c]
    text += "class CApi_%s {\npublic:\n" % c
    for i in mem:
        text += '    int Call_%s(int b) __asm__("FUN_%s");\n' % (i["a"], i["a"])
    text += ("\nprivate:\n    CBSSHandleT *lookup(const char *name) __asm__(\"FUN_08f71c00\");\n"
             "    int send(CBSSHandleT *handle, int a, void *msg) __asm__(\"FUN_08f735c8\");\n};\n\n")
for i in items:
    a = i["a"]
    text += ('extern const CHBTraceInfo trace_%s __asm__("%s");\nextern const char msg_%s[] __asm__("%s");\n'
             'extern const CBSSMessageId id_%s __asm__("%s");\nextern const char name_%s[] __asm__("%s");\n') % (
        a, i["trace"], a, i["msg"], a, i["id"], a, i["name"])
text += "\n"
for i in items:
    a = i["a"]
    text += ("int CApi_%s::Call_%s(int b)\n{\n    CHBTrace trace(&trace_%s);\n    trace.info(msg_%s);\n"
             "    CMsg_%s msg(this, id_%s);\n    CBSSHandleT *handle = lookup(name_%s);\n    return send(handle, b, &msg);\n}\n\n") % (
        i["ctor"], a, a, a, i["ctor"], a, a)
open(out, "w").write(text)
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:2500])
    sys.exit(1)
print("items", len(items), "bad", sorted(bad))
