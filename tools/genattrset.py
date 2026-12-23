"""Generate the attribute setters that mark a flag on a second member after a successful set (setter FUN_xxxx, flag test
FUN_0809b520, flag set FUN_0809b566): genattrset.py <out.cc> <address file>. Source variants (body shape, parameter type)
are tried in turn for the functions left over; keeps only functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split()
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        + os.environ.get("EXTRA_FLAGS", "") + " -fno-rerun-cse-after-loop */\n"
        "int flagTest(char *a, int k) __asm__(\"FUN_0809b520\");\n"
        "void flagSet(char *a, int k) __asm__(\"FUN_0809b566\");\n\n")
HINT = {None: [("int", "int"), ("unsigned char", "unsigned char"), ("short", "short"), ("unsigned short", "unsigned short"),
               ("char", "char")],
        "extu.b r5,r5": [("unsigned char", "int")], "extu.w r5,r5": [("unsigned short", "int")],
        "exts.w r5,r5": [("short", "int")], "exts.b r5,r5": [("char", "int")]}


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    txt = " ; ".join(ins)
    pool = re.findall(r"\.u?a?long (\S+)", t)
    funs = [p for p in pool if p.startswith("FUN_")]
    if len(funs) != 3 or funs[1:] != ["FUN_0809b520", "FUN_0809b566"] or funs[0].startswith("FUN_08c"):
        return None
    ext = ins[1] if ins[1] in HINT else None
    offs = re.findall(r"mov\.w 0x[0-9a-f]+,r(?:1|8|9) ! ([0-9a-f]+)", txt)
    ks = re.findall(r"mov #(-?\d+),r5", txt)
    if len(offs) != 2 or len(ks) != 2:
        return None
    return dict(a=a, setter=funs[0], o1=int(offs[0], 16), o2=int(offs[1], 16), k1=int(ks[0]), k2=int(ks[1]), ext=ext)


BODY = {
    "A": "    int r = S(self + @o1, v);\n    if (!flagTest(self + @o2, @k1) && r)\n        flagSet(self + @o2, @k2);\n    return r;\n",
    "B": "    int ok = 0;\n    if (S(self + @o1, v)) {\n        if (!flagTest(self + @o2, @k1))\n            flagSet(self + @o2, @k2);\n        ok = 1;\n    }\n    return ok;\n",
    "C": "    int ok = 0;\n    if (S(self + @o1, v)) {\n        ok = 1;\n        if (!flagTest(self + @o2, @k1))\n            flagSet(self + @o2, @k2);\n    }\n    return ok;\n",
    "D": "    int ok = 0;\n    if (S(self + @o1, v)) {\n        if (!flagTest(self + @o2, @k1)) {\n            flagSet(self + @o2, @k2);\n            ok = 1;\n        }\n    }\n    return ok;\n",
}


def emit(ft, variant, st, pt):
    a = ft["a"]
    L = 'int attrSet%s(char *a, %s v) __asm__("%s");\n' % (a, st, ft["setter"])
    L += 'int f%s(char *self, %s v) __asm__("FUN_%s");\n\n' % (a, pt, a)
    body = BODY[variant].replace("S(", "attrSet%s(" % a)
    for k in ("o1", "o2", "k1", "k2"):
        body = body.replace("@" + k, str(ft[k]))
    return L + "int f%s(char *self, %s v)\n{\n%s}\n" % (a, pt, body)


feats = [f for f in (parse(a) for a in addrs) if f]
print("parsed", len(feats), "of", len(addrs))
matched = []
remaining = feats
for variant in ("A", "D", "C", "B"):
    for hint in (None, "extu.b r5,r5", "extu.w r5,r5", "exts.w r5,r5", "exts.b r5,r5"):
        for st, pt in HINT[hint]:
            cand = [f for f in remaining if f["ext"] == hint]
            if not cand:
                continue
            open("out/attr_try.cc", "w").write(HEAD + "\n".join(emit(f, variant, st, pt) for f in cand))
            buf = io.StringIO()
            with contextlib.redirect_stdout(buf):
                clscheck.check("out/attr_try.cc", None, True)
            res = buf.getvalue()
            bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
            if "rror" in res and not bad:
                print(variant, st, pt, res[:400])
                continue
            good = [f for f in cand if f["a"] not in bad]
            print(variant, hint, st, pt, "tried", len(cand), "ok", len(good))
            matched += [(f, variant, st, pt) for f in good]
            gs = {f["a"] for f in good}
            remaining = [f for f in remaining if f["a"] not in gs]
open(out, "w").write(HEAD + "\n".join(emit(f, v, st, pt) for f, v, st, pt in matched))
open(out + ".bad", "w").write("\n".join(f["a"] for f in remaining))
print("matched", len(matched), "remaining", len(remaining))
