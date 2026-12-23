"""Generate the traced SA request handlers whose switch over the request id is a compare chain (no jump table): genreqsw2.py <out.cc> <address file or comma list>; case constants are taken from the literal pool and `add #k,r1` steps, block order from the code; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

"""


def s32(x):
    x &= 0xffffffff
    return x


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    txt = "\n".join(ins)
    if "braf r1" in txt:
        return None
    pl = [m.zfill(8) for m in re.findall(r"mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)", txt)]
    if len(pl) < 12 or pl[0] != "08079758" or pl[2] != "08084cfc" or pl[-8] != "086fd088" or pl[-7] != "086fcfd8" or pl[-6] != "086fd0ec" or pl[-5] != "08079ddc" or pl[-1] != "0807970c":
        return None
    ln = re.search(r"mov #(\d+),r4\n", txt)
    wl = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", txt)
    if not (ln or wl):
        return None
    line = ln.group(1) if ln else str(int(wl.group(1), 16))
    zi = re.search(r"mov #(-?\d+),r6\n(?:tst|mov\.l)", txt)
    z = zi.group(1) if zi else "1"
    consts = []
    cur = None
    for l in ins:
        m = re.match(r"mov\.l 0x[0-9a-f]+,r\d+ ! (c[0-9a-f]{7})$", l)
        if m:
            cur = int(m.group(1), 16)
            consts.append(cur)
            continue
        m = re.match(r"(?:add #(-?\d+),r1|mov #(-?\d+),r1)$", l) if cur is not None and not l.startswith("add #124") and not l.startswith("add #64") else None
        if m and m.group(1) is not None and cur is not None:
            cur += int(m.group(1))
            consts.append(cur)
        if l.startswith("movt r6"):
            break
    seen = []
    for c in consts:
        if c not in seen:
            seen.append(c)
    blocks = []
    for m in re.finditer(r"mov\.l @\(56,r8\),r1\n(?:mov r\d+,r[45]\n)*(?:add #(\d+),r1\n)?(?:mov r\d+,r[45]\n)*mov\.l @\((\d+),r1\),r0\nmov\.l 0x[0-9a-f]+,r1 ! 86fd020\ncmp/eq #(-?\d+),r0\njsr @r1\nmovt r6\n", txt):
        off = (int(m.group(1)) if m.group(1) else 0) + int(m.group(2))
        blocks.append((off, int(m.group(3))))
    if not blocks:
        return None
    return dict(a=a, trace=pl[1], file=pl[3], put=pl[-4], ma=pl[-3], mb=pl[-2], z=z, line=line, blocks=blocks, consts=seen)


def build(its):
    s = HEAD
    for a, r in its:
        offs = sorted({o for o, c in r["blocks"]})
        lay = ""
        pos = 0
        for o in offs:
            if o > pos:
                lay += "    char m_pad%d[%d];\n" % (pos, o - pos)
            lay += "    int m_d%d;\n" % o
            pos = o + 4
        s += 'extern const CHBTraceInfo trace%s __asm__("d_%s");\nextern const char file%s[] __asm__("s_%s");\n' % (a, r["trace"], a, r["file"])
        s += 'extern const char msgA%s[] __asm__("s_%s");\nextern const char msgB%s[] __asm__("s_%s");\n\n' % (a, r["ma"], a, r["mb"])
        s += "struct Y%s {\n    void put(unsigned p, void *q) __asm__(\"FUN_%s\");\n%s};\n\n" % (a, r["put"], lay)
        s += "struct S%s {\n    void f(unsigned p) __asm__(\"FUN_%s\");\n" % (a, a)
        s += '    int test(unsigned p, int z) __asm__("FUN_086fd088");\n    void req(unsigned p, int z) __asm__("FUN_086fd020");\n'
        s += '    int name() __asm__("FUN_086fcfd8");\n    int value(unsigned p) __asm__("FUN_086fd0ec");\n'
        s += "    struct Sub { char m_pad[56]; Y%s *m_y; };\n    Sub &sub() { return *(Sub *)((char *)this + 124); }\n};\n\n" % a
        s += "void S%s::f(unsigned p)\n{\n    CHBTrace trace(&trace%s);\n    if (!sub().m_y)\n        hbAssertFailed(%s, file%s);\n    switch (p) {\n" % (a, a, r["line"], a)
        order = r["order"]
        for (o, c), cst in zip(r["blocks"], order):
            s += "    case 0x%08x:\n        req(0x%08x, sub().m_y->m_d%d == %d);\n        break;\n" % (cst, cst, o, c)
        s += "    }\n    if (!test(p, %s)) {\n        sub().m_y->put(p, (char *)this + 148);\n        int n = name();\n        trace.info(msgA%s, n, value(p));\n" % (r["z"], a)
        s += "    } else {\n        int n = name();\n        trace.info(msgB%s, n, value(p));\n    }\n}\n\n" % a
    return s


import itertools

items = []
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if not r:
        continue
    n = len(r["blocks"])
    cs = sorted(r["consts"])
    if len(cs) != n:
        print("skip", a, "consts", [hex(c) for c in cs], "blocks", n)
        continue
    found = None
    for perm in itertools.permutations(cs):
        r2 = dict(r)
        r2["order"] = list(perm)
        open(out, "w").write(build([(a, r2)]))
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check(out, None, True)
        if "differs" not in buf.getvalue() and "rror" not in buf.getvalue():
            found = r2
            break
    if found:
        items.append((a, found))
    else:
        print("nomatch", a)
open(out, "w").write(build(items))
print("matched", len(items), [a for a, _ in items])
