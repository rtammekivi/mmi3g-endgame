"""Generate `new T(address(), p)` factories (address() struct return, null-checked operator new, constructor taking the address by reference plus one int, CHBAddress destructor): genfactaddr.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: @SYMS@ */
class CHBAddress {
public:
    char m_[16];
    ~CHBAddress();
};
class HolderBase {
public:
    CHBAddress address() const __asm__("FUN_0809313c");
};

"""
items = []
syms = ["_ZN10CHBAddressD1Ev=0x0806b194"]
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if len(pool) != 4 or pool[0] != "FUN_0809313c" or pool[1] != "FUN_0807e738" or pool[3] != "FUN_0806b194" or not pool[2].startswith("FUN_"):
        continue
    ins = [l for l in t.split("\n") if l.startswith("\t.short")]
    size = None
    for l in ins:
        m = re.search(r"mov #(\d+),r4$", l)
        if m:
            size = int(m.group(1))
        m = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)$", l)
        if m:
            size = int(m.group(1), 16)
    if size is None:
        continue
    ctor = pool[2][4:]
    b = "class O%s {\npublic:\n    O%s(const CHBAddress &a, int p) __asm__(\"FUN_%s\");\n    void *operator new(unsigned) throw();\n    char m_[%d];\n};\n" % (a, a, ctor, size)
    b += "class F%s : public HolderBase {\npublic:\n    O%s *make(int p) __asm__(\"FUN_%s\");\n};\n" % (a, a, a)
    b += "O%s *F%s::make(int p)\n{\n    return new O%s(address(), p);\n}\n\n" % (a, a, a)
    syms.append("_ZN%dO%sC1ERK10CHBAddressi=0x%s _ZN%dO%snwEj=0x0807e738" % (len(a) + 1, a, ctor, len(a) + 1, a))
    items.append((a, b))
head = HEAD.replace("@SYMS@", " ".join(syms))
open(out, "w").write(head + "".join(b for _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
syms2 = ["_ZN10CHBAddressD1Ev=0x0806b194"] + [s for s in syms[1:] if any(("O%s" % a) in s for a, _ in good)]
open(out, "w").write(HEAD.replace("@SYMS@", " ".join(syms2)) + "".join(b for _, b in good))
print("matched", len(good), "of", len(items))
