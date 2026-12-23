"""Generate the traced SA request handlers with a switch over the request id (`switch (p) { case C: req(p, stub.field == v); break; ... }` in code-block order) followed by the test/put/info tail of genreqtest.py: genreqsw.py <out.cc> <address file or comma list>; keeps functions that match."""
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


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    txt = "\n".join(ins)
    if ins[:4] != ["mov.l r8,@-r15", "mov.l r9,@-r15", "mov r4,r9", "mov.l r10,@-r15"]:
        return None
    if "braf r1" not in txt:
        return None
    pl = [m.zfill(8) for m in re.findall(r"mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)", txt)]
    if pl[0] != "08079758" or pl[2] != "08084cfc" or pl[-8] != "086fd088" or pl[-7] != "086fcfd8" or pl[-6] != "086fd0ec" or pl[-5] != "08079ddc" or pl[-1] != "0807970c":
        return None
    zi = re.search(r"mov #(-?\d+),r6\njsr @r0\n|jsr @r0\nmov #(-?\d+),r6\n", txt)
    zi = re.search(r"mov #(-?\d+),r6\n", txt.split("jsr @r0")[0][-60:] + "\n") or re.search(r"jsr @r0\nmov #(-?\d+),r6", txt)
    ln = re.search(r"mov #(\d+),r4\n", txt)
    wl = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", txt)
    if not (zi and (ln or wl)):
        return None
    line = ln.group(1) if ln else str(int(wl.group(1), 16))
    req = re.search(r"mov\.l 0x[0-9a-f]+,r2 ! ([0-9a-f]+)", txt)
    if not req:
        return None
    blocks = []
    for b, c in re.findall(r"mov\.l @\(56,r8\),r1\nmov r9,r4\n(.*?)cmp/eq #(-?\d+),r0\njsr @r2\nmovt r6\n", txt, re.S):
        cst = re.search(r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)", b)
        w = re.search(r"mov\.w 0x[0-9a-f]+,r0 ! ([0-9a-f]+)", b)
        ad = re.search(r"add #(\d+),r1\n", b)
        d = re.search(r"mov\.l @\((\d+),r1\),r0\n", b)
        if not cst:
            return None
        if w:
            blocks.append((cst.group(1), "d", int(w.group(1), 16), 0, int(c)))
        elif ad and d:
            blocks.append((cst.group(1), "n", int(ad.group(1)), int(d.group(1)), int(c)))
        elif d:
            blocks.append((cst.group(1), "d", int(d.group(1)), 0, int(c)))
        else:
            return None
    if len(blocks) < 2:
        return None
    return dict(a=a, trace=pl[1], file=pl[3], req=req.group(1).zfill(8), put=pl[-4], ma=pl[-3], mb=pl[-2], z=zi.group(1), line=line, blocks=blocks)


def layout(blocks):
    elems = {}
    for cst, k, o, d, c in blocks:
        if k == "d":
            elems[o] = ("d", o, None)
        else:
            elems.setdefault(o, ("n", o, set()))
            elems[o][2].add(d)
    s = ""
    pos = 0
    for o in sorted(elems):
        e = elems[o]
        if e[0] == "d":
            if o > pos:
                s += "    char m_pad%d[%d];\n" % (pos, o - pos)
            s += "    int m_d%d;\n" % o
            pos = o + 4
        else:
            if o > pos:
                s += "    char m_pad%d[%d];\n" % (pos, o - pos)
            ds = sorted(e[2])
            s += "    struct N%d {\n" % o
            p2 = 0
            for d in ds:
                if d > p2:
                    s += "        char m_pad%d[%d];\n" % (p2, d - p2)
                s += "        int m_%d;\n" % d
                p2 = d + 4
            s += "    } m_n%d;\n" % o
            pos = o + p2
    return s


def build(its):
    s = HEAD
    for a, r in its:
        s += 'extern const CHBTraceInfo trace%s __asm__("d_%s");\nextern const char file%s[] __asm__("s_%s");\n' % (a, r["trace"], a, r["file"])
        s += 'extern const char msgA%s[] __asm__("s_%s");\nextern const char msgB%s[] __asm__("s_%s");\n\n' % (a, r["ma"], a, r["mb"])
        s += "struct Y%s {\n    void put(unsigned p, void *q) __asm__(\"FUN_%s\");\n%s};\n\n" % (a, r["put"], layout(r["blocks"]))
        s += "struct S%s {\n    void f(unsigned p) __asm__(\"FUN_%s\");\n" % (a, a)
        s += '    int test(unsigned p, int z) __asm__("FUN_086fd088");\n    void req(unsigned p, int z) __asm__("FUN_%s");\n' % r["req"]
        s += '    int name() __asm__("FUN_086fcfd8");\n    int value(unsigned p) __asm__("FUN_086fd0ec");\n'
        s += "    struct Sub { char m_pad[56]; Y%s *m_y; };\n    Sub &sub() { return *(Sub *)((char *)this + 124); }\n};\n\n" % a
        s += "void S%s::f(unsigned p)\n{\n    CHBTrace trace(&trace%s);\n    if (!sub().m_y)\n        hbAssertFailed(%s, file%s);\n    switch (p) {\n" % (a, a, r["line"], a)
        for cst, k, o, d, c in r["blocks"]:
            f = "m_d%d" % o if k == "d" else "m_n%d.m_%d" % (o, d)
            s += "    case 0x%s:\n        req(0x%s, sub().m_y->%s == %d);\n        break;\n" % (cst, cst, f, c)
        s += "    }\n    if (!test(p, %s)) {\n        sub().m_y->put(p, (char *)this + 148);\n        int n = name();\n        trace.info(msgA%s, n, value(p));\n" % (r["z"], a)
        s += "    } else {\n        int n = name();\n        trace.info(msgB%s, n, value(p));\n    }\n}\n\n" % a
    return s


items = []
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if r:
        items.append((a, r))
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
if os.environ.get("KEEP_ALL"):
    open(out[:-3] + "_all.cc", "w").write(build(items))
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items), "bad", sorted(bad))
