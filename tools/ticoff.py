import struct
from collections import namedtuple

Section = namedtuple("Section", "name size data relocs start globals", defaults=[0, ()])
Reloc = namedtuple("Reloc", "offset kind symbol section addend")
BRANCHES = [(0x7c, 0x10, 7, 21), (0x1ffc, 0x120, 16, 12), (0xffc, 0x20, 13, 10), (0x1ffc, 0x160, 16, 7)]
NEAR = {2: "near8", 1: "near8", 3: "near8", 4: "near16", 0: "near16", 5: "near16", 6: "near32", 7: "near32"}
SCALES = {"near8": 1, "near16": 2, "near32": 4}
STATIC_BASE = 0x809d8a60
KINDS = {0x11: "abs32", 0x50: "near", 0x52: "pcr21", 0x54: "low16", 0x55: "high16"}


def signed(value, bits):
    return value - (1 << bits) if value >> (bits - 1) else value


def field(kind, word, offset):
    if kind == "abs32":
        return word
    if kind == "pcr21":
        return (offset & ~31) + 4 * signed(word >> 7 & 0x1fffff, 21)
    if kind in SCALES:
        return SCALES[kind] * (word >> 8 & 0x7fff)
    return word >> 7 & 0xffff


def read(path):
    data = open(path, "rb").read()
    version, count, _, symtab, symbols, optional, _, target = struct.unpack_from("<HHIIIHHH", data)
    if (version, target) != (0xc2, 0x99):
        raise SystemExit("%s: not a C6000 COFF object" % path)
    strings = symtab + 18 * symbols

    def name(raw):
        if raw[:4] == b"\0\0\0\0":
            start = strings + struct.unpack("<I", raw[4:])[0]
            return data[start:data.index(b"\0", start)].decode("latin1")
        return raw.rstrip(b"\0").decode("latin1")

    headers = [struct.unpack_from("<8s9I2H", data, 22 + optional + 48 * i) for i in range(count)]
    names = [name(h[0]) for h in headers]
    found = []
    for title, header in zip(names, headers):
        size, raw, table, relocs = header[3], header[4], header[5], header[7]
        blob, fixes = data[raw:raw + size] if raw else None, []
        for i in range(relocs if not title.startswith(".debug") else 0):
            offset, index, extra, code = struct.unpack_from("<IIHH", data, table + 12 * i)
            if code not in KINDS:
                raise SystemExit("%s: %s+%x has relocation type %#x" % (path, title, offset, code))
            word = struct.unpack_from("<I", blob, offset)[0]
            kind = KINDS[code] if code != 0x50 else NEAR[word >> 4 & 7]
            addend = field(kind, word, offset)
            if kind == "high16":
                addend = addend << 16 | extra
            if index >= symbols:
                fixes.append(Reloc(offset, kind, "_", title, addend))
                continue
            symbol, value, number = struct.unpack_from("<8sIh", data, symtab + 18 * index)
            local = names[number - 1] if number > 0 else None
            fixes.append(Reloc(offset, kind, name(symbol), local, addend))
        found.append(Section(title, size, blob, fixes))
    index = 0
    while index < symbols:
        symbol, value, number, _, storage, extra = struct.unpack_from("<8sIhHBB", data, symtab + 18 * index)
        if number > 0 and storage == 2 and name(symbol).startswith("_"):
            found[number - 1] = found[number - 1]._replace(globals=(*found[number - 1].globals, (value, name(symbol)[1:])))
        index += 1 + extra
    whole = next((s for s in found if s.name == ".text" and s.size), None)
    if whole:
        number, starts, index = names.index(".text") + 1, {}, 0
        while index < symbols:
            symbol, value, section, _, storage, extra = struct.unpack_from("<8sIhHBB", data, symtab + 18 * index)
            if section == number and storage in (2, 6) and name(symbol).startswith("_"):
                starts[value] = name(symbol)
            index += 1 + extra
        for start, end in zip(sorted(starts), sorted(starts)[1:] + [whole.size]):
            fixes = [r._replace(offset=r.offset - start) for r in whole.relocs if start <= r.offset < end]
            fixes += calls(whole, start, end, {r.offset for r in whole.relocs})
            found.append(Section(".text=" + starts[start], end - start, whole.data[start:end], fixes, start))
    return found


def calls(whole, start, end, relocated):
    """the branches from start..end to other functions of the section, which the assembler resolves without a relocation"""
    for at in range(start, end & ~3, 4):
        word, = struct.unpack_from("<I", whole.data, at)
        if at not in relocated and any(bits == 21 and word & mask == code for mask, code, _, bits in BRANCHES):
            target = field("pcr21", word, at)
            if not start <= target < end:
                yield Reloc(at - start, "pcr21", "_", ".text", target)


def unit_name(source, section):
    stem = source.rsplit("/", 1)[-1].rsplit(".", 1)[0]
    if section.startswith((".text:_", ".text=_")):
        return section[len(".text:_"):]
    return stem + section.replace(".", "_").replace(":", "_")


def moved(section, size, address):
    found, relocated = list(struct.unpack_from("<%dI" % (size // 4), section.data)), {r.offset for r in section.relocs}
    for i, word in enumerate(found):
        for mask, code, shift, bits in BRANCHES:
            if word & mask == code and 4 * i not in relocated and section.name.startswith(".text"):
                was, now = (section.start + 4 * i & ~31) - section.start, (address + 4 * i & ~31) - address
                reach = signed(word >> shift & (1 << bits) - 1, bits) + (was - now) // 4
                if not -(1 << bits - 1) <= reach < 1 << bits - 1:
                    raise SystemExit("%s+%x: the branch does not reach" % (section.name, 4 * i))
                found[i] = word & ~((1 << bits) - 1 << shift) | (reach & (1 << bits) - 1) << shift
                break
    return found


def read_lines(path):
    for line in open(path):
        if line.strip() and not line.startswith("#"):
            address, size, source, section, *flags = line.split()
            yield int(address, 16), int(size, 16), source, section, flags


def lines(path):
    stock, _, variant = path.partition("+")
    changed = list(read_lines(variant)) if variant else []
    replaced = {(source, section) for _, _, source, section, _ in changed}
    kept = [line for line in read_lines(stock) if (line[2], line[3]) not in replaced]
    return sorted(kept + changed, key=lambda line: line[0]) if variant else kept


def changed(path):
    stock, _, variant = path.partition("+")
    same = {line[:4] for line in read_lines(stock)} if variant else set()
    return {line[2:4] for line in read_lines(variant) if line[:4] not in same} if variant else set()


def functions(path):
    return [line for line in lines(path) if not line[3].startswith(".gap=")]


def gaps(path, source):
    return {section[len(".gap="):]: size for _, size, name, section, _ in lines(path) if name == source and section.startswith(".gap=")}
