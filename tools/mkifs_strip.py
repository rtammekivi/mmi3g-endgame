#!/usr/bin/env python3
"""Turn a linked ELF into the form mkifs stores it in an IFS image (ifs-root files).

mkifs keeps only the loaded part of the file: everything up to the end of the last PT_LOAD's file data. The section
headers and the non-alloc sections behind the data (.comment, .shstrtab, .symtab, .strtab) are dropped and
e_shoff/e_shentsize/e_shnum/e_shstrndx are zeroed. Each PT_LOAD's p_paddr becomes the physical address of its file
data in the image (--paddr, the file's address in the IFS, plus p_offset); the other program headers keep
p_paddr = p_vaddr. The file is zero-padded to --size, the distance to the next file in the image; without it, to the
end of the highest segment in memory (p_vaddr + p_memsz) rounded up to a page, which is what most shared libraries
in the 3G High ifs-root show. With --fill-bss each PT_LOAD's p_filesz is raised to its p_memsz, so the zero-filled
.bss is part of the stored data, as mkifs does for some executables. --zero-rw-paddr leaves p_paddr 0 on the writable
PT_LOAD (lnAll). --legacy also gives the headers the older usemsg pass left: PT_PHDR's p_paddr 0 and the empty PT_NOTE
reduced to its type and an alignment of 4 (conditional_link). --note-size N points the PT_NOTE at a note of that size at
the first 4-byte boundary after the loaded data, with no address and no flags (a note the final strip wrote over and
the padding zeroed: PrintTime).

usage: mkifs_strip.py --paddr ADDR [--size N] [--fill-bss] [--zero-rw-paddr] [--legacy] [--note-size N] <in> <out>
"""
import argparse
import struct

PT_LOAD = 1
PT_NOTE = 4
PT_PHDR = 6
PAGE = 0x1000


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--paddr", type=lambda v: int(v, 0), required=True)
    ap.add_argument("--size", type=lambda v: int(v, 0))
    ap.add_argument("--fill-bss", action="store_true")
    ap.add_argument("--zero-rw-paddr", action="store_true")
    ap.add_argument("--legacy", action="store_true")
    ap.add_argument("--note-size", type=lambda v: int(v, 0))
    ap.add_argument("input")
    ap.add_argument("output")
    args = ap.parse_args()

    d = bytearray(open(args.input, "rb").read())
    if d[:6] != b"\x7fELF\x01\x01":
        raise SystemExit("expected a 32-bit little-endian ELF")
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", d, 0x2A)
    end = fend = vend = 0
    note_at = None
    for i in range(phnum):
        at = phoff + phentsize * i
        p_type, p_offset, p_vaddr, _, p_filesz, p_memsz, p_flags = struct.unpack_from("<7I", d, at)
        if args.legacy and p_type == PT_PHDR:
            struct.pack_into("<I", d, at + 12, 0)
        if args.legacy and p_type == PT_NOTE and not p_memsz:
            struct.pack_into("<8I", d, at, PT_NOTE, 0, 0, 0, 0, 0, 0, 4)
        if args.note_size is not None and p_type == PT_NOTE:
            note_at = at
        if p_type != PT_LOAD:
            continue
        rw = (args.zero_rw_paddr or args.legacy) and p_flags & 2
        struct.pack_into("<I", d, at + 12, 0 if rw else args.paddr + p_offset)
        if args.fill_bss:
            struct.pack_into("<I", d, at + 16, p_memsz)
        end = max(end, p_offset + p_filesz)
        fend = max(fend, p_offset + (p_memsz if args.fill_bss else p_filesz))
        vend = max(vend, p_vaddr + p_memsz)
    if note_at is not None:
        struct.pack_into("<8I", d, note_at, PT_NOTE, (end + 3) & ~3, 0, 0, args.note_size, 0, 0, 4)
    struct.pack_into("<I", d, 0x20, 0)
    struct.pack_into("<HHH", d, 0x2E, 0, 0, 0)
    size = args.size if args.size is not None else (vend + PAGE - 1) // PAGE * PAGE
    if size < fend:
        raise SystemExit("--size %#x is smaller than the loaded data (%#x)" % (size, fend))
    out = bytes(d[:end]) + bytes(size - end)
    open(args.output, "wb").write(out)


if __name__ == "__main__":
    main()
