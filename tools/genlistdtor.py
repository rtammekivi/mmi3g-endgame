#!/usr/bin/env python3
"""Destructors and release functions of classes holding N pointer lists with a shared byte count:
genlistdtor.py <out.cc> addr...|listfile. Two shapes are read from the asm (GEN_ASM names the tree):
  - destructors: vptr store, then per list `for (i = count - 1; i >= 0; i--) { e = *at(l, i); remove(l, i, i);
    if (e) delete e; }`, then the calls that follow (member destructors, base destructor, operator delete), each
    with `self + K` and the integer arguments set since the previous call;
  - release: a virtual call at slot 11, per list `for (i = 0; i < count; i++) g(*at(l, i));`, then a zero store.
All loops share one induction variable. Keeps the functions that match; run in nix develop."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb %s*/\n")
INS = re.compile(r"\.short 0x[0-9a-f]+\t! ([0-9a-f]{8}) (\S+)\s*([^!\n]*)(?:! (\S+))?")


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [(int(m.group(1), 16), m.group(2), m.group(3).strip(), m.group(4)) for m in INS.finditer(t)]
    return ins


def val(c):
    if c is None:
        return None
    return int(c, 16)


def sym(c):
    v = int(c, 16)
    return "FUN_%08x" % v


def tail_calls(ins, start, base):
    regs = {base: ("self", 0)}
    args = {}
    calls = []
    i = start
    pending = None
    while i < len(ins):
        ad, op, ops, c = ins[i]
        o = [x.strip() for x in ops.split(",")] if ops else []
        if op == "mov.l" and o and o[0].startswith("0x") and c:
            regs[o[1]] = ("fn", sym(c))
        elif op == "mov.w" and o and o[0].startswith("0x") and c:
            regs[o[1]] = ("int", val(c))
        elif op == "mov" and o[0].startswith("#"):
            regs[o[1]] = ("int", int(o[0][1:]))
            args[o[1]] = int(o[0][1:])
        elif op == "mov" and o[0] in regs:
            regs[o[1]] = regs[o[0]]
            if o[1] in ("r5", "r6", "r7") and regs[o[0]][0] == "int":
                args[o[1]] = regs[o[0]][1]
        elif op == "add" and o[0].startswith("#") and o[1] in regs and regs[o[1]][0] == "self":
            regs[o[1]] = ("self", regs[o[1]][1] + int(o[0][1:]))
        elif op == "add" and o[0] in regs and o[1] in regs:
            x, y = regs[o[0]], regs[o[1]]
            if x[0] == "self" and y[0] == "int":
                regs[o[1]] = ("self", x[1] + y[1])
            elif y[0] == "self" and x[0] == "int":
                regs[o[1]] = ("self", y[1] + x[1])
            else:
                return None
        elif op in ("jsr", "jmp"):
            pending = (op, o[0][1:])
            i += 1
            continue
        elif op in ("lds.l", "rts", "nop") or (op == "mov.l" and o and o[0] == "@r15+") or (op == "mov" and o == ["r14", "r15"]):
            pass
        else:
            return None
        if pending:
            kind, r = pending
            pending = None
            if r not in regs or regs[r][0] != "fn" or regs.get("r4", ("",))[0] != "self":
                return None
            calls.append((regs[r][1], regs["r4"][1], [args[k] for k in ("r5", "r6", "r7") if k in args], kind))
            args = {}
            if kind == "jmp" or op == "rts":
                return calls
        elif op == "rts":
            return calls
        i += 1
    return None


def gen_dtor(a, ins):
    if len(ins) < 20 or ins[6][1] != "mov.l" or not ins[6][3] or ins[9][1:3] != ("mov.l", "r1,@r4"):
        return None
    vt = val(ins[6][3])
    if ins[8][1] != "mov.w":
        return None
    cnt = val(ins[8][3])
    offs = []
    at = rm = None
    last = 0
    for k in range(len(ins) - 1):
        ad, op, ops, c = ins[k]
        if op == "mov.w" and ops.endswith(",r8") and ins[k + 3][1:3] == ("add", "r11,r8"):
            offs.append(val(c))
        if op == "mov.l" and ops.endswith(",r0") and c and ins[k + 3][1] == "mov" and ins[k + 3][2] == "r8,r4":
            at = sym(c)
        if op == "mov.l" and ops.endswith(",r1") and c and ins[k + 2][2] == "@r0,r10":
            rm = sym(c)
        if op == "bt" and int(ops, 16) < ad:
            last = k + 1
    if not offs or not at or not rm or not last:
        return None
    calls = tail_calls(ins, last, "r11")
    if not calls:
        return None
    body = ["struct E%s {" % a, "    virtual ~E%s();" % a, "};",
            "E%s **at%s(void *, int) __asm__(\"%s\");" % (a, a, at),
            "void rm%s(void *, int, int) __asm__(\"%s\");" % (a, rm)]
    seen = {}
    for fn, off, args, kind in calls:
        if fn not in seen:
            seen[fn] = "c%d_%s" % (len(seen), a)
            body.append("void %s(void *%s) __asm__(\"%s\");" % (seen[fn], ", int" * len(args), fn))
    body += ["void f%s(char *self) __asm__(\"FUN_%s\");" % (a, a), "void f%s(char *self)" % a, "{",
             "    *(int *)self = %#x;" % vt, "    int i;"]
    for k in offs:
        body += ["    for (i = *(unsigned char *)(self + %d) - 1; i >= 0; i--) {" % cnt,
                 "        E%s *e = *at%s(self + %d, i);" % (a, a, k),
                 "        rm%s(self + %d, i, i);" % (a, k),
                 "        if (e)", "            delete e;", "    }"]
    for fn, off, args, kind in calls:
        body.append("    %s(self%s%s);" % (seen[fn], " + %d" % off if off else "", "".join(", %d" % x for x in args)))
    body.append("}")
    nosib = calls[-1][3] == "jsr"
    return ("-fno-optimize-sibling-calls " if nosib else ""), "\n".join(body) + "\n"


def gen_release(a, ins):
    if len(ins) < 20 or ins[6][1:3] != ("mov.l", "@r4,r1") or not ins[7][2].startswith("@("):
        return None
    slot = int(re.match(r"@\((\d+),r1\)", ins[7][2]).group(1))
    if ins[10][1] != "mov.w":
        return None
    cnt = val(ins[10][3])
    offs = []
    at = g = None
    for k in range(len(ins) - 3):
        ad, op, ops, c = ins[k]
        if op == "mov.w" and ops.endswith(",r1") and ins[k + 4][1:3] == ("add", "r1,r4"):
            offs.append(val(c))
        if op == "mov.l" and ops.endswith(",r0") and c and at is None:
            at = sym(c)
        if op == "mov.l" and ops.endswith(",r1") and c and ins[k + 2][2] == "@r0,r4":
            g = sym(c)
    m = [k for k in range(len(ins) - 2) if ins[k][1] == "mov.w" and ins[k][2].endswith(",r0")
         and ins[k + 1][1:3] == ("mov", "#0,r1") and ins[k + 2][1:3] == ("mov.l", "r1,@(r0,r8)")]
    if not offs or not at or not g or not m:
        return None
    z = val(ins[m[0]][3])
    body = ["int *at%s(void *, int) __asm__(\"%s\");" % (a, at), "void g%s(int) __asm__(\"%s\");" % (a, g),
            "void f%s(char *self) __asm__(\"FUN_%s\");" % (a, a), "void f%s(char *self)" % a, "{",
            "    ((void (*)(char *))*(void **)(*(char **)self + %d))(self);" % slot, "    int i;"]
    for k in offs:
        body += ["    for (i = 0; i < *(unsigned char *)(self + %d); i++)" % cnt,
                 "        g%s(*at%s(self + %d, i));" % (a, a, k)]
    body += ["    *(int *)(self + %d) = 0;" % z, "}"]
    return "-fno-omit-frame-pointer ", "\n".join(body) + "\n"


def check(path):
    import io
    import contextlib
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ok = clscheck.check(path, None, True)
    t = buf.getvalue()
    if not ok and "differs" not in t:
        return None
    return set(re.findall(r"differs: FUN_([0-9a-f]{8})", t))


def main():
    out = sys.argv[1]
    addrs = []
    for x in sys.argv[2:]:
        addrs += open(x).read().split() if os.path.exists(x) else [x]
    groups = {}
    for a in addrs:
        a = a.replace("FUN_", "")
        try:
            ins = parse(a)
        except OSError:
            continue
        r = gen_dtor(a, ins) or gen_release(a, ins)
        if r:
            groups.setdefault(r[0], {})[a] = r[1]
    tmp = out + ".try.cc"
    kept = {}
    for flags, fns in groups.items():
        good = dict(fns)
        for a in list(good):
            open(tmp, "w").write(HEAD % flags + good[a])
            if check(tmp) != set():
                del good[a]
        if good:
            kept[flags] = good
    os.remove(tmp) if os.path.exists(tmp) else None
    for n, (flags, good) in enumerate(sorted(kept.items())):
        name = out if n == 0 else out.replace(".cc", "_%d.cc" % n)
        open(name, "w").write(HEAD % flags + "\n".join(good[a] for a in sorted(good)))
        print(name, len(good), " ".join(sorted(good)))
    tried = sum(len(f) for f in groups.values())
    print("matched", sum(len(g) for g in kept.values()), "of", tried, "generated")


if __name__ == "__main__":
    main()
