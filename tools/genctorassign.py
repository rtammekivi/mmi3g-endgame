"""Generate copy constructors that default-construct their members and assign them in the body
(`S(const S &o) { m_K = o.m_K; ... }`): genctorassign.py <out.cc> <address file or comma list>; the asm is walked
symbolically: `T()` calls at this + K come first, then word/short/byte copies, `T::operator=` calls with (this + K,
o + K), `memcpy(this + K, o + K, n)` (a byte-aligned `char[n]` member, its default `operator=`) and `__movstrSI12_i4`
(a 12-byte POD); keeps functions that match."""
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
        "-fno-rerun-cse-after-loop -fno-optimize-sibling-calls */\n")
MOVSTR = "0804d180"
MEMCPY = "08049910"
EMPTY = "09a31390"
TYPES = "struct P0 { int a, b; };\nstruct M12 { int a, b, c; };\nstruct CValueBase {\n    CValueBase() {}\n    virtual ~CValueBase();\n};\n\n"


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
    ev = []
    frame = {}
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
            if x is None or y is None:
                return None
            if x[0] == "c" and y[0] in ("t", "o"):
                reg[m.group(2)] = (y[0], y[1] + x[1])
            elif y[0] == "c" and x[0] in ("t", "o"):
                reg[m.group(2)] = (x[0], x[1] + y[1])
            else:
                return None
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            reg[m.group(1)] = ("f", m.group(2).zfill(8))
            continue
        m = re.match(r"mov\.([bwl]) @r(\d+)\+,r(\d+)$", l)
        if m:
            b = reg.get(m.group(2))
            if b is None or b[0] != "o":
                return None
            reg[m.group(3)] = ("v", b[1], m.group(1))
            ev.append((b[1], "load", m.group(1)))
            reg[m.group(2)] = ("o", b[1] + {"b": 1, "w": 2, "l": 4}[m.group(1)])
            continue
        m = re.match(r"mov\.([bwl]) @(?:\((\d+),r(\d+)\)|r(\d+))?,r(\d+)$", l)
        if m:
            d, b = int(m.group(2) or 0), reg.get(m.group(3) or m.group(4))
            if b is None or b[0] != "o":
                return None
            reg[m.group(5)] = ("v", b[1] + d, m.group(1))
            ev.append((b[1] + d, "load", m.group(1)))
            continue
        m = re.match(r"mov\.([bwl]) r(\d+),@(?:\((\d+),r(\d+)\)|r(\d+))$", l)
        if m:
            src = reg.get(m.group(2))
            d, b = int(m.group(3) or 0), reg.get(m.group(4) or m.group(5))
            if b is None or b[0] != "t" or src is None:
                return None
            off = b[1] + d
            if src[0] == "f" and src[1] == EMPTY and m.group(1) == "l":
                ev.append((off, "value"))
                continue
            if src[0] != "v" or src[1] != off or src[2] != m.group(1):
                return None
            ev.append((off, "copy", m.group(1)))
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            f, r4, r5 = reg.get(m.group(1)), reg.get("4"), reg.get("5")
            if f is None or f[0] != "f" or r4 is None or r4[0] != "t":
                return None
            if r5 is not None and r5[0] == "o" and r5[1] == r4[1] and not (r5 == ("o", 0) and not any(
                    e[1] not in ("ctor", "value") for e in ev) and f[1] not in (MEMCPY, MOVSTR) and not any(
                    e[1] == "ctor" and e[0] == r4[1] for e in ev)):
                if f[1] == MEMCPY:
                    r6 = reg.get("6")
                    if r6 is None or r6[0] != "c":
                        return None
                    ev.append((r4[1], "blk", r6[1]))
                elif f[1] == MOVSTR:
                    ev.append((r4[1], "m12"))
                else:
                    ev.append((r4[1], "assign", f[1]))
            else:
                if any(e[1] not in ("ctor", "value") for e in ev):
                    return None
                ev.append((r4[1], "ctor", f[1]))
            if f[1] != MOVSTR:
                for r in ("0", "1", "2", "3", "4", "5", "6", "7"):
                    reg.pop(r, None)
            continue
        return None
    if not any(e[1] in ("ctor", "value") for e in ev) or not any(e[1] in ("assign", "blk", "copy", "m12") for e in ev):
        return None
    pairs = []
    for i, e in enumerate(ev):
        if e[1] != "copy" or e[2] != "l":
            continue
        for k in (e[0] - 4, e[0] + 4):
            j = next((j for j, x in enumerate(ev) if x[1] == "copy" and x[2] == "l" and x[0] == k), None)
            if j is None or j < i:
                continue
            li = [n for n, x in enumerate(ev[:i]) if x[1] == "load" and x[0] in (e[0], k)]
            if len(li) == 2 and min(e[0], k) not in pairs and max(e[0], k) - 4 not in pairs:
                pairs.append(min(e[0], k))
    return [e for e in ev if e[1] != "load"], pairs


def build(a, ev, pairs={}):
    syms = ["_ZN%dS%sC1ERKS_=0x%s" % (len(a) + 1, a, a)]
    if any(e[1] == "value" for e in ev):
        syms.append("_ZTV10CValueBase=0x09a31388")
    mem = {}
    for e in ev:
        d = mem.setdefault(e[0], {})
        if e[1] in ("ctor", "assign", "blk", "copy"):
            d[e[1]] = e[2]
        else:
            d[e[1]] = 1
    offs = sorted(mem)
    kinds = {}
    tsize = {}
    keys = []
    for k in pairs:
        if k + 4 in mem:
            del mem[k + 4]
    offs = sorted(mem)
    for i, k in enumerate(offs):
        d = mem[k]
        nxt = offs[i + 1] if i + 1 < len(offs) else None
        if k in pairs:
            kinds[k] = ("plain", pairs[k], 8)
        elif "copy" in d and len(d) == 1:
            kinds[k] = ("plain", {"b": "char", "w": "short", "l": "int"}[d["copy"]], {"b": 1, "w": 2, "l": 4}[d["copy"]])
        elif "m12" in d and len(d) == 1:
            kinds[k] = ("plain", "M12", 12)
        elif "value" in d and len(d) == 1:
            kinds[k] = ("plain", "CValueBase", 4)
        elif set(d) == {"value", "assign"}:
            kinds[k] = ("w", d["assign"], 4)
        elif not set(d) - {"ctor", "assign", "blk"}:
            key = (d.get("ctor"), d.get("assign"), d.get("blk"))
            if key not in keys:
                keys.append(key)
            if "blk" in d:
                tsize[key] = d["blk"]
            elif nxt is not None:
                tsize[key] = min(tsize.get(key, 1 << 30), max(nxt - k, 1))
            kinds[k] = ("t", key)
        else:
            return None
    pre = ""
    names = {}
    for n, key in enumerate(keys):
        t = "T%s_%d" % (a, n)
        names[key] = t
        tsize.setdefault(key, 4)
        pre += "struct %s {\n" % t
        if key[0]:
            pre += "    %s();\n" % t
            syms.append("_ZN%d%sC1Ev=0x%s" % (len(t), t, key[0]))
        if key[1]:
            pre += '    %s &operator=(const %s &) __asm__("FUN_%s");\n' % (t, t, key[1])
        pre += "    char m_[%d];\n};\n" % tsize[key]
    s = "struct S%s {\n    S%s(const S%s &o);\n" % (a, a, a)
    pos = 0
    for k in offs:
        if k < pos:
            return None
        if k > pos:
            s += "    char m_pad%d[%d];\n" % (pos, k - pos)
        kd = kinds[k]
        if kd[0] == "plain":
            s += "    %s m_%d;\n" % (kd[1], k)
            pos = k + kd[2]
        elif kd[0] == "w":
            t = "W%s_%d" % (a, k)
            pre += 'struct %s {\n    CValueBase v;\n    %s &operator=(const %s &) __asm__("FUN_%s");\n};\n' % (t, t, t, kd[1])
            s += "    %s m_%d;\n" % (t, k)
            pos = k + 4
        else:
            s += "    %s m_%d;\n" % (names[kd[1]], k)
            pos = k + tsize[kd[1]]
    if any("blk" in d for d in mem.values()):
        syms.append("memcpy=0x%s" % MEMCPY)
    if any("m12" in d for d in mem.values()):
        syms.append("__movstrSI12_i4=0x%s" % MOVSTR)
    body = ""
    seen = set()
    for e in ev:
        if e[1] == "copy" and e[0] - 4 in pairs:
            continue
        if e[1] in ("copy", "assign", "blk", "m12") and e[0] not in seen:
            seen.add(e[0])
            body += "    m_%d = o.m_%d;\n" % (e[0], e[0])
    s += "};\n\nS%s::S%s(const S%s &o)\n{\n%s}\n" % (a, a, a, body)
    return syms, pre + s


good = []
for a in addrs:
    try:
        ev = parse(a)
    except OSError:
        continue
    if not ev:
        continue
    ev, pl = ev
    ok = False
    r = None
    for combo in itertools.islice(itertools.product(("P0", "long long"), repeat=len(pl)), 16):
        r = build(a, ev, dict(zip(pl, combo)))
        if not r:
            break
        open(out, "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(r[0]) + TYPES + r[1])
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            ok = clscheck.check(out, None, True)
        if ok:
            break
    if not r:
        continue
    print(a, "OK" if ok else "FAIL")
    if not ok and os.environ.get("GEN_KEEP"):
        open(os.environ["GEN_KEEP"], "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(r[0]) + TYPES + r[1])
    if ok:
        good.append((a, r))
open(out, "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(s for _, (sy, _) in good for s in sy) + TYPES +
                     "".join(b + "\n" for _, (_, b) in good) if good else HEAD)
print("matched", len(good))
