"""Generate default constructors that only store constants and empty CHBString members (no calls): gendefctor.py <out.cc> <address file or comma list>; members come from the stores at r4+offset (empty string pool d_09a31390, small constants); keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    callee = None
    if len(ins) < 8 or len(ins) > 24:
        return None
    if ins[0] != "mov.l r14,@-r15" and not (ins[1] == "mov.l r14,@-r15"):
        return None
    regs = {}
    fields = {}
    call = None
    ins = list(ins)
    for i, l in enumerate(ins):
        if l == "jsr @r0" and i + 1 < len(ins):
            ins[i], ins[i + 1] = ins[i + 1], "CALL"
    for l in ins:
        if l == "CALL":
            if call is not None:
                return None
            call = callee
            continue
        if l in ("mov.l r14,@-r15", "sts.l pr,@-r15", "mov r15,r14", "mov r14,r15", "lds.l @r15+,pr", "mov.l @r15+,r14", "rts"):
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            if m.group(1) == "0":
                callee = m.group(2).zfill(8)
                continue
            if m.group(2).lstrip("0") != "9a31390":
                return None
            regs[m.group(1)] = "S"
            continue
        m = re.match(r"mov #(-?\d+),r(\d+)$", l)
        if m:
            regs[m.group(2)] = int(m.group(1))
            continue
        m = re.match(r"mov\.l r(\d+),@(?:r4|\((\d+),r4\))$", l)
        if m:
            v = regs.get(m.group(1))
            if v is None:
                return None
            off = int(m.group(2) or 0)
            if off in fields:
                return None
            fields[off] = v
            continue
        return None
    if not fields:
        return None
    return fields, call


def build(its):
    body = ""
    syms = []
    for a, (f, call) in its:
        syms.append("_ZN9S%sC1Ev=0x%s" % (a, a))
        offs = sorted(f)
        s = "struct S%s {\n" % a
        pos = 0
        init = []
        for o in offs:
            if o > pos:
                s += "    int m_pad%d[%d];\n" % (pos, (o - pos) // 4)
            if f[o] == "S":
                s += "    CHBString m_%d;\n" % o
            else:
                s += "    int m_%d;\n" % o
                init.append("m_%d(%d)" % (o, f[o]))
            pos = o + 4
        if call:
            s += "    void init() __asm__(\"FUN_%s\");\n" % call
        s += "    S%s();\n};\n\nS%s::S%s()%s\n{\n%s}\n\n" % (a, a, a, (" : " + ", ".join(init)) if init else "", "    init();\n" if call else "")
        body += s
    return HEAD + "/* asmtree-syms: %s */\n#include \"CHBString.h\"\n\n" % " ".join(syms) + body


items = []
for a in addrs:
    try:
        f = parse(a)
    except OSError:
        continue
    if f:
        items.append((a, f))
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
