#!/usr/bin/env python3
"""Generate destructors of classes whose members have destructors: gendtormembers.py <out-dir> <address file>.
The asm is walked symbolically: vptr stores (this + 0 and an optional secondary vptr), member destructor calls on
this + K in descending K, the base destructor on this (a second base when a call hits the secondary vptr's offset),
then `operator delete` for a deleting destructor. Each function becomes `struct X : B { M0 m0; ...; ~X(); }` with
the destructors mapped by asmtree-syms; flag sets are tried in turn and matches go to <out-dir>/dtormembers_<set>.cc."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
BASE = ("-gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop")
DELETE = 0x0807e414
SETS = {"fp": "-fno-omit-frame-pointer", "fp_nosib": "-fno-omit-frame-pointer -fno-optimize-sibling-calls",
        "plain": "", "nosib": "-fno-optimize-sibling-calls"}


def lines(a):
    t = open(D + "FUN_%s.S" % a).read()
    if "@function" not in t:
        return None, None
    return t, [m.group(1).strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]


def walk(ins):
    reg = {"r4": ("self", 0)}
    stores = []
    calls = []
    end = None
    i = 0
    pending = None

    def val(r):
        return reg.get(r, ("unk",))

    def step(l):
        nonlocal end
        m = re.match(r"(\S+)\s*(.*?)\s*(?:! (\S+))?$", l)
        op, args, com = m.group(1), m.group(2), m.group(3)
        a = [x.strip() for x in re.split(r",(?![^(]*\))", args)] if args else []
        if any("r15" in x or "r14" in x for x in a) or op in ("sts.l", "lds.l", "nop"):
            if op == "mov" and a[0] == "r15" and a[1] == "r14":
                return True
            if op in ("mov.l",) and (a[1] == "@-r15" or a[0] == "@r15+"):
                return True
            if op in ("sts.l", "lds.l", "nop") or (op == "mov" and a == ["r14", "r15"]):
                return True
            return False
        if op in ("mov.l", "mov.w") and com and not a[0].startswith("@") and a[0].startswith("0x"):
            v = int(com, 16)
            if op == "mov.w" and v >= 0x8000:
                v -= 0x10000
            reg[a[1]] = ("const", v)
            return True
        if op == "mov" and a[0].startswith("#"):
            reg[a[1]] = ("const", int(a[0][1:]))
            return True
        if op == "mov" and re.match(r"r\d+$", a[0]):
            reg[a[1]] = val(a[0])
            return True
        if op == "add" and a[0].startswith("#"):
            v = val(a[1])
            reg[a[1]] = (v[0], v[1] + int(a[0][1:])) if v[0] in ("self", "const") else ("unk",)
            return True
        if op == "add" and re.match(r"r\d+$", a[0]):
            x, y = val(a[0]), val(a[1])
            if x[0] == "self" and y[0] == "const":
                reg[a[1]] = ("self", x[1] + y[1])
            elif y[0] == "self" and x[0] == "const":
                reg[a[1]] = ("self", x[1] + y[1])
            elif x[0] == "const" and y[0] == "const":
                reg[a[1]] = ("const", x[1] + y[1])
            else:
                reg[a[1]] = ("unk",)
            return True
        if op == "mov.l" and re.match(r"r\d+$", a[0]) and a[1].startswith("@"):
            m2 = re.match(r"@\((\d+),(r\d+)\)$", a[1]) or re.match(r"@()(r\d+)$", a[1])
            if m2:
                b = val(m2.group(2))
                off = int(m2.group(1) or 0)
            else:
                m2 = re.match(r"@\(r0,(r\d+)\)$", a[1])
                if not m2:
                    return False
                b, o = val(m2.group(1)), val("r0")
                if o[0] != "const":
                    return False
                off = o[1]
            v = val(a[0])
            if b[0] != "self" or v[0] != "const":
                return False
            stores.append((b[1] + off, v[1], len(calls)))
            return True
        return False

    while i < len(ins):
        l = ins[i]
        op = l.split()[0]
        if op in ("jsr", "jmp"):
            r = l.split()[1][1:]
            tgt = val(r)
            if i + 1 >= len(ins) or not step(ins[i + 1]):
                return None
            arg = val("r4")
            if tgt[0] != "const" or arg[0] != "self":
                return None
            calls.append((tgt[1], arg[1], op == "jmp"))
            for k in range(0, 8):
                reg.pop("r%d" % k, None)
            if op == "jmp":
                end = "jmp"
                break
            i += 2
            continue
        if op == "rts":
            if i + 1 < len(ins) and not step(ins[i + 1]):
                return None
            end = "rts"
            break
        if not step(l):
            return None
        i += 1
    if end is None:
        return None
    return stores, calls


def mangle(n):
    return "%d%s" % (len(n), n)


def build(a, stores, calls):
    if not calls or any(n != 0 for _, _, n in stores):
        return None
    vts = sorted((k, v) for k, v, _ in stores)
    if not vts or vts[0][0] != 0 or len(vts) > 2 or any(v < 0x09000000 for _, v in vts):
        return None
    deleting = calls[-1][0] == DELETE and calls[-1][1] == 0
    body = calls[:-1] if deleting else calls
    if not body or any(c[0] == DELETE for c in body):
        return None
    k2 = vts[1][0] if len(vts) == 2 else None
    base = body[-1] if body[-1][1] == 0 else None
    rest = body[:-1] if base else body
    second = None
    if rest and k2 is not None and rest[-1][1] == k2:
        second = rest[-1]
        rest = rest[:-1]
    offs = [c[1] for c in rest]
    if any(x <= y for x, y in zip(offs, offs[1:])) or any(o <= 0 for o in offs):
        return None
    lo = min(offs) if offs else None
    if k2 is not None and lo is not None and lo <= k2 + 3:
        return None
    X = "X" + a
    syms = []
    src = []
    if k2 is None:
        top = lo if lo is not None else 4
        if base:
            src.append("struct B%s { virtual ~B%s(); char b[%d]; };" % (a, a, top - 4))
            syms.append("_ZN%sD2Ev=0x%08x" % (mangle("B" + a), base[0]))
        else:
            src.append("struct B%s { virtual ~B%s() {} char b[%d]; };" % (a, a, top - 4))
        nv = 0
    else:
        nv = (vts[1][1] - vts[0][1] - 8) // 4
        if nv < 2 or vts[1][1] - vts[0][1] - 8 != nv * 4 or nv > 400:
            return None
        if second:
            if not base:
                return None
            top = lo if lo is not None else k2 + 4
            src.append("struct B%s { virtual ~B%s(); char b[%d]; };" % (a, a, k2 - 4))
            src.append("struct C%s { virtual void c(); ~C%s(); char c_[%d]; };" % (a, a, top - k2 - 4))
            syms.append("_ZN%sD2Ev=0x%08x" % (mangle("B" + a), base[0]))
            syms.append("_ZN%sD2Ev=0x%08x" % (mangle("C" + a), second[0]))
        else:
            top = lo if lo is not None else k2 + 4
            dt = ";" if base else " {}"
            src.append("struct P%s { virtual ~P%s()%s char p[%d]; };" % (a, a, dt, k2 - 4))
            src.append("struct Q%s { virtual void q(); };" % a)
            src.append("struct B%s : P%s, Q%s { ~B%s()%s char b[%d]; };" % (a, a, a, a, dt, top - k2 - 4))
            if base:
                syms.append("_ZN%sD2Ev=0x%08x" % (mangle("B" + a), base[0]))
    mem = sorted(rest, key=lambda c: c[1])
    decl = []
    gaps = {}
    for j, (f, o, _) in enumerate(mem):
        if j + 1 < len(mem):
            gaps[f] = min(gaps.get(f, 1 << 20), mem[j + 1][1] - o)
    types = {}
    for f, o, _ in mem:
        if f not in types:
            n = "M%s_%d" % (a, len(types))
            types[f] = (n, gaps.get(f, 4))
            src.append("struct %s { ~%s(); char x[%d]; };" % (n, n, types[f][1]))
            syms.append("_ZN%sD1Ev=0x%08x" % (mangle(n), f))
    for j, (f, o, _) in enumerate(mem):
        n, size = types[f]
        decl.append("    %s m%d;\n" % (n, j))
        if j + 1 < len(mem) and mem[j + 1][1] - o > size:
            decl.append("    char pad%d[%d];\n" % (j, mem[j + 1][1] - o - size))
    if k2 is None or nv >= 3:
        virt = "    virtual void key();\n" + "".join("    virtual void v%d();\n" % k for k in range(max(nv - 3, 0)))
    else:
        virt = ""
    bases = ("B%s, C%s" % (a, a)) if second else ("B" + a)
    src.append("struct %s : %s {\n%s%s    ~%s();\n};" % (X, bases, virt, "".join(decl), X))
    src.append("%s::~%s() {}" % (X, X))
    syms.append("_ZN%s%sEv=0x%s" % (mangle(X), "D0" if deleting else "D1", a))
    syms.append("_ZTV%s=0x%08x" % (mangle(X), vts[0][1] - 8))
    if deleting:
        syms.append("_ZdlPv=0x%08x" % DELETE)
    return syms, "\n".join(src) + "\n", vts[0][1]


def check(path, items, flags):
    good = dict(items)
    for _ in range(4):
        if not good:
            break
        write(path, good, flags)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            ok = clscheck.check(path, None, True)
        t = buf.getvalue()
        if "error" in t:
            bad = set()
            for m in re.finditer(r"[XMBCPQ](0[0-9a-f]{7})", "\n".join(l for l in t.split("\n") if "error" in l)):
                bad.add(m.group(1))
            if not bad:
                print(t[:2000])
                return {}
        else:
            bad = set(x[4:] for x in re.findall(r"differs: (FUN_[0-9a-f]{8})", t))
            if ok or not bad:
                return good
        for x in bad:
            good.pop(x, None)
    return {}


def write(path, good, flags):
    syms = " ".join(s for a in sorted(good) for s in good[a][0])
    open(path, "w").write("/* cflags: %s %s */\n/* asmtree-syms: %s */\n" % (BASE, flags, syms) +
                          "\n".join(good[a][1] for a in sorted(good)))


def main():
    outdir = sys.argv[1]
    addrs = open(sys.argv[2]).read().split()
    items = {}
    fp = set()
    for a in addrs:
        t, ins = lines(a)
        if not ins or len(ins) > 200:
            continue
        w = walk(ins)
        if not w:
            continue
        b = build(a, *w)
        if b:
            items[a] = b
            if "mov r15,r14" in ins:
                fp.add(a)
    print(len(items), "shaped")
    if os.environ.get("SHAPED"):
        open(os.environ["SHAPED"], "w").write("\n".join(sorted(items)) + "\n")
    os.makedirs(outdir, exist_ok=True)
    done = set()
    for st, fl in SETS.items():
        todo = {a: items[a] for a in items if a not in done and (a in fp) == st.startswith("fp")}
        good = {}
        part = 0
        while todo:
            seen = set()
            batch = {}
            for a in sorted(todo):
                if todo[a][2] not in seen:
                    seen.add(todo[a][2])
                    batch[a] = todo.pop(a)
            got = check(os.path.join(outdir, "try_%s.cc" % st), batch, fl)
            print(st, len(got), "of", len(batch), " ".join(sorted(got)))
            if got:
                write(os.path.join(outdir, "dtormembers_%s%s.cc" % (st, "_%d" % part if part else "")), got, fl)
                part += 1
            good.update(got)
        done |= set(good)


if __name__ == "__main__":
    main()
