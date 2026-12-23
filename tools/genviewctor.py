#!/usr/bin/env python3
"""Generate the view constructors that call FUN_08098884 on their object and then store constants, vtable and sub-object
calls (G1/G12-style, see tools/famtpl/g1.in): genviewctor.py <out.cc> <address file>; the asm is traced symbolically
(registers hold a + K, constants or pool values) and every store and call is emitted in instruction order (a call's delay
slot first). Keeps only functions that match (GEN_ASM selects the asm tree)."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split()
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */\n")
NOISE = re.compile(r"^(mov\.l r\d+,@-r15|mov\.l @r15\+,r\d+|sts\.l pr,@-r15|lds\.l @r15\+,pr|mov r15,r14|mov r14,r15|nop|add #-?\d+,r15|add #\d+,r14)$")


def trace(a):
    t = open(D + "FUN_%s.S" % a).read()
    if "FUN_08098884" not in t:
        return None
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) if False else l for l in t.split("\n") if l.startswith("\t.short")]
    ins = [re.sub(r"^\t\.short 0x[0-9a-f]+\t! [0-9a-f]{8} ", "", l) for l in ins]
    ins = [l for l in ins if not NOISE.match(l.split("!")[0].strip())]
    regs = {"r4": ("a", 0)}
    ev = []
    pend = []

    def val(r):
        return regs.get(r)

    stack = {}

    def do(l, allow_call=True):
        m = re.match(r"mov\.l (r\d+),@(?:\((\d+),r14\)|r14)$", l)
        if m:
            stack[int(m.group(2) or 0)] = regs.get(m.group(1))
            return True
        m = re.match(r"mov\.l @(?:\((\d+),r14\)|r14),(r\d+)$", l)
        if m:
            regs[m.group(2)] = stack.get(int(m.group(1) or 0))
            return True
        m = re.match(r"mov (r\d+),(r\d+)$", l)
        if m:
            regs[m.group(2)] = regs.get(m.group(1))
            return True
        m = re.match(r"mov #(-?\d+),(r\d+)$", l)
        if m:
            regs[m.group(2)] = ("c", int(m.group(1)))
            return True
        m = re.match(r"mov\.w 0x[0-9a-f]+,(r\d+) ! ([0-9a-f]+)$", l)
        if m:
            v = int(m.group(2), 16)
            regs[m.group(1)] = ("c", v - 0x10000 if v >= 0x8000 else v)
            return True
        m = re.match(r"mov\.l 0x[0-9a-f]+,(r\d+) ! ([0-9a-f]+)$", l)
        if m:
            regs[m.group(1)] = ("l", int(m.group(2), 16))
            return True
        m = re.match(r"add #(-?\d+),(r\d+)$", l)
        if m:
            v = regs.get(m.group(2))
            if v and v[0] in ("a", "c"):
                regs[m.group(2)] = (v[0], v[1] + int(m.group(1)))
                return True
            return False
        m = re.match(r"add (r\d+),(r\d+)$", l)
        if m:
            x, y = regs.get(m.group(1)), regs.get(m.group(2))
            if x and y and x[0] == "c" and y[0] == "a":
                regs[m.group(2)] = ("a", y[1] + x[1])
                return True
            if x and y and x[0] == "a" and y[0] == "c":
                regs[m.group(2)] = ("a", y[1] + x[1])
                return True
            return False
        m = re.match(r"mov\.([lw]) (r\d+),@(?:\(([-\d]+),(r\d+)\)|(r\d+))$", l)
        if m:
            sz = m.group(1)
            base = m.group(4) or m.group(5)
            d = int(m.group(3) or 0)
            b = regs.get(base)
            v = regs.get(m.group(2))
            if not b or b[0] != "a" or not v or v[0] not in ("c", "l"):
                return False
            ev.append(("st", sz, b[1], d, v))
            return True
        m = re.match(r"mov\.l (r\d+),@\(r0,(r\d+)\)$", l)
        if m:
            b, o, v = regs.get(m.group(2)), regs.get("r0"), regs.get(m.group(1))
            if not b or b[0] != "a" or not o or o[0] != "c" or not v or v[0] not in ("c", "l"):
                return False
            ev.append(("st", "l", b[1] + o[1], 0, v))
            return True
        return False

    i = 0
    while i < len(ins):
        l = ins[i]
        if l.startswith("jsr @") or l.startswith("jmp @"):
            fn = regs.get(l.split("@")[1])
            if not fn or fn[0] != "l":
                return None
            if i + 1 < len(ins):
                if not do(ins[i + 1]):
                    return None
                m = re.search(r",(r[4-7])(?: !.*)?$", ins[i + 1])
                if m:
                    pend.append(m.group(1))
            args = []
            for r in ("r4", "r5", "r6", "r7"):
                if r in regs and regs[r] is not None and r in pend:
                    args.append(regs[r])
                elif r in regs and r == "r4" and regs[r] is not None:
                    args.append(regs[r])
                else:
                    break
            ev.append(("call", fn[1], args))
            for r in ("r4", "r5", "r6", "r7"):
                regs.pop(r, None)
            pend.clear()
            i += 2
            continue
        if l == "rts":
            i += 1
            continue
        m = re.match(r"(?:mov|add)\S* .*,(r[4-7])$", l)
        ok = do(l)
        if not ok:
            if re.match(r"(mov|add)\b", l) and re.search(r",r(8|9|1[0-3])$", l):
                if not do(l):
                    return None
            else:
                return None
        m = re.search(r",(r[4-7])(?: !.*)?$", l)
        if m:
            pend.append(m.group(1))
        i += 1
    return ev


def emit(a, ev):
    syms = {}

    def lit(v):
        return v

    lines = []
    decl = []
    protos = {}
    n = 0

    def expr(v):
        k, x = v
        if k == "a":
            return "a" if x == 0 else "(%d + a)" % x
        if k == "c":
            return str(x)
        if x < 0x8000000:
            return str(x)
        if x < 0x93caf60:
            return None
        nm = "G%s_%08x" % (a, x)
        if nm not in syms:
            syms[nm] = x
        return "(int)%s" % nm

    for e in ev:
        if e[0] == "st":
            _, sz, base, d, v = e
            vv = expr(v)
            if vv is None:
                return None
            if v[0] == "l":
                vv = vv
            ty = "int" if sz == "l" else "short"
            if base == 0:
                lines.append("    *(%s *)(a + %d) = %s;\n" % (ty, d, vv))
            elif d == 0:
                lines.append("    *(%s *)(a + %d) = %s;\n" % (ty, base, vv))
            else:
                lines.append("    *(%s *)((%d + a) + %d) = %s;\n" % (ty, base, d, vv))
        else:
            _, fn, args = e
            nm = "V%s_%08x" % (a, fn)
            protos[nm] = (fn, len(args))
            av = []
            for x in args:
                s = expr(x)
                if s is None:
                    return None
                av.append(s)
            lines.append("    %s(%s);\n" % (nm, ", ".join(av)))
    s = ""
    for nm, x in sorted(syms.items()):
        s += 'extern char %s[] __asm__("d_%08x");\n' % (nm, x)
    for nm, (fn, na) in sorted(protos.items()):
        s += 'void %s(%s) __asm__("FUN_%08x");\n' % (nm, ", ".join(["int"] * na), fn)
    s += 'void F%s(int a) __asm__("FUN_%s");\nvoid F%s(int a)\n{\n%s}\n\n' % (a, a, a, "".join(lines))
    return s


items = []
for a in addrs:
    try:
        ev = trace(a)
    except OSError:
        continue
    if not ev:
        continue
    s = emit(a, ev)
    if s:
        items.append((a, s))
open(out + ".all", "w").write(HEAD + "".join(s for _, s in items))
open(out, "w").write(HEAD + "".join(s for _, s in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:2500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(out, "w").write(HEAD + "".join(s for _, s in good))
print("matched", len(good), "of", len(items), "bad", sorted(bad))
print(" ".join(a for a, _ in good))
