"""Generate the SA request writers with call arguments beyond one field: `if (!this) hbAssertFailed(line, file); op(p.f0, p.f1); if (lockStatus(&lock) == -1) { op2(p); ... lockStatus(&lock); }` (each call takes fields, immediates or the whole parameter): genlockedser2.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

struct P2 {
    int a, b;
};

"""
TY = {"l": "int", "w": "short", "b": "char", "P": "P2", "B": "unsigned char", "W": "unsigned short"}
SZ = {"l": 4, "w": 2, "b": 1, "P": 8, "B": 1, "W": 2}


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) < 20 or len(ins) > 140 or ins[0] != "mov.l r8,@-r15" or ins[1] != "tst r4,r4":
        return None
    ins = list(ins)
    for i in range(len(ins) - 1):
        if ins[i].startswith("jsr @r") and re.match(r"mov\.[lwb] @|mov #-?\d+,r[56]$|mov r9,r5$|extu\.[bw] r[56],r[56]$", ins[i + 1]):
            ins[i], ins[i + 1] = ins[i + 1], ins[i]
    line = file = lock = None
    regs = {}
    args = {}
    calls = []
    nlock = 0
    for l in ins:
        m = re.match(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)$", l)
        if m and line is None:
            line = int(m.group(1), 16)
            continue
        m = re.match(r"mov #(\d+),r4$", l)
        if m and line is None:
            line = int(m.group(1))
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)$", l)
        if m and file is None:
            file = m.group(1).zfill(8)
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            if m.group(1) == "4":
                lock = m.group(2).zfill(8)
            else:
                regs[m.group(1)] = m.group(2).zfill(8)
            continue
        m = re.match(r"mov #(-?\d+),r([56])$", l)
        if m:
            args[m.group(2)] = ("i", int(m.group(1)))
            continue
        if l == "mov r9,r5":
            args["5"] = ("p",)
            continue
        m = re.match(r"mov\.([lwb]) @(?:r9|\((\d+),r9\)),r([56])$", l)
        if m:
            args[m.group(3)] = ("f", m.group(1), int(m.group(2) or 0))
            continue
        m = re.match(r"extu\.([bw]) r([56]),r\2$", l)
        if m and args.get(m.group(2)) and args[m.group(2)][0] == "f":
            f = args[m.group(2)]
            args[m.group(2)] = ("f", m.group(1).upper(), f[2])
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            c = regs.get(m.group(1))
            if c is None:
                return None
            if c == "08084cfc":
                pass
            elif c == "086fb6d4":
                nlock += 1
            else:
                calls.append((c, tuple(args.get(r) for r in "56")))
            args = {}
    pc = []
    for c, ar in calls:
        if ar[0] and ar[1] and ar[0][0] == "f" and ar[1][0] == "f" and ar[0][1] == "l" and ar[1][1] == "l" and ar[1][2] == ar[0][2] + 4:
            ar = (("f", "P", ar[0][2]), None)
        pc.append((c, ar))
    calls = pc
    if not calls or line is None or file is None or lock is None or nlock != len(calls):
        return None
    shape = {}
    for c, ar in calls:
        k = tuple(x[0] if x else None for x in ar)
        if shape.setdefault(c, k) != k:
            return None
    return line, file, lock, calls


def build(its):
    s = HEAD
    for a, (line, file, lock, calls) in its:
        s += 'extern char lock%s __asm__("d_%s");\nextern const char file%s[] __asm__("d_%s");\n' % (a, lock, a, file)
        flds = {}
        for c, ar in calls:
            for x in ar:
                if x and x[0] == "f":
                    flds[x[2]] = x[1]
        pos = 0
        st = "struct A%s {\n" % a
        for o in sorted(flds):
            if o > pos:
                st += "    char m_pad%d[%d];\n" % (pos, o - pos)
            st += "    %s m_%d;\n" % (TY[flds[o]], o)
            pos = o + SZ[flds[o]]
        if not flds:
            st += "    int m_0;\n"
        st += "};\n"
        s += st
        s += "struct C%s {\n" % a
        opn = {}
        for c, ar in calls:
            if c not in opn:
                opn[c] = "op%s_%d" % (c, len(opn))
                ps = []
                for x in ar:
                    if x is None:
                        continue
                    ps.append("const A%s &" % a if x[0] == "p" else "P2" if x[0] == "f" and x[1] == "P" else "int")
                s += '    void %s(%s) __asm__("FUN_%s");\n' % (opn[c], ", ".join(ps), c)
        s += '    void f(const A%s &p) __asm__("FUN_%s");\n};\n\n' % (a, a)
        s += "void C%s::f(const A%s &p)\n{\n    if (!this)\n        hbAssertFailed(%d, file%s);\n" % (a, a, line, a)
        ind = "    "
        for i, (c, ar) in enumerate(calls):
            vs = []
            for x in ar:
                if x is None:
                    continue
                vs.append("p" if x[0] == "p" else "p.m_%d" % x[2] if x[0] == "f" else str(x[1]))
            s += "%s%s(%s);\n" % (ind, opn[c], ", ".join(vs))
            if i + 1 < len(calls):
                s += "%sif (lockStatus(&lock%s) == -1) {\n" % (ind, a)
                ind += "    "
            else:
                s += "%slockStatus(&lock%s);\n" % (ind, a)
        for k in range(len(calls) - 1):
            ind = ind[:-4]
            s += "%s}\n" % ind
        s += "}\n\n"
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
