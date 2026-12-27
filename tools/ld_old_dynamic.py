#!/usr/bin/env python3
"""Write .dynamic and .dynstr of an executable linked with ld 2.15 as a 2003 linker did, in place:
ld_old_dynamic.py <linked ELF> [<name>:<next name>...]
.dynamic loses DT_FLAGS_1 and the spare entries behind DT_NULL. Each <name> that ld stored as the tail of a longer
string gets a string of its own ahead of <next name>. The link script leaves the room in .dynstr and places what
follows .dynamic at its shortened end."""
import struct
import sys

PT_DYNAMIC = 2
SHT_DYNAMIC = 6
SHT_DYNSYM = 11
DT_NULL = 0
DT_NEEDED = 1
DT_STRSZ = 10
DT_FLAGS_1 = 0x6FFFFFFB


def main():
    path, *splits = sys.argv[1:]
    d = bytearray(open(path, "rb").read())
    phoff, shoff = struct.unpack_from("<II", d, 0x1C)
    phnum, _, shnum = struct.unpack_from("<HHH", d, 0x2C)
    headers = [shoff + 40 * i for i in range(shnum)]

    def find(kind):
        return next(at for at in headers if struct.unpack_from("<I", d, at + 4)[0] == kind)

    symoff, symsize, link = struct.unpack_from("<III", d, find(SHT_DYNSYM) + 16)
    stroff, strsize = struct.unpack_from("<II", d, headers[link] + 16)
    strings = d[stroff:stroff + strsize]
    symbols = range(symoff + 16, symoff + symsize, 16)

    def name(at):
        start = struct.unpack_from("<I", d, at)[0]
        return bytes(strings[start:strings.index(0, start)])

    names = {at: name(at) for at in symbols}
    table = [bytes(s) for s in strings.rstrip(b"\0").split(b"\0")]
    for split in splits:
        new, before = split.encode().split(b":")
        table.insert(table.index(before), new)
    offsets, out = {}, b""
    for s in table:
        offsets[s] = len(out)
        out += s + b"\0"
    if len(out) != strsize:
        raise SystemExit("%s: .dynstr is %#x bytes, the link script leaves %#x" % (path, len(out), strsize))
    d[stroff:stroff + strsize] = out
    for at in symbols:
        struct.pack_into("<I", d, at, offsets[names[at]])

    section = find(SHT_DYNAMIC)
    segment = next(at for at in range(phoff, phoff + 32 * phnum, 32) if struct.unpack_from("<I", d, at)[0] == PT_DYNAMIC)
    off, size = struct.unpack_from("<II", d, section + 16)
    entries = b""
    for tag, value in struct.iter_unpack("<II", d[off:off + size]):
        if tag == DT_NEEDED:
            value = offsets[bytes(strings[value:strings.index(0, value)])]
        elif tag == DT_STRSZ:
            value = strsize
        if tag != DT_FLAGS_1:
            entries += struct.pack("<II", tag, value)
        if tag == DT_NULL:
            break
    d[off:off + size] = entries + bytes(size - len(entries))
    struct.pack_into("<I", d, section + 20, len(entries))
    struct.pack_into("<II", d, segment + 16, len(entries), len(entries))
    open(path, "wb").write(d)


if __name__ == "__main__":
    main()
