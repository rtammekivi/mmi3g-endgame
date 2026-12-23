"""Generate SA request writers that mix field/immediate calls with local CHBString copies: `op(p.f0, 0); if (lockStatus(&lock) == -1) { { CHBString s(p.s); op2(s); if (lockStatus(&lock) != -1) return; } op3(p.f8); lockStatus(&lock); }`: genlockedser3.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

struct P2 {
    int a, b;
};

"""
TY = {"L": "long long", "F": "float", "l": "int", "w": "short", "b": "char", "P": "P2", "B": "unsigned char", "W": "unsigned short"}
SZ = {"L": 8, "S": 4, "Q": 1, "F": 4, "l": 4, "w": 2, "b": 1, "P": 8, "B": 1, "W": 2}
STRCOPY, STRDTOR, STROP, LOCK, ASSERT, STRASG = "08078b38", "08077774", "08700698", "086fb6d4", "08084cfc", "080641d0"


def load(a):
    t = open(D + "FUN_%s.S" % a).read()
    return [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]


def norm(ins):
    ins = list(ins)
    i = 0
    while i < len(ins) - 1:
        mj = re.match(r"jsr @(r\d+)$", ins[i])
        if re.match(r"(jsr @r|bt\.s|bf\.s|bra )", ins[i]) and ins[i + 1] != "nop" and not (mj and ins[i + 1].endswith("," + mj.group(1))):
            ins[i], ins[i + 1] = ins[i + 1], ins[i]
            i += 1
        i += 1
    return ins


REASON = {}


def fail(n, l):
    REASON[n] = l
    return None


def calls(a):
    ins = norm(load(a))
    if len(ins) < 20 or "tst r4,r4" not in ins[:10]:
        return fail(1, ins[:2])
    regs = {"4": ("this",), "5": ("p",), "6": ("a6",), "7": ("a7",), "15": ("sp", 0)}
    out = []
    stores = {}
    stores2 = {}
    lastpool = {}
    ncmp = 0
    callcmp = {}
    for l in ins:
        if l == "cmp/eq #-1,r0":
            ncmp += 1
        m = re.match(r"mov\.([lwb]) r(\d+),@(?:r(\d+)|\((\d+),r(\d+)\))$", l)
        if m:
            v = regs.get(m.group(2))
            if v and v[0] == "ret2" and m.group(1) == "l" and boff(regs.get(m.group(3) or m.group(5))) is not None:
                stores2[v[1]] = int(m.group(4) or 0) + boff(regs.get(m.group(3) or m.group(5)))
                continue
            if v and v[0] == "ret" and len(v) > 1 and boff(regs.get(m.group(3) or m.group(5))) is not None:
                stores[v[1]] = (m.group(1), int(m.group(4) or 0) + boff(regs.get(m.group(3) or m.group(5))), callcmp[v[1]] == ncmp)
                continue
            bs = regs.get(m.group(3) or m.group(5))
            if bs and bs[0] == "sp" and v and v[0] == "pool":
                continue
            return fail(2, l)
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            regs[m.group(1)] = ("pool", m.group(2).zfill(8))
            lastpool[m.group(1)] = regs[m.group(1)]
            continue
        m = re.match(r"mov\.w 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            regs[m.group(1)] = ("imm", int(m.group(2), 16))
            continue
        m = re.match(r"mov #(-?\d+),r(\d+)$", l)
        if m:
            regs[m.group(2)] = ("imm", int(m.group(1)))
            continue
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m:
            regs[m.group(2)] = regs.get(m.group(1), ("r", m.group(1)))
            continue
        m = re.match(r"mov\.([lwb]) @(?:r(\d+)|\((\d+),r(\d+)\)),r(\d+)$", l)
        if m:
            regs[m.group(5)] = ("f", m.group(1), int(m.group(3) or 0), regs.get(m.group(2) or m.group(4)))
            continue
        m = re.match(r"fmov @(?:r(\d+)|\(r0,r(\d+)\)),fr(\d+)$", l)
        if m:
            if m.group(1):
                b = regs.get(m.group(1))
                o = 0
                if b and b[0] == "add" and b[1] == ("p",):
                    o = b[2]
                elif b != ("p",):
                    return fail(3, l)
            else:
                if regs.get(m.group(2)) != ("p",) or not regs.get("0") or regs["0"][0] != "imm":
                    return fail(4, l)
                o = regs["0"][1]
            regs["fr" + m.group(3)] = ("ff", o)
            continue
        m = re.match(r"extu\.([bw]) r(\d+),r(\d+)$", l)
        if m:
            regs[m.group(3)] = ("x", m.group(1), regs.get(m.group(2)))
            continue
        m = re.match(r"add #(-?\d+),r(\d+)$", l)
        if m:
            v = regs.get(m.group(2))
            regs[m.group(2)] = ("sp", v[1] + int(m.group(1))) if v and v[0] == "sp" else ("add", v, int(m.group(1)))
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            c = regs.get(m.group(1))
            if c and c[0] == "ret2":
                c = lastpool.get(m.group(1))
            if not c or c[0] != "pool":
                return fail(5, l)
            fl = tuple(regs.get("fr" + r) for r in "5476" if regs.get("fr" + r))
            out.append((c[1], tuple(regs.get(r) for r in "4567") + fl))
            for r in "4567":
                regs.pop(r, None)
            for r in "4567":
                regs.pop("fr" + r, None)
            callcmp[len(out) - 1] = ncmp
            regs["0"] = ("ret", len(out) - 1)
            regs["1"] = ("ret2", len(out) - 1)
    return out, stores, stores2


def boff(v):
    if v == ("p",):
        return 0
    if v and v[0] == "add" and v[1] == ("p",):
        return v[2]
    return None


def arg(x):
    if x is None or x[0] in ("a6", "a7"):
        return None
    if x[0] == "imm":
        return ("i", x[1])
    if x[0] == "f" and boff(x[3]) is not None:
        return ("f", x[1], x[2] + boff(x[3]))
    if x[0] == "x" and x[2] and x[2][0] == "f" and boff(x[2][3]) is not None and x[2][1] == x[1]:
        return ("f", x[1].upper(), x[2][2] + boff(x[2][3]))
    if x[0] == "add" and x[1] == ("p",):
        return ("q", x[2])
    return False


def parse(a):
    r = calls(a)
    if not r:
        return None
    cs, stores, stores2 = r
    if not cs or cs[0][0] != ASSERT:
        return None
    a0 = cs[0][1]
    if a0[0][0] != "imm" or a0[1][0] != "pool":
        return None
    line, file = a0[0][1], a0[1][1]
    steps = []
    lock = None
    i = 1
    while i < len(cs):
        c, ar = cs[i]
        if c == STRCOPY:
            seq = [x[0] for x in cs[i : i + 5]]
            if seq != [STRCOPY, STROP, LOCK, STRDTOR, STRDTOR]:
                return None
            src = ar[1]
            if src == ("p",):
                off = 0
            elif src and src[0] == "add" and src[1] == ("p",):
                off = src[2]
            else:
                return None
            if ar[0][0] != "sp" or cs[i + 1][1][0] != ("this",) or cs[i + 1][1][1] != ar[0]:
                return None
            lock = cs[i + 2][1][0][1]
            steps.append(("s", off))
            i += 5
            continue
        if c == STRASG:
            return None
        if i + 6 < len(cs) and ar[0] == ("this",) and ar[1:] == (None, None, None) and [x[0] for x in cs[i + 1 : i + 7]] == [STRASG, STRDTOR, LOCK, STRDTOR, STRASG, STRDTOR]:
            d = cs[i + 5][1][0]
            if boff(d) is None or cs[i + 1][1][0][0] != "sp" or cs[i + 1][1][1][0] != "sp":
                return None
            lock = cs[i + 3][1][0][1]
            steps.append(("g", c, boff(d)))
            i += 7
            continue
        if c in (LOCK, STRDTOR, STROP, ASSERT) or ar[0] != ("this",):
            return None
        if i + 1 >= len(cs) or cs[i + 1][0] != LOCK:
            return None
        lock = cs[i + 1][1][0][1]
        ps = []
        for x in ar[1:]:
            v = ("f", "F", x[1]) if x and x[0] == "ff" else arg(x)
            if v is False:
                return None
            if v is not None:
                ps.append(v)
        sv = stores.get(i)
        if i in stores2:
            if not sv or sv[0] != "l" or stores2[i] != sv[1] + 4:
                return None
            sv = ("L", sv[1], sv[2])
        steps.append(("o", c, ps, sv))
        i += 2
    if not steps or lock is None:
        return None
    seen = {}
    for st in steps:
        if st[0] == "s":
            use = [(st[1], 4, "S")]
        elif st[0] == "g":
            use = [(st[2], 4, "S")]
        else:
            use = [(x[2], SZ[x[1]], x[1]) for x in st[2] if x[0] == "f"] + [(x[1], 1, "Q") for x in st[2] if x[0] == "q"]
            if st[3]:
                use.append((st[3][1], SZ[st[3][0]], st[3][0]))
        for o, z, t in use:
            if seen.setdefault(o, (z, t)) != (z, t):
                return None
    ex = sorted(seen.items())
    for (o1, (z1, _)), (o2, _) in zip(ex, ex[1:]):
        if o1 + z1 > o2:
            return None
    return line, file, lock, steps


CUR = ""


def ptype(x):
    return "P2" if x[0] == "T" else "const Q%s &" % CUR if x[0] == "q" else "P2" if x[0] == "P" else "float" if x[0] == "f" and x[1] == "F" else "int"


def build(its):
    s = HEAD
    for a, (line, file, lock, steps), mode in its:
        s += 'extern char lock%s __asm__("d_%s");\nextern const char file%s[] __asm__("d_%s");\n' % (a, lock, a, file)
        flds = {}
        for st in steps:
            if st[0] == "s":
                flds[st[1]] = "S"
            elif st[0] == "g":
                flds[st[2]] = "S"
            else:
                for x in st[2]:
                    if x[0] == "f":
                        flds[x[2]] = x[1]
                    if x[0] == "q":
                        flds[x[1]] = "Q"
                if st[3]:
                    flds[st[3][1]] = st[3][0]
        ps = []
        pos = 0
        global CUR
        CUR = a
        st_s = "struct Q%s {\n    char c;\n};\nstruct A%s {\n" % (a, a)
        for o in sorted(flds):
            if o > pos:
                st_s += "    char m_pad%d[%d];\n" % (pos, o - pos)
            if flds[o] == "S":
                st_s += "    CHBString m_%d;\n" % o
                pos = o + 4
            elif flds[o] == "Q":
                st_s += "    Q%s m_%d;\n" % (a, o)
                pos = o + 1
            else:
                st_s += "    %s m_%d;\n" % (TY[flds[o]], o)
                pos = o + SZ[flds[o]]
        st_s += "};\n"
        s += st_s
        s += "struct C%s {\n" % a
        opn = {}
        sig = {}
        seenc = set()
        wide = set(st[1] for st in steps if st[0] == "o" and st[3] and st[3][0] == "L")
        for st in steps:
            if st[0] == "g":
                if ("G", st[1]) not in opn:
                    opn[("G", st[1])] = "opG%s_%d" % (st[1], len(opn))
                    s += '    CHBString %s() __asm__("FUN_%s");\n' % (opn[("G", st[1])], st[1])
                sig[id(st)] = (opn[("G", st[1])], [])
                continue
            if st[0] != "o":
                continue
            args = []
            ar = list(st[2])
            j = 0
            while j < len(ar):
                if j + 1 < len(ar) and ar[j][0] == "f" and ar[j + 1][0] == "f" and ar[j][1] == "l" and ar[j + 1][1] == "l" and ar[j + 1][2] == ar[j][2] + 4:
                    args.append(("P", ar[j][2]))
                    j += 2
                else:
                    args.append(ar[j])
                    j += 1
            rt = "long long" if st[1] in wide else TY[st[3][0]] if st[3] else "void"
            first = (st[1], 2) not in seenc
            seenc.add((st[1], 2))
            if (mode == 1 or (mode == 2 and first)) and len(args) == 2 and all(x[0] == "i" or (x[0] == "f" and x[1] == "l") for x in args):
                args = [("T", args[0], args[1])]
            key = (st[1], rt, tuple(ptype(x) for x in args))
            nm = opn.setdefault(key, "op%s_%d" % (st[1], len(opn)))
            sig[id(st)] = (nm, args)
            if nm not in sig:
                sig[nm] = 1
                s += '    %s %s(%s) __asm__("FUN_%s");\n' % (rt, nm, ", ".join(ptype(x) for x in args), st[1])
        s += '    void opStr(const CHBString &) __asm__("FUN_%s");\n' % STROP
        cq = "" if any(st[0] in "g" or (st[0] == "o" and st[3]) for st in steps) else "const "
        s += '    void f(%sA%s &p) __asm__("FUN_%s");\n};\n\n' % (cq, a, a)
        s += "void C%s::f(%sA%s &p)\n{\n    if (!this)\n        hbAssertFailed(%d, file%s);\n" % (a, cq, a, line, a)
        L = "lockStatus(&lock%s)" % a
        ind = "    "
        closes = 0
        for k, st in enumerate(steps):
            last = k == len(steps) - 1
            if st[0] == "g":
                s += "%s{\n%s    CHBString s;\n%s    s = %s();\n%s    if (%s != -1)\n%s        return;\n%s    p.m_%d = s;\n%s}\n" % (ind, ind, ind, sig[id(st)][0], ind, L, ind, ind, st[2], ind)
                continue
            if st[0] == "s":
                s += "%s{\n%s    CHBString s(p.m_%d);\n%s    opStr(s);\n%s    if (%s != -1)\n%s        return;\n%s}\n" % (ind, ind, st[1], ind, ind, L, ind, ind)
                continue
            nm, args = sig[id(st)]
            vs = []
            for x in args:
                if x[0] == "T":
                    vs.append("t%d" % k)
                    s += "%sP2 t%d = { %s, %s };\n" % (ind, k, ", ".join(["p.m_%d" % x[1][2] if x[1][0] == "f" else str(x[1][1])]), "p.m_%d" % x[2][2] if x[2][0] == "f" else str(x[2][1]))
                elif x[0] == "P":
                    vs.append("*(const P2 *)&p.m_%d" % x[1])
                elif x[0] == "i":
                    vs.append(str(x[1]))
                elif x[0] == "q":
                    vs.append("p.m_%d" % x[1])
                else:
                    vs.append("p.m_%d" % x[2])
            cast = "(int)" if st[3] and st[1] in wide and st[3][0] != "L" else ""
            if st[3] and st[3][2]:
                s += "%sp.m_%d = %s%s(%s);\n" % (ind, st[3][1], cast, nm, ", ".join(vs))
            elif st[3]:
                s += "%s%s r%d = %s%s(%s);\n" % (ind, TY[st[3][0]], k, cast, nm, ", ".join(vs))
            else:
                s += "%s%s(%s);\n" % (ind, nm, ", ".join(vs))
            if last and (not st[3] or st[3][2]):
                s += "%s%s;\n" % (ind, L)
            else:
                s += "%sif (%s == -1) {\n" % (ind, L)
                ind += "    "
                closes += 1
                if st[3] and not st[3][2]:
                    s += "%sp.m_%d = r%d;\n" % (ind, st[3][1], k)
        for _ in range(closes):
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


def badset(its):
    open(out, "w").write(build(its))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    res = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
    if "rror" in res and not bad:
        print(res[:1500])
        sys.exit(1)
    return bad


import shutil
if os.environ.get("KEEP_ALL"):
    open(out[:-3] + "_all.cc", "w").write(build([(a, r, int(os.environ["KEEP_ALL"])) for a, r in items]))
bad0 = badset([(a, r, 0) for a, r in items])
bad2 = badset([(a, r, 2) for a, r in items if a in bad0])
bad1 = badset([(a, r, 1) for a, r in items if a in bad2])
good = [(a, r, 0) for a, r in items if a not in bad0] + [(a, r, 2) for a, r in items if a in bad0 and a not in bad2] + [(a, r, 1) for a, r in items if a in bad2 and a not in bad1]
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items), "bad", sorted(bad1))
