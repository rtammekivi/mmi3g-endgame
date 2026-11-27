"""Per-class compare of two J9 ROM images with the bytes jar2jxe never writes masked (byte 16 of each ROM method
header, header word 25, the padding after the constant pool shape table); pointers to strings compare by content.
usage: jxe_romcmp.py rebuilt.jxe [original.jxe] [-v]"""
import collections
import os
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lsd import JXE, rom_classes

HMI = ("de/audi", "com/harmanbecker", "org/dsi")


def method_offsets(r, o):
    p = o + 32 + struct.unpack_from("<i", r, o + 32)[0]
    out = []
    for _ in range(struct.unpack_from("<I", r, o + 28)[0]):
        out.append(p - o)
        mod = struct.unpack_from("<I", r, p + 8)[0]
        q = p + 20 + struct.unpack_from("<H", r, p + 14)[0] * 4
        if mod & 0x02000000:
            q += 4
        if mod & 0x00020000:
            ce, te = struct.unpack_from("<HH", r, q)
            q += 4 + 16 * ce + 4 * te
        p = q
    return out


def utf(r, t):
    if 0 <= t < len(r) - 2:
        n = struct.unpack_from("<H", r, t)[0]
        return r[t:t + 2 + n]
    return None


def diff(ra, oa, sa, rb, ob, sb):
    if sa != sb:
        return ["size %d/%d" % (sa, sb)]
    mask = {100}
    try:
        mask |= {m + 16 for m in method_offsets(rb, ob)}
    except struct.error:
        pass
    shape = 72 + struct.unpack_from("<i", rb, ob + 72)[0]
    if 0 < shape < sb:
        mask |= set(range(shape + (struct.unpack_from("<I", rb, ob + 52)[0] + 1) // 2, sb))
    bad = []
    for i in range(0, sa, 4):
        if i in mask:
            continue
        x, y = bytearray(ra[oa + i:oa + i + 4]), bytearray(rb[ob + i:ob + i + 4])
        for m in range(i + 1, i + 4):
            if m in mask:
                x[m - i] = y[m - i] = 0
        if x == y:
            continue
        wa, wb = struct.unpack("<i", x)[0], struct.unpack("<i", y)[0]
        if not 0 <= i + wa < sa and not 0 <= i + wb < sb:
            s1, s2 = utf(ra, oa + i + wa), utf(rb, ob + i + wb)
            if s1 is not None and s1 == s2:
                continue
        bad.append(i)
    return bad


def main():
    args = [a for a in sys.argv[1:] if a != "-v"]
    with zipfile.ZipFile(args[1] if len(args) > 1 else JXE) as z:
        a = z.read("rom.classes")
    with zipfile.ZipFile(args[0]) as z:
        b = z.read("rom.classes")
    ca, cb = rom_classes(a), rom_classes(b)
    st = collections.Counter()
    for k in sorted(ca):
        g = "hmi" if k.startswith(HMI) else "lib"
        if k not in cb:
            r = "missing"
        else:
            d = diff(a, ca[k][0], ca[k][1], b, cb[k][0], cb[k][1])
            r = "equal" if not d else "size" if isinstance(d[0], str) else "differ"
        st[(g, r)] += 1
        if "-v" in sys.argv and r != "equal":
            print(r, k)
    for g in ("lib", "hmi"):
        n = sum(v for (h, _), v in st.items() if h == g)
        print("%s: %d of %d equal, %d differ, %d differ in size, %d missing" % (
            g, st[(g, "equal")], n, st[(g, "differ")], st[(g, "size")], st[(g, "missing")]))


if __name__ == "__main__":
    main()
