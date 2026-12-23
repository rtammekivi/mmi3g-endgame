"""Generate constructors of CHBProxy-style classes that go on after the base call: D(a, b) : Base(a, b, kind, info(),
x, y), then the vptr, vptr stores of members with an inline constructor and constructor calls of other members:
genproxyctor2.py <out.cc> <address file or comma list>; keeps functions that match (with and without a member that
has an inline empty constructor)."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
SAVE = re.compile(r"(mov\.l r(8|9|1[0-4]),@-r15|sts\.l pr,@-r15|mov r15,r14|mov r14,r15|lds\.l @r15\+,pr|mov\.l @r15\+,r(8|9|1[0-4])|rts|nop|add #-?12,r15)$")


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if not ins or ins[0] != "mov.l r8,@-r15" or len(ins) > 90:
        return None
    seq = list(ins)
    i = 0
    while i < len(seq) - 1:
        if seq[i].startswith("jsr @r"):
            seq[i], seq[i + 1] = seq[i + 1], seq[i]
            i += 1
        i += 1
    regs, stack, calls, vptrs, members = {}, {}, [], {}, {}
    this = None
    for l in seq:
        if SAVE.match(l):
            continue
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m:
            if m.group(1) == "4" and this is None and "4" not in regs:
                this = m.group(2)
                regs[this] = ("t", 0)
            else:
                regs[m.group(2)] = regs.get(m.group(1), ("a", m.group(1)))
            continue
        m = re.match(r"mov\.([lw]) 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            regs[m.group(2)] = ("p" if m.group(1) == "l" else "c", int(m.group(3), 16))
            continue
        m = re.match(r"mov #(-?\d+),r(\d+)$", l)
        if m:
            regs[m.group(2)] = ("c", int(m.group(1)))
            continue
        m = re.match(r"add #(-?\d+),r(\d+)$", l)
        if m and regs.get(m.group(2), ("",))[0] in ("t", "c"):
            k, v = regs[m.group(2)]
            regs[m.group(2)] = (k, v + int(m.group(1)))
            continue
        m = re.match(r"add r(\d+),r(\d+)$", l)
        if m:
            x, y = regs.get(m.group(1)), regs.get(m.group(2))
            if x and y and {x[0], y[0]} == {"t", "c"}:
                regs[m.group(2)] = ("t", x[1] + y[1])
                continue
            return None
        m = re.match(r"mov\.l r(\d+),@(?:\((\d+),)?r15\)?$", l)
        if m:
            stack[int(m.group(2) or 0)] = regs.get(m.group(1), ("r", m.group(1)))
            continue
        m = re.match(r"mov\.l r(\d+),@(?:\((\d+|r0),)?r(\d+)\)?$", l)
        if m:
            b, v = regs.get(m.group(3)), regs.get(m.group(1))
            d = m.group(2) or "0"
            if d == "r0":
                d = regs.get("0", (None,))
                d = d[1] if d[0] == "c" else None
            if not b or b[0] != "t" or not v or v[0] != "p" or d is None:
                return None
            vptrs[b[1] + int(d)] = v[1]
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            c = regs.get(m.group(1))
            if not c or c[0] != "p":
                return None
            if len(calls) == 0:
                calls.append(c[1])
            elif len(calls) == 1:
                calls.append(c[1])
                kind = regs.get("7")
                if not kind or kind[0] != "c" or regs.get("4", ("t", 0)) != ("t", 0):
                    return None
                base = (kind[1], stack.get(4), stack.get(8))
            else:
                r4 = regs.get("4")
                if not r4 or r4[0] != "t" or r4[1] < 100:
                    return None
                members[r4[1]] = c[1]
            for r in "01234567":
                regs.pop(r, None)
            regs["0"] = ("r", "0")
            continue
        return None
    if len(calls) != 2 or 0 not in vptrs or set(vptrs) & set(members):
        return None
    kind, x, y = base
    if not x or not y or x[0] not in "ct" or y[0] not in "ct" or any(o < 100 for o in vptrs if o):
        return None
    return calls[0], calls[1], kind, x, y, vptrs, members


def expr(v):
    return str(v[1]) if v[0] == "c" else ("(int)this + %d" % v[1] if v[1] else "(int)this")


def build(its):
    syms, types, s = [], {}, ""
    for a, (info, base, kind, x, y, vptrs, members), variant in its:
        syms.append("_ZN9B%sC2EiiiPiii=0x%08x _ZN9D%sC1Eii=0x%s _ZTV9D%s=0x%08x" % (a, base, a, a, a, vptrs[0] - 8))
        body, pos = "", 100
        for o in sorted(set(vptrs) | set(members)):
            if o == 0:
                continue
            if o < pos:
                return None
            if o > pos:
                body += "    char m_%d[%d];\n" % (pos, o - pos)
            if o in vptrs:
                n = "V%08x" % vptrs[o]
                types[n] = "struct %s {\n    %s() {}\n    virtual ~%s();\n};\n" % (n, n, n)
                syms.append("_ZTV9%s=0x%08x" % (n, vptrs[o] - 8))
            else:
                n = "T%08x" % members[o]
                types[n] = "struct %s {\n    %s();\n    int m_0;\n};\n" % (n, n)
                syms.append("_ZN9%sC1Ev=0x%08x" % (n, members[o]))
            body += "    %s m_%d;\n" % (n, o)
            pos = o + 4
        s += 'int *info%s() __asm__("FUN_%08x");\n' % (a, info)
        s += "class B%s {\npublic:\n    B%s(int a, int b, int kind, int *i, int x, int y);\n    virtual ~B%s();\n    char m_[96];\n};\n" % (a, a, a)
        s += "class D%s : public B%s {\npublic:\n    D%s(int a, int b);\n    virtual void f();\n%s%s};\n" % (a, a, a, body, "    E m_e;\n" if variant else "")
        s += "D%s::D%s(int a, int b) : B%s(a, b, %d, info%s(), %s, %s)\n{\n}\n\n" % (a, a, a, kind, a, expr(x), expr(y))
    return (HEAD + "/* asmtree-syms: %s */\nstruct E {\n    E() {}\n};\n\n" % " ".join(sorted(set(syms)))
            + "\n".join(types[n] for n in sorted(types)) + "\n" + s)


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


items = []
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if r and build([(a, r, 0)]):
        items.append((a, r))
good, left = [], items
for variant in (0, 1):
    its = [(a, r, variant) for a, r in left]
    if not its:
        break
    bad = badset(its)
    good += [x for x in its if x[0] not in bad]
    left = [(a, r) for a, r in left if a in bad]
good.sort()
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items), "parsed,", len(addrs), "addresses; differs", sorted(a for a, _ in left)[:40])
