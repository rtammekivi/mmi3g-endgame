"""Generate message senders `m = create(self, kind); char *q = m + 56; *(T *)(q + off) = arg or *arg; ...;
post(self, m)` (post `FUN_08093164`, as a sibcall or not): genmsgq.py <out.cc> <address file or comma list>; the stores
are walked symbolically (message + K, parameters in r5-r7 and on the stack, values loaded through a parameter) and
tried in the firmware's order and in offset order, as casts or as fields of a data struct (through `m->d` or a late
`D &d = m->d`), last with `self` in the firmware's register; keeps functions that match."""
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
POST = "08093164"
FLAGS = ("-gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
         "-fno-rerun-cse-after-loop")


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) < 8 or len(ins) > 120:
        return None
    seq = []
    i = 0
    sib = False
    while i < len(ins):
        l = ins[i]
        if (l.startswith("jsr @") or l.startswith("jmp @")) and i + 1 < len(ins):
            seq += [ins[i + 1], l]
            if l.startswith("jmp @"):
                sib = True
                break
            i += 2
            continue
        if l == "rts":
            break
        if re.match(r"(bsr|bra|bt|bf|braf|bsrf)", l):
            return None
        seq.append(l)
        i += 1
    reg = {"4": ("self",), "5": ("p", 1), "6": ("p", 2), "7": ("p", 3)}
    fp = None
    pushes = 0
    create = kind = None
    stores = []
    posted = False
    for l in seq:
        if re.match(r"mov\.l r\d+,@-r15$", l):
            pushes += 1
            continue
        if l == "sts.l pr,@-r15":
            pushes += 1
            continue
        if l == "nop" or l.startswith("lds.l") or l.startswith("mov.l @r15+") or l == "mov r14,r15":
            continue
        m = re.match(r"add #(-?\d+),r15$", l)
        if m:
            pushes -= int(m.group(1)) // 4
            continue
        if l == "mov r15,r14":
            fp = pushes * 4
            continue
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m:
            reg[m.group(2)] = reg.get(m.group(1))
            continue
        m = re.match(r"mov #(-?\d+),r(\d+)$", l)
        if m:
            reg[m.group(2)] = ("c", int(m.group(1)))
            continue
        m = re.match(r"add #(-?\d+),r(\d+)$", l)
        if m:
            v = reg.get(m.group(2))
            if v is None or v[0] != "m":
                return None
            reg[m.group(2)] = ("m", v[1] + int(m.group(1)))
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            reg[m.group(1)] = ("f", m.group(2).zfill(8))
            continue
        m = re.match(r"mov\.l @\((\d+),r14\),r(\d+)$", l)
        if m and fp is not None:
            n = (int(m.group(1)) - fp) // 4 + 4
            reg[m.group(2)] = ("p", n)
            continue
        m = re.match(r"mov\.([bwl]) @r(\d+),r(\d+)$", l)
        if m:
            v = reg.get(m.group(2))
            if v is None or v[0] != "p":
                return None
            reg[m.group(3)] = ("d", v[1], m.group(1))
            continue
        m = re.match(r"mov\.([bwl]) r(\d+),@(?:\((\d+),r(\d+)\)|r(\d+))$", l)
        if m:
            src = reg.get(m.group(2))
            d, b = int(m.group(3) or 0), reg.get(m.group(4) or m.group(5))
            if b is None or b[0] != "m" or src is None or src[0] not in ("p", "d", "c"):
                return None
            stores.append((b[1] + d, m.group(1), src))
            continue
        m = re.match(r"(jsr|jmp) @r(\d+)$", l)
        if m:
            f = reg.get(m.group(2))
            if f is None or f[0] != "f":
                return None
            if create is None:
                if reg.get("4") != ("self",) or not reg.get("5") or reg["5"][0] != "c":
                    return None
                create, kind = f[1], reg["5"][1]
                for r in ("0", "1", "2", "3", "4", "5", "6", "7"):
                    reg.pop(r, None)
                reg["0"] = ("m", 0)
                continue
            if f[1] != POST or reg.get("4") != ("self",) or reg.get("5") != ("m", 0):
                return None
            posted = True
            continue
        return None
    if not posted or not stores:
        return None
    return create, kind, stores, sib


def src_is_val(t):
    return "*" not in t


def self_reg(a):
    m = re.search(r"mov r4,r(\d+)$", open(D + "FUN_%s.S" % a).read(), re.M)
    return m.group(1) if m else None


def render(a, info, order, form, cst=False, style="char", late=False, pin=False):
    create, kind, stores, sib = info
    if order == "offset":
        stores = sorted(stores, key=lambda s: s[0])
    elif order == "param":
        stores = sorted(stores, key=lambda s: (s[2][1] if s[2][0] in ("p", "d") else 99, s[0]))
    np = max([s[2][1] for s in stores if s[2][0] in ("p", "d")] + [0])
    ptype = {}
    for off, w, src in stores:
        ty = {"b": "char", "w": "short", "l": "int"}[w]
        if src[0] == "d":
            ptype[src[1]] = "const %s *" % ty
        elif src[0] == "p":
            ptype[src[1]] = ty + " "
    params = "".join(", %sp%d" % (ptype.get(i, "int "), i) for i in range(1, np + 1))
    dparams = "".join(", %s%sp%d" % ("const " if cst and i >= 4 and src_is_val(ptype.get(i, "int ")) else "",
                                       ptype.get(i, "int "), i) for i in range(1, np + 1))
    s = "self"
    body = ""
    if pin:
        r = self_reg(a)
        if r is None:
            return None
        body += '    register void *s __asm__("r%s") = self;\n' % r
        s = "s"
    types = ""
    if style == "struct":
        pos = 0
        fields = ""
        for off, w, src in sorted(stores, key=lambda s: s[0]):
            size = {"b": 1, "w": 2, "l": 4}[w]
            if off - 56 < pos or (off - 56) % size:
                return None
            if off - 56 > pos:
                fields += " char g%d[%d];" % (pos, off - 56 - pos)
            fields += " %s f%d;" % ({"b": "char", "w": "short", "l": "int"}[w], off - 56)
            pos = off - 56 + size
        types = "struct D%s {%s };\nstruct M%s { char h[56]; D%s d; };\n" % (a, fields, a, a)
        mt = "M%s *" % a
        qdecl = "    D%s &d = m->d;\n" % a
    else:
        mt = "char *"
        qdecl = "    char *q = m + 56;\n"
    body += "    %sm = create%s(%s, %d);\n" % (mt, a, s, kind)
    declared = False
    if not late:
        body += qdecl
        declared = True
    for off, w, src in stores:
        ty = {"b": "char", "w": "short", "l": "int"}[w]
        val = "*p%d" % src[1] if src[0] == "d" else "p%d" % src[1] if src[0] == "p" else str(src[1])
        useq = form == "q" or (form == "mix" and off >= 60) or (form == "mix2" and off > 60)
        if useq and not declared:
            body += qdecl
            declared = True
        if style == "struct":
            body += "    %s.f%d = %s;\n" % ("d" if useq else "m->d", off - 56, val)
        elif useq:
            body += "    *(%s *)(q + %d) = %s;\n" % (ty, off - 56, val)
        else:
            body += "    *(%s *)(m + %d) = %s;\n" % (ty, off, val)
    body += "    post%s(%s, m);\n" % (a, s)
    src = types + '%screate%s(void *self, int kind) __asm__("FUN_%s");\n' % (mt, a, create)
    src += 'void post%s(void *self, %sm) __asm__("FUN_%s");\n' % (a, mt, POST)
    src += 'void f%s(void *self%s) __asm__("FUN_%s");\nvoid f%s(void *self%s)\n{\n%s}\n' % (a, params, a, a, dparams, body)
    return sib, src


good = {True: [], False: []}
for a in addrs:
    try:
        info = parse(a)
    except OSError:
        continue
    if not info:
        continue
    ok = None
    seen = set()
    for pin, style, late, order, cst, form in itertools.product(
            (False, True), ("char", "struct"), (False, True), ("param", "offset", "asm"), (True, False),
            ("q", "mix", "mix2", "m")):
        res = render(a, info, order, form, cst, style, late, pin)
        if res is None or res[1] in seen:
            continue
        sib, src = res
        seen.add(src)
        head = "/* cflags: %s%s */\n\n" % (FLAGS, "" if sib else " -fno-optimize-sibling-calls")
        open(out, "w").write(head + src)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            r = clscheck.check(out, None, True)
        if r:
            ok = (sib, src)
            break
    print(a, "OK" if ok else "FAIL")
    if not ok and os.environ.get("GEN_KEEP"):
        open(os.environ["GEN_KEEP"], "w").write(head + src)
    if ok:
        good[ok[0]].append(ok[1])
for sib in (True, False):
    name = out if sib else re.sub(r"\.cc$", "Nosib.cc", out)
    head = "/* cflags: %s%s */\n\n" % (FLAGS, "" if sib else " -fno-optimize-sibling-calls")
    open(name, "w").write(head + "\n".join(good[sib]) if good[sib] else head)
print("matched", len(good[True]) + len(good[False]))
