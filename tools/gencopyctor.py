"""Generate copy constructors `S(const S &o) : m_0(o.m_0), m_4(o.m_4)` (an int copied, then the member copy constructor at this+4 tail-called): gencopyctor.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
SHAPE = ["mov.l r14,@-r15", "sts.l pr,@-r15", "mov.l @r5+,r1", "mov r15,r14", "mov.l r1,@r4", "add #4,r4", None, "mov r14,r15", "lds.l @r15+,pr", "jmp @r1", "mov.l @r15+,r14"]
items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) != len(SHAPE) or any(s and s != i for s, i in zip(SHAPE, ins)):
        continue
    m = re.match(r"mov\.l 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", ins[6])
    if not m:
        continue
    items.append((a, m.group(1).zfill(8)))


def build(its):
    syms = []
    body = ""
    for a, cal in its:
        syms.append("_ZN9X%sC1ERKS_=0x%s _ZN9S%sC1ERKS_=0x%s" % (a, cal, a, a))
        body += ("struct X%s {\n    X%s(const X%s &o);\n    int m_;\n};\nstruct S%s {\n    S%s(const S%s &o);\n    int m_0;\n    X%s m_4;\n};\n\n"
                 "S%s::S%s(const S%s &o) : m_0(o.m_0), m_4(o.m_4)\n{\n}\n\n") % ((a,) * 10)
    return HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(syms) + body


open(out, "w").write(build(items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items))
