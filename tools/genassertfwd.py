"""Generate the delegating wrappers that test a member pointer and assert (FUN_08084cfc) when it is null:
genassertfwd.py <out.cc> <address file>. Shapes: void f(self) -> g(p) / p->slot(); int f(self, a[, b]) -> g(p, self, a[, b])
with `return 0` after the assert. Keeps only functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split()
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        + os.environ.get("EXTRA_FLAGS", "") + " -fno-rerun-cse-after-loop */\n"
        "void hbAssertFailed(int line, const char *file) __asm__(\"FUN_08084cfc\");\n\n")


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    pool = [x for x in re.findall(r"\.u?a?long (\S+)", t)]
    if len(ins) < 17 or ins[0] != "mov.l r14,@-r15":
        return None
    txt = " ; ".join(ins)
    m = re.search(r"mov\.l @\((\d+),r4\),r4 ; (?:mov r15,r14 ; )?tst r4,r4", txt)
    if not m:
        return None
    off = int(m.group(1))
    ml = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", txt)
    if ml:
        line = int(ml.group(1), 16)
    else:
        ml = re.search(r"mov #(\d+),r4", txt)
        if not ml:
            return None
        line = int(ml.group(1))
    fpool = next((p for p in pool if not p.startswith("FUN_") and not p.startswith("0x000")), None)
    if fpool is None:
        return None
    if fpool.startswith("0x"):
        fpool = "d_0" + fpool[3:]
    funs = [p for p in pool if p.startswith("FUN_") and p != "FUN_08084cfc"]
    nulljsr = "jsr @r1 ; nop ; mov #0,r0" in txt
    vc = re.search(r"mov\.l @r4,r1 ; add #(\d+),r1 ; mov\.l @\((\d+),r1\),r1 ; jsr @r1", txt)
    if vc and not funs:
        return dict(kind="v", off=off, line=line, file=fpool, base=int(vc.group(1)), slot=int(vc.group(2)))
    if len(funs) != 1:
        return None
    g = funs[0]
    shifts = re.findall(r"mov r([567]),r([67])", txt)
    nargs = 0
    if "mov r5,r6" in txt or "mov r5,r2" in txt:
        nargs = 1
    if "mov r6,r7" in txt:
        nargs = 2
    if nargs == 0:
        if len(ins) > 20:
            return None
        return dict(kind="a", off=off, line=line, file=fpool, g=g)
    if not nulljsr:
        return None
    return dict(kind="b", off=off, line=line, file=fpool, g=g, n=nargs)


def emit(a, ft):
    L = 'extern const char f%s[] __asm__("%s");\n' % (a, ft["file"])
    k = ft["kind"]
    if k == "a":
        L += 'void g%s(char *p) __asm__("%s");\nvoid fwd%s(char *self) __asm__("FUN_%s");\n\n' % (a, ft["g"], a, a)
        L += "void fwd%s(char *self)\n{\n    char *p = *(char **)(self + %d);\n    if (p == 0)\n        hbAssertFailed(%d, f%s);\n    else\n        g%s(p);\n}\n" % (a, ft["off"], ft["line"], a, a)
    elif k == "v":
        L += 'typedef void (*VFn)(char *p);\nvoid fwd%s(char *self) __asm__("FUN_%s");\n\n' % (a, a)
        L += "void fwd%s(char *self)\n{\n    char *p = *(char **)(self + %d);\n    if (p == 0)\n        hbAssertFailed(%d, f%s);\n    else\n        (*(VFn *)(*(char **)p + %d + %d))(p);\n}\n" % (a, ft["off"], ft["line"], a, ft["base"], ft["slot"])
    else:
        n = ft["n"]
        ps = "".join(", int a%d" % i for i in range(n))
        ar = "".join(", a%d" % i for i in range(n))
        L += 'int g%s(char *p, char *self%s) __asm__("%s");\nint fwd%s(char *self%s) __asm__("FUN_%s");\n\n' % (a, ps, ft["g"], a, ps, a)
        L += "int fwd%s(char *self%s)\n{\n    char *p = *(char **)(self + %d);\n    if (p == 0) {\n        hbAssertFailed(%d, f%s);\n        return 0;\n    }\n    return g%s(p, self%s);\n}\n" % (a, ps, ft["off"], ft["line"], a, a, ar)
    return L


items = []
for a in addrs:
    try:
        ft = parse(a)
    except OSError:
        continue
    if ft:
        items.append((a, emit(a, ft)))
open(out, "w").write(HEAD + "\n".join(b for _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
open(out + ".all.cc", "w").write(HEAD + "\n".join(b for _, b in items))
good = [x for x in items if x[0] not in bad]
open(out, "w").write(HEAD + "\n".join(b for _, b in good))
open(out + ".bad", "w").write("\n".join(sorted(bad)))
print("parsed", len(items), "matched", len(good), "of", len(addrs))
