import re, sys
src = open(sys.argv[1]).read()
addr = sys.argv[2]
i = src.index("int *get%s()\n{" % addr)
head_end = src.rindex("extern", 0, i)
j = src.index("\n}\n", i)
decl_start = src.rfind("\n\n", 0, src.index("extern int guard%s " % addr)) + 2
decls = src[decl_start:i]
prefix = src.split("\n\n")[0]
block = src[i:j]
lines = block.split("\n")
k0 = [n for n, l in enumerate(lines) if l.strip().startswith("if (!guard")][0]
body = lines[k0 + 1: -2]
g = [l for l in body if "guard%s = 1" % addr in l][0]
rest = [l for l in body if l is not g]
out = [prefix + "\n\n" + decls.split("int *get")[0]]
for pos in range(len(rest) + 1):
    b = rest[:pos] + [g] + rest[pos:]
    out.append("//---\nint *get%s()\n{\n    if (!guard%s) {\n%s\n    }\n    return obj%s;\n}\n" % (addr, addr, "\n".join(b), addr))
head = out[0] + 'int *get%s() __asm__("FUN_%s");\n' % (addr, addr)
open(sys.argv[3], "w").write(head + "".join(out[1:]))
