#!/usr/bin/env python3
import struct
import sys
import zipfile

LOAD = {0x15: "i", 0x16: "l", 0x17: "f", 0x18: "d", 0x19: "a"}
STORE = {0x36: "i", 0x37: "l", 0x38: "f", 0x39: "d", 0x3a: "a"}
for i, t in enumerate("ilfda"):
    for n in range(4):
        LOAD[0x1a + i * 4 + n] = t
        STORE[0x3b + i * 4 + n] = t
CONST1 = set(range(0x01, 0x09)) | {0x0b, 0x0c, 0x0d, 0x10, 0x11, 0x12, 0x13}
CONST2 = {0x09, 0x0a, 0x0e, 0x0f, 0x14}
DUP, DUP2, GETFIELD, PUTFIELD, MONITORENTER, WIDE = 0x59, 0x5c, 0xb4, 0xb5, 0xc2, 0xc4
BRANCH16 = set(range(0x99, 0xa9)) | {0xc6, 0xc7}
BRANCH32 = {0xc8, 0xc9}

LEN = [1] * 256
for op in (0x10, 0x12, 0x15, 0x16, 0x17, 0x18, 0x19, 0x36, 0x37, 0x38, 0x39, 0x3a, 0xa9, 0xbc):
    LEN[op] = 2
for op in (0x11, 0x13, 0x14, 0x84, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xbb, 0xbd, 0xc0, 0xc1) + tuple(BRANCH16):
    LEN[op] = 3
LEN[0xc5] = 4
for op in (0xb9, 0xba, 0xc8, 0xc9):
    LEN[op] = 5


class Insn:
    def __init__(self, off, op, raw, targets=(), switch=None):
        self.off, self.op, self.raw, self.targets, self.switch = off, op, raw, list(targets), switch

    def var(self):
        if self.raw[0] == WIDE:
            return struct.unpack_from(">H", self.raw, 2)[0]
        if self.op in (0x15, 0x16, 0x17, 0x18, 0x19, 0x36, 0x37, 0x38, 0x39, 0x3a):
            return self.raw[1]
        return (self.op - (0x1a if self.op in LOAD else 0x3b)) % 4

    def key(self):
        return bytes(self.raw)


def decode(code):
    out, pc = [], 0
    while pc < len(code):
        op = code[pc]
        if op == WIDE:
            n = 6 if code[pc + 1] == 0x84 else 4
            out.append(Insn(pc, code[pc + 1], code[pc:pc + n]))
            pc += n
        elif op in (0xaa, 0xab):
            p = (pc + 4) & ~3
            default, = struct.unpack_from(">i", code, p)
            if op == 0xaa:
                lo, hi = struct.unpack_from(">ii", code, p + 4)
                offs = struct.unpack_from(">%di" % (hi - lo + 1), code, p + 12)
                sw = ("table", lo, hi, [pc + o for o in offs])
                end = p + 12 + 4 * (hi - lo + 1)
            else:
                n, = struct.unpack_from(">i", code, p + 4)
                pairs = struct.unpack_from(">%di" % (2 * n), code, p + 8)
                sw = ("lookup", pairs[0::2], [pc + o for o in pairs[1::2]])
                end = p + 8 + 8 * n
            out.append(Insn(pc, op, code[pc:end], [pc + default], sw))
            pc = end
        elif op in BRANCH16:
            out.append(Insn(pc, op, code[pc:pc + 3], [pc + struct.unpack_from(">h", code, pc + 1)[0]]))
            pc += 3
        elif op in BRANCH32:
            out.append(Insn(pc, op, code[pc:pc + 5], [pc + struct.unpack_from(">i", code, pc + 1)[0]]))
            pc += 5
        else:
            out.append(Insn(pc, op, code[pc:pc + LEN[op]]))
            pc += LEN[op]
    return out


def load_for(store):
    t = STORE[store.op]
    n = store.var()
    base = "ilfda".index(t)
    if store.raw[0] == WIDE:
        return bytes([WIDE, 0x15 + base]) + struct.pack(">H", n)
    if n < 4:
        return bytes([0x1a + base * 4 + n])
    return bytes([0x15 + base, n])


def is_const(i):
    return i.raw[0] != WIDE and (i.op in CONST1 or i.op in CONST2)


def width(i):
    if i.op in CONST2:
        return 2
    if i.op in LOAD:
        return 2 if LOAD[i.op] in "ld" else 1
    if i.op in STORE:
        return 2 if STORE[i.op] in "ld" else 1
    return 1


def unpeephole(insns, targets, ref):
    """Undo the JXE linker's rewrites of a repeated value into dup."""
    changed = 0
    restored = set()
    k = 1
    while k < len(insns):
        a, b = insns[k - 1], insns[k]
        dupop = DUP if width(a) == 1 else DUP2
        c = insns[k + 1] if k + 1 < len(insns) else None
        if b.op == dupop and b.off not in targets and is_const(a) and c and c.op in STORE and width(c) == width(a) \
                and c.off not in targets and not (k + 2 < len(insns) and insns[k + 2].op in STORE):
            insns[k], insns[k + 1] = Insn(b.off, c.op, c.raw), Insn(c.off, a.op, a.raw)
            changed += 1
        elif b.op == dupop and b.off not in targets and a.raw[0] != WIDE \
                and (is_const(a) or (a.op in LOAD and k - 1 not in restored)):
            if not (a.op in LOAD and LOAD[a.op] == "a" and c and c.op == GETFIELD and compound(insns, k + 1, ref)):
                insns[k] = Insn(b.off, a.op, a.raw)
                restored.add(k)
                changed += 1
        elif a.op in (DUP, DUP2) and b.op in STORE and b.off not in targets and width(b) == (1 if a.op == DUP else 2) \
                and not (c and c.op == MONITORENTER):
            insns[k - 1] = Insn(a.off, b.op, b.raw)
            raw = load_for(b)
            insns[k] = Insn(b.off, raw[1] if raw[0] == WIDE else raw[0], raw)
            restored.add(k)
            changed += 1
        k += 1
    return changed


def compound(insns, g, ref):
    field = ref(insns[g].raw)
    for i in insns[g + 1:g + 12]:
        if i.op == PUTFIELD:
            return ref(i.raw) == field
        if i.op in BRANCH16 or i.op in BRANCH32 or i.switch:
            return False
    return False


def encode(insns):
    newoff, pc = {}, 0
    for i in insns:
        newoff[i.off] = pc
        if i.switch:
            pad = (4 - (pc + 1) % 4) % 4
            n = len(i.switch[3]) if i.switch[0] == "table" else len(i.switch[1])
            pc += 1 + pad + (12 + 4 * n if i.switch[0] == "table" else 8 + 8 * n)
        else:
            pc += len(i.raw)
    out = bytearray()
    for i in insns:
        here = len(out)
        if i.switch:
            out.append(i.op)
            out += b"\0" * ((4 - (here + 1) % 4) % 4)
            out += struct.pack(">i", newoff[i.targets[0]] - here)
            if i.switch[0] == "table":
                out += struct.pack(">ii", i.switch[1], i.switch[2])
                for t in i.switch[3]:
                    out += struct.pack(">i", newoff[t] - here)
            else:
                out += struct.pack(">i", len(i.switch[1]))
                for key, t in zip(i.switch[1], i.switch[2]):
                    out += struct.pack(">ii", key, newoff[t] - here)
        elif i.op in BRANCH16 and i.raw[0] != WIDE:
            d = newoff[i.targets[0]] - here
            if not -32768 <= d < 32768:
                raise ValueError("branch out of range")
            out += bytes([i.op]) + struct.pack(">h", d)
        elif i.op in BRANCH32:
            out += bytes([i.op]) + struct.pack(">i", newoff[i.targets[0]] - here)
        else:
            out += i.raw
    return bytes(out), newoff


def rewrite_code(attr, ref):
    max_stack, max_locals, code_len = struct.unpack_from(">HHI", attr, 0)
    code = attr[8:8 + code_len]
    p = 8 + code_len
    n_exc, = struct.unpack_from(">H", attr, p)
    exc = [struct.unpack_from(">HHHH", attr, p + 2 + 8 * i) for i in range(n_exc)]
    p += 2 + 8 * n_exc
    n_attr, = struct.unpack_from(">H", attr, p)
    if n_attr:
        return attr, 0
    insns = decode(code)
    targets = set()
    for i in insns:
        targets.update(i.targets)
        if i.switch:
            targets.update(i.switch[3] if i.switch[0] == "table" else i.switch[2])
    for s, e, h, _ in exc:
        targets.update((s, e, h))
    changed = unpeephole(insns, targets, ref)
    if not changed:
        return attr, 0
    new, newoff = encode(insns)
    newoff.setdefault(code_len, len(new))
    out = struct.pack(">HHI", max_stack, max_locals, len(new)) + new + struct.pack(">H", n_exc)
    for s, e, h, t in exc:
        out += struct.pack(">HHHH", newoff[s], newoff[e], newoff[h], t)
    return out + struct.pack(">H", 0), changed


def rewrite_class(data):
    p = 10
    n_cp, = struct.unpack_from(">H", data, 8)
    utf8, refs = {}, {}
    i = 1
    while i < n_cp:
        tag = data[p]
        if tag in (7, 9, 12):
            refs[i] = struct.unpack_from(">HH" if tag != 7 else ">H", data, p + 1)
        if tag == 1:
            ln, = struct.unpack_from(">H", data, p + 1)
            utf8[i] = data[p + 3:p + 3 + ln]
            p += 3 + ln
        elif tag in (3, 4, 9, 10, 11, 12):
            p += 5
        elif tag in (5, 6):
            p += 9
            i += 1
        elif tag in (7, 8, 16):
            p += 3
        elif tag == 15:
            p += 4
        elif tag == 18:
            p += 5
        else:
            raise ValueError("constant tag %d" % tag)
        i += 1
    def name(i):
        r = refs.get(i)
        return utf8.get(i) if r is None else tuple(name(x) for x in r)

    def ref(raw):
        return name(struct.unpack_from(">H", raw, 1)[0])

    p += 6
    n_if, = struct.unpack_from(">H", data, p)
    p += 2 + 2 * n_if
    out = bytearray(data[:p])
    total = 0

    def members(p, rewrite):
        nonlocal total
        n, = struct.unpack_from(">H", data, p)
        out.extend(data[p:p + 2])
        p += 2
        for _ in range(n):
            out.extend(data[p:p + 6])
            na, = struct.unpack_from(">H", data, p + 6)
            out.extend(data[p + 6:p + 8])
            p += 8
            for _ in range(na):
                name, ln = struct.unpack_from(">HI", data, p)
                body = data[p + 6:p + 6 + ln]
                if rewrite and utf8.get(name) == b"Code":
                    body, c = rewrite_code(body, ref)
                    total += c
                out.extend(struct.pack(">HI", name, len(body)) + body)
                p += 6 + ln
        return p

    p = members(p, False)
    p = members(p, True)
    out.extend(data[p:])
    return bytes(out), total


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: unlink.py <in.jar> <out.jar>")
    total = 0
    with zipfile.ZipFile(sys.argv[1]) as zi, zipfile.ZipFile(sys.argv[2], "w", zipfile.ZIP_DEFLATED) as zo:
        for info in zi.infolist():
            data = zi.read(info.filename)
            if info.filename.endswith(".class"):
                data, n = rewrite_class(data)
                total += n
            zo.writestr(info, data)
    print("undid %d linker rewrites" % total)


if __name__ == "__main__":
    main()
