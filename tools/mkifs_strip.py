#!/usr/bin/env python3
"""Turn a linked ELF into the form mkifs stores it in an IFS image (ifs-root files).

mkifs keeps only the loaded part of the file: everything up to the end of the last PT_LOAD's file data. The section
headers and the non-alloc sections behind the data (.comment, .shstrtab, .symtab, .strtab) are dropped and
e_shoff/e_shentsize/e_shnum/e_shstrndx are zeroed. Each PT_LOAD's p_paddr becomes the physical address of its file
data in the image (--paddr, the file's address in the IFS, plus p_offset); the other program headers keep
p_paddr = p_vaddr. The file is zero-padded to --size, the distance to the next file in the image; without it, to the
end of the highest segment in memory (p_vaddr + p_memsz) rounded up to a page, which is what most shared libraries
in the 3G High ifs-root show. With --fill-bss each PT_LOAD's p_filesz is raised to its p_memsz, so the zero-filled
.bss is part of the stored data, as mkifs does for some executables. With --bss-paddr-zero a PT_LOAD whose .bss is
not stored (p_filesz < p_memsz) gets p_paddr 0, as mkifs writes it for executables that keep their .bss out.

usage: mkifs_strip.py --paddr ADDR [--size N] [--fill-bss] [--bss-paddr-zero] <in> <out>
"""
import argparse
import struct

PT_LOAD = 1
PAGE = 0x1000


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--paddr", type=lambda v: int(v, 0), required=True)
    ap.add_argument("--size", type=lambda v: int(v, 0))
    ap.add_argument("--fill-bss", action="store_true")
    ap.add_argument("--bss-paddr-zero", action="store_true")
    ap.add_argument("input")
    ap.add_argument("output")
    args = ap.parse_args()

    d = bytearray(open(args.input, "rb").read())
    if d[:6] != b"\x7fELF\x01\x01":
        raise SystemExit("expected a 32-bit little-endian ELF")
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", d, 0x2A)
    end = fend = vend = 0
    for i in range(phnum):
        at = phoff + phentsize * i
        p_type, p_offset, p_vaddr, _, p_filesz, p_memsz = struct.unpack_from("<6I", d, at)
        if p_type != PT_LOAD:
            continue
        zero = args.bss_paddr_zero and p_filesz < p_memsz
        struct.pack_into("<I", d, at + 12, 0 if zero else args.paddr + p_offset)
        if args.fill_bss:
            struct.pack_into("<I", d, at + 16, p_memsz)
        end = max(end, p_offset + p_filesz)
        fend = max(fend, p_offset + (p_memsz if args.fill_bss else p_filesz))
        vend = max(vend, p_vaddr + p_memsz)
    struct.pack_into("<I", d, 0x20, 0)
    struct.pack_into("<HHH", d, 0x2E, 0, 0, 0)
    size = args.size if args.size is not None else (vend + PAGE - 1) // PAGE * PAGE
    if size < fend:
        raise SystemExit("--size %#x is smaller than the loaded data (%#x)" % (size, fend))
    out = bytes(d[:end]) + bytes(size - end)
    open(args.output, "wb").write(out)


if __name__ == "__main__":
    main()
