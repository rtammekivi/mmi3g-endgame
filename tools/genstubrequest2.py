"""Generate the HB stubs' request handlers by emulating each request id through the firmware code (jump tables,
compare trees, stack and by-value arguments, check calls): `CHBStubClient client(msg.m_id, 0, msg.sender()); if
(msg.m_kind == 0x100) { switch (msg.m_id) { case N: vS(args); break; ... } m_busy = 0; }`:
genstubrequest2.py <out.cc> <address file or comma list>, extra cflags in GEN_CFLAGS; keeps functions that match."""
import contextlib
import io
import os
import re
import struct
import sys

sys.path.insert(0, "tools")
import clscheck
from classdb import fw, off
from genstubnotifyreq import disasm, funcs

HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN13CHBStubClientC1EjiRK10CHBProcess=0x080604ec _ZN10CHBProcessC1ERKS_=0x08072692 */

struct CHBProcess {
    CHBProcess(const CHBProcess &p);
    char m_0[8];
};

struct CHBStubClient {
    CHBStubClient(unsigned id, int state, const CHBProcess &process);
    unsigned m_id;
    int m_state;
    CHBProcess m_process;
};

struct CStubField {
    const CStubField &at(int off) const { return *(const CStubField *)((const char *)this + off); }
    template <class T> const T &get(int off) const { return *(const T *)((const char *)this + off); }
    int m_0;
};

struct CStubRequest {
    const CStubField &at(int off) const { return *(const CStubField *)((const char *)this + off); }
    template <class T> const T &get(int off) const { return *(const T *)((const char *)this + off); }
    char m_0[20];
    CHBProcess m_sender;
    char m_28[16];
    int m_kind;
    unsigned m_id;
    int m_52;
    CStubField m_data;
    CHBProcess sender() const { return m_sender; }
};

"""
CTOR, CLIENT = 0x80604EC, 0x8072692
VTYPES = {("l", ""): "int", ("w", ""): "short", ("w", "u"): "unsigned short", ("b", ""): "char",
          ("b", "u"): "unsigned char"}


class Fail(Exception):
    pass


def imm(x):
    m = re.search(r"! (?:0x)?([0-9a-f]+)\s*$", x)
    v = int(m.group(1), 16)
    if x.startswith("mov.w") and v >= 0x8000:
        v -= 0x10000
    return v & 0xffffffff


def run(code, a, rid):
    """Emulate the function for request id rid; returns the list of calls after the client constructor."""
    r = {4: ("this", 0), 5: ("msg", 0), 15: ("sp", 0)}
    stack = {}
    t = False
    pc = a
    calls = []
    seen = None
    busy = False

    def val(n):
        return r.get(n)

    def setr(n, v):
        r[n] = v

    def load(base, d, size):
        if base is None:
            return None
        k = base[0]
        if k == "c" and size == "b" and base[1] + d in tables:
            return ("c", tables[base[1] + d])
        if k == "this" and base[1] + d == 0:
            return ("vt", 0)
        if k == "vt":
            return ("slot", (base[1] + d) // 4)
        if k == "msg":
            o = base[1] + d
            if o == 48 and size == "l":
                return ("c", rid)
            if o == 44 and size == "l":
                return ("c", 0x100)
            return ("val", o, size, "")
        if k == "sp":
            return stack.get(base[1] + d)
        return None

    def step(x, pc):
        nonlocal t, busy
        m = re.match(r"mov r(\d+),r(\d+)$", x)
        if m:
            setr(int(m.group(2)), val(int(m.group(1))))
            return
        m = re.match(r"mov #(-?\d+),r(\d+)$", x)
        if m:
            setr(int(m.group(2)), ("c", int(m.group(1)) & 0xffffffff))
            return
        m = re.match(r"mov\.[lw] 0x[0-9a-f]+,r(\d+)", x)
        if m:
            setr(int(m.group(1)), ("c", imm(x)))
            return
        m = re.match(r"mova 0x([0-9a-f]+),r0", x)
        if m:
            setr(0, ("c", int(m.group(1), 16)))
            return
        m = re.match(r"add #(-?\d+),r(\d+)$", x)
        if m:
            v = val(int(m.group(2)))
            setr(int(m.group(2)), (v[0], (v[1] + int(m.group(1))) & 0xffffffff) if v and v[0] in ("c", "this", "msg", "sp", "vt") else None)
            return
        m = re.match(r"add r(\d+),r(\d+)$", x)
        if m:
            u, v = val(int(m.group(1))), val(int(m.group(2)))
            if u and v and u[0] == "c" and v[0] in ("c", "this", "msg", "sp", "vt"):
                setr(int(m.group(2)), (v[0], (v[1] + u[1]) & 0xffffffff))
            elif u and v and v[0] == "c" and u[0] in ("this", "msg", "sp", "vt"):
                setr(int(m.group(2)), (u[0], (u[1] + v[1]) & 0xffffffff))
            else:
                setr(int(m.group(2)), None)
            return
        m = re.match(r"(extu|exts)\.([bw]) r(\d+),r(\d+)$", x)
        if m:
            v = val(int(m.group(3)))
            if v and v[0] == "val":
                v = v[:3] + ("u" if m.group(1) == "extu" else "s",)
            elif v and v[0] == "c":
                v = ("c", v[1] & (0xff if m.group(2) == "b" else 0xffff))
            setr(int(m.group(4)), v)
            return
        m = re.match(r"shll2 r(\d+)$", x)
        if m:
            v = val(int(m.group(1)))
            setr(int(m.group(1)), ("c", (v[1] << 2) & 0xffffffff) if v and v[0] == "c" else None)
            return
        m = re.match(r"mov\.([lwb]) @(?:\((\d+),r(\d+)\)|\(r0,r(\d+)\)|r(\d+)),r(\d+)$", x)
        if m:
            if m.group(2):
                base, d = val(int(m.group(3))), int(m.group(2))
            elif m.group(4):
                base, c = val(int(m.group(4))), val(0)
                if base and base[0] == "c" and c and c[0] != "c":
                    base, c = c, base
                if not c or c[0] != "c":
                    raise Fail("r0 index " + x)
                d = c[1]
            else:
                base, d = val(int(m.group(5))), 0
            if base and base[0] == "c" and m.group(1) in "bw":
                b = fw[off(base[1] + d)] if m.group(1) == "b" else struct.unpack_from("<H", fw, off(base[1] + d))[0]
                lim = 128 if m.group(1) == "b" else 0x8000
                setr(int(m.group(6)), ("c", (b - 2 * lim if b >= lim else b) & 0xffffffff))
                return
            setr(int(m.group(6)), load(base, d, m.group(1)))
            return
        m = re.match(r"mov\.l r(\d+),@-r15$", x)
        if m:
            sp = val(15)
            setr(15, ("sp", sp[1] - 4))
            stack[sp[1] - 4] = val(int(m.group(1)))
            return
        m = re.match(r"mov\.l r(\d+),@(?:\((\d+),r(\d+)\)|r(\d+))$", x)
        if m:
            base = val(int(m.group(3) or m.group(4)))
            d = int(m.group(2) or 0)
            v = val(int(m.group(1)))
            if base and base[0] == "sp":
                stack[base[1] + d] = v
                return
            if base and base[0] == "this" and base[1] + d == 100 and v == ("c", 0):
                busy = True
                return
            raise Fail("store " + x)
        m = re.match(r"cmp/(eq|hi|hs|gt|ge) r(\d+),r(\d+)$", x)
        if m:
            u, v = val(int(m.group(3))), val(int(m.group(2)))
            if not (u and v and u[0] == v[0] == "c"):
                raise Fail("cmp " + x)
            a_, b_ = u[1] & 0xffffffff, v[1] & 0xffffffff
            sa, sb = a_ - (a_ >> 31 << 32), b_ - (b_ >> 31 << 32)
            t = {"eq": a_ == b_, "hi": a_ > b_, "hs": a_ >= b_, "gt": sa > sb, "ge": sa >= sb}[m.group(1)]
            return
        m = re.match(r"cmp/eq #(-?\d+),r0$", x)
        if m:
            v = val(0)
            if not v or v[0] != "c":
                raise Fail("cmp " + x)
            t = v[1] & 0xffffffff == int(m.group(1)) & 0xffffffff
            return
        m = re.match(r"tst r(\d+),r(\d+)$", x)
        if m and m.group(1) == m.group(2):
            v = val(int(m.group(1)))
            if v and v[0] == "c":
                t = v[1] == 0
            elif v and v[0] == "chk":
                t = False
            else:
                raise Fail("tst " + x)
            return
        if re.match(r"(sts\.l pr,@-r15|lds\.l @r15\+,pr|nop)$", x):
            return
        m = re.match(r"mov\.l @r15\+,r(\d+)$", x)
        if m:
            sp = val(15)
            setr(15, ("sp", sp[1] + 4))
            return
        raise Fail("insn " + x)

    tables = {}
    for _ in range(400):
        x = code.get(pc)
        if x is None:
            raise Fail("pc %x" % pc)
        op = x.split()[0]
        if op == "rts":
            if not busy and calls:
                raise Fail("no busy")
            return calls, busy
        if op in ("bt", "bf", "bt.s", "bf.s", "bra", "braf", "jsr"):
            slot = op.endswith(".s") or op in ("bra", "braf", "jsr")
            if op == "braf":
                v = val(int(x.split("r")[-1]))
                if not v or v[0] != "c":
                    raise Fail("braf")
                dest = (pc + 4 + v[1]) & 0xffffffff
                take = True
            elif op == "jsr":
                fn = val(int(x.split("@r")[1]))
                take = False
                dest = None
            else:
                dest = int(x.split()[1], 16)
                take = op == "bra" or (op[:2] == "bt") == t
            if slot:
                step(code[pc + 2], pc + 2)
            if op == "jsr":
                if fn == ("c", CLIENT):
                    setr(0, None)
                elif fn == ("c", CTOR):
                    seen = r[15][1]
                    setr(0, None)
                elif seen is not None:
                    regs = {k: r.get(k) for k in (4, 5, 6, 7)}
                    if regs[5] == r[15] or regs[5] == ("sp", seen):
                        regs[5] = ("client",)
                    calls.append((pc, fn, regs, dict((k - r[15][1], v) for k, v in stack.items() if r[15][1] <= k < seen)))
                    setr(0, ("chk",) if fn and fn[0] == "c" else None)
                else:
                    raise Fail("call before ctor")
                for k in (1, 2, 3, 4, 5, 6, 7):
                    r.pop(k, None)
                pc += 4
                continue
            pc = dest if take else pc + (4 if slot else 2)
            continue
        step(x, pc)
        pc += 2
    raise Fail("loop")


def arg(v, msgoff=0):
    if v and v[0] == "msg":
        return ("ref", v[1])
    if v and v[0] == "val":
        return ("val", v[1], v[2], v[3] if v[3] == "u" else "")
    if v and v[0] == "c":
        return ("const", v[1])
    return None


def parse(a, starts, ranges):
    nx = starts[starts.index(a) + 1]
    code = {k: v for k, v in disasm(a, max([nx] + [hi for _, hi in ranges[a]])).items() if any(lo <= k < hi for lo, hi in ranges[a])}
    for k, v in list(code.items()):
        code[k] = v.split("!")[0].strip() if not re.match(r"mov\.[lw] 0x", v) else v
    base, busy0 = run(code, a, 0x7fff0000)
    if base or busy0 is None:
        raise Fail("default path")
    arms = {}
    for rid in range(0, 256):
        calls, busy = run(code, a, rid)
        if not calls:
            continue
        ev = []
        chk = None
        for pc, fn, regs, stk in calls:
            if fn and fn[0] == "c":
                if chk or regs[4] != ("this", 0) or regs[5] != ("client",) or not regs[6] or regs[6][0] != "c":
                    raise Fail("check call")
                if not regs[7] or regs[7][:2] != ("val", 52):
                    raise Fail("check arg")
                chk = (fn[1], regs[6][1])
                continue
            if not fn or fn[0] != "slot" or regs[4] != ("this", 0):
                raise Fail("call %r" % (fn,))
            args = [arg(regs[k]) for k in (5, 6, 7)] + [arg(stk[o]) for o in sorted(stk)]
            if stk and any(x is None for x in args):
                raise Fail("args %r %r" % (regs, stk))
            if None in args:
                args = args[:args.index(None)]
            ev.append((fn[1], tuple(args), chk, pc))
            chk = None
        if chk or len(ev) != 1:
            raise Fail("arm")
        arms.setdefault(ev[0][3], [ev[0][:3], []])[1].append(rid)
    if not arms:
        raise Fail("no arms")
    return [arms[k] for k in sorted(arms)]


def ptype(x):
    if x[0] == "ref":
        return "const CStubField &"
    if x[0] == "val":
        return VTYPES[(x[2], x[3])]
    return "int"


def aexpr(x, data=False):
    b, o = ("msg.m_data", x[1] - 56) if data and x[0] in ("ref", "val") and x[1] >= 56 else ("msg", x[1] if len(x) > 1 else 0)
    if x[0] == "ref":
        return "%s.at(%d)" % (b, o)
    if x[0] == "val":
        return "%s.get<%s>(%d)" % (b, VTYPES[(x[2], x[3])], o)
    return "%d" % x[1]


def emit(a, arms, variant=0):
    slots = {}
    for (s, args, chk), ids in arms:
        p = tuple(ptype(x) for x in args)
        if slots.setdefault(s, p) != p:
            return None
    virt = "".join("    virtual void v%d(%s);\n" % (s, ", ".join(slots.get(s, ()))) for s in range(max(slots) + 1))
    chks = sorted(set(c[0] for (_, _, c), _ in arms if c))
    virt += "".join("    int check%08x(const CHBStubClient &client, unsigned id, int n) __asm__(\"FUN_%08x\");\n" % (f, f) for f in chks)

    def call(s, args, chk):
        t = "v%d(%s);" % (s, ", ".join(aexpr(x, variant & 2) for x in args))
        return t if not chk else "if (check%08x(client, 0x%08x, msg.m_52))\n    %s" % (chk[0], chk[1], t)

    s = "class S%s {\npublic:\n%s    void handle(const CStubRequest &msg) __asm__(\"FUN_%s\");\n    char m_4[96];\n    int m_busy;\n};\n\n" % (a, virt, a)
    s += "void S%s::handle(const CStubRequest &msg)\n{\n    CHBStubClient client(msg.m_id, 0, msg.sender());\n    if (msg.m_kind == 0x100) {\n" % a
    if len(arms) == 1 and arms[0][1] == [0]:
        c = call(*arms[0][0])
        if arms[0][0][2]:
            s += "        if (msg.m_id == 0) {\n            %s\n        }\n" % c.replace("\n", "\n            ")
        else:
            s += "        if (msg.m_id == 0)\n            %s\n" % c
    else:
        s += "        switch (msg.m_id) {\n"
        order = arms if not variant & 1 else sorted(arms, key=lambda x: x[1][0])
        for ev, ids in order:
            s += "".join("        case %d:\n" % i for i in ids)
            s += "            %s\n            break;\n" % call(*ev).replace("\n", "\n            ")
        s += "        }\n"
    s += "        m_busy = 0;\n    }\n}\n\n"
    return s


def badset(out, its):
    head = HEAD.replace(" */", " " + os.environ["GEN_CFLAGS"] + " */", 1) if os.environ.get("GEN_CFLAGS") else HEAD
    open(out, "w").write(head + "".join(b for _, b in its))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    res = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
    if "rror" in res and not bad:
        print(res[:1500])
        sys.exit(1)
    return bad


def main():
    out = sys.argv[1]
    addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
    starts, ranges = funcs()
    items, why = {}, {}
    for a in addrs:
        try:
            items[a] = parse(int(a, 16), starts, ranges)
        except Fail as e:
            why[a] = str(e)
    good, left = {}, dict(items)
    for variant in range(4):
        its = [(a, b) for a, b in ((a, emit(a, p, variant)) for a, p in left.items()) if b]
        if not its:
            break
        bad = badset(out, its)
        for a, b in its:
            if a not in bad:
                good[a] = b
                left.pop(a)
    badset(out, sorted(good.items()))
    for a, w in sorted(why.items()):
        print("unparsed", a, w)
    print("matched", len(good), "of", len(items), "parsed,", len(addrs), "addresses; differs", sorted(left))


if __name__ == "__main__":
    main()
