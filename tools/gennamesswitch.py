"""Generate a name lookup that is a chain of id compares returning string labels: gennamesswitch.py <FUN address> <method> <out.cc> <class>."""
import re, sys
D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n"
addr, name, outpath, cname = sys.argv[1:5]
t = open(D + "FUN_%s.S" % addr).read()
ins = [re.sub(r"^0[0-9a-f]{7} ", "", l.split("! ", 1)[1]) for l in t.split("\n") if l.startswith("\t.short")]
r1 = None
cases = []
cur = None
for l in ins:
    m = re.match(r"mov\.(?:l|w) 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", l)
    if m:
        r1 = int(m.group(1), 16)
        continue
    m = re.match(r"add #(-?\d+),r1$", l)
    if m:
        r1 += int(m.group(1))
        continue
    m = re.match(r"mov\.l 0x[0-9a-f]+,r0 ! ([0-9a-f]+)$", l)
    if m:
        cur = m.group(1)
        if cases and cases[-1][1] is None:
            cases[-1] = (cases[-1][0], cur)
        continue
    if l.startswith("cmp/eq r1,r5"):
        cases.append((r1 & 0xffffffff, cur))
default = cur
strs = {}
for v, s in cases:
    strs[s] = "n%s" % s
strs[default] = "n%s" % default
out = ['extern const char %s[] __asm__("s_0%s");' % (strs[s], s) for s in sorted(strs)]
cls = 'class %s {\npublic:\n    const char *%s(int id) __asm__("FUN_%s");\n};\n\n' % (cname, name, addr)
body = HEAD + "\n".join(out) + "\n\n" + cls
body += "const char *%s::%s(int id)\n{\n    const char *name;\n" % (cname, name)
for i, (v, s) in enumerate(cases):
    body += "    %sif (id == 0x%x)\n        name = %s;\n" % ("else " if i else "", v, strs[s])
body += "    else\n        name = %s;\n    return name;\n}\n" % strs[default]
open(outpath, "w").write(body)
print(len(cases), default)
