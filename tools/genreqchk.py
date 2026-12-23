"""Generate the traced SA request handlers `trace; if (!check(&p.m_20)) { if (p.m_22 == 1000) { info(msg, name()); if (!stub) assert; stub->put(p fields...); } }`: genreqchk.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
sys.path.insert(0, "out")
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
    pl = [m.zfill(8) for m in re.findall(r"mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)", txt)]
    if len(pl) != 11 or pl[0] != "08079758" or pl[2] != "086fd83c" or pl[3] != "0807970c" or pl[4] != "086fcfd8" or pl[5] != "08079ddc" or pl[7] != "08084cfc":
        return None
    if ins[:4] != ["mov.l r8,@-r15", "mov r4,r8", "mov.l r9,@-r15", "mov r5,r9"]:
        return None
    cm = re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)\ncmp/eq r1,r2", txt)
    ln = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", txt)
    sh = re.search(r"add #(\d+),r1\nmov\.w @r1,r2", txt)
    if not (cm and ln and sh):
        return None
    tail = txt.split("jsr @r1\nmov.l @(56,r8),r4\n")[-1] if False else txt
    m = re.search(r"mov\.l 0x[0-9a-f]+,r1 ! (" + pl[9].lstrip("0") + r")\n(.*?)jsr @r1\n", txt, re.S)
    if not m:
        return None
    blk = m.group(2)
    args = []
    for l in blk.split("\n"):
        mm = re.match(r"mov\.l @\((\d+),r10\),r(\d)$", l)
        if mm:
            args.append(("v", int(mm.group(1)) + 20, int(mm.group(2))))
        mm = re.match(r"add #(\d+),r(\d)$", l)
        if mm and mm.group(2) in "567":
            args = [x for x in args if x[2] != int(mm.group(2))]
            args.append(("a", int(mm.group(1)), int(mm.group(2))))
        mm = re.match(r"mov\.l @\((\d+),r9\),r(\d)$", l)
        if mm:
            args.append(("v", int(mm.group(1)), int(mm.group(2))))
        mm = re.match(r"mov\.l @r9,r(\d)$", l)
        if mm:
            args.append(("v", 0, int(mm.group(1))))
        if re.match(r"mov r9,r[567]$", l):
            args.append(("a", 0, int(l[-1])))
    args.sort(key=lambda x: x[2])
    off = int(sh.group(1)) - 2
    return dict(a=a, trace=pl[1], msg=pl[6], file=pl[8], put=pl[9], line=int(ln.group(1), 16), cmp=int(cm.group(1), 16), hoff=off, args=args)


def build(its):
    s = HEAD
    for a, r in its:
        h = r["hoff"]
        flds = {h: "short", h + 2: "short"}
        for k, o, reg in r["args"]:
            if o not in flds:
                flds[o] = "int"
        st = ""
        pos = 0
        for o in sorted(flds):
            if o > pos:
                st += "    char m_pad%d[%d];\n" % (pos, o - pos)
            st += "    %s m_%d;\n" % (flds[o], o)
            pos = o + (2 if flds[o] == "short" else 4)
        ps = ", ".join("int *" if k == "a" else "int" for k, o, reg in r["args"])
        vs = ", ".join("&p->m_%d" % o if k == "a" else "p->m_%d" % o for k, o, reg in r["args"])
        s += 'extern const CHBTraceInfo trace%s __asm__("d_%s");\nextern const char file%s[] __asm__("s_%s");\nextern const char msg%s[] __asm__("s_%s");\n\n' % (a, r["trace"], a, r["file"], a, r["msg"])
        s += "struct P%s {\n%s};\n\n" % (a, st)
        s += "struct Y%s {\n    void put(%s) __asm__(\"FUN_%s\");\n};\n\n" % (a, ps, r["put"])
        s += "struct S%s {\n    void f(P%s *p) __asm__(\"FUN_%s\");\n    int check(void *h) __asm__(\"FUN_086fd83c\");\n    int name() __asm__(\"FUN_086fcfd8\");\n" % (a, a, a)
        s += "    struct Sub { char m_pad[56]; Y%s *m_y; };\n    Sub &sub() { return *(Sub *)((char *)this + 124); }\n};\n\n" % a
        s += "void S%s::f(P%s *p)\n{\n    CHBTrace trace(&trace%s);\n    if (check(&p->m_%d))\n        return;\n" % (a, a, a, h)
        s += "    if (p->m_%d == %d) {\n        trace.info(msg%s, name());\n        if (!sub().m_y)\n            hbAssertFailed(%d, file%s);\n        sub().m_y->put(%s);\n    }\n}\n\n" % (h + 2, r["cmp"], a, r["line"], a, vs)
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
