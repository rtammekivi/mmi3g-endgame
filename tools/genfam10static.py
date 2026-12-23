"""Generate accessors of guarded static descriptor objects (`if (!guard) { stores...; guard = 1; } return obj;`): genlocalstatic.py <out.cc> <address file or comma list>; the stores are replayed in asm order from a symbolic register walk; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */\n\n"
SKIP = ("mov.l r14,@-r15", "sts.l pr,@-r15", "mov r15,r14", "mov r14,r15", "lds.l @r15+,pr", "mov.l @r15+,r14", "rts")


def sym(a):
    return ("s_%08x" if a < 0x09a2acd4 else "d_%08x") % a


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) < 20 or len(ins) > 50 or ins[0] != "mov.l r14,@-r15":
        return None
    regs = {}
    stmts = []
    uses = {}
    guard = None
    obj = None
    seq = []
    state = 0
    for l in ins:
        if l in SKIP:
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            regs[m.group(1)] = ("a", int(m.group(2), 16))
            if guard is None:
                guard = m.group(1)
                guard_reg = m.group(1)
            continue
        m = re.match(r"mov #(-?\d+),r(\d+)$", l)
        if m:
            regs[m.group(2)] = ("c", int(m.group(1)))
            continue
        m = re.match(r"mov\.l @r(\d+),r(\d+)$", l)
        if m:
            b = regs.get(m.group(1))
            if not b or b[0] != "a":
                return None
            if state == 0:
                regs[m.group(2)] = ("z",)
                state = 1
            else:
                regs[m.group(2)] = ("l", b[1])
            continue
        if l == "tst r%s,r%s" % (m.group(2), m.group(2)) if False else False:
            continue
        m = re.match(r"tst r(\d+),r(\d+)$", l)
        if m:
            continue
        m = re.match(r"bf\.s 0x[0-9a-f]+$", l)
        if m:
            continue
        m = re.match(r"mov\.l r(\d+),@(?:r(\d+)|\((\d+),r(\d+)\))$", l)
        if m:
            v = regs.get(m.group(1))
            base = m.group(2) or m.group(4)
            b = regs.get(base)
            if not v or not b or b[0] != "a":
                return None
            seq.append((v, b[1], int(m.group(3) or 0)))
            continue
        return None
    if not seq or guard is None:
        return None
    g = regs[guard][1]
    gs = [x for x in seq if x[1] == g and x[0] == ("c", 1) and x[2] == 0]
    if len(gs) != 1:
        return None
    body = seq
    offs = {}
    for v, b, o in body:
        if b == g:
            continue
        offs.setdefault(b, set()).add(o)
    cands = [b for b in offs if len(offs[b]) > 1 or max(offs[b]) > 0]
    if len(cands) != 1:
        return None
    objaddr = cands[0]
    m = re.search(r"mov\.l 0x[0-9a-f]+,r0 ! ([0-9a-f]+)$", ins[-5] if False else "\n".join(ins), re.M)
    rets = re.findall(r"mov\.l 0x[0-9a-f]+,r0 ! ([0-9a-f]+)", "\n".join(ins))
    if not rets or int(rets[-1], 16) != objaddr:
        return None
    return g, objaddr, body


def build(its):
    s = HEAD
    for a, (g, objaddr, body) in its:
        names = {}
        decl = ""
        decl += "extern int guard%s __asm__(\"%s\");\n" % (a, sym(g))
        decl += "extern int obj%s[] __asm__(\"%s\");\n" % (a, sym(objaddr))
        code = ""

        def val(v):
            if v[0] == "c":
                return str(v[1])
            if v[0] == "z":
                return "0"
            nonlocal decl
            if v[0] == "a":
                k = "str%s_%x" % (a, v[1])
                if k not in names:
                    names[k] = 1
                    decl += "extern const char %s[] __asm__(\"%s\");\n" % (k, sym(v[1]))
                return "(int)%s" % k
            k = "var%s_%x" % (a, v[1])
            if k not in names:
                names[k] = 1
                decl += "extern int %s __asm__(\"%s\");\n" % (k, sym(v[1]))
            return k

        for v, b, o in body:
            if b == g:
                code += "        guard%s = 1;\n" % a
                continue
            if b == objaddr:
                code += "        obj%s[%d] = %s;\n" % (a, o // 4, val(v))
            else:
                k = "var%s_%x" % (a, b)
                if k not in names:
                    names[k] = 1
                    decl += "extern int %s __asm__(\"%s\");\n" % (k, sym(b))
                code += "        %s = %s;\n" % (k, val(v))
        s += decl + "int *get%s() __asm__(\"FUN_%s\");\n\nint *get%s()\n{\n    if (!guard%s) {\n%s    }\n    return obj%s;\n}\n\n" % (a, a, a, a, code, a)
    return s


items = []
for a in addrs:
    try:
        r = parse(a)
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
good = items if os.environ.get("ALL") else [x for x in items if x[0] not in bad]
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items), "bad", sorted(bad)[:30])
