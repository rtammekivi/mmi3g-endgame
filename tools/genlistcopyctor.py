#!/usr/bin/env python3
"""Generate CHBList<E>::CHBList(const CHBList &) instances (new[] of E, element constructor loop, default copy, hbListCopy) read
from the asm tree: genlistcopyctor.py <out.cc> <address file>; element size, constructor and copy callees come from the pool.
Keeps only functions that match. Run in nix develop (GEN_ASM selects the asm tree)."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split()
FLAGS = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing "
         "-fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */\n")
items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    pool = re.findall(r"\.(?:u)?a?long (FUN_[0-9a-f]+)", t)
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(pool) != 4 or pool[0] != "FUN_0807e760" or "mov r4,r10" not in ins or "mov.l @(4,r5),r8" not in ins:
        continue
    size = None
    for i, l in enumerate(ins):
        m = re.match(r"mov #(-?\d+),r(?:0|1)$", l)
        if m and i + 1 < len(ins):
            nxt = " ".join(ins[i + 1:i + 4])
            if "shld r" in nxt and int(m.group(1)) > 0:
                size = 1 << int(m.group(1))
                break
            if "mul.l r1," in nxt:
                size = int(m.group(1))
                break
    if not size:
        continue
    items.append((a, size, pool))


def build(path, sel):
    syms = []
    b = ""
    for a, size, p in sel:
        E = "E" + a
        ln = len(E)
        syms += ["_ZN7CHBListI%d%sEC1ERKS1_=0x%s" % (ln, E, a), "_Z10hbListCopyI%d%sEvPT_PKS1_i=0x%s" % (ln, E, p[3][4:]),
                 "_ZN%d%sC1Ev=0x%s" % (ln, E, p[1][4:]), "_ZN%d%sC1ERKS_=0x%s" % (ln, E, p[2][4:])]
        b += ("struct %s {\n    %s();\n    %s(const %s &o);\n    ~%s();\n    char m_d[%d];\n};\n\n"
              "template CHBList<%s>::CHBList(const CHBList &other);\n\n") % (E, E, E, E, E, size, E)
    open(path, "w").write(FLAGS + "/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c %s */\n#include \"CHBList.h\"\n\n%s" % (
        " ".join(syms), b))


build("out/lcc_try.cc", items)
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/lcc_try.cc", None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
good = [x for x in items if x[0] not in bad]
build(out, good)
print("matched", len(good), "of", len(items), "bad", sorted(bad))
print(" ".join(a for a, _, _ in good))
