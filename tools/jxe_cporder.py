"""Each class's constant pool in the order the romizer keeps. Source-built classes get the order the firmware's
romizer gave them, derived from the class itself (rom_slots); library classes take the order of the same entries in a
reference jar (the image unpacked by jxe2jar). LSD_NAT_FIRST puts NameAndType entries before the member references, as
in the firmware's class files, in the order the code first uses them; for library classes with the image, they follow
its name-and-signature blocks. Equal constants become one entry.
usage: jxe_cporder.py in.jar ref.jar out.jar [image.jxe|out/lsd/ref/lsd.nas]"""
import sys, os, struct, zipfile

TAGS = {1: None, 3: 4, 4: 4, 5: 8, 6: 8, 7: 2, 8: 2, 9: 4, 10: 4, 11: 4, 12: 4}
REFS = {7: "H", 8: "H", 9: "HH", 10: "HH", 11: "HH", 12: "HH"}


def read_pool(d, p):
    n = struct.unpack_from(">H", d, p)[0]; p += 2
    pool = [None] * n; i = 1
    while i < n:
        t = d[p]
        if t == 1:
            ln = struct.unpack_from(">H", d, p + 1)[0]
            pool[i] = (1, d[p + 3:p + 3 + ln]); p += 3 + ln
        else:
            sz = TAGS[t]; pool[i] = (t, d[p + 1:p + 1 + sz]); p += 1 + sz
            if t in (5, 6):
                i += 1
        i += 1
    return pool, p


def key(pool, i, depth=0):
    t, b = pool[i]
    if t in REFS:
        vals = struct.unpack(">" + REFS[t], b)
        return (t,) + tuple(key(pool, v, depth + 1) for v in vals)
    return (t, b)


OPS1 = {0x12}
OPS2 = {0x13, 0x14, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xbb, 0xbd, 0xc0, 0xc1}
LEN = {}
for o in range(256):
    LEN[o] = 1
for o in (0x10, 0x12, 0x15, 0x16, 0x17, 0x18, 0x19, 0x36, 0x37, 0x38, 0x39, 0x3a, 0xa9, 0xbc):
    LEN[o] = 2
for o in list(range(0x99, 0xa9)) + [0x11, 0x13, 0x14, 0x84, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xbb, 0xbd, 0xc0, 0xc1, 0xc6, 0xc7]:
    LEN[o] = 3
for o in (0xb9, 0xc8, 0xc9):
    LEN[o] = 5
LEN[0xc5] = 4


ASTORE = {0x3a, 0x4b, 0x4c, 0x4d, 0x4e}
ALOAD = {0x19, 0x2a, 0x2b, 0x2c, 0x2d}
POOL_OPS = OPS1 | OPS2 | {0xb9, 0xc5}


def steps(code):
    """(position, opcode, operand): the pool index of a pool instruction, the target of goto_w, else None; a wide
    instruction counts as the one it widens"""
    i = 0
    while i < len(code):
        o = code[i]
        if o == 0xaa:
            j = (i + 4) & ~3
            lo, hi = struct.unpack_from(">ii", code, j + 4)
            yield i, o, None
            i = j + 12 + 4 * (hi - lo + 1); continue
        if o == 0xab:
            j = (i + 4) & ~3
            yield i, o, None
            i = j + 8 + 8 * struct.unpack_from(">i", code, j + 4)[0]; continue
        if o == 0xc4:
            yield i, code[i + 1], None
            i += 6 if code[i + 1] == 0x84 else 4; continue
        if o in OPS1:
            yield i, o, code[i + 1]
        elif o in POOL_OPS:
            yield i, o, struct.unpack_from(">H", code, i + 1)[0]
        elif o == 0xc8:
            yield i, o, i + struct.unpack_from(">i", code, i + 1)[0]
        else:
            yield i, o, None
        i += LEN[o]


def pool_ops(code):
    return [(o, v) for _, o, v in steps(code) if o in POOL_OPS]


def walk(code):
    """pool_ops in the order of the code before its finally subroutines were expanded: a subroutine stood after the
    rethrow of its catch-all handler, and the copies after the method are left out"""
    ins = list(steps(code))
    at = {x[0]: n for n, x in enumerate(ins)}
    def copy(n):
        t = at.get(ins[n][2]) if ins[n][1] == 0xc8 else None
        if t is not None and n < t < len(ins) - 1 and ins[t][1] == 0x01 and ins[t + 1][1] in ASTORE:
            return t
    starts = sorted({copy(n) for n in range(len(ins))} - {None})
    end = dict(zip(starts, starts[1:] + [len(ins)]))
    order = []
    for n in range(starts[0] if starts else len(ins)):
        order.append(n)
        if n >= 2 and ins[n][1] == 0xbf and ins[n - 1][1] in ALOAD and copy(n - 2) is not None:
            order += range(copy(n - 2), end[copy(n - 2)])
    return [(ins[n][1], ins[n][2]) for n in order if ins[n][1] in POOL_OPS]


def codes(d, pool, p):
    p += 6; ni = struct.unpack_from(">H", d, p)[0]; p += 2 + 2 * ni
    for kind in range(2):
        n = struct.unpack_from(">H", d, p)[0]; p += 2
        for _ in range(n):
            p += 6; na = struct.unpack_from(">H", d, p)[0]; p += 2
            for _ in range(na):
                nidx, ln = struct.unpack_from(">HI", d, p)
                if kind == 1 and pool[nidx][1] == b"Code":
                    yield d[p + 14:p + 14 + struct.unpack_from(">I", d, p + 10)[0]]
                p += 6 + ln


def remap_code(code, m):
    c = bytearray(code); i = 0
    while i < len(c):
        o = c[i]
        if o == 0xaa:
            j = (i + 4) & ~3
            lo, hi = struct.unpack_from(">ii", c, j + 4); i = j + 12 + 4 * (hi - lo + 1); continue
        if o == 0xab:
            j = (i + 4) & ~3
            n = struct.unpack_from(">i", c, j + 4)[0]; i = j + 8 + 8 * n; continue
        if o == 0xc4:
            i += 6 if c[i + 1] == 0x84 else 4; continue
        if o in OPS1:
            nv = m.get((o, c[i + 1]), m[c[i + 1]])
            assert nv < 256
            c[i + 1] = nv
        elif o in OPS2 or o in (0xb9, 0xc5):
            v = struct.unpack_from(">H", c, i + 1)[0]
            struct.pack_into(">H", c, i + 1, m.get((o, v), m[v]))
        i += LEN[o]
    return bytes(c)


def remap_attrs(d, p, pool, m, out):
    n = struct.unpack_from(">H", d, p)[0]; p += 2; out += struct.pack(">H", n)
    for _ in range(n):
        ni, ln = struct.unpack_from(">HI", d, p); body = d[p + 6:p + 6 + ln]; p += 6 + ln
        name = pool[ni][1].decode()
        if name == "Code":
            ms, ml, cl = struct.unpack_from(">HHI", body, 0)
            code = remap_code(body[8:8 + cl], m); q = 8 + cl
            ne = struct.unpack_from(">H", body, q)[0]; q += 2
            nb = bytearray(struct.pack(">HHI", ms, ml, cl) + code + struct.pack(">H", ne))
            for _ in range(ne):
                a, b, h, t = struct.unpack_from(">HHHH", body, q); q += 8
                nb += struct.pack(">HHHH", a, b, h, m[t] if t else 0)
            sub = bytearray(); remap_attrs(body, q, pool, m, sub); nb += sub
            body = bytes(nb)
        elif name in ("ConstantValue", "SourceFile", "Signature"):
            body = struct.pack(">H", m[struct.unpack(">H", body)[0]])
        elif name == "Exceptions":
            k = struct.unpack_from(">H", body)[0]
            body = struct.pack(">H", k) + b"".join(struct.pack(">H", m[x]) for x in struct.unpack_from(">%dH" % k, body, 2))
        elif name == "InnerClasses":
            k = struct.unpack_from(">H", body)[0]; nb = struct.pack(">H", k)
            for j in range(k):
                a, b, c2, f = struct.unpack_from(">HHHH", body, 2 + 8 * j)
                nb += struct.pack(">HHHH", m[a] if a else 0, m[b] if b else 0, m[c2] if c2 else 0, f)
            body = nb
        elif name == "EnclosingMethod":
            a, b = struct.unpack(">HH", body); body = struct.pack(">HH", m[a], m[b] if b else 0)
        elif name not in ("Synthetic", "Deprecated"):
            raise ValueError("attribute " + name)
        out += struct.pack(">HI", m[ni], len(body)) + body
    return p


NAS = {}


OBJECT_FINAL = {b"wait", b"notify", b"notifyAll", b"getClass"}


def members(d, pool, p):
    """ConstantValue indexes of the fields in order, the methods as (flags, name, descriptor, code, catch types,
    declared exceptions)"""
    p += 6; ni = struct.unpack_from(">H", d, p)[0]; p += 2 + 2 * ni
    consts, methods = [], []
    for kind in range(2):
        n = struct.unpack_from(">H", d, p)[0]; p += 2
        for _ in range(n):
            f, a, b = struct.unpack_from(">HHH", d, p); p += 6
            na = struct.unpack_from(">H", d, p)[0]; p += 2
            code, catches, throws = None, [], []
            for _ in range(na):
                nidx, ln = struct.unpack_from(">HI", d, p); body = d[p + 6:p + 6 + ln]; p += 6 + ln
                attr = pool[nidx][1]
                if kind == 0 and attr == b"ConstantValue":
                    consts.append(struct.unpack(">H", body)[0])
                elif kind == 1 and attr == b"Code":
                    cl = struct.unpack_from(">I", body, 4)[0]
                    code = body[8:8 + cl]
                    ne = struct.unpack_from(">H", body, 8 + cl)[0]
                    catches = [struct.unpack_from(">H", body, 16 + cl + 8 * e)[0] for e in range(ne)]
                elif kind == 1 and attr == b"Exceptions":
                    throws = list(struct.unpack_from(">%dH" % struct.unpack_from(">H", body)[0], body, 2))
            if kind == 1:
                methods.append((f, pool[a][1], pool[b][1], code, catches, throws))
    return consts, methods


def rom_slots(d, pool, p):
    """the romizer's constant pool as (group, key) in order, and the group an instruction's operand is in. Groups:
    0 ldc constants, 1 classes and static members read or called, 2 instance fields read and virtual calls,
    3 special calls and static fields written, 4 instance fields written, classes instantiated and interface calls,
    5 long and double constants. An entry gets its slot in every group it belongs to where the walk first meets it:
    the class, its superclass and its interfaces where code refers to them, the field string constants no code
    loads, the field long and double constants code loads, then per method the code, the caught and the declared
    exception classes; a member's class comes ahead of the member. A virtual call of a final method of Object or of
    the class itself is in group 3."""
    acc, this, sup, ni = struct.unpack_from(">HHHH", d, p)
    consts, methods = members(d, pool, p)
    final = {(n, s) for f, n, s, _, _, _ in methods if f & 0x10}
    own = key(pool, this)
    def group(o, k):
        if o in (0x12, 0x13):
            return 0
        if o == 0x14:
            return 5
        if o == 0xb6:
            name = k[2][1][1]
            late = (k[1][1][1] == b"java/lang/Object" and name in OBJECT_FINAL) or (k[1] == own and (name, k[2][2][1]) in final)
            return 3 if late else 2
        return {0xb2: 1, 0xb8: 1, 0xb4: 2, 0xb7: 3, 0xb3: 3, 0xb5: 4, 0xb9: 4, 0xbb: 4}.get(o, 1)
    groups, used = {}, set()
    for _, _, _, code, catches, _ in methods:
        for o, i in pool_ops(code or b""):
            k = key(pool, i)
            groups.setdefault(k, set()).add(group(o, k))
            used.add(k[1] if k[0] in (9, 10, 11) else k)
        used.update(key(pool, c) for c in catches if c)
    out, seen = [[] for _ in range(6)], set()
    def add(g, k):
        if (g, k) not in seen:
            seen.add((g, k)); out[g].append((g, k))
    def cls(k):
        add(1, k)
        if 4 in groups.get(k, ()):
            add(4, k)
    for c in (this, sup) + struct.unpack_from(">%dH" % ni, d, p + 8):
        if c and key(pool, c) in used:
            cls(key(pool, c))
    for i in consts:
        k = key(pool, i)
        if pool[i][0] == 8 and k not in groups:
            add(1, k)
        elif pool[i][0] in (5, 6) and k in groups:
            add(5, k)
    for _, _, _, code, catches, throws in methods:
        for o, i in walk(code or b""):
            k = key(pool, i)
            if k[0] == 7:
                cls(k)
            else:
                if k[0] in (9, 10, 11):
                    cls(k[1])
                for g in sorted(groups[k]):
                    add(g, k)
        for c in catches + throws:
            if c and key(pool, c) in used:
                cls(key(pool, c))
    return [x for g in out for x in g], group


def reorder(d, ref=None, name=None):
    pool, p = read_pool(d, 8)
    rank, twins, split, same = {}, {}, {}, {}
    if ref is None:
        slots, group = rom_slots(d, pool, p)
        first = {}
        for i in range(1, len(pool)):
            if pool[i] is not None and pool[i][0] not in (1, 12):
                same[i] = first.setdefault(key(pool, i), i)
        place, head, placed = {}, [], set()
        for g, k in slots:
            if first[k] in placed:
                place[(g, k)] = len(pool); pool.append(pool[first[k]])
            else:
                place[(g, k)] = first[k]
            head.append(place[(g, k)]); placed.add(place[(g, k)])
        nas = []
        for code in codes(d, pool, p):
            for o, i in pool_ops(code):
                k = key(pool, i)
                split[(o, i)] = place[(group(o, k), k)]
            for o, i in walk(code):
                if pool[i][0] in (9, 10, 11):
                    a, b = struct.unpack(">HH", pool[struct.unpack(">HH", pool[i][1])[1]][1])
                    nas.append((pool[a][1].decode("utf-8", "replace"), pool[b][1].decode("utf-8", "replace")))
    else:
        nas = NAS.get(name)
        rpool, rp = read_pool(ref, 8)
        for i in range(1, len(rpool)):
            if rpool[i] is not None:
                rank.setdefault(key(rpool, i), i)
        used = {}
        for code in codes(ref, rpool, rp):
            for o, i in pool_ops(code):
                used.setdefault((o, key(rpool, i)), i)
        for code in codes(d, pool, p):
            for o, i in pool_ops(code):
                r = used.get((o, key(pool, i)))
                if r is not None and r != rank.get(key(pool, i)) and (o, i) not in split:
                    if r not in twins:
                        twins[r] = len(pool)
                        pool.append(pool[i])
                    split[(o, i)] = twins[r]
    if ref is None:
        tail = [i for i in range(1, len(pool)) if pool[i] is not None and same.get(i, i) == i and i not in placed]
        order = head + tail
    else:
        trank = {v: r for r, v in twins.items()}
        seen = {}
        for i in range(1, len(pool)):
            if pool[i] is not None and pool[i][0] in (3, 4, 5, 6):
                same[i] = seen.setdefault(pool[i], i)
        idx = [i for i in range(1, len(pool)) if pool[i] is not None and same.get(i, i) == i]
        order = sorted(idx, key=lambda i: trank.get(i, rank.get(key(pool, i), 10 ** 6 + i)))
    if nas:
        nrank = {}
        for r_, (a, b) in enumerate(nas):
            nrank.setdefault((a, b), r_)
        def ns(i):
            a, b = struct.unpack(">HH", pool[i][1])
            return (pool[a][1].decode("utf-8", "replace"), pool[b][1].decode("utf-8", "replace"))
        slots = [n for n, i in enumerate(order) if pool[i][0] == 12]
        nats = sorted((order[n] for n in slots), key=lambda i: nrank.get(ns(i), 10 ** 6))
        for n, i in zip(slots, nats):
            order[n] = i
    if os.environ.get("LSD_NAT_FIRST"):
        nat = [i for i in order if pool[i][0] == 12]
        rest = [i for i in order if pool[i][0] != 12]
        first = next((n for n, i in enumerate(rest) if pool[i][0] in (9, 10, 11)), len(rest))
        order = rest[:first] + nat + rest[first:]
    m = {0: 0}; k = 1
    for i in order:
        m[i] = k; k += 2 if pool[i][0] in (5, 6) else 1
    for i, j in same.items():
        m[i] = m[j]
    for oi, v in split.items():
        m[oi] = m[v]
    return write(d, p, pool, order, m, k)


def write(d, p, pool, order, m, k):
    out = bytearray(d[:8]) + struct.pack(">H", k)
    for i in order:
        t, b = pool[i]
        if t == 1:
            out += bytes([1]) + struct.pack(">H", len(b)) + b
        elif t in REFS:
            vals = struct.unpack(">" + REFS[t], b)
            out += bytes([t]) + struct.pack(">" + REFS[t], *[m[v] for v in vals])
        else:
            out += bytes([t]) + b
    acc, this, sup, ni = struct.unpack_from(">HHHH", d, p); p += 8
    out += struct.pack(">HHHH", acc, m[this], m[sup] if sup else 0, ni)
    out += b"".join(struct.pack(">H", m[x]) for x in struct.unpack_from(">%dH" % ni, d, p)); p += 2 * ni
    for _ in range(2):
        n = struct.unpack_from(">H", d, p)[0]; p += 2; out += struct.pack(">H", n)
        for _ in range(n):
            f, a, b = struct.unpack_from(">HHH", d, p); p += 6
            out += struct.pack(">HHH", f, m[a], m[b])
            p = remap_attrs(d, p, pool, m, out)
    p = remap_attrs(d, p, pool, m, out)
    return bytes(out)


def nas_order(jxe):
    """per class, the (name, signature) pairs of the image's name-and-signature blocks in address order"""
    from lsd import rom_classes
    with zipfile.ZipFile(jxe) as z:
        r = z.read("rom.classes")
    utf = lambda t: r[t + 2:t + 2 + struct.unpack_from("<H", r, t)[0]].decode("utf-8", "replace")
    out = {}
    for k, (o, sz) in rom_classes(r).items():
        romcp = struct.unpack_from("<I", r, o + 56)[0]
        nas = {}
        for i in range(1, romcp):
            p = o + 104 + 8 * i
            w0, w1 = struct.unpack_from("<Ii", r, p)
            t = p + 4 + w1
            if w0 < romcp and w1 > 0 and o + 104 + 8 * romcp <= t < o + sz:
                try:
                    nas[t] = (utf(t + struct.unpack_from("<i", r, t)[0]), utf(t + 4 + struct.unpack_from("<i", r, t + 4)[0]))
                except (struct.error, IndexError):
                    continue
        out[k] = [nas[t] for t in sorted(nas)]
    return out


if __name__ == "__main__":
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import lsd
    if len(sys.argv) > 4:
        NAS.update(nas_order(sys.argv[4]) if sys.argv[4].endswith(".jxe") else lsd.ref_nas())
    with zipfile.ZipFile(sys.argv[1]) as zi, zipfile.ZipFile(sys.argv[2]) as zr, zipfile.ZipFile(sys.argv[3], "w", zipfile.ZIP_DEFLATED) as zo:
        names = set(lsd.entries())
        for info in zi.infolist():
            d = zi.read(info.filename)
            if info.filename.endswith(".class") and info.filename in names:
                name = info.filename[:-6]
                d = reorder(d, zr.read(info.filename) if lsd.library(name) else None, name)
            zo.writestr(info, d)
