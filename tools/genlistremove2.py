"""Generate CHBList<R>::remove(int, int) instances for power-of-two element sizes (`shld`): tools/genlistremove2.py <out.cc>. Run from the repo root inside nix develop; keeps only functions that match."""
import glob, re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    addr = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and addr not in GEN_ONLY:
        continue
    t = open(f).read()
    pool = re.findall(r"\.(?:u)?a?long (\w+)", t)[:3]
    if len(pool) != 3 or pool[0] != "0x0009030b" or pool[1] != "FUN_08084924" or not pool[2].startswith("FUN_"):
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) not in (54, 56):
        continue
    size = None
    for i, l in enumerate(ins):
        m = re.match(r"mov #(\d+),r1$", l)
        if m and any("shld r1," in x for x in ins[i + 1:i + 4]):
            size = 1 << int(m.group(1))
        elif m and any("mul.l r1," in x for x in ins[i + 1:i + 3]):
            size = int(m.group(1))
        m = re.match(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", l)
        if m and any("mul.l r1," in x for x in ins[i + 1:i + 3]):
            size = int(m.group(1), 16)
    if size is None:
        continue
    feat[addr] = (size, pool[2][4:])


def build(items, path):
    syms = []
    body = ""
    for a in items:
        size, op = feat[a]
        E = "R" + a
        syms.append("_ZN7CHBListI%d%sE6removeEii=0x%s" % (len(E), E, a))
        body += "struct %s {\n    %s &operator=(const %s &e) __asm__(\"FUN_%s\");\n    char m_d[%d];\n};\n\ntemplate void CHBList<%s>::remove(int first, int last);\n\n" % (E, E, E, op, size, E)
    open(path, "w").write(FLAGS + "/* asmtree-syms: %s */\n#include \"CHBList.h\"\n\n" % " ".join(syms) + body)


items = sorted(feat)
build(items, "out/rm2_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/rm2_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out and not bad:
    print(out[:1000]); sys.exit(1)
good = [a for a in items if a not in bad]
print("tried", len(items), "ok", len(good), "bad", sorted(bad))
build(good, sys.argv[1])
