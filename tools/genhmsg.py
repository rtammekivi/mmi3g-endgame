"""Generate the SA update handlers that build a heap message (`new M(id, n0, 0, 0, cnt, v)`, per-code arms of put/helper calls with lockStatus checks, then send): genhmsg.py <out.cc> <suffix> <address list>; the arm bodies come from a symbolic walk of the firmware asm; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
KNOWN = {0x8700a80: "put", 0x8700aa8: "putp", 0x86fb6d4: "lock", 0x86fcfd8: "name", 0x86fcffe: "conv", 0x8079ddc: "info",
         0x86fcf76: "op0", 0x8700ad0: "counter", 0x807e738: "new", 0x8700b78: "ctor", 0x8079758: "tctor", 0x807970c: "tdtor",
         0x8084cfc: "assert", 0x86fe934: "send", 0x8079c54: "error"}

HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M%(S)sC1Eisiiii=0x08700b78 _ZN4M%(S)snwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock%(S)s __asm__("d_09cf5e04");

struct M%(S)s {
    M%(S)s(int a, short b, int c, int d, int e, int f);
    void *operator new(unsigned size) throw();
    virtual void v0();
    virtual void v1();
    void put(int v) __asm__("FUN_08700a80");
    void putp(int *v) __asm__("FUN_08700aa8");
    char m_pad[28];
    int m_32;
    short m_36;
    char m_tail[42];
};

struct S%(S)s {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M%(S)s *m) __asm__("FUN_086fe934");
%(F)s    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S%(S)s *, unsigned);
%(H)s
"""


def why(x=""):
    if os.environ.get("GEN_WHY"):
        print("  fail at line", sys._getframe(1).f_lineno, x)
    return None


class Stop(Exception):
    pass


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = []
    for l in t.split("\n"):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! ([0-9a-f]+) (.*)", l)
        if m:
            ins.append((int(m.group(1), 16), m.group(2)))
    for k in range(len(ins)):
        m = re.match(r"braf r(\d+)$", ins[k][1])
        if not m:
            continue
        r = m.group(1)
        j = k - 1
        while j >= 0 and not re.match(r"mov\.w 0x[0-9a-f]+,r%s !" % r, ins[j][1]):
            j -= 1
        if j < k - 3:
            continue
        v = int(ins[j][1].split("! ")[1], 16)
        if v >= 0x8000:
            v -= 0x10000
        tgt = "bra 0x%x" % (ins[k][0] + 4 + v)
        if ins[k + 1][1].startswith("mov.l @r15+"):
            ins[j] = (ins[j][0], "nop")
            ins[k] = (ins[k][0], tgt)
        else:
            ins[j] = (ins[j][0], tgt)
            ins[k] = (ins[k][0], "nop")
    names = {}
    for l in t.split("\n"):
        m = re.match(r"\t\.(?:ualong|long) (\S+)\t! ([0-9a-f]+)", l)
        if m:
            names[int(m.group(2), 16)] = m.group(1)
    return ins, names


class Sim:
    def __init__(self, ins, names):
        self.ins = ins
        self.idx = {a: i for i, (a, t) in enumerate(ins)}
        self.names = names
        self.r = {}
        self.sp = 0
        self.stk = {}
        self.frame = {}
        self.loops = []
        self.ev = []
        self.cmp = None

    def g(self, n):
        return self.r.get(n, ("u", n))

    def is_tail(self, tgt):
        k = self.idx[tgt]
        nx = [self.ins[k + j][1] for j in range(4) if k + j < len(self.ins)]
        return bool(re.match(r"tst r\d+,r\d+$", nx[0])) or "! 86fe934" in nx[0] or ("! 86fb6d4" in nx[0] and "! 9cf5e04" in nx[1])

    def addc(self, b, n):
        if b == ("s", "self") and n == 124:
            return ("sub",)
        if b[0] == "y":
            return ("y", b[1] + n, b[2] or (b[1] == 0 and n == 124))
        return ("add", b, n)

    def pool(self, v):
        return v[0] == "pool" or v[0] == "c"

    def pv(self, v):
        return v[2] if v[0] == "pool" else v[1]

    def load(self, b, n, sz):
        if b == ("fp",) and n in self.frame:
            return self.frame[n]
        if b == ("sp",) and (self.sp + n) in self.stk:
            return self.stk[self.sp + n]
        if b == ("sub",) and n == 56 and sz == 4:
            return ("y", 0, False)
        if b[0] == "y":
            return ("ldy", b[1] + n, sz, b[2])
        if b[0] == "ret" and n == 0:
            return ("ldr", b[1], sz)
        return ("ld", b, n, sz)

    def exec1(self, i):
        a, t = self.ins[i]
        m = re.match(r"(\S+)\s*(.*)", t)
        op, args = m.group(1), m.group(2)
        cm = re.search(r" ! ([0-9a-f]+)$", args)
        args = args.split(" ! ")[0].strip()
        R = lambda s: int(s[1:]) if re.fullmatch(r"r\d+", s) else None
        if op in ("nop", "sts.l", "lds.l"):
            return
        if op in ("mov.l", "mov.w", "mov.b") and (args.endswith("@-r15") or args.startswith("@r15+")):
            return
        if op == "mov":
            s, d = re.split(r",(?![^(]*\))", args)
            if s.startswith("#"):
                self.r[R(d)] = ("c", int(s[1:]) & 0xffffffff)
            elif R(s) == 15:
                self.r[R(d)] = ("fp",)
            else:
                self.r[R(d)] = self.g(R(s))
            return
        if op in ("mov.w", "mov.l") and args.startswith("0x"):
            p, d = re.split(r",(?![^(]*\))", args)
            v = int(cm.group(1), 16)
            if op == "mov.w" and v >= 0x8000:
                v -= 0x10000
            self.r[R(d)] = ("pool", int(p, 16), v)
            return
        if op == "add":
            s, d = re.split(r",(?![^(]*\))", args)
            if s.startswith("#"):
                n = int(s[1:])
                if R(d) == 15:
                    self.sp += n
                    return
                b = self.g(R(d))
                if self.pool(b):
                    self.r[R(d)] = ("c", (self.pv(b) + n) & 0xffffffff)
                else:
                    self.r[R(d)] = self.addc(b, n)
            else:
                b = self.g(R(d))
                c = self.g(R(s))
                if self.pool(c) and b[0] == "y":
                    self.r[R(d)] = self.addc(b, self.pv(c))
                elif self.pool(b) and c[0] == "y":
                    self.r[R(d)] = self.addc(c, self.pv(b))
                else:
                    raise Stop("add reg %s %r %r" % (t, b, c))
            return
        if op == "exts.w":
            s, d = re.split(r",(?![^(]*\))", args)
            self.r[R(d)] = ("ext", self.g(R(s)))
            return
        if op in ("mov.l", "mov.w", "mov.b"):
            s, d = re.split(r",(?![^(]*\))", args)
            sz = {"mov.l": 4, "mov.w": 2, "mov.b": 1}[op]
            mm = re.fullmatch(r"@\((\d+),r(\d+)\)", s)
            if mm:
                self.r[R(d)] = self.load(self.g(int(mm.group(2))), int(mm.group(1)), sz)
                return
            mm = re.fullmatch(r"@r(\d+)", s)
            if mm:
                self.r[R(d)] = self.load(self.g(int(mm.group(1))), 0, sz)
                return
            mm = re.fullmatch(r"@\(r0,r(\d+)\)", s)
            if mm:
                k = self.g(0)
                if not self.pool(k):
                    raise Stop("r0 index")
                b = self.g(int(mm.group(1)))
                v = self.load(b, self.pv(k), sz)
                if v[0] == "ldy":
                    v = ("ldy", v[1], v[2], v[3], "idx")
                self.r[R(d)] = v
                return
            mm = re.fullmatch(r"@\((\d+),r(\d+)\)", d)
            if mm:
                self.store(self.g(int(mm.group(2))), int(mm.group(1)), self.g(R(s)), sz)
                return
            mm = re.fullmatch(r"@r(\d+)", d)
            if mm:
                self.store(self.g(int(mm.group(1))), 0, self.g(R(s)), sz)
                return
            raise Stop("mov " + t)
        if op == "cmp/eq":
            self.cmp = args
            return
        if op in ("extu.b", "extu.w"):
            sr, d = re.split(r",", args)
            v = self.g(R(sr))
            if v[0] not in ("ldy", "ldr"):
                raise Stop("extu " + t)
            self.r[R(d)] = v + ("u",)
            return
        if op == "cmp/ge":
            self.cmp = "ge " + args
            return
        if op in ("tst", "cmp/pl", "cmp/gt"):
            return
        raise Stop("op " + t)

    def store(self, b, n, v, sz):
        if b == ("m",):
            self.ev.append(("st", n, sz, v))
        elif b[0] == "add" and b[1] == ("m",):
            self.ev.append(("st", n + b[2], sz, v))
        elif b == ("sp",):
            self.stk[self.sp + n] = v
        elif b == ("fp",):
            self.frame[n] = v
        elif b[0] == "add" and b[1] == ("fp",):
            pass
        else:
            raise Stop("store %r" % (b,))

    def call(self, i, tgt):
        args = [self.g(k) for k in (4, 5, 6, 7)]
        stk = [self.stk.get(self.sp + 4 * k) for k in range(3)]
        self.ev.append(("call", tgt, args, stk, self.ins[i][0]))
        for k in range(1, 8):
            self.r.pop(k, None)
        self.r[0] = ("ret", len(self.ev) - 1)
        if tgt == 0x807e738:
            self.r[0] = ("m",)

    def run(self, start, stop_at=None, prologue=False):
        i = self.idx[start]
        while True:
            a, t = self.ins[i]
            if stop_at is not None and a in stop_at:
                return ("stop", a)
            if prologue and a in self.armstarts:
                return ("arm", a)
            op = t.split()[0]
            if op in ("bra", "bt.s", "bf.s", "jsr", "bt", "bf", "rts"):
                arg = t.split()[1] if len(t.split()) > 1 else ""
                if op == "jsr":
                    reg = int(arg[2:])
                    v = self.g(reg)
                    tgt = self.pv(v) if self.pool(v) else None
                    self.exec1(i + 1)
                    self.call(i, tgt)
                    i += 2
                    continue
                if op in ("bt", "bf"):
                    isl = self.cmp and self.cmp.startswith("#-1")
                    cmpv = self.cmp
                    self.cmp = None
                    tgt = int(arg, 16)
                    if cmpv and cmpv.startswith("ge ") and op == "bt" and (tgt > a or tgt in self.idx and self.ins[self.idx[tgt]][1].startswith("bra")):
                        mm = re.match(r"ge r(\d+),r(\d+)", cmpv)
                        self.loops.append((self.ins[i + 1][0], tgt, len(self.ev), int(mm.group(1))))
                        self.r[int(mm.group(2))] = ("i",)
                        i += 1
                        continue
                    if self.loops and op == "bf" and tgt == self.loops[-1][0]:
                        start, after, evi, rn = self.loops.pop()
                        body = self.ev[evi:]
                        del self.ev[evi:]
                        self.ev.append(("loop", body, self.g(rn), evi, rn))
                        i = self.idx[after]
                        continue
                    nxt = self.ins[i + 1][1] if i + 1 < len(self.ins) else ""
                    if op == "bt" and nxt.startswith("bra") and tgt in self.idx and tgt > a and not self.is_tail(tgt):
                        if isl:
                            self.ev.append(("chk", "bf"))
                        i = self.idx[tgt]
                        continue
                    if isl:
                        self.ev.append(("chk", op))
                    i += 1
                    continue
                if op in ("bt.s", "bf.s"):
                    isl = self.cmp and self.cmp.startswith("#-1")
                    self.cmp = None
                    tgt = int(arg, 16)
                    if self.loops and op == "bf.s" and tgt == self.loops[-1][0]:
                        start, after, evi, rn = self.loops.pop()
                        body = self.ev[evi:]
                        del self.ev[evi:]
                        self.ev.append(("loop", body, self.g(rn), evi, rn))
                        i = self.idx[after]
                        continue
                    if op == "bt.s" and self.loops and isl and tgt in self.idx and tgt > a and self.ins[self.idx[tgt]][1].startswith("cmp/ge"):
                        self.ev.append(("chk", "bf"))
                        self.exec1(i + 1)
                        i = self.idx[tgt]
                        continue
                    if isl:
                        self.ev.append(("chk", op[:2]))
                    self.exec1(i + 1)
                    i += 2
                    continue
                if op == "bra":
                    self.exec1(i + 1)
                    tgt = int(arg, 16)
                    if prologue:
                        i = self.idx[tgt]
                        continue
                    return ("bra", tgt)
                if op == "rts":
                    return ("rts", a)
            self.exec1(i)
            i += 1
            if prologue and self.ins[i][0] in self.armstarts:
                return ("arm", self.ins[i][0])


def pool_name(v, names):
    return names.get(v[1])


_STRS = None


def lab(v):
    global _STRS
    if _STRS is None:
        import glob
        _STRS = set()
        for f in glob.glob(D + "data_*.S"):
            for l in open(f):
                m = re.match(r"s_([0-9a-f]{8}):", l)
                if m:
                    _STRS.add(int(m.group(1), 16))
    return ("s_%08x" if v in _STRS else "d_%08x") % v


def analyze(a):
    ins, names = parse(a)
    txt = [t for _, t in ins]
    armstarts = set()
    for i in range(len(ins) - 2):
        if re.match(r"cmp/eq r1,r\d+", txt[i + 1]) and txt[i].startswith("mov.l 0x") and re.search(r"! ([89c][0-9a-f]{7})$", txt[i]):
            armstarts.add(ins[i][0])
    if not armstarts:
        return why("no arms")
    sim = Sim(ins, names)
    sim.armstarts = armstarts
    sim.r[4] = ("s", "self")
    sim.r[5] = ("s", "p")
    sim.r[14] = ("u", 14)
    sim.r[15] = ("sp",)
    try:
        res = sim.run(ins[0][0], prologue=True)
    except Stop as e:
        return why("prologue " + str(e))
    if res[0] != "arm":
        return why("no arm reached")
    pro = list(sim.ev)
    calls = [e for e in pro if e[0] == "call"]
    tg = [c[1] for c in calls]
    if tg[:2] != [0x8079758, 0x8084cfc] or tg.count(0x807e738) != 1 or 0x8700b78 not in tg:
        return why("prologue shape %r" % [hex(x) if x else x for x in tg])
    ctor = [c for c in calls if c[1] == 0x8700b78][0]
    info = {"a": a, "ins": ins, "names": names, "txt": txt}
    info["msgid"] = ctor[2][1][1]
    info["trace"] = lab(calls[0][2][1][2])
    info["file"] = lab(calls[1][2][1][2])
    if not info["trace"] or not info["file"]:
        return why("labels")
    slot = None
    for i in range(0, 40):
        m = re.match(r"add #(\d+),r(\d+)$", txt[i])
        if m and i + 4 < len(txt):
            m2 = re.match(r"mov\.l @\((\d+),r%s\),r0$" % m.group(2), txt[i + 2]) or re.match(r"mov\.l @\((\d+),r%s\),r0$" % m.group(2), txt[i + 1])
            if m2 and int(m.group(1)) != 124:
                slot = int(m.group(1)) + int(m2.group(1))
    if slot is None:
        return why("slot")
    info["slot"] = slot
    vcall_i = None
    for i, (ad, t) in enumerate(ins):
        if t == "jsr @r0":
            vcall_i = i
            break
    info["vspill"] = txt[vcall_i + 2].startswith("mov.l r0,@(") or txt[vcall_i + 3].startswith("mov.l r0,@(")
    m = None
    for i in range(vcall_i + 1, vcall_i + 10):
        if txt[i].startswith("jsr"):
            for j in range(i, i + 4):
                m = re.match(r"mov r0,r(\d+)$", txt[j])
                if m:
                    break
            break
    info["n0reg"] = int(m.group(1)) if m else None
    asserts = []
    for i, t in enumerate(txt):
        if t.startswith("mov.l 0x") and t.endswith("! 8084cfc"):
            ln = None
            for j in range(i + 1, i + 6):
                mm = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)$", txt[j])
                if mm:
                    ln = int(mm.group(1), 16)
                    break
                mm = re.match(r"mov #(\d+),r4$", txt[j])
                if mm:
                    ln = int(mm.group(1))
                    break
            asserts.append((ins[i][0], ln))
    if len(asserts) != 5 or any(x[1] is None for x in asserts):
        return why("asserts %r" % asserts)
    info["tail"] = [x[1] for x in asserts[2:]]
    info["line1"] = asserts[0][1]
    info["line2"] = asserts[1][1]
    em = None
    for i, t in enumerate(txt):
        if t.startswith("mov.l 0x") and t.endswith("! 8079c54"):
            for j in range(max(0, i - 4), i + 5):
                mm = re.match(r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)$", txt[j])
                if mm and lab(int(mm.group(1), 16)).startswith("s_"):
                    em = lab(int(mm.group(1), 16))
    if not em:
        return why("errmsg")
    info["errmsg"] = em
    base = (dict(sim.r), sim.sp, dict(sim.stk))
    out = []
    addrs = [x for x, _ in ins]
    for st in sorted(armstarts):
        s2 = Sim(ins, names)
        s2.armstarts = armstarts
        s2.r = dict(base[0])
        s2.sp = base[1]
        s2.stk = dict(base[2])
        s2.frame = dict(sim.frame)
        s2.ev = list(pro)
        try:
            r = s2.run(st, stop_at=armstarts - {st})
        except Stop as e:
            return why("arm %x %s" % (st, e))
        if r[0] != "bra":
            return why("arm end %r" % (r,))
        code = int(re.search(r"! ([0-9a-f]{8})$", txt[addrs.index(st)]).group(1), 16)
        out.append((st, code, s2.ev[len(pro):], len(pro)))
    info["arms"] = out
    return info


def tname(sz):
    return {4: "int", 2: "short", 1: "char"}[sz]


class Arm:
    pass


def parse_ev(ev, base, A, ops):
    for k, e in enumerate(ev):
        g = base + k
        if e[0] == "st":
            if e[1] == 32:
                A.m32 = e[3]
            elif e[1] == 36:
                A.m36 = e[3]
            else:
                return why("store %r" % (e,))
            continue
        if e[0] == "chk":
            A.chks.append(e[1])
            ops.append(("chk", e[1]))
            continue
        if e[0] == "loop":
            body = []
            if parse_ev(e[1], e[3], A, body) is None:
                return None
            ops.append(("loop", body, e[2], e[4]))
            continue
        tgt = e[1]
        if tgt == 0x86fcfd8:
            ops.append(("name", g))
        elif tgt == 0x86fcffe:
            ops.append(("conv", g, e[2][1]))
        elif tgt == 0x8079ddc:
            ops.append(("info", g, e[2][1], e[2][3], e[3][0]))
        elif tgt == 0x86fb6d4:
            ops.append(("lock", g))
        elif tgt == 0x8700a80:
            ops.append(("put", g, e[2][1]))
        elif tgt == 0x8700aa8:
            ops.append(("putp", g, e[2][1]))
        elif tgt is not None and e[2][0] == ("m",):
            a1, a2 = e[2][1], e[2][2]
            if a2 == ("c", 0):
                a1 = ("ll", a1)
            elif a1[0] == "ldy" and a2[0] == "ldy" and a1[2] == 4 and a2[2] == 4 and a2[1] == a1[1] + 4:
                a1 = ("q", a1)
            ops.append(("help", g, tgt, a1))
        elif tgt is not None and e[2][0][0] == "y" and (e[2][1] == ("c", 0) or e[2][1] == ("i",)):
            A.at[g] = (tgt, e[2][0], e[2][1])
            ops.append(("at", g))
        else:
            return why("call %s args %r" % (hex(tgt) if tgt else tgt, e[2][:3]))
    return ops


def parse_arm(st, code, ev, base):
    A = Arm()
    A.st, A.code = st, code
    A.m32 = A.m36 = None
    A.ops = []
    A.base = base
    A.at = {}
    A.chks = []
    if parse_ev(ev, base, A, A.ops) is None:
        return None
    return A


def val(v):
    return v[2] if v[0] == "pool" else v[1]


def gen_func(info, S, ch, hel):
    a = info["a"]
    L = []
    w = L.append
    w("extern const CHBTraceInfo trace%s __asm__(\"%s\");" % (a, info["trace"]))
    w("extern const char file%s[] __asm__(\"%s\");" % (a, info["file"]))
    msgs = {}

    def msg(lbl):
        if lbl not in msgs:
            msgs[lbl] = "msg%s_%d" % (a, len(msgs))
            w("extern const char %s[] __asm__(\"%s\");" % (msgs[lbl], lbl))
        return msgs[lbl]

    body = []
    b = body.append
    pro = info["arms"][0][3]
    parsed = []
    for st, code, ev, base in info["arms"]:
        A = parse_arm(st, code, ev, base)
        if not A:
            return None
        parsed.append(A)
    lock = "lock" + S
    chain = []
    for ai, A in enumerate(parsed):
        o = ch.get(("arm", ai), {})
        B = []
        c = B.append
        ops = list(A.ops)
        if not ops:
            return why("empty arm")
        kind = "U" if ops[0][0] == "name" else "C"
        # sub-expression helpers
        uses_y2 = False
        for op in ops:
            for x in op[2:]:
                if isinstance(x, tuple) and x and x[0] in ("y", "ldy") and x[-1] is not None:
                    pass
        yform = o.get("yform")
        if yform is None:
            yform = False
            vs = []
            for op in ops:
                if op[0] in ("put", "putp", "help"):
                    vs.append(op[-1])
                if op[0] == "conv":
                    vs.append(op[2])
            for v in vs:
                if v[0] in ("y", "ldy"):
                    via = v[2] if v[0] == "y" else v[3]
                    if via is True and v[1] < 124:
                        yform = True
        else:
            yform = bool(yform)
        first_arg = True
        first_conv_done = False
        tload = None
        for op in ops:
            if op[0] == "conv" and tload is None:
                tload = op[2]
        # m_y share: y0 when the t load and the first call arg both use it
        firstarg = None
        for op in ops:
            if op[0] in ("put", "putp", "help"):
                firstarg = op[-1]
                break
        use_y0 = False
        if not yform and tload is not None and tload[0] == "ldy" and firstarg is not None and firstarg[0] in ("y", "ldy"):
            use_y0 = True
        if o.get("y0") is not None:
            use_y0 = bool(o["y0"])
        Y = "y2" if yform else ("y0" if use_y0 else "sub().m_y")

        def addr(v, sz=None, first=False):
            off = v[1]
            via = v[2] if v[0] == "y" else v[3]
            if yform and via is True:
                rel = off - 124
                return "%s + %d" % ("y2", rel) if rel >= 0 else "y2 - %d" % -rel
            return "%s + %d" % (Y if (use_y0 and not first_call_done[0]) else "sub().m_y", off)

        first_call_done = [False]
        mstmt = None
        listvar = [None, "n"]
        lcount = [0]

        def atx(g, inloop):
            tgt, lst, idx = A.at[g]
            hel.setdefault(("at", tgt), "at%08x" % tgt)
            L = listvar[0] if (inloop and listvar[0]) else addr(lst)
            I = "i" if idx == ("i",) else str(idx[1])
            return "%s(%s, %s)" % (hel[("at", tgt)], L, I)

        def argex(v, inloop, i):
            if v[0] == "ret" and v[1] in A.at:
                return "char *", atx(v[1], inloop)
            if v[0] == "ldr" and v[1] in A.at:
                ty = ("unsigned " if "u" in v[3:] else "") + tname(v[2])
                return ty, "*(%s *)%s" % (ty, atx(v[1], inloop))
            if v[0] == "q":
                ty, ex = argex(v[1], inloop, i)
                ex = ex.replace("*(int *)", "*(long long *)", 1)
                qf = o.get("qform", 0)
                if qf == 1:
                    c("const long long &q%d = %s;" % (i, ex))
                    c("long long v%d = q%d;" % (i, i))
                    ex = "v%d" % i
                elif qf == 2:
                    c("long long v%d = %s;" % (i, ex))
                    ex = "v%d" % i
                elif qf == 0:
                    c("const long long &q%d = %s;" % (i, ex))
                    ex = "q%d" % i
                return "long long", ex
            if v[0] == "ll":
                ty, ex = argex(v[1], inloop, i)
                if ex is None:
                    return None, None
                return "unsigned long long", "(unsigned)" + ex
            if v[0] == "ext" and v[1][0] == "ldr" and v[1][1] in A.at and v[1][2] == 1 and "u" in v[1][3:]:
                c("const short &r%d = *(unsigned char *)%s;" % (i, atx(v[1][1], inloop)))
                return "short", "r%d" % i
            if v[0] == "y":
                return "int *", "(int *)(%s)" % addr(v)
            if v[0] == "ldy":
                ty = ("unsigned " if "u" in v[4:] else "") + tname(v[2])
                ex = "*(%s *)(%s)" % (ty, addr(v))
                if "idx" in v[4:] and v[1] > 60 and v[2] == 4:
                    c("int k%d = %d;" % (i, v[1]))
                    ex = "*(%s *)(%s + k%d)" % (ty, Y if (use_y0 and not first_call_done[0]) else "sub().m_y", i)
                return ty, ex
            return None, None

        def emit_ops(opl, inloop, base_i):
            j = 0
            while j < len(opl):
                op = opl[j]
                if op[0] in ("put", "help", "putp"):
                    ty, ex = argex(op[-1], inloop, base_i + j)
                    if ex is None:
                        return why("loop arg %r" % (op[-1],))
                    if op[0] == "put":
                        c("m->put(%s);" % ex)
                    elif op[0] == "putp":
                        c("m->putp((int *)%s);" % ex)
                    else:
                        key = (op[2], ty)
                        hel.setdefault(key, "h%08x%s" % (op[2], re.sub(r"\W", "", ty)))
                        c("%s(m, %s);" % (hel[key], ex))
                elif op[0] == "at":
                    pass
                elif op[0] == "lock":
                    pass
                elif op[0] == "chk":
                    c("if (lockStatus(&%s) != -1)" % lock)
                    c("    goto fail;")
                else:
                    return why("loop op %r" % (op,))
                j += 1
            return True
        if A.m32 is None or A.m36 is None:
            return why("stores")
        v32, v36 = val(A.m32), val(A.m36)
        if kind == "U":
            nm = [x for x in ops if x[0] == "name"][0]
            inf = [x for x in ops if x[0] == "info"][0]
            c("trace.info(%s, name(), %d);" % (msg(lab(val(inf[2]))), val(inf[3])))
        if o.get("two") and v32 == 2:
            c("int two = 2;")
            c("m->m_32 = two;")
        else:
            c("m->m_32 = %d;" % v32)
        c("m->m_36 = %d;" % v36)
        if yform:
            c("char *y2 = sub().m_y + 124;")
        elif use_y0:
            c("char *y0 = sub().m_y;")
        TT = "int"
        if o.get("tpin"):
            TT = 'register int'
        TPN = ' __asm__("r13")' if o.get("tpin") else ""
        if tload is not None:
            if tload[0] != "ldy" or tload[2] != 4:
                return why("tload")
            via = tload[3]
            if "idx" in tload[4:]:
                c("int k = %d;" % tload[1])
                c("%s t%s = *(int *)(%s + k);" % (TT, TPN, Y if (use_y0 or yform) else "sub().m_y"))
            elif yform and via is True:
                rel = tload[1] - 124
                c("int t = *(int *)(y2 + %d);" % rel)
            else:
                c("%s t%s = *(int *)(%s + %d);" % (TT, TPN, (Y if use_y0 else "sub().m_y"), tload[1]))
        pend = None
        calls = 0
        i = 0
        n = len(ops)
        big_first = True
        lastchk = None
        while i < n:
            op = ops[i]
            if op[0] in ("name", "info"):
                if kind == "C" and op[0] == "name":
                    # trailing info group
                    inf = [x for x in ops[i:] if x[0] == "info"]
                    cv = [x for x in ops[i:] if x[0] == "conv"]
                    if not inf or not cv:
                        return why("tail")
                    c("trace.info(%s, name(), %d, conv(t));" % (msg(lab(val(inf[0][2]))), val(inf[0][3])))
                    break
                i += 1
                continue
            if op[0] == "conv":
                # conv(t) then put(conv)
                nxt = ops[i + 1]
                if nxt[0] != "put" or nxt[2] != ("ret", op[1]):
                    return why("conv group")
                c("m->put(conv(t));")
                first_call_done[0] = True
                lk = ops[i + 2:i + 4]
                if len(lk) < 2 or lk[0][0] != "lock" or lk[1][0] != "chk":
                    return why("lock chk conv")
                c("if (lockStatus(&%s) != -1)" % lock)
                c("    goto fail;")
                i += 4
                continue
            if op[0] == "loop":
                body, cnt = op[1], op[2]
                ipk = "ipin" if lcount[0] <= 1 else "ipin%d" % lcount[0]
                ipv = o.get(ipk) or (o.get("ipin") if ipk != "ipin" and o.get(ipk) is None and False else None) or (ch.get("ipin") if ipk == "ipin" or not o.get("ipin") else None)
                if ipk != "ipin" and o.get(ipk) is None:
                    ipv = o.get("ipin") or ch.get("ipin")
                if ipv:
                    c("for (register int i __asm__(\"r%d\") = 0; i < %s; i++) {" % (ipv, listvar[1]))
                else:
                    c("for (int i = 0; i < %s; i++) {" % listvar[1])
                save = B[:]
                del B[:]
                if emit_ops(body, True, 1000) is None:
                    return None
                inner = B[:]
                del B[:]
                B.extend(save)
                for x in inner:
                    c("    " + x)
                c("}")
                i += 1
                continue
            if op[0] == "at":
                i += 1
                continue
            if op[0] == "put" and op[2][0] == "ldy" and op[2][2] == 4 and any(x[0] == "loop" and x[2] == op[2] for x in ops[i:]):
                v = op[2]
                lp = ("y", v[1], v[3])
                lcount[0] += 1
                sf = "" if lcount[0] == 1 else str(lcount[0])
                c("char *list%s = %s;" % (sf, addr(lp)))
                lp_op = [x for x in ops[i:] if x[0] == "loop" and x[2] == op[2]][0]
                if o.get("pinn"):
                    c("register int n%s __asm__(\"r%d\") = *(int *)list%s;" % (sf, lp_op[3], sf))
                else:
                    c("int n%s = *(int *)list%s;" % (sf, sf))
                c("m->put(n%s);" % sf)
                listvar[0] = "list" + sf
                listvar[1] = "n" + sf
                first_call_done[0] = True
                lk = ops[i + 1:i + 3]
                if len(lk) < 2 or lk[0][0] != "lock" or lk[1][0] != "chk":
                    return why("lock chk")
                c("if (lockStatus(&%s) != -1)" % lock)
                c("    goto fail;")
                i += 3
                continue
            if op[0] in ("put", "putp", "help") and op[-1][0] in ("ret", "ldr", "ll", "ext", "q"):
                ty, ex = argex(op[-1], False, i)
                if ex is None:
                    return why("at arg")
                if op[0] == "put":
                    c("m->put(%s);" % ex)
                elif op[0] == "putp":
                    c("m->putp((int *)%s);" % ex)
                else:
                    key = (op[2], ty)
                    hel.setdefault(key, "h%08x%s" % (op[2], re.sub(r"\W", "", ty)))
                    c("%s(m, %s);" % (hel[key], ex))
                first_call_done[0] = True
                lk = ops[i + 1:i + 3]
                if len(lk) < 2 or lk[0][0] != "lock" or lk[1][0] != "chk":
                    return why("lock chk")
                islast = not any(x[0] in ("put", "putp", "help", "conv", "loop") for x in ops[i + 3:])
                if kind == "U" and islast:
                    c("if (lockStatus(&%s) == -1)" % lock)
                    c("    goto ok;")
                    c("goto fail;")
                else:
                    c("if (lockStatus(&%s) != -1)" % lock)
                    c("    goto fail;")
                i += 3
                continue
            if op[0] in ("put", "putp", "help"):
                v = op[-1]
                if op[0] == "putp":
                    if v[0] != "y":
                        return why("putp arg")
                    c("m->putp((int *)(%s));" % addr(v))
                elif v[0] == "ldy" and op[0] == "put" and v[2] != 4:
                    ty = ("unsigned " if "u" in v[4:] else "") + tname(v[2])
                    if "idx" in v[4:] and v[1] > 60:
                        c("{")
                        c("    int k = %d;" % v[1])
                        c("    m->put(*(%s *)(%s + k));" % (ty, Y if (use_y0 and not first_call_done[0]) else "sub().m_y"))
                        c("}")
                    else:
                        c("m->put(*(%s *)(%s));" % (ty, addr(v)))
                elif v[0] == "ldy" and op[0] == "put" and v[2] == 4:
                    big =v[1] > 60 and not (yform and v[3] is True) and "idx" in v[4:]
                    if yform and v[3] is True and (o.get("ref", 1)):
                        c("{")
                        c("    const int &r = *(int *)(%s);" % addr(v))
                        c("    m->put(r);")
                        c("}")
                    elif o.get("ref2") and v[1] > 60:
                        c("{")
                        c("    const int &r = *(int *)(%s);" % addr(v))
                        c("    m->put(r);")
                        c("}")
                    elif big and not first_call_done[0]:
                        c("{")
                        c("    int k = %d;" % v[1])
                        c("    m->put(*(int *)(%s + k));" % (Y if use_y0 else "sub().m_y"))
                        c("}")
                    elif big:
                        c("m->put(rd(sub().m_y, %d));" % v[1])
                    else:
                        c("m->put(*(int *)(%s));" % addr(v))
                elif op[0] == "help":
                    if v[0] == "y":
                        ty, ex = "int *", "(int *)(%s)" % addr(v)
                    elif v[0] == "ldy":
                        ty = ("unsigned " if "u" in v[4:] else "") + tname(v[2])
                        ex = "*(%s *)(%s)" % (ty, addr(v))
                        if "idx" in v[4:] and v[1] > 60 and v[2] == 4 and o.get("hrd"):
                            ex = "rd(%s, %d)" % (Y if (use_y0 and not first_call_done[0]) else "sub().m_y", v[1])
                        elif "idx" in v[4:] and v[1] > 60 and v[2] == 4 and o.get("hsw"):
                            c("int k%d = %d;" % (i, v[1]))
                            ex = "*(%s *)(k%d + %s)" % (ty, i, Y if (use_y0 and not first_call_done[0]) else "sub().m_y")
                        elif "idx" in v[4:] and v[1] > 60 and v[2] == 4:
                            c("int k%d = %d;" % (i, v[1]))
                            ex = "*(%s *)(%s + k%d)" % (ty, Y if (use_y0 and not first_call_done[0]) else "sub().m_y", i)
                    else:
                        return why("help arg")
                    key = (op[2], ty)
                    hel.setdefault(key, "h%08x%s" % (op[2], re.sub(r"\W", "", ty)))
                    if o.get("href") and v[0] == "ldy" and ty == "int":
                        c("const int &hr%d = %s;" % (i, ex))
                        ex = "hr%d" % i
                    c("%s(m, %s);" % (hel[key], ex))
                else:
                    return why("put arg %r" % (v,))
                first_call_done[0] = True
                lk = ops[i + 1:i + 3]
                if len(lk) < 2 or lk[0][0] != "lock" or lk[1][0] != "chk":
                    return why("lock chk")
                lastchk = lk[1][1]
                islast = not any(x[0] in ("put", "putp", "help", "conv") for x in ops[i + 3:])
                if kind == "U" and islast:
                    c("if (lockStatus(&%s) == -1)" % lock)
                    c("    goto ok;")
                    c("goto fail;")
                else:
                    c("if (lockStatus(&%s) != -1)" % lock)
                    c("    goto fail;")
                i += 3
                continue
            return why("op %r" % (op,))
        if kind == "C":
            c("goto ok;")
        chain.append(("p == 0x%x" % val(("c", A.code)) if False else "p == 0x%08x" % A.code, B))
    out = []
    o2 = out.append
    o2("")
    o2("void S%s::f%s(unsigned p)" % (S, a))
    o2("{")
    o2("    CHBTrace trace(&trace%s);" % a)
    o2("    if (!sub().m_y)")
    o2("        hbAssertFailed(%d, file%s);" % (info["line1"], a))
    o2("    char *vt = *(char **)this;")
    o2("    int v = (*(Vf *)(vt + %d))(this, p);" % info["slot"])
    if info["n0reg"] is not None and ((info["vspill"] and ch.get("pin", 1)) or ch.get("pinforce")):
        o2("    register int n0 __asm__(\"r%d\") = op0();" % info["n0reg"])
    else:
        o2("    int n0 = op0();")
    o2("    int cnt = counter();")
    o2("    M%s *m = new M%s(%d, n0, 0, 0, cnt, v);" % (S, S, val(("c", info["msgid"])) if False else info["msgid"]))
    o2("    if (!m)")
    o2("        hbAssertFailed(%d, file%s);" % (info["line2"], a))
    for ci, (cond, B) in enumerate(chain):
        o2("    %sif (%s) {" % ("} else " if ci else "", cond))
        for x in B:
            o2("        " + x)
    o2("    } else {")
    o2("        trace.error(%s, name(), p);" % msg(info["errmsg"]))
    o2("        goto done;")
    o2("    }")
    o2("ok:")
    o2("    if (!m)")
    o2("        hbAssertFailed(%d, file%s);" % (info["tail"][0], a))
    o2("    if (!send(m))")
    o2("        hbAssertFailed(%d, file%s);" % (info["tail"][1], a))
    o2("    return;")
    o2("fail:")
    o2("    if (lockStatus(&%s) == -1)" % lock)
    o2("        hbAssertFailed(%d, file%s);" % (info["tail"][2], a))
    o2("done:")
    o2("    if (m)")
    o2("        m->v1();")
    o2("}")
    return "\n".join(L) + "\n" + "\n".join(out) + "\n"


def norm(x):
    x = re.sub(r"(bt|bf|bra|bt\.s|bf\.s) 0x[0-9a-f]+", r"\1 L", x)
    x = re.sub(r"0x[0-9a-f]+(?=,r\d+ !)", "P", x)
    return re.sub(r"\s+", " ", x).strip()


def score(src, a):
    import tempfile, subprocess, difflib
    import clsdiff
    import liftstraight as ls
    from classdb import fw, off
    with tempfile.TemporaryDirectory() as tmp:
        keep = tmp + "/k.s"
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check(src, keep, False)
        if not os.path.exists(keep):
            return None
        s = open(keep).read()
        subprocess.run(["sh4-unknown-linux-gnu-as", "-little", "--isa=sh4", "-o", tmp + "/r.o", keep], check=True)
        secs = ls.sections(tmp + "/r.o", clsdiff.OBJDUMP)
    n = "FUN_" + a
    got = secs.get(n)
    if got is None:
        return None
    want = fw[off(int(a, 16)):off(int(a, 16)) + len(got) + 2]
    if ls.same(got, want) or got == want[:len(got)]:
        return (True, 0, 10 ** 9)
    g = [norm(x[1]) for x in clsdiff.dis(bytes(got))]
    wd = [norm(x[1]) for x in clsdiff.dis(bytes(want))]
    sm = difflib.SequenceMatcher(None, g, wd, autojunk=False)
    bad = 0
    first = None
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != "equal":
            bad += max(i2 - i1, j2 - j1)
            if first is None:
                first = j1
    return (bad == 0, bad, first if first is not None else 10 ** 9)


def render(info, S, ch):
    hel = {}
    fn = gen_func(info, S, ch, hel)
    if fn is None:
        return None
    H = []
    mem = "    void f%s(unsigned p) __asm__(\"FUN_%s\");\n" % (info["a"], info["a"])
    for (tgt, ty), nm in sorted(hel.items(), key=lambda x: str(x[0])):
        if tgt == "at":
            H.append("char *%s(char *, int) __asm__(\"FUN_%08x\");" % (nm, ty))
        else:
            H.append("void %s(M%s *, %s) __asm__(\"FUN_%08x\");" % (nm, S, ty, tgt))
    head = HEAD % {"S": S, "F": mem, "H": "\n".join(H)}
    return head + fn


def tune(info, S, path, a):
    ch = eval(os.environ.get("GEN_SEED", "{}"))
    best = None

    def ev(ch):
        t = render(info, S, ch)
        if t is None:
            return None
        open(path, "w").write(t)
        return score(path, a)

    cur = ev(ch)
    if cur is None:
        if os.environ.get("GEN_WHY") and os.path.exists(path):
            clscheck.check(path, None, True)
        return why("compile") or None
    if cur[0]:
        return ch, cur
    nar = len(info["arms"])
    keys = [("pin", 0)]
    for ai in range(nar):
        for k, vals in (("two", (1,)), ("yform", (0, 1)), ("ref", (0,)), ("y0", (0, 1))):
            keys.append((("arm", ai), k, vals))
    # global pin option
    for opt in ((0, 0), (0, 1), (1, 1)):
        c2 = dict(ch)
        c2["pin"], c2["pinforce"] = opt
        r = ev(c2)
        if r and (r[0] or r[2] > cur[2] or (r[2] == cur[2] and r[1] < cur[1])):
            ch, cur = c2, r
    for ai in range(nar):
        for k, vals in (("two", (1,)), ("yform", (0, 1)), ("ref", (0,)), ("y0", (0, 1)), ("ref2", (1,)), ("pinn", (1,)), ("tpin", (1,)), ("hrd", (1,)), ("href", (1,)), ("qform", (1, 2, 3)), ("hsw", (1,)), ("ipin", (8, 9, 10, 11, 12, 13)), ("ipin2", (8, 9, 10, 11, 12, 13))):
            for v in vals:
                c2 = {kk: (dict(vv) if isinstance(vv, dict) else vv) for kk, vv in ch.items()}
                d = c2.setdefault(("arm", ai), {})
                d[k] = v
                r = ev(c2)
                if r and (r[0] or r[2] > cur[2] or (r[2] == cur[2] and r[1] < cur[1])):
                    ch, cur = c2, r
                if cur[0]:
                    return ch, cur
    ev(ch)
    return ch, cur


def main():
    prefix = sys.argv[1]
    letter = ord(sys.argv[2])
    addrs = []
    for x in sys.argv[3:]:
        addrs += x.split(",")
    ok = []
    for a in addrs:
        info = analyze(a)
        if not info:
            print(a, "analysis failed")
            continue
        S = "39" + chr(letter)
        tmp = os.environ.get("GEN_TMP", "out/gen_tmp.cc")
        r = tune(info, S, tmp, a)
        if not r:
            print(a, "render failed")
            continue
        ch, sc = r
        print(a, "match" if sc[0] else "diffs %s first %s" % (sc[1], sc[2]), ch)
        if sc[0]:
            dst = "%s%s.cc" % (prefix, chr(letter))
            os.replace(tmp, dst)
            ok.append((a, dst))
            letter += 1
    print("matched", ok)


if __name__ == "__main__":
    main()
