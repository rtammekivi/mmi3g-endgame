"""Generate the SA request writers without trace: `if (!this) hbAssertFailed(line, file); op(p); if (lockStatus(&lock) == -1) { op(p + K); if (lockStatus(&lock) == -1) { op(*(int *)(p + K)); lockStatus(&lock); } }` (straight-line chains whose one argument is p, p + K or a field load of p). genserchain.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
FLAGS = os.environ.get("GEN_FLAGS", "-fno-optimize-sibling-calls ")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping %s-fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

""" % FLAGS


def load(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    return ins


def parse(a):
    ins = load(a)
    n = len(ins)
    regs = {"r4": ("self",), "r5": ("p",)}
    lit = {}
    calls = []
    assertline = None
    afile = None
    pending = []
    saved = {}
    i = 0
    seen_tst = False
    lock = None
    ok = True

    def ex(s):
        nonlocal assertline, afile
        m = re.match(r"mov (r\d+),(r\d+)$", s)
        if m:
            regs[m.group(2)] = regs.get(m.group(1), ("?",))
            return
        m = re.match(r"mov\.l 0x[0-9a-f]+,(r\d+) ! ([0-9a-f]+)$", s)
        if m:
            regs[m.group(1)] = ("lit", m.group(2).zfill(8))
            return
        m = re.match(r"mov\.w 0x[0-9a-f]+,(r\d+) ! ([0-9a-f]+)$", s)
        if m:
            regs[m.group(1)] = ("w", int(m.group(2), 16))
            return
        m = re.match(r"mov #(-?\d+),(r\d+)$", s)
        if m:
            regs[m.group(2)] = ("imm", int(m.group(1)))
            return
        m = re.match(r"add #(-?\d+),(r\d+)$", s)
        if m:
            v = regs.get(m.group(2), ("?",))
            if v[0] == "p":
                regs[m.group(2)] = ("pk", int(m.group(1)))
            elif v[0] == "pk":
                regs[m.group(2)] = ("pk", v[1] + int(m.group(1)))
            else:
                regs[m.group(2)] = ("?",)
            return
        m = re.match(r"mov\.l @\((\d+),(r\d+)\),(r\d+)$", s)
        if m:
            v = regs.get(m.group(2), ("?",))
            if v[0] == "p":
                regs[m.group(3)] = ("ld", int(m.group(1)))
            elif v[0] == "pk":
                regs[m.group(3)] = ("ld", v[1] + int(m.group(1)))
            else:
                regs[m.group(3)] = ("?",)
            return
        m = re.match(r"mov\.l @(r\d+),(r\d+)$", s)
        if m:
            v = regs.get(m.group(1), ("?",))
            if v[0] == "p":
                regs[m.group(2)] = ("ld", 0)
            elif v[0] == "pk":
                regs[m.group(2)] = ("ld", v[1])
            else:
                regs[m.group(2)] = ("?",)
            return
        m = re.match(r"add (r\d+),(r\d+)$", s)
        if m:
            v = regs.get(m.group(2), ("?",))
            w = regs.get(m.group(1), ("?",))
            if v[0] in ("p", "pk") and w[0] == "w":
                regs[m.group(2)] = ("pk", (v[1] if v[0] == "pk" else 0) + w[1])
            else:
                regs[m.group(2)] = ("?",)
            return
        if re.match(r"(cmp/|tst |nop|sts|lds|mov\.l r\d+,@-r15|mov\.l @r15\+|mov r14,r15|add #-4,r15|add #4,r14|mov r15,r14)", s):
            return
        raise ValueError(s)

    state = "pro"
    asserted = False
    j = 0
    while j < n:
        s = ins[j]
        if re.match(r"(bf|bt)(\.s)? ", s):
            if s.endswith("") and s.split()[0].endswith(".s"):
                ex(ins[j + 1])
                j += 2
            else:
                j += 1
            continue
        if s.startswith("bra") or s.startswith("braf"):
            return None
        if s.startswith("jsr @"):
            r = s.split("@")[1]
            ex(ins[j + 1])
            t = regs.get(r, ("?",))
            if t[0] != "lit":
                return None
            calls.append((t[1], dict(regs)))
            j += 2
            continue
        if s.startswith("rts"):
            break
        if s.startswith("jmp"):
            return None
        ex(s)
        j += 1
    steps = []
    k = 0
    if not calls or calls[0][0] != "08084cfc":
        return None
    t, rg = calls[0]
    ln = rg.get("r4", ("?",))
    fl = rg.get("r5", ("?",))
    if ln[0] not in ("w", "imm") or fl[0] != "lit":
        return None
    assertline = ln[1]
    afile = fl[1]
    seq = calls[1:]
    res = []
    lockaddr = None
    for idx, (t, rg) in enumerate(seq):
        if t == "086fb6d4":
            if rg.get("r4", ("?",))[0] != "lit":
                return None
            lockaddr = rg["r4"][1]
            res.append(("lock",))
        else:
            if rg.get("r4", ("?",))[0] != "self":
                return None
            a5 = rg.get("r5", ("?",))
            if a5[0] == "p":
                res.append(("op", t, "p", 0))
            elif a5[0] == "pk":
                res.append(("op", t, "pk", a5[1]))
            elif a5[0] == "ld":
                res.append(("op", t, "ld", a5[1]))
            else:
                return None
    if not res or res[-1] != ("lock",) or lockaddr is None:
        return None
    for i2 in range(0, len(res), 2):
        if res[i2][0] != "op" or i2 + 1 >= len(res) or res[i2 + 1] != ("lock",):
            return None
    return dict(a=a, line=assertline, file=afile, lock=lockaddr, ops=[r for r in res if r[0] == "op"])


def build(items):
    s = HEAD
    for a, r in items:
        names = {}
        for _, t, k, o in r["ops"]:
            names.setdefault((t, "c" if k == "ld" else "p"), None)
        s += 'extern char lock%s __asm__("d_%s");\nextern const char file%s[] __asm__("s_%s");\n\n' % (a, r["lock"], a, r["file"])
        s += "struct C%s {\n" % a
        for (t, ty) in sorted(names):
            s += '    void op%s_%s(%s) __asm__("FUN_%s");\n' % (t, ty, "int" if ty == "c" else "char *", t)
        s += '    void f(char *p) __asm__("FUN_%s");\n};\n\n' % a
        s += "void C%s::f(char *p)\n{\n    if (!this)\n        hbAssertFailed(%d, file%s);\n" % (a, r["line"], a)
        ind = "    "
        nops = len(r["ops"])
        for i2, (_, t, k, o) in enumerate(r["ops"]):
            if k == "p":
                arg = "p"
            elif k == "pk":
                arg = "p + %d" % o
            else:
                arg = "*(int *)(p + %d)" % o
            ty = "c" if k == "ld" else "p"
            s += "%sop%s_%s(%s);\n" % (ind, t, ty, arg)
            if i2 < nops - 1:
                s += "%sif (lockStatus(&lock%s) == -1) {\n" % (ind, a)
                ind += "    "
            else:
                s += "%slockStatus(&lock%s);\n" % (ind, a)
        for i2 in range(nops - 1):
            ind = ind[:-4]
            s += "%s}\n" % ind
        s += "}\n\n"
    return s


items = []
for a in addrs:
    try:
        r = parse(a)
    except (OSError, ValueError, IndexError):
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
print("parsed", len(items), "matched", len(good), "bad", sorted(bad))
