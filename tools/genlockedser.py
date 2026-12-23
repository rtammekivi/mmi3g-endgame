"""Generate the SA request writers `if (!this) hbAssertFailed(line, file); op(p.f0); if (lockStatus(&lock) == -1) { op(p.f1); ... lockStatus(&lock); }` (field list and op functions from the asm): genlockedser.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

"""
TY = {"l": "int", "w": "short", "b": "char"}


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) < 20 or len(ins) > 120 or ins[0] != "mov.l r8,@-r15" or ins[1] != "tst r4,r4":
        return None
    ins = list(ins)
    for i in range(len(ins) - 1):
        if ins[i].startswith("jsr @r") and re.match(r"mov\.[lwb] @|mov #-?\d+,r6$", ins[i + 1]):
            ins[i], ins[i + 1] = ins[i + 1], ins[i]
    line = file = lock = None
    regs = {}
    fields = []
    last = None
    ops = []
    nlock = 0
    extra = None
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
            elif m.group(2) != "8084cfc":
                regs[m.group(1)] = m.group(2).zfill(8)
            continue
        m = re.match(r"mov #(-?\d+),r6$", l)
        if m:
            extra = int(m.group(1))
            continue
        m = re.match(r"mov\.([lwb]) @(?:r9|\((\d+),r9\)),r5$", l)
        if m:
            last = (m.group(1), int(m.group(2) or 0))
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            c = regs.get(m.group(1))
            if c == "086fb6d4":
                nlock += 1
            elif c is not None and last is not None:
                ops.append((c, last, extra))
                last = None
                extra = None
            elif m.group(1) == "1":
                pass
            else:
                return None
    if not ops or line is None or file is None or lock is None or nlock != len(ops):
        return None
    for c in set(o[0] for o in ops):
        if len(set(o[2] is None for o in ops if o[0] == c)) > 1:
            return None
    return line, file, lock, ops


def build(its):
    s = HEAD
    for a, (line, file, lock, ops) in its:
        s += 'extern char lock%s __asm__("d_%s");\nextern const char file%s[] __asm__("s_%s");\n' % (a, lock, a, file)
        flds = {}
        for c, (w, o), ex in ops:
            flds[o] = w
        pos = 0
        st = "struct A%s {\n" % a
        for o in sorted(flds):
            if o > pos:
                st += "    char m_pad%d[%d];\n" % (pos, o - pos)
            st += "    %s m_%d;\n" % (TY[flds[o]], o)
            pos = o + {"l": 4, "w": 2, "b": 1}[flds[o]]
        st += "};\n"
        s += st
        s += "struct C%s {\n" % a
        opn = {}
        for c, (w, o), ex in ops:
            if c not in opn:
                opn[c] = "op%s_%d" % (c, len(opn))
                s += '    void %s(int%s) __asm__("FUN_%s");\n' % (opn[c], ", int" if ex is not None else "", c)
        s += '    void f(const A%s &p) __asm__("FUN_%s");\n};\n\n' % (a, a)
        s += "void C%s::f(const A%s &p)\n{\n    if (!this)\n        hbAssertFailed(%d, file%s);\n" % (a, a, line, a)
        ind = "    "
        for i, (c, (w, o), ex) in enumerate(ops):
            s += "%s%s(p.m_%d%s);\n" % (ind, opn[c], o, ", %d" % ex if ex is not None else "")
            if i + 1 < len(ops):
                s += "%sif (lockStatus(&lock%s) == -1) {\n" % (ind, a)
                ind += "    "
            else:
                s += "%slockStatus(&lock%s);\n" % (ind, a)
        for k in range(len(ops) - 1):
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
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items), "bad", sorted(bad))
