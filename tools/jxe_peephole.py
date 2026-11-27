"""The vendor romizer's bytecode peephole, applied to class files before romizing:
x store n; x load n -> dup; x store n (dup2 for long/double), a repeated load -> dup (each of a run) unless it becomes aload0getfield, a repeated getstatic f -> dup, a repeated aload_0; getfield f -> dup per repeat,
a repeated int, long or string constant -> dup; ldc_w for a constant whose slot is 256 or more when the loaded constants are counted from 1 in pool order, a string taking two (its Utf8 first); no nop; max stack raised to what
the new code needs.
usage: jxe_peephole.py in.jar out.jar"""
import sys, struct, zipfile

sys.path.insert(0, __import__("os").path.dirname(__import__("os").path.abspath(__file__)))
from jxe_cporder import read_pool, codes, pool_ops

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
BR16 = set(range(0x99, 0xa9)) | {0xc6, 0xc7}
BR32 = {0xc8, 0xc9}


def decode(code):
    ins = []; i = 0
    while i < len(code):
        o = code[i]
        if o in (0xaa, 0xab):
            j = (i + 4) & ~3
            d = struct.unpack_from(">i", code, j)[0]
            if o == 0xaa:
                lo, hi = struct.unpack_from(">ii", code, j + 4)
                ts = list(struct.unpack_from(">%di" % (hi - lo + 1), code, j + 12))
                ins.append([i, o, ("table", lo, hi, d + i, [t + i for t in ts])]); i = j + 12 + 4 * (hi - lo + 1)
            else:
                n = struct.unpack_from(">i", code, j + 4)[0]
                pairs = [struct.unpack_from(">ii", code, j + 8 + 8 * k) for k in range(n)]
                ins.append([i, o, ("lookup", d + i, [(k, t + i) for k, t in pairs])]); i = j + 8 + 8 * n
            continue
        if o == 0xc4:
            n = 6 if code[i + 1] == 0x84 else 4
            ins.append([i, o, code[i + 1:i + n]]); i += n; continue
        n = LEN[o]
        if o in BR16:
            ins.append([i, o, ("br", i + struct.unpack_from(">h", code, i + 1)[0])])
        elif o in BR32:
            ins.append([i, o, ("br", i + struct.unpack_from(">i", code, i + 1)[0])])
        else:
            ins.append([i, o, code[i + 1:i + n]])
        i += n
    return ins


def var(ins):
    """(type, kind, slot) of a plain local load/store, else None"""
    o, a = ins[1], ins[2]
    if 0x1a <= o <= 0x2d:
        return ("ilfda"[(o - 0x1a) // 4], "load", (o - 0x1a) % 4)
    if 0x3b <= o <= 0x4e:
        return ("ilfda"[(o - 0x3b) // 4], "store", (o - 0x3b) % 4)
    if 0x15 <= o <= 0x19:
        return ("ilfda"[o - 0x15], "load", a[0])
    if 0x36 <= o <= 0x3a:
        return ("ilfda"[o - 0x36], "store", a[0])
    if o == 0xc4 and len(a) == 3 and a[0] != 0x84:
        op = a[0]
        if 0x15 <= op <= 0x19:
            return ("ilfda"[op - 0x15], "load", struct.unpack(">H", a[1:3])[0])
        if 0x36 <= op <= 0x3a:
            return ("ilfda"[op - 0x36], "store", struct.unpack(">H", a[1:3])[0])
    return None


def index(ins):
    return ins[2][0] if ins[1] == 0x12 else struct.unpack(">H", bytes(ins[2][:2]))[0]


def const(ins, fp=()):
    o = ins[1]
    if 0x02 <= o <= 0x08 or o in (0x10, 0x11) or (o in (0x12, 0x13) and index(ins) not in fp):
        return (o, bytes(ins[2]))
    return None


def const2(ins, fp=()):
    o = ins[1]
    return (o, bytes(ins[2])) if o in (0x09, 0x0a) or (o == 0x14 and index(ins) not in fp) else None


DUP, DUP2 = [None, 0x59, b""], [None, 0x5c, b""]


def ldc(x, wide):
    i = index(x)
    w = wide(i) if wide else None
    if w is None:
        w = i >= 256
    return [x[0], 0x13, struct.pack(">H", i)] if w or i >= 256 else [x[0], 0x12, bytes([i])]


def field_dups(ins, targets, fields):
    """aload_0; getfield f twice in a row -> once and dup: the repeated aload0getfield"""
    out = [list(x) for x in ins]
    k = 0
    while k + 3 < len(out):
        a, b, c, d = out[k:k + 4]
        if (a[1] == 0x2a and b[1] == 0xb4 and c[1] == 0x2a and d[1] == 0xb4 and bytes(b[2]) == bytes(d[2])
                and struct.unpack(">H", bytes(b[2]))[0] in fields and c[0] not in targets and d[0] not in targets):
            dup = (DUP2 if fields[struct.unpack(">H", bytes(b[2]))[0]] else DUP)[1:]
            out[k + 2:k + 4] = [[c[0]] + dup]
            k += 3
            while (k + 1 < len(out) and out[k][1] == 0x2a and out[k + 1][1] == 0xb4 and bytes(out[k + 1][2]) == bytes(b[2])
                   and out[k][0] not in targets and out[k + 1][0] not in targets):
                out[k:k + 2] = [[out[k][0]] + dup]
                k += 1
            continue
        k += 1
    return out


def peephole(ins, targets, fp=(), wide=None, fields=()):
    if fields:
        ins = field_dups(ins, targets, fields)
    ins = [ldc(x, wide) if x[1] in (0x12, 0x13) else x for x in ins]
    orig = [list(x) for x in ins]
    out = [list(x) for x in ins]
    for i in range(1, len(ins)):
        if orig[i][0] in targets:
            continue
        a, b = orig[i - 1], orig[i]
        va, vb = var(a), var(b)
        same_prev = out[i - 1][1:] == a[1:]
        fused = b[1] == 0x2a and i + 1 < len(ins) and orig[i + 1][1] == 0xb4
        if va and vb and va[0] == vb[0] and va[2] == vb[2] and vb[1] == "load" and not (fused and va[1] == "load"):
            d = DUP2 if va[0] in "ld" else DUP
            if va[1] == "load":
                out[i] = [b[0]] + d[1:]
            elif same_prev:
                out[i - 1], out[i] = [a[0]] + d[1:], [b[0]] + a[1:]
        elif a[1] == b[1] == 0xb2 and bytes(a[2]) == bytes(b[2]):
            out[i] = [b[0]] + (DUP2 if fields.get(struct.unpack(">H", bytes(b[2]))[0]) else DUP)[1:]
        elif (const(a, fp) and const(a, fp) == const(b, fp)) or (const2(a, fp) and const2(a, fp) == const2(b, fp)):
            out[i] = [b[0]] + (DUP2 if const2(a, fp) else DUP)[1:]
    return out


def size(o, a, pos):
    if o in (0xaa, 0xab):
        pad = (4 - (pos + 1) % 4) % 4
        return 1 + pad + (12 + 4 * len(a[4]) if o == 0xaa else 8 + 8 * len(a[2]))
    if isinstance(a, tuple) and a[0] == "br":
        return 5 if o in BR32 else 3
    return 1 + len(a)


def encode(ins):
    pos = {}
    while True:
        p = 0; new = {}
        for x in ins:
            new[x[0]] = p; p += size(x[1], x[2], p)
        new["end"] = p
        if new == pos:
            break
        pos = new
    offs = sorted(k for k in pos if k != "end")
    at = lambda old: pos[old] if old in pos else pos[next((k for k in offs if k > old), "end")]
    out = bytearray()
    for x in ins:
        o, a = x[1], x[2]; here = len(out)
        if o in (0xaa, 0xab):
            out.append(o); out += b"\0" * ((4 - (here + 1) % 4) % 4)
            if o == 0xaa:
                _, lo, hi, d, ts = a
                out += struct.pack(">iii", at(d) - here, lo, hi) + b"".join(struct.pack(">i", at(t) - here) for t in ts)
            else:
                _, d, pairs = a
                out += struct.pack(">ii", at(d) - here, len(pairs)) + b"".join(struct.pack(">ii", k, at(t) - here) for k, t in pairs)
        elif isinstance(a, tuple):
            out.append(o); out += struct.pack(">i" if o in BR32 else ">h", at(a[1]) - here)
        else:
            out.append(o); out += a
    return bytes(out), at




def jsr_copies(ins, exc, cl):
    """each jsr -> goto_w to a copy of its subroutine after the method, last call first: aconst_null before the
    return address store, ret -> goto_w back after the call"""
    sites = [n for n, x in enumerate(ins) if x[1] in (0xa8, 0xc9)]
    if not sites:
        return ins, exc
    at = {x[0]: n for n, x in enumerate(ins)}
    subs = {}
    for n in sites:
        t = ins[n][2][1]
        if t not in subs:
            k = at[t]
            slot = var(ins[k])[2]
            r = next(j for j in range(k, len(ins)) if ins[j][1] == 0xa9 and ins[j][2][0] == slot)
            subs[t] = (k, r)
    drop = {j for k, r in subs.values() for j in range(k, r + 1)}
    out = [list(x) for j, x in enumerate(ins) if j not in drop]
    sub_exc = {t: [e for e in exc if ins[k][0] <= e[0] and e[1] <= ins[r][0]] for t, (k, r) in subs.items()}
    inner = {e for v in sub_exc.values() for e in v}
    base = cl + 1
    span = cl + 2
    copies = []
    for c, n in enumerate(reversed(sites)):
        t = ins[n][2][1]; k, r = subs[t]
        key = lambda old: base + c * span + (old - t)
        back = ins[n + 1][0] if n + 1 < len(ins) else cl
        out[next(j for j, x in enumerate(out) if x[0] == ins[n][0])] = [ins[n][0], 0xc8, ("br", key(t) - 0.5)]
        out.append([key(t) - 0.5, 0x01, b""])
        for x in ins[k:r + 1]:
            a = x[2]
            if x[1] == 0xa9:
                out.append([key(x[0]), 0xc8, ("br", back)])
            elif isinstance(a, tuple) and a[0] == "br":
                out.append([key(x[0]), x[1], ("br", key(a[1]))])
            else:
                out.append([key(x[0]), x[1], a])
        copies.append([(key(s), key(e), key(h), ty) for s, e, h, ty in sub_exc[t]])
    grouped = [v[i] for i in range(max(map(len, copies))) for v in copies if i < len(v)]
    outer = []
    for e in exc:
        outer.append(e)
        if e in inner:
            continue
        spans = []
        for c, n in enumerate(reversed(sites)):
            t = ins[n][2][1]; k, r = subs[t]
            lo, hi = ins[k][0], ins[r + 1][0] if r + 1 < len(ins) else cl
            if e[0] < hi and lo < e[1]:
                f = base + c * span + (max(e[0], lo) - t) - (0.5 if e[0] <= lo else 0)
                spans.append([f, base + c * span + (min(e[1], hi) - t), e[0] <= lo and hi <= e[1]])
        merged = []
        for sp in spans:
            if merged and merged[-1][2] and sp[2]:
                merged[-1][1] = sp[1]
            else:
                merged.append(sp)
        outer += [(f, t, e[2], e[3]) for f, t, _ in merged]
    exc = outer
    at_first = next((k for k, e in enumerate(exc) if e in inner), len(exc))
    new_exc = [e for e in exc[:at_first] if e not in inner] + grouped + [e for e in exc[at_first:] if e not in inner]
    return out, new_exc


def zero_ands(ins):
    targets = {x[2][1] for x in ins if isinstance(x[2], tuple) and x[2][0] == "br"}
    out = [list(x) for x in ins]
    for i in range(1, len(ins)):
        if ins[i][1] == 0x7e and ins[i - 1][1] == 0x03 and ins[i][0] not in targets:
            out[i - 1], out[i] = [ins[i - 1][0], 0x57, b""], [ins[i][0], 0x03, b""]
    return out


def code_tables(d):
    """(name, descriptor) -> (instruction offsets, exception table with class names) of each method"""
    pool, p = read_pool(d, 8)
    p += 6; ni = struct.unpack_from(">H", d, p)[0]; p += 2 + 2 * ni
    res = {}
    for kind in range(2):
        n = struct.unpack_from(">H", d, p)[0]; p += 2
        for _ in range(n):
            _, name, desc = struct.unpack_from(">HHH", d, p); p += 6
            na = struct.unpack_from(">H", d, p)[0]; p += 2
            for _ in range(na):
                nidx, ln = struct.unpack_from(">HI", d, p); body = d[p + 6:p + 6 + ln]; p += 6 + ln
                if kind == 1 and pool[nidx][1] == b"Code":
                    cl = struct.unpack_from(">I", body, 4)[0]
                    q = 8 + cl
                    ne = struct.unpack_from(">H", body, q)[0]; q += 2
                    exc = [struct.unpack_from(">HHHH", body, q + 8 * k) for k in range(ne)]
                    cls = lambda t: pool[struct.unpack(">H", pool[t][1])[0]][1] if t else None
                    res[pool[name][1], pool[desc][1]] = ([x[0] for x in decode(body[8:8 + cl])] + [cl], [(s, e, h, cls(t)) for s, e, h, t in exc])
    return res


def jsr_class(d, tables=None, found=None):
    """tables: code_tables of the class as the romizer expanded it; its exception tables replace the ones built here"""
    pool, p = read_pool(d, 8)
    classes = {pool[struct.unpack(">H", c[1])[0]][1]: i for i, c in enumerate(pool) if c and c[0] == 7}
    p += 6; ni = struct.unpack_from(">H", d, p)[0]; p += 2 + 2 * ni
    out = bytearray(d[:p])
    for kind in range(2):
        n = struct.unpack_from(">H", d, p)[0]; out += d[p:p + 2]; p += 2
        for _ in range(n):
            member = (pool[struct.unpack_from(">H", d, p + 2)[0]][1], pool[struct.unpack_from(">H", d, p + 4)[0]][1])
            out += d[p:p + 6]; p += 6
            na = struct.unpack_from(">H", d, p)[0]; out += d[p:p + 2]; p += 2
            for _ in range(na):
                nidx, ln = struct.unpack_from(">HI", d, p); body = d[p + 6:p + 6 + ln]; p += 6 + ln
                if kind == 1 and pool[nidx][1] == b"Code":
                    ms, ml, cl = struct.unpack_from(">HHI", body, 0)
                    q = 8 + cl
                    ne = struct.unpack_from(">H", body, q)[0]; q += 2
                    exc = [struct.unpack_from(">HHHH", body, q + 8 * k) for k in range(ne)]; q += 8 * ne
                    ins = decode(body[8:8 + cl])
                    zeroed = zero_ands(ins)
                    ins, new_exc = jsr_copies(zeroed, exc, cl)
                    if new_exc is not exc or zeroed != [list(x) for x in decode(body[8:8 + cl])]:
                        nc, at = encode(ins)
                        rows = [(at(s), at(e), at(h), t) for s, e, h, t in new_exc]
                        if new_exc is not exc:
                            if found is not None:
                                found.append(member)
                            if tables is not None:
                                theirs, texc = tables[member]
                                ours = [x[0] for x in decode(nc)] + [len(nc)]
                                assert len(ours) == len(theirs), member
                                pc = dict(zip(theirs, ours))
                                rows = [(pc[s], pc[e], pc[h], classes[t] if t else 0) for s, e, h, t in texc]
                        body = (struct.pack(">HHI", ms, ml, len(nc)) + nc + struct.pack(">H", len(rows))
                                + b"".join(struct.pack(">HHHH", *r) for r in rows) + body[q:])
                out += struct.pack(">HI", nidx, len(body)) + body
    out += d[p:]
    return bytes(out)


DELTA = {}
for o, v in ((0x00, 0), (0x09, 2), (0x0a, 2), (0x0e, 2), (0x0f, 2), (0x14, 2), (0x16, 2), (0x18, 2), (0x2f, 0), (0x31, 0),
             (0x37, -2), (0x39, -2), (0x50, -4), (0x52, -4), (0x57, -1), (0x58, -2), (0x59, 1), (0x5a, 1), (0x5b, 1),
             (0x5c, 2), (0x5d, 2), (0x5e, 2), (0x5f, 0), (0x84, 0), (0x85, 1), (0x86, 0), (0x87, 1), (0x88, -1), (0x89, -1),
             (0x8a, 0), (0x8b, 0), (0x8c, 1), (0x8d, 1), (0x8e, -1), (0x8f, 0), (0x90, -1), (0x91, 0), (0x92, 0), (0x93, 0),
             (0x94, -3), (0x95, -1), (0x96, -1), (0x97, -3), (0x98, -3), (0xa7, 0), (0xa9, 0), (0xaa, -1), (0xab, -1),
             (0xbb, 1), (0xbc, 0), (0xbd, 0), (0xbe, 0), (0xc0, 0), (0xc1, 0), (0xc2, -1), (0xc3, -1), (0xc6, -1),
             (0xc7, -1), (0xc8, 0)):
    DELTA[o] = v
for o in list(range(0x01, 0x09)) + [0x0b, 0x0c, 0x0d, 0x10, 0x11, 0x12, 0x13, 0x15, 0x17, 0x19]:
    DELTA[o] = 1
for o in range(0x1a, 0x2e):
    DELTA[o] = 2 if 0x1e <= o <= 0x21 or 0x26 <= o <= 0x29 else 1
for o in (0x2e, 0x30, 0x32, 0x33, 0x34, 0x35, 0x36, 0x38, 0x3a):
    DELTA[o] = -1
for o in range(0x3b, 0x4f):
    DELTA[o] = -2 if 0x3f <= o <= 0x42 or 0x47 <= o <= 0x4a else -1
for o in (0x4f, 0x51, 0x53, 0x54, 0x55, 0x56):
    DELTA[o] = -3
for o in range(0x60, 0x74):
    DELTA[o] = -2 if o & 1 else -1
for o in range(0x74, 0x7e):
    DELTA[o] = 0 if o < 0x78 else -1
for o in range(0x7e, 0x84):
    DELTA[o] = -2 if o & 1 else -1
for o in range(0x99, 0x9f):
    DELTA[o] = -1
for o in range(0x9f, 0xa7):
    DELTA[o] = -2
END = {0xa7, 0xc8, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xbf, 0xa9}


def slots(desc):
    """(argument slots, result slots) of a field or method descriptor"""
    if desc[:1] != b"(":
        return 0, 2 if desc[:1] in (b"J", b"D") else 1
    args, i = 0, 1
    while desc[i:i + 1] != b")":
        c = desc[i:i + 1]
        if c == b"[":
            while desc[i:i + 1] == b"[":
                i += 1
            i = desc.index(b";", i) + 1 if desc[i:i + 1] == b"L" else i + 1
            args += 1
        elif c == b"L":
            i = desc.index(b";", i) + 1; args += 1
        else:
            i += 1; args += 2 if c in (b"J", b"D") else 1
    r = desc[i + 1:i + 2]
    return args, 0 if r == b"V" else 2 if r in (b"J", b"D") else 1


def depth(ins, handlers, pool):
    """the deepest operand stack the code reaches"""
    def desc(a):
        nat = pool[struct.unpack(">H", bytes(a[:2]))[0]][1]
        return slots(pool[struct.unpack(">HH", pool[struct.unpack(">HH", nat)[1]][1])[1]][1])
    at = {h: 1 for h in handlers}
    d = top = 0
    for n, x in enumerate(ins):
        o, a = x[1], x[2]
        d = at.get(x[0], d)
        if o in (0xb2, 0xb3, 0xb4, 0xb5):
            v = desc(a)[1]
            d += {0xb2: v, 0xb3: -v, 0xb4: v - 1, 0xb5: -v - 1}[o]
        elif o in (0xb6, 0xb7, 0xb8, 0xb9):
            args, r = desc(a)
            d += r - args - (o != 0xb8)
        elif o == 0xc5:
            d += 1 - a[2]
        elif o == 0xc4:
            w = a[0]
            d += 0 if w in (0x84, 0xa9) else DELTA[w]
        elif o in DELTA:
            d += DELTA[o]
        top = max(top, d)
        if isinstance(a, tuple):
            for t in ([a[1]] if a[0] == "br" else [a[3]] + a[4] if a[0] == "table" else [a[1]] + [t for _, t in a[2]]):
                at.setdefault(t, d)
        if o in END:
            d = 0
    return top


def method_code(body, fp=(), wide=None, fields=(), pool=None):
    ms, ml, cl = struct.unpack_from(">HHI", body, 0)
    code = body[8:8 + cl]; q = 8 + cl
    ne = struct.unpack_from(">H", body, q)[0]; q += 2
    exc = [struct.unpack_from(">HHHH", body, q + 8 * k) for k in range(ne)]; q += 8 * ne
    ins = decode(code)
    targets = set()
    for x in ins:
        a = x[2]
        if isinstance(a, tuple):
            if a[0] == "br": targets.add(a[1])
            elif a[0] == "table": targets.update([a[3]] + a[4])
            else: targets.update([a[1]] + [t for _, t in a[2]])
    for s, e, h, t in exc:
        targets.update((s, e, h))
    new = [x for x in peephole(ins, targets, fp, wide, fields) if x[1] != 0x00]
    if new == ins:
        return body
    nc, at = encode(new)
    ms = max(ms, depth(new, {h for _, _, h, _ in exc}, pool))
    nb = struct.pack(">HHI", ms, ml, len(nc)) + nc + struct.pack(">H", ne)
    nb += b"".join(struct.pack(">HHHH", at(s), at(e), at(h), t) for s, e, h, t in exc)
    return nb + body[q:]


def rewrite(d):
    pool, p = read_pool(d, 8)
    fp = {i for i, e in enumerate(pool) if e and e[0] in (4, 6)}
    def field_wide(i):
        nat = pool[struct.unpack(">HH", pool[i][1])[1]][1]
        return pool[struct.unpack(">HH", nat)[1]][1][:1] in (b"J", b"D")
    fields = {i: field_wide(i) for i, e in enumerate(pool) if e and e[0] == 9}
    loaded = {i for code in codes(d, pool, p) for o, i in pool_ops(code) if o in (0x12, 0x13)}
    slot, at = 1, {}
    for i, e in enumerate(pool):
        if e and i in loaded:
            at[i] = slot + (e[0] == 8) >= 256
            slot += 2 if e[0] == 8 else 1
    wide = at.get
    p += 6; ni = struct.unpack_from(">H", d, p)[0]; p += 2 + 2 * ni
    out = bytearray(d[:p])
    for kind in range(2):
        n = struct.unpack_from(">H", d, p)[0]; out += d[p:p + 2]; p += 2
        for _ in range(n):
            out += d[p:p + 6]; p += 6
            na = struct.unpack_from(">H", d, p)[0]; out += d[p:p + 2]; p += 2
            for _ in range(na):
                nidx, ln = struct.unpack_from(">HI", d, p); body = d[p + 6:p + 6 + ln]; p += 6 + ln
                if kind == 1 and pool[nidx][1] == b"Code":
                    body = method_code(body, fp, wide, fields, pool)
                out += struct.pack(">HI", nidx, len(body)) + body
    out += d[p:]
    return bytes(out)


if __name__ == "__main__":
    with zipfile.ZipFile(sys.argv[1]) as zi, zipfile.ZipFile(sys.argv[2], "w", zipfile.ZIP_DEFLATED) as zo:
        for info in zi.infolist():
            d = zi.read(info.filename)
            zo.writestr(info, rewrite(d) if info.filename.endswith(".class") else d)
