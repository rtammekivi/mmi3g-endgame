"""Generate the get<Interface>Proxy(name) forwarders into hbGetProxy (FUN_0809323c): genproxyget.py <out.cc> <address file>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split()
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

typedef void *(*ProxyCreate)(const char *, const char *);

void *hbGetProxy(const char *interface, const char *name, ProxyCreate create, int major, int minor)
    __asm__("FUN_0809323c");

"""
items = []
for a in addrs:
    t = open(D + "FUN_%s.S" % a).read()
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    s = next((p for p in pool if p.startswith(("s_", "d_", "0x"))), None)
    if s and s.startswith("0x"):
        s = "d_0" + s[3:]
    cr = next((p for p in pool if p.startswith("FUN_") and p != "FUN_0809323c"), None)
    minor = next((int(m.group(1)) for m in (re.match(r"mov #(-?\d+),r1$", i) for i in ins) if m), None)
    major = next((int(m.group(1)) for m in (re.match(r"mov #(-?\d+),r7$", i) for i in ins) if m), None)
    if None in (s, cr, minor, major):
        continue
    b = 'extern const char s%s[] __asm__("%s");\nvoid *create%s(const char *, const char *) __asm__("%s");\n' % (a, s, a, cr)
    b += 'void *getProxy%s(const char *name) __asm__("FUN_%s");\n\nvoid *getProxy%s(const char *name)\n{\n    return hbGetProxy(s%s, name, create%s, %d, %d);\n}\n\n' % (a, a, a, a, a, major, minor)
    items.append((a, b))
open(out, "w").write(HEAD + "".join(b for _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(out, "w").write(HEAD + "".join(b for _, b in good))
print("matched", len(good), "of", len(addrs))
