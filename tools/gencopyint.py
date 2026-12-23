"""Generate frame-pointer constructors `S(const A &a, const int &b) : s(a), f(b)` (copy constructor of a sub-object, then an int copied from the reference): gencopyint.py <out.cc>; keeps functions that match. Run from the repo root in nix develop."""
import contextlib
import glob
import io
import os
import re
import sys

sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */\n")
PRO = ["mov.l r8,@-r15", "mov r4,r8", "mov.l r9,@-r15", "mov r6,r9", "mov.l r14,@-r15"]
items = []
for f in sorted(glob.glob(D + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and a not in GEN_ONLY:
        continue
    t = open(f).read()
    if "@function" not in t:
        continue
    full = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(full) != 17 or full[:5] != PRO:
        continue
    m = re.match(r"mov\.l 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", full[5])
    m2 = re.match(r"mov\.l r1,@\((\d+),r8\)$", full[10])
    if not m or not m2 or full[6] != "sts.l pr,@-r15" or full[7] != "jsr @r1" or full[8] != "mov r15,r14" or full[9] != "mov.l @r9,r1":
        continue
    items.append((a, m.group(1), int(m2.group(1))))


def build(its, path):
    syms = []
    body = ""
    for a, c, k in its:
        syms.append("_ZN9A%sC1ERKS_=0x%s" % (a, c))
        syms.append("_ZN9S%sC2ERK9A%sRKi=0x%s" % (a, a, a))
        body += ("struct A%s {\n    char m[%d];\n    A%s(const A%s &);\n};\nstruct S%s {\n    A%s s;\n    int f;\n    S%s(const A%s &a, const int &b);\n};\n"
                 "S%s::S%s(const A%s &a, const int &b) : s(a), f(b)\n{\n}\n\n") % (a, k, a, a, a, a, a, a, a, a, a)
    open(path, "w").write(HEAD + "/* asmtree-syms: %s */\n" % " ".join(syms) + body)


build(items, "out/ci_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/ci_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "rror" in out and not bad:
    print(out[:1500])
    sys.exit(1)
good = [i for i in items if i[0] not in bad]
print("tried", len(items), "ok", len(good), "bad", sorted(bad))
build(good, sys.argv[1])
