"""Generate hb/hbListCopyInst.cc from the asm tree (out/build-hnav/MMI3GApplication/asm/seg0): every CHBList copy instance whose element type (size, operator=, constructor/destructor addresses) is read from the asm; keeps only functions that match. Run from the repo root inside nix develop: tools/genlistcopy.py <out.cc>"""
import glob, re, os, sys, io, contextlib, subprocess
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
GEN_SKIP = set(open(os.environ["GEN_SKIP"]).read().split()) if os.environ.get("GEN_SKIP") else set()
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */\n\nvoid hbAssertFailed(int line, const char *file) __asm__(\"FUN_08084cfc\");\n\n"
SKIP = set(open("out/lc_done.txt").read().split()) if os.path.exists("out/lc_done.txt") else set()

feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    t = open(f).read()
    if "mov #51,r4" not in t or "FUN_08084cfc" not in t:
        continue
    addr = os.path.basename(f)[4:12]
    if (GEN_ONLY is not None and addr not in GEN_ONLY) or addr in GEN_SKIP:
        continue
    if addr in SKIP:
        continue
    callees = [c for c in re.findall(r"\.(?:u)?a?long (FUN_[0-9a-f]+)", t) if c != "FUN_08084cfc"]
    strs = re.findall(r"\.(?:u)?a?long (s_[0-9a-f]+)", t)
    if not strs:
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    size = None
    for i, l in enumerate(ins):
        m = re.match(r"mov #(-?\d+),r1$", l)
        if m and i + 1 < len(ins):
            nxt = " ".join(ins[i + 1:i + 3])
            if "shld r1," in nxt:
                size = 1 << int(m.group(1)); break
            if "mul.l r1," in nxt:
                size = int(m.group(1)); break
        m = re.match(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", l)
        if m and i + 1 < len(ins) and "mul.l r1," in " ".join(ins[i + 1:i + 3]):
            size = int(m.group(1), 16); break
    if size is None:
        shifts = [l for l in ins if re.match(r"shll[28]? r1$|shll16 r1$", l)]
        if shifts and any(re.match(r"mov r9,r1$|mov r\d+,r1$", x) for x in ins):
            size = {"shll r1": 2, "shll2 r1": 4, "shll8 r1": 256}.get(shifts[0]) if len(shifts) == 1 else None
    memn = None
    for l in ins:
        m = re.match(r"mov #(\d+),r6$", l)
        if m:
            memn = int(m.group(1))
    feat[addr] = dict(size=size, callees=callees, s=strs[0], memn=memn, n=len(ins))

VARIANTS = []
def variant(name, kind, cty=None):
    VARIANTS.append((name, kind, cty))
variant("op", "op")
variant("opv", "opv")
for ty in ("char", "short", "int", "long long", "double", "float", "unsigned char", "unsigned short"):
    variant(ty, "scalar", ty)
for n in (2, 3):
    variant("s%d" % n, "pod", n)
variant("mem", "mem")


def emit(addr, ft, v):
    name, kind, cty = v
    s = ft["s"]
    L = []
    if kind in ("op", "opv"):
        if ft["size"] is None or len(ft["callees"]) != 1 or ft["callees"][0] < "FUN_08060000" and False:
            return None
        c = ft["callees"][0]
        if c in ("FUN_08049910", "FUN_0804d180"):
            return None
        L.append("struct E%s {" % addr)
        if kind == "op":
            L.append('    E%s &operator=(const E%s &e) __asm__("%s");' % (addr, addr, c))
        else:
            L.append('    void operator=(const E%s &e) __asm__("%s");' % (addr, c))
        L.append("    char m_d[%d];" % ft["size"])
        L.append("};")
        T = "E" + addr
    elif kind == "scalar":
        if ft["callees"]:
            return None
        T = cty
    elif kind == "pod":
        if ft["callees"] not in (["FUN_0804d180"],):
            return None
        L.append("struct E%s { int m[%d]; };" % (addr, cty + 1))
        T = "E" + addr
    elif kind == "mem":
        if ft["callees"] != ["FUN_08049910"] or not ft["memn"]:
            return None
        L.append("struct E%s { int m[%d]; };" % (addr, ft["memn"] // 4))
        T = "E" + addr
    L.append('void copy%s(%s *dst, const %s *src, int n) __asm__("FUN_%s");' % (addr, T, T, addr))
    L.append("void copy%s(%s *dst, const %s *src, int n)" % (addr, T, T))
    L += ["{", "    if ((dst == 0 || src == 0 || n < 0) != 0) {", "        hbAssertFailed(51, file_%s);" % s[2:],
          "        return;", "    }", "    while (n-- > 0)", "        dst[n] = src[n];", "}", ""]
    return "\n".join(L)


def build(items, path):
    syms = sorted({feat[a]["s"] for a, _ in items})
    body = HEAD + "".join('extern const char file_%s[] __asm__("%s");\n' % (s[2:], s) for s in syms) + "\n"
    body += "\n".join(t for _, t in items)
    open(path, "w").write(body)


remaining = dict(feat)
matched = {}
for v in VARIANTS:
    items = []
    for a, ft in remaining.items():
        t = emit(a, ft, v)
        if t:
            items.append((a, t))
    if not items:
        continue
    build(items, "out/lc_try.cc")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/lc_try.cc", None, True)
    out = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
    if "error" in out and not bad:
        print(v[0], "compile error", out[:300])
        continue
    good = [(a, t) for a, t in items if a not in bad]
    print(v[0], len(items), "tried", len(good), "ok")
    for a, t in good:
        matched[a] = (v, t)
        del remaining[a]
open("out/lc_matched.txt", "w").write("\n".join("%s %s" % (a, matched[a][0][0]) for a in sorted(matched)))
print("matched", len(matched), "remaining", len(remaining))
print("remaining", " ".join(sorted(remaining)))
build([(a, matched[a][1]) for a in sorted(matched)], sys.argv[1])
