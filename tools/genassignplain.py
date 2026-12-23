"""Generate `operator=` of plain structs (identity test, field copies, returns this) from the loads off the source pointer: genassignplain.py <out.cc> <address file or comma list>; no calls; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n"
TY = {"l": "int", "w": "short", "b": "char"}
SZ = {"l": 4, "w": 2, "b": 1}


def parse(a, ret):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) < 12 or len(ins) > 40 or any(l.startswith(("jsr", "jmp", "bsr", "mova")) for l in ins):
        return None
    if "cmp/eq r4,r5" not in ins and "cmp/eq r5,r4" not in ins:
        return None
    swap = "cmp/eq r5,r4" in ins
    regs = {"4": ("d", 0), "5": ("s", 0)}
    loads = {}
    for l in ins:
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m:
            if m.group(1) in regs:
                regs[m.group(2)] = regs[m.group(1)]
            continue
        m = re.match(r"add #(-?\d+),r(\d+)$", l)
        if m and m.group(2) in regs:
            b, o = regs[m.group(2)]
            regs[m.group(2)] = (b, o + int(m.group(1)))
            continue
        m = re.match(r"mov\.([lwb]) @r(\d+)\+,r(\d+)$", l)
        if m:
            b, o = regs.get(m.group(2), (None, 0))
            if b == "s":
                loads[o] = m.group(1)
            if m.group(2) in regs:
                regs[m.group(2)] = (b, o + SZ[m.group(1)])
            continue
        m = re.match(r"mov\.([lwb]) @(?:r(\d+)|\((\d+),r(\d+)\)),r(\d+)$", l)
        if m:
            base = m.group(2) or m.group(4)
            b, o = regs.get(base, (None, 0))
            if b == "s":
                loads[o + int(m.group(3) or 0)] = m.group(1)
            continue
    if not loads:
        return None
    return loads, swap


def build(its):
    body = ""
    for a, (loads, swap) in its:
        s = "struct S%s {\n" % a
        pos = 0
        stmts = ""
        for o in sorted(loads):
            w = loads[o]
            if o > pos:
                s += "    char m_pad%d[%d];\n" % (pos, o - pos)
            s += "    %s m_%d;\n" % (TY[w], o)
            stmts += "        m_%d = o.m_%d;\n" % (o, o)
            pos = o + SZ[w]
        cond = "this != &o" if swap else "&o != this"
        s += "    S%s &operator=(const S%s &o) __asm__(\"FUN_%s\");\n};\n\nS%s &S%s::operator=(const S%s &o)\n{\n    if (%s) {\n%s    }\n    return *this;\n}\n\n" % (a, a, a, a, a, a, cond, stmts)
        body += s
    return HEAD + body


items = []
for a in addrs:
    try:
        r = parse(a, None)
    except OSError:
        continue
    if r:
        items.append((a, r))
open(out, "w").write(build(items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items))
