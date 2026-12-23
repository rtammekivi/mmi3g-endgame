"""Generate CInterfaceVersion getters: genifver.py <out.cc> <addr list file or comma list>. The class name comes from the
vtable slot (out/classes.txt from classdb.py), else C<addr>."""
import re, sys, os
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
names = {}
cur = None
for l in open("out/classes.txt"):
    if l.startswith("vtable"):
        p = l.split()
        cur = p[2] if len(p) > 3 and p[2][0] == "C" else None
    elif cur and l.startswith("  slots"):
        for w in l.split()[3:]:
            names.setdefault(w, cur)
HEAD = open("src/MMI3GApplication/media/CMediaInterfaceVersion.cc").read().split("class CMlDeviceInfo")[0]
cls = {}
body = ""
for a in addrs:
    t = open(D + "FUN_%s.S" % a).read()
    ins = re.findall(r"! [0-9a-f]+ (.*)", t)
    v = {}
    for i in ins:
        m = re.match(r"mov #(-?\d+),(r[56])$", i)
        if m:
            v[m.group(2)] = int(m.group(1))
    n = names.get(a)
    if n is None:
        n = "C%s" % a
    cls.setdefault(n, []).append((a, v.get("r5", 0), v.get("r6", 0)))
import io, contextlib


def render(cls):
    body = ""
    for n, fs in cls.items():
        body += "class %s {\npublic:\n" % n
        for a, x, y in fs:
            body += '    CInterfaceVersion getInterfaceVersion%s() __asm__("FUN_%s");\n' % (a, a)
        body += "};\n\n"
    for n, fs in cls.items():
        for a, x, y in fs:
            body += "CInterfaceVersion %s::getInterfaceVersion%s()\n{\n    return CInterfaceVersion(%d, %d);\n}\n\n" % (n, a, x, y)
    return HEAD + body.rstrip() + "\n"


open(out, "w").write(render(cls))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
cls = {n: [f for f in fs if f[0] not in bad] for n, fs in cls.items()}
cls = {n: fs for n, fs in cls.items() if fs}
open(out, "w").write(render(cls))
print("matched", sum(len(v) for v in cls.values()), "of", len(addrs))
