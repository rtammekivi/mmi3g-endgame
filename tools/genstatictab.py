"""Generate the lazily filled 8-word tables `T *get() { if (flag == 0) { pa = A; pb = B; t.v0..v3 = n; t.p = A; t.q = B; t.v4 = n; t.z = 0; flag = 1; } return &t; }`: genstatictab.py <out.cc> <lo-hi,...>; takes the functions left in the asm tree, reads the stores from the firmware in whatever order they are scheduled and keeps functions that match."""
import glob, io, contextlib, os, re, struct, sys
sys.path.insert(0, "tools")
import clscheck
from classdb import fw, off

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n\nstruct Tab {\n    int v0, v1, v2, v3, v4, z;\n    const char *p;\n    const char *q;\n};\n"
ranges = [tuple(int(x, 16) for x in r.split("-")) for r in sys.argv[2].split(",")]
PROLOGUE = ((0xffff, 0x2fe6), (0xffff, 0x4f22), (0xf000, 0xd000), (0xf00f, 0x6002), (0xf00f, 0x2008), (0xff00, 0x8f00),
            (0xffff, 0x6ef3))


def cand(a):
    o = off(a)
    if any(struct.unpack_from("<H", fw, o + 2 * i)[0] & m != v for i, (m, v) in enumerate(PROLOGUE)):
        return None
    reg, stores, flag, tab = {}, [], None, None
    for k in range(2, 48):
        w, nxt = struct.unpack_from("<2H", fw, o + 2 * k)
        n, m, op = (w >> 8) & 15, (w >> 4) & 15, w >> 12
        if op == 0xd:
            v = struct.unpack_from("<I", fw, off(((a + 2 * k) & ~3) + 4 + (w & 0xff) * 4))[0]
            if n == 0 and nxt == 0x6fe3:
                tab = v
                break
            reg[n] = v
        elif op == 9:
            reg[n] = struct.unpack_from("<h", fw, off(a + 2 * k + 4 + (w & 0xff) * 2))[0]
        elif op == 0xe:
            reg[n] = (w & 0xff) - (w & 0x80) * 2
        elif op == 7 and isinstance(reg.get(n), int):
            reg[n] += (w & 0xff) - (w & 0x80) * 2
        elif op == 6 and w & 15 == 2 and isinstance(reg.get(m), int):
            if flag is None:
                flag, reg[n] = reg[m], 0
            else:
                reg[n] = "d_%08x" % reg[m]
        elif (op == 2 and w & 15 == 8) or w & 0xff00 == 0x8f00 or w == 0x6ef3:
            pass
        elif op == 2 and w & 15 == 2 and isinstance(reg.get(n), int) and m in reg:
            stores.append((reg[n], reg[m]))
        elif op == 1 and isinstance(reg.get(n), int) and m in reg:
            stores.append((reg[n] + 4 * (w & 15), reg[m]))
        else:
            return None
    s = dict(stores)
    if tab is None or len(s) != len(stores) or s.get(flag) != 1 or any(tab + 4 * i not in s for i in range(8)):
        return None
    if any(not isinstance(s[tab + 4 * i], int) for i in range(6)):
        return None
    ptrs = sorted(x for x in s if x != flag and not tab <= x < tab + 32)
    if len(s) != 9 + len(ptrs) or any(not isinstance(s[x], int) for x in ptrs):
        return None
    return [s[tab + 4 * i] for i in range(6)], flag, tab, [(x, s[x]) for x in ptrs], [s[tab + 24], s[tab + 28]]


items = []
for f in sorted(glob.glob(d + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if not any(lo <= int(a, 16) < hi for lo, hi in ranges):
        continue
    c = cand(int(a, 16))
    if c:
        items.append((a, c))
print(len(items), "candidates")


def render(its):
    body = HEAD
    for a, (nums, flag, tab, ptrs, pq) in its:
        body += '\nextern int flag%s __asm__("d_%08x");\nextern Tab tab%s __asm__("d_%08x");\n' % (a, flag, a, tab)
        names, assign = {}, ""
        for k, (var, val) in enumerate(ptrs):
            names["d_%08x" % var] = "ptr%s%s" % ("AB"[k], a)
            names[val] = "str%s%s" % ("AB"[k], a)
            assign += "        ptr%s%s = str%s%s;\n" % ("AB"[k], a, "AB"[k], a)
        for k, v in enumerate(pq):
            if v not in names:
                names[v] = ("ptr%s%s" if isinstance(v, str) else "str%s%s") % ("PQ"[k], a)
        for v, n in sorted(names.items(), key=lambda t: t[1]):
            if isinstance(v, str):
                body += 'extern const char *%s __asm__("%s");\n' % (n, v)
            else:
                body += 'extern const char %s[] __asm__("d_%08x");\n' % (n, v)
        body += "\nTab *get%s() __asm__(\"FUN_%s\");\n\nTab *get%s()\n{\n    if (flag%s == 0) {\n" % (a, a, a, a) + assign
        for k in range(4):
            body += "        tab%s.v%d = %d;\n" % (a, k, nums[k])
        body += "        tab%s.p = %s;\n        tab%s.q = %s;\n" % (a, names[pq[0]], a, names[pq[1]])
        body += "        tab%s.v4 = %d;\n        tab%s.z = %d;\n        flag%s = 1;\n    }\n    return &tab%s;\n}\n" % (a, nums[4], a, nums[5], a, a)
    return body


os.makedirs("out/t", exist_ok=True)
open("out/t/st_all.cc", "w").write(render(items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/t/st_all.cc", None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(sys.argv[1], "w").write(render(good))
print("matched", len(good), "of", len(items), sorted(bad)[:10])
