"""Generate member-wise copy constructors `S(const S &o) : m_K(o.m_K), ...`: gencopymembers.py <out.cc> <address file or
comma list>; the asm is walked symbolically (this + K, o + K, also hoisted into callee-saved registers), a word copied
alone is an `int`, two words loaded before either store are an 8-byte member (`struct P0 { int a, b; }` or `long long`,
every combination is tried), a call with (this + K, o + K) is a member copy constructor (`__movstrSI12_i4` is a 12-byte
POD struct); keeps functions that match."""
import contextlib
import io
import itertools
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop */\n")
TYPES = "struct P0 { int a, b; };\nstruct M12 { int a, b, c; };\n\n"
MOVSTR = "0804d180"
MEMCPY = "08049910"


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) < 8 or len(ins) > 300:
        return None
    seq = []
    i = 0
    while i < len(ins):
        l = ins[i]
        if l.startswith("jsr @") and i + 1 < len(ins):
            seq += [ins[i + 1], l]
            i += 2
            continue
        if l == "rts":
            break
        if re.match(r"(bsr|bra|bt|bf|jmp|braf|bsrf)", l):
            return None
        seq.append(l)
        i += 1
    reg = {"4": ("t", 0), "5": ("o", 0)}
    frame = {}
    ev = []
    loaded = {}
    for l in seq:
        if l == "nop" or l.startswith("lds.l") or l.startswith("sts.l") or l.startswith("mov.l @r15+"):
            continue
        if re.match(r"mov\.l r\d+,@-r15$", l) or l == "mov r14,r15" or re.match(r"add #-?\d+,r1[45]$", l):
            continue
        if l == "mov r15,r14":
            reg["14"] = ("fp", 0)
            continue
        m = re.match(r"mov\.l r(\d+),@(?:\((\d+),r14\)|r14)$", l)
        if m and reg.get("14") == ("fp", 0):
            frame[int(m.group(2) or 0)] = reg.get(m.group(1))
            continue
        m = re.match(r"mov\.l @(?:\((\d+),r14\)|r14),r(\d+)$", l)
        if m and reg.get("14") == ("fp", 0):
            reg[m.group(2)] = frame.get(int(m.group(1) or 0))
            continue
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m:
            reg[m.group(2)] = reg.get(m.group(1))
            continue
        m = re.match(r"add #(-?\d+),r(\d+)$", l)
        if m:
            v = reg.get(m.group(2))
            if v is None or v[0] not in ("t", "o", "c"):
                return None
            reg[m.group(2)] = (v[0], v[1] + int(m.group(1)))
            continue
        m = re.match(r"mov #(-?\d+),r(\d+)$", l)
        if m:
            reg[m.group(2)] = ("c", int(m.group(1)))
            continue
        m = re.match(r"mov\.w 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            v = int(m.group(2), 16)
            reg[m.group(1)] = ("c", v - 0x10000 if v & 0x8000 else v)
            continue
        m = re.match(r"add r(\d+),r(\d+)$", l)
        if m:
            x, y = reg.get(m.group(1)), reg.get(m.group(2))
            if x is None or y is None or x[0] != "c" or y[0] not in ("t", "o"):
                return None
            reg[m.group(2)] = (y[0], y[1] + x[1])
            continue
        m = re.match(r"mov\.l @r(\d+)\+,r(\d+)$", l)
        if m:
            b = reg.get(m.group(1))
            if b is None or b[0] != "o":
                return None
            reg[m.group(2)] = ("v", b[1])
            reg[m.group(1)] = ("o", b[1] + 4)
            loaded[b[1]] = len(ev)
            ev.append((b[1], "load"))
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            reg[m.group(1)] = ("f", m.group(2).zfill(8))
            continue
        m = re.match(r"mov\.([bw]) @(?:\((\d+),r(\d+)\)|r(\d+))?,r(\d+)$", l)
        if m:
            d, b = int(m.group(2) or 0), reg.get(m.group(3) or m.group(4))
            if b is None or b[0] != "o":
                return None
            reg[m.group(5)] = ("n", b[1] + d, m.group(1))
            continue
        m = re.match(r"mov\.([bw]) r(\d+),@(?:\((\d+),r(\d+)\)|r(\d+))$", l)
        if m:
            src = reg.get(m.group(2))
            d, b = int(m.group(3) or 0), reg.get(m.group(4) or m.group(5))
            if b is None or b[0] != "t" or src is None or src[0] != "n" or src[1] != b[1] + d or src[2] != m.group(1):
                return None
            ev.append((src[1], "small", m.group(1)))
            continue
        m = re.match(r"mov\.l @(?:\((\d+),r(\d+)\)|r(\d+))?,r(\d+)$", l)
        if m:
            d, b = int(m.group(1) or 0), reg.get(m.group(2) or m.group(3))
            if b is None or b[0] != "o":
                return None
            off = b[1] + d
            reg[m.group(4)] = ("v", off)
            loaded[off] = len(ev)
            ev.append((off, "load"))
            continue
        m = re.match(r"mov\.l r(\d+),@(?:\((\d+),r(\d+)\)|r(\d+))$", l)
        if m:
            src = reg.get(m.group(1))
            d, b = int(m.group(2) or 0), reg.get(m.group(3) or m.group(4))
            if b is None or b[0] != "t" or src is None or src[0] != "v" or src[1] != b[1] + d:
                return None
            ev.append((src[1], "store"))
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            f, r4, r5 = reg.get(m.group(1)), reg.get("4"), reg.get("5")
            if f is None or f[0] != "f" or r4 is None or r5 is None or r4[0] != "t" or r5[0] != "o" or r4[1] != r5[1]:
                return None
            if f[1] == MEMCPY:
                r6 = reg.get("6")
                if r6 is None or r6[0] != "c":
                    return None
                ev.append((r4[1], "call", "blk%d" % r6[1]))
            else:
                ev.append((r4[1], "call", f[1]))
            if f[1] != MOVSTR:
                for r in ("0", "1", "2", "3", "4", "5", "6", "7"):
                    reg.pop(r, None)
            continue
        return None
    mem = {}
    order = []
    pend = []
    for e in ev:
        if e[1] == "load":
            pend.append(e[0])
        elif e[1] == "store":
            if e[0] not in pend:
                return None
            if e[0] not in mem:
                if len(pend) >= 2 and e[0] in pend and (e[0] + 4 in pend or e[0] - 4 in pend):
                    lo = min(e[0], e[0] + 4 if e[0] + 4 in pend else e[0] - 4)
                    mem[lo] = ("pair",)
                    mem.setdefault(lo + 4, ("in",))
                    order.append(lo)
                elif e[0] not in mem:
                    mem[e[0]] = ("int",)
                    order.append(e[0])
            pend.remove(e[0])
        elif e[1] == "small":
            mem[e[0]] = ("small", e[2])
            order.append(e[0])
        else:
            mem[e[0]] = ("call", e[2])
            order.append(e[0])
    if pend or not any(v[0] == "call" for v in mem.values()):
        return None
    offs = sorted(k for k, v in mem.items() if v[0] != "in")
    if order != sorted(order):
        last = -1
        for o in order:
            if o < last:
                return None
            last = o
    return {k: mem[k] for k in offs}


def build(a, mem, pairs):
    syms = ["_ZN%dS%sC1ERKS_=0x%s" % (len(a) + 1, a, a)]
    pre = ""
    offs = sorted(mem)
    tsz = {}
    for i, k in enumerate(offs):
        if mem[k][0] == "call" and mem[k][1] != MOVSTR and not mem[k][1].startswith("blk"):
            nxt = offs[i + 1] if i + 1 < len(offs) else k + 4
            tsz[mem[k][1]] = min(tsz.get(mem[k][1], 1 << 30), max(nxt - k, 1))
    for f in sorted(tsz):
        t = "A%s_%s" % (a, f)
        pre += "struct %s {\n    %s(const %s &);\n    char m_[%d];\n};\n" % (t, t, t, tsz[f])
        syms.append("_ZN%d%sC1ERKS_=0x%s" % (len(t), t, f))
    if any(v[0] == "call" and v[1] == MOVSTR for v in mem.values()):
        syms.append("__movstrSI12_i4=0x%s" % MOVSTR)
    if any(v[0] == "call" and v[1].startswith("blk") for v in mem.values()):
        syms.append("memcpy=0x%s" % MEMCPY)
    for n in sorted(set(int(v[1][3:]) for v in mem.values() if v[0] == "call" and v[1].startswith("blk"))):
        if "struct B%d_%s " % (n, a) not in pre:
            pre += "struct B%d_%s { int w[%d]; };\n" % (n, a, n // 4)
    s = "struct S%s {\n    S%s(const S%s &o);\n" % (a, a, a)
    pos = 0
    init = []
    pi = 0
    for k in offs:
        if k < pos:
            return None
        if k > pos:
            s += "    int m_pad%d[%d];\n" % (pos, (k - pos) // 4) if (k - pos) % 4 == 0 else "    char m_pad%d[%d];\n" % (pos, k - pos)
        v = mem[k]
        if v[0] == "int":
            s += "    int m_%d;\n" % k
            pos = k + 4
        elif v[0] == "small":
            s += "    %s m_%d;\n" % ("char" if v[1] == "b" else "short", k)
            pos = k + (1 if v[1] == "b" else 2)
        elif v[0] == "pair":
            s += "    %s m_%d;\n" % (pairs[pi], k)
            pi += 1
            pos = k + 8
        elif v[1] == MOVSTR:
            s += "    M12 m_%d;\n" % k
            pos = k + 12
        elif v[1].startswith("blk"):
            n = int(v[1][3:])
            s += "    B%d_%s m_%d;\n" % (n, a, k)
            pos = k + n
        else:
            t = "A%s_%s" % (a, v[1])
            s += "    %s m_%d;\n" % (t, k)
            pos = k + tsz[v[1]]
        init.append("m_%d(o.m_%d)" % (k, k))
    s += "};\n\nS%s::S%s(const S%s &o) : %s\n{\n}\n" % (a, a, a, ", ".join(init))
    return syms, pre + s


good = []
for a in addrs:
    try:
        mem = parse(a)
    except OSError:
        continue
    if not mem:
        continue
    npairs = sum(1 for v in mem.values() if v[0] == "pair")
    ok = None
    for pairs in itertools.islice(itertools.product(("P0", "long long"), repeat=npairs), 16):
        r = build(a, mem, pairs)
        if not r:
            break
        open(out, "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(r[0]) + TYPES + r[1])
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            res = clscheck.check(out, None, True)
        if res:
            ok = r
            break
    print(a, "OK" if ok else "FAIL")
    if not ok and r and os.environ.get("GEN_KEEP"):
        open(os.environ["GEN_KEEP"], "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(r[0]) + TYPES + r[1])
    if ok:
        good.append((a, ok))
open(out, "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(s for _, (sy, _) in good for s in sy) + TYPES +
                     "".join(b + "\n" for _, (_, b) in good) if good else HEAD)
print("matched", len(good))
