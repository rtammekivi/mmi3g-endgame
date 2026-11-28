#!/usr/bin/env python3
"""Add QNX_usage (from the source's #ifdef __USAGE block) and QNX_info like the QNX post-link step:
qnx_usemsg.py [--legacy] [--psp3] [--crlf] [--no-final-newline] [--note TYPE:DESC] <in> <out> <source.c> [KEY=value ...]
--legacy: the older usemsg (tagit): only PHDR loses its paddr, an empty NOTE header keeps its type, every
non-alloc section moves behind the loaded part, the QNX sections have alignment 1 and the section headers start
4-aligned.
--psp3: the PSP3 usemsg (srv-drvflsh): only PHDR loses its paddr, the non-alloc sections start right at the end of
the loaded data, the QNX sections have alignment 1 and the section headers start 4-aligned.
--crlf: the usage lines end in CRLF (a source saved with DOS line endings)."""
import struct
import sys


def usage_text(path, final_newline, eol="\n"):
    lines = open(path).read().split("\n")
    start = lines.index("#ifdef __USAGE") + 1
    end = lines.index("#endif", start)
    return (eol.join(lines[start:end]) + (eol if final_newline else "")).encode()


def main():
    args = sys.argv[1:]
    legacy = args[0] == "--legacy"
    if legacy:
        args = args[1:]
    psp3 = args[0] == "--psp3"
    if psp3:
        args = args[1:]
    eol = "\n"
    if args[0] == "--crlf":
        eol = "\r\n"
        args = args[1:]
    final_newline = args[0] != "--no-final-newline"
    if not final_newline:
        args = args[1:]
    note = b""
    if args[0] == "--note":
        kind, desc = args[1].split(":", 1)
        desc = desc.encode() + b"\0"
        desc += b"\0" * (-len(desc) % 4)
        note = struct.pack("<III", 4, len(desc.rstrip(b"\0")) + 1, int(kind)) + b"QNX\0" + desc
        args = args[2:]
    src, dst, csrc = args[:3]
    info = "".join(a + "\n" for a in args[3:]).encode()
    d = bytearray(open(src, "rb").read())
    phoff, shoff = struct.unpack_from("<II", d, 0x1C)
    phnum, _, shnum, shstrndx = struct.unpack_from("<HHHH", d, 0x2C)
    sh = [list(struct.unpack_from("<10I", d, shoff + 40 * i)) for i in range(shnum)]
    shstr = sh[shstrndx]
    names = bytes(d[shstr[4]:shstr[4] + shstr[5]])

    def name(s):
        return names[s[0]:names.index(b"\0", s[0])]

    phdrs = [list(struct.unpack_from("<8I", d, phoff + 32 * i)) for i in range(phnum)]
    loaded_end = max(p[1] + p[4] for p in phdrs if p[0] == 1)
    for i, p in enumerate(phdrs):
        if p[0] == 6 or (p[0] != 1 and not legacy and not psp3):
            p[3] = 0
        if p[0] == 4 and p[4] == 0:
            if note:
                p = [4, loaded_end, 0, 0, len(note), 0, 0, 4]
            else:
                p = [4, 0, 0, 0, 0, 0, 0, 4] if legacy else [0] * 8
        struct.pack_into("<8I", d, phoff + 32 * i, *p)
    for s in sh:
        if name(s) == b".note":
            s[2] &= ~2

    order = [i for i in range(shnum) if i != shstrndx]
    remap = {old: new for new, old in enumerate(order)}
    new_names = names + b"QNX_usage\0" + (b"QNX_info\0" if info else b"")
    usage = usage_text(csrc, final_newline, eol)
    align = 1 if legacy or psp3 else 0
    extra = [[len(names), 1, 0, 0, 0, len(usage), 0, 0, align, 0, usage]]
    if info:
        extra.append([len(names) + 10, 1, 0, 0, 0, len(info), 0, 0, align, 0, info])
    out = bytearray(d[:loaded_end])
    if legacy:
        out += b"\0" * (-len(out) % 16)
    elif not psp3:
        out += note + b"\0" * 4
    table = []
    for i in order:
        s = sh[i][:]
        if s[6] and s[1] in (2, 11):
            s[6] = remap[s[6]]
        if s[1] == 0 or (s[2] & 2 if legacy else s[3]):
            table.append(s)
            continue
        data = d[s[4]:s[4] + s[5]] if s[1] != 8 else b""
        s[4] = len(out)
        out += data
        table.append(s)
    for s in extra:
        s[4] = len(out)
        out += s[10]
        table.append(s[:10])
    s = shstr[:]
    s[4], s[5] = len(out), len(new_names)
    out += new_names
    table.append(s)
    if legacy or psp3:
        out += b"\0" * (-len(out) % 4)
    struct.pack_into("<I", out, 0x20, len(out))
    struct.pack_into("<HH", out, 0x30, len(table), len(table) - 1)
    for s in table:
        out += struct.pack("<10I", *s)
    open(dst, "wb").write(out)


if __name__ == "__main__":
    main()
