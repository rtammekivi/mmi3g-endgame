#!/usr/bin/env python3
"""Keep the loaded data plus QNX_info (and QNX_usage) and .shstrtab, as in the ifs-root files. With --pack each
PT_LOAD after the first is moved up to the end of the previous one's data (PT_DYNAMIC keeps ld's offset):
qnx_info.py --paddr ADDR [--size N] [--usage SOURCE.c] [--pack] [--no-trim] <in> <out> KEY=value..."""
import argparse
import struct

from qnx_usemsg import usage_text

ET_EXEC = 2
PT_LOAD = 1
PT_NOTE = 4
PT_PHDR = 6
PF_W = 2
SHF_ALLOC = 2
SHT_NOBITS = 8
PAGE = 0x1000


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--paddr", type=lambda v: int(v, 0), required=True)
    ap.add_argument("--size", type=lambda v: int(v, 0))
    ap.add_argument("--usage")
    ap.add_argument("--crlf", action="store_true", help="QNX_usage lines end in CRLF, as written on Windows")
    ap.add_argument("--no-final-newline", action="store_true", help="QNX_usage does not end in a newline")
    ap.add_argument("--pack", action="store_true")
    ap.add_argument("--usage-raw", help="file whose bytes are the QNX_usage section")
    ap.add_argument("--fill-bss", action="store_true", help="store each PT_LOAD's bss in the file")
    ap.add_argument("--load-paddr", action="store_true", help="every PT_LOAD gets a physical address, other headers 0")
    ap.add_argument("--data-paddr", action="store_true", help="the writable PT_LOAD of an executable gets a physical "
                    "address too, other headers as without it")
    ap.add_argument("--usemsg", action="store_true", help="headers as usemsg left them: no p_paddr outside PT_LOAD, "
                    "the empty PT_NOTE zeroed")
    ap.add_argument("--note-size", type=lambda v: int(v, 0), help="the PT_NOTE points at a note of this size at the "
                    "first 4-byte boundary after the loaded data, which the section headers then overwrite")
    ap.add_argument("--no-trim", action="store_true", help="keep ld's PT_LOAD sizes instead of trimming each to "
                    "its last non-empty section")
    ap.add_argument("--e-flags", type=lambda v: int(v, 0), help="ELF header e_flags, where the firmware linker's ISA "
                    "merge differs from ld 2.15's")
    ap.add_argument("--poke", metavar="FILE", help="lines of `OFFSET HEX`: bytes the firmware linker left unwritten "
                    "(PLT0's tail, -z now jump slots), so they hold its own memory")
    ap.add_argument("input")
    ap.add_argument("output")
    ap.add_argument("info", nargs="*")
    args = ap.parse_args()

    d = bytearray(open(args.input, "rb").read())
    exe = struct.unpack_from("<H", d, 0x10)[0] == ET_EXEC
    phoff, shoff = struct.unpack_from("<II", d, 0x1C)
    phnum, _, shnum = struct.unpack_from("<HHH", d, 0x2C)
    sections = [struct.unpack_from("<10I", d, shoff + 40 * i) for i in range(shnum)]
    alloc = [s for s in sections if s[2] & SHF_ALLOC and s[5]]

    vend = 0
    note_at = None
    packed = bytearray()
    for i in range(phnum):
        at = phoff + 32 * i
        p = list(struct.unpack_from("<8I", d, at))
        inside = [s for s in alloc if p[2] <= s[3] < p[2] + max(p[5], 1)]
        if p[0] == PT_LOAD:
            if not args.no_trim:
                p[4] = max(s[4] + s[5] for s in inside if s[1] != SHT_NOBITS) - p[1]
                p[5] = max(s[3] + s[5] for s in inside) - p[2]
            if args.fill_bss:
                d[p[1] + p[4]:p[1] + p[5]] = bytes(p[5] - p[4])
                p[4] = p[5]
            if packed and args.pack:
                packed += d[p[1]:p[1] + p[4]]
                p[1] = len(packed) - p[4]
            else:
                packed[len(packed):] = d[len(packed):p[1] + p[4]]
            p[3] = 0 if exe and p[6] & PF_W and not (args.load_paddr or args.data_paddr) else args.paddr + p[1]
            vend = max(vend, p[2] + p[5])
        elif p[0] == PT_NOTE and args.note_size:
            note_at = at
        elif p[0] == PT_NOTE and not p[5]:
            p = [0] * 8 if args.usemsg else [PT_NOTE, 0, 0, 0, 0, 0, 0, 4]
        elif p[0] == PT_PHDR and exe or args.load_paddr or args.usemsg:
            p[3] = 0
        struct.pack_into("<8I", d, at, *p)

    if note_at is not None:
        struct.pack_into("<8I", d, note_at, PT_NOTE, (len(packed) + 3) & ~3, 0, 0, args.note_size, 0, 0, 4)
    sections = [(b"QNX_info", 1, "".join(kv + "\n" for kv in args.info).encode(), 0 if args.usemsg else 1)] if args.info else []
    if args.usage_raw:
        sections.append((b"QNX_usage", 1, open(args.usage_raw, "rb").read(), 0))
    elif args.usage:
        text = usage_text(args.usage, not args.no_final_newline, "\r\n" if args.crlf else "\n")
        sections.append((b"QNX_usage", 1, text, 1))
    names = b"\0.shstrtab\0" + b"".join(name + b"\0" for name, _, _, _ in sections)
    sections.append((b".shstrtab", 3, names, 1))
    struct.pack_into("<%dI" % (phnum * 8), packed, phoff, *struct.unpack_from("<%dI" % (phnum * 8), d, phoff))
    out = packed
    shoff = len(out)
    data_off = shoff + (len(sections) + 1) * 40
    out += bytes(40)
    for name, kind, data, align in sections:
        out += struct.pack("<10I", names.index(name), kind, 0, 0, data_off, len(data), 0, 0, align, 0)
        data_off += len(data)
    out += b"".join(data for _, _, data, _ in sections)
    struct.pack_into("<I", out, 0x20, shoff)
    if args.e_flags is not None:
        struct.pack_into("<I", out, 0x24, args.e_flags)
    for line in open(args.poke).read().split("\n") if args.poke else []:
        if line.strip():
            at, data = line.split()
            data = bytes.fromhex(data)
            out[int(at, 0):int(at, 0) + len(data)] = data
    struct.pack_into("<HHH", out, 0x2E, 40, len(sections) + 1, len(sections))
    size = args.size or (vend + PAGE - 1) // PAGE * PAGE
    if size < len(out):
        raise SystemExit("output (%#x bytes) does not fit in %#x" % (len(out), size))
    open(args.output, "wb").write(bytes(out) + bytes(size - len(out)))


if __name__ == "__main__":
    main()
