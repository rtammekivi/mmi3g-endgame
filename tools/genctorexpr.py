#!/usr/bin/env python3
"""Lift branch-free MMI3GApplication functions whose call results feed later calls as nested expressions (widget
constructors: `base(this, create(ctx(), skin()->v2(), ...))`, then stores and member calls). Run in nix develop:
genctorexpr.py <asm/seg0> <out.cc> addr... [--flags F] [--keep-all]. Keeps only functions that match."""
import argparse
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import liftstraight as ls
import clscheck

FLAGS = ("-gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
         "-fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls")
NARGS = {"FUN_08c59114": 0, "FUN_0855666c": 0}


class Bail(Exception):
    pass


class V:
    def __init__(self, kind, a=None, b=None):
        self.kind, self.a, self.b = kind, a, b

    def __repr__(self):
        return "V(%s,%r,%r)" % (self.kind, self.a, self.b)


def C(v):
    return V("const", v)


def lift(name, addr, ins, data, pool):
    def word(a, n):
        o = a - addr
        if o < 0 or o + n > len(data):
            raise Bail("pool")
        if n == 2:
            return struct.unpack_from("<h", data, o)[0]
        if a in pool:
            return V("sym", pool[a])
        w = struct.unpack_from("<i", data, o)[0]
        if 0x093caf60 <= w < 0x0a000000:
            return V("sym", "d_%08x" % w)
        return C(w)

    R = {"r%d" % i: V("in", i) for i in range(16)}
    R["r4"] = V("self", 0)
    sp = 0
    frame = {}
    out = {}
    calls = []
    stmts = []
    setregs = set()
    pend = []

    def reg(x):
        return V("sp", sp) if x == "r15" else R[x]

    def store(dst, v, size):
        if dst.kind == "sp":
            if fp_off is not None and dst.a >= fp_off:
                frame[dst.a] = v
            else:
                out[dst.a - sp] = v
            return
        if dst.kind == "self":
            stmts.append(("store", dst.a, v, size))
            return
        raise Bail("store %r" % dst)

    fp_off = None
    i = 0
    n = len(ins)
    while i < n:
        t = ins[i]
        delay = None
        if re.match(r"(jsr|rts|bsr|jmp)\b", t):
            delay = ins[i + 1] if i + 1 < n else None
        m = re.fullmatch(r"(\S+) ?(.*)", t)
        op, args = m.group(1), m.group(2)
        a = [x.strip() for x in re.split(r",(?![^()]*\))", args)] if args else []

        def step(op, a):
            nonlocal sp, fp_off
            if op == "mov" and a[0].startswith("#"):
                R[a[1]] = C(int(a[0][1:]))
                setregs.add(a[1])
            elif op == "mov" and a[0] == "r15":
                R[a[1]] = V("sp", sp)
                setregs.add(a[1])
            elif op == "mov" and a[1] == "r15":
                v = R[a[0]]
                if v.kind != "sp":
                    raise Bail("sp")
                sp = v.a
            elif op == "mov":
                R[a[1]] = R[a[0]]
                setregs.add(a[1])
            elif op in ("mov.l", "mov.w") and re.fullmatch(r"0x[0-9a-f]+", a[0]):
                w = word(int(a[0], 16), 4 if op == "mov.l" else 2)
                R[a[1]] = w if isinstance(w, V) else C(w)
                setregs.add(a[1])
            elif op == "add" and a[0].startswith("#"):
                k = int(a[0][1:])
                if a[1] == "r15":
                    sp += k
                    return
                v = R[a[1]]
                if v.kind in ("self", "sp", "slotbase"):
                    R[a[1]] = V(v.kind, v.a + k, v.b) if v.kind == "slotbase" else V(v.kind, v.a + k)
                elif v.kind == "const":
                    R[a[1]] = C(v.a + k)
                else:
                    raise Bail("add %r" % v)
                setregs.add(a[1])
            elif op == "add":
                x, y = R[a[0]], R[a[1]]
                if x.kind == "self" and y.kind == "const":
                    R[a[1]] = V("self", x.a + y.a)
                elif y.kind == "self" and x.kind == "const":
                    R[a[1]] = V("self", y.a + x.a)
                else:
                    raise Bail("add2")
                setregs.add(a[1])
            elif op in ("mov.l", "mov.w", "mov.b") and a[1].startswith("@"):
                size = {"mov.l": 4, "mov.w": 2, "mov.b": 1}[op]
                d = a[1]
                if d.startswith("@-"):
                    if d != "@-r15":
                        raise Bail("push")
                    sp -= 4
                    return
                m2 = re.fullmatch(r"@\((\d+),(r\d+)\)", d)
                if m2:
                    base, off = reg(m2.group(2)), int(m2.group(1))
                elif re.fullmatch(r"@\(r0,(r\d+)\)", d):
                    base, off = reg(d[5:-1]), None
                    o = R["r0"]
                    if o.kind != "const":
                        raise Bail("idx")
                    off = o.a
                else:
                    base, off = reg(d[1:]), 0
                if base.kind not in ("self", "sp"):
                    raise Bail("base %r" % base)
                store(V(base.kind, base.a + off), R[a[0]], size)
            elif op in ("mov.l",) and a[0].startswith("@"):
                s = a[0]
                if s.endswith("+"):
                    if s != "@r15+":
                        raise Bail("pop")
                    sp += 4
                    return
                m2 = re.fullmatch(r"@\((\d+),(r\d+)\)", s)
                base, off = (reg(m2.group(2)), int(m2.group(1))) if m2 else (reg(s[1:]), 0)
                if base.kind == "res" and off == 0:
                    R[a[1]] = V("vptr", base)
                elif base.kind == "vptr":
                    R[a[1]] = V("slot", base.a, off)
                elif base.kind == "slotbase":
                    R[a[1]] = V("slot", base.b, base.a + off)
                elif base.kind == "sp" and base.a + off in frame:
                    R[a[1]] = frame[base.a + off]
                else:
                    raise Bail("load %r" % base)
                setregs.add(a[1])
            elif op == "sts.l" and a[1] == "@-r15":
                sp -= 4
            elif op == "lds.l" and a[0] == "@r15+":
                sp += 4
            else:
                raise Bail("op " + op)

        if op == "add" and a[0].startswith("#") and R.get(a[1], V("x")).kind == "vptr":
            v = R[a[1]]
            R[a[1]] = V("slotbase", int(a[0][1:]), v.a)
            i += 1
            continue
        if op == "mov" and a == ["r15", "r14"] and fp_off is None:
            fp_off = sp
            R["r14"] = V("sp", sp)
            i += 1
            continue
        if op in ("jsr", "rts"):
            tgt = R[args[1:]] if op == "jsr" else None
            if delay:
                dm = re.fullmatch(r"(\S+) ?(.*)", delay)
                da = [x.strip() for x in re.split(r",(?![^()]*\))", dm.group(2))] if dm.group(2) else []
                step(dm.group(1), da)
            if op == "rts":
                break
            if tgt.kind == "sym" and tgt.a.startswith("FUN_"):
                fn = tgt.a
                na = NARGS.get(fn)
                if na is None:
                    na = max([int(r[1:]) - 3 for r in setregs if r in ("r4", "r5", "r6", "r7")] or [0])
                    if out:
                        na = 4 + max(out) // 4 + 1
                cargs = [R["r%d" % (4 + k)] for k in range(min(na, 4))] + [out.get(4 * k, C(0)) for k in range(na - 4)]
                c = ("call", fn, cargs)
            elif tgt.kind == "slot":
                obj = tgt.a
                if R["r4"] is not obj:
                    raise Bail("this")
                c = ("vcall", obj, tgt.b)
            else:
                raise Bail("tgt %r" % tgt)
            k = len(calls)
            calls.append(c)
            stmts.append(("call", k))
            if na > 4:
                out.clear()
            setregs.clear()
            for r in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7"):
                R[r] = V("dead")
            R["r0"] = V("res", k)
            i += 2
            continue
        step(op, a)
        i += 1
    return calls, stmts


def emit(addr, calls, stmts):
    p = "x%08x_" % addr
    uses = {}

    def walk(v):
        if v.kind == "res":
            uses[v.a] = uses.get(v.a, 0) + 1
        elif v.kind in ("vptr",):
            walk(v.a)

    for c in calls:
        if c[0] == "call":
            for v in c[2]:
                walk(v)
        else:
            walk(c[1])
    for s in stmts:
        if s[0] == "store":
            walk(s[2])
    objs = {c[1].a for c in calls if c[0] == "vcall"}
    decls = []
    externs = set()
    done = set()

    def ty(v):
        return "char *" if v.kind in ("self", "sym") else "int"

    def ex(v):
        if v.kind == "const":
            return str(v.a)
        if v.kind == "self":
            return "self" if v.a == 0 else "self + %d" % v.a
        if v.kind == "sym":
            externs.add(v.a)
            return p + v.a
        if v.kind == "res":
            done.add(v.a)
            return cx(v.a)
        raise Bail("expr %r" % v)

    def cx(k):
        c = calls[k]
        if c[0] == "vcall":
            if c[2] % 4:
                raise Bail("slot")
            return "%s->v%d()" % (ex(c[1]), c[2] // 4)
        return "%s%s(%s)" % (p, c[1], ", ".join(ex(v) for v in c[2]))

    sig = {}
    for k, c in enumerate(calls):
        if c[0] == "call":
            rt = "Skin *" if k in objs else ("int " if uses.get(k) else "void ")
            key = c[1]
            s = "%s%s%s(%s) __asm__(\"%s\");" % (rt, p, key, ", ".join(ty(v) for v in c[2]), key)
            if key in sig and sig[key] != s:
                if sig[key].split("(", 1)[1] != s.split("(", 1)[1]:
                    raise Bail("sig")
                if not sig[key].startswith("void"):
                    continue
            sig[key] = s
    body = []
    for s in stmts:
        if s[0] == "call":
            k = s[1]
            if uses.get(k, 0) == 1:
                continue
            if uses.get(k, 0) > 1:
                raise Bail("multi")
            body.append("    %s;" % cx(k))
        else:
            _, off, v, size = s
            t = {4: "int", 2: "short", 1: "char"}[size]
            e = ex(v)
            if v.kind == "sym":
                body.append("    *(char **)(self + %d) = %s;" % (off, e))
            else:
                body.append("    *(%s *)(self + %d) = %s;" % (t, off, e))
    text = []
    for e in sorted(externs):
        if e.startswith("d_") or e.startswith("s_"):
            text.append("extern char %s%s[] __asm__(\"%s\");" % (p, e, e))
        else:
            raise Bail("fn sym")
    text += list(sig.values())
    text.append("void f%08x(char *self) __asm__(\"FUN_%08x\");" % (addr, addr))
    text.append("void f%08x(char *self)\n{" % addr)
    text += body
    text.append("}\n")
    return "\n".join(text)


HEAD = "/* cflags: %s */\nstruct Skin {\n%s\n};\n\n"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("asm")
    ap.add_argument("out")
    ap.add_argument("addrs", nargs="+")
    ap.add_argument("--flags", default=FLAGS)
    ap.add_argument("--keep-all", action="store_true")
    o = ap.parse_args()
    head = HEAD % (o.flags, "\n".join("    virtual int v%d();" % k for k in range(64)))
    good = []
    for a in o.addrs:
        a = a.lower().replace("0x", "").zfill(8)
        path = os.path.join(o.asm, "FUN_%s.S" % a)
        fs = [f for f in ls.functions(path) if f[0] == "FUN_" + a]
        if not fs:
            print(a, "no function")
            continue
        try:
            calls, stmts = lift(*fs[0])
            src = emit(int(a, 16), calls, stmts)
        except (Bail, KeyError, IndexError, ValueError, AttributeError) as e:
            print(a, "bail", e)
            continue
        with tempfile.NamedTemporaryFile("w", suffix=".cc", dir="out", delete=False) as f:
            f.write(head + src)
        ok = clscheck.check(f.name, verbose=False)
        print(a, "match" if ok else "differs", f.name if not ok else "")
        if ok:
            os.unlink(f.name)
        if ok or o.keep_all:
            good.append(src)
    open(o.out, "w").write(head + "\n".join(good))


if __name__ == "__main__":
    main()
