#!/usr/bin/env python3
"""Boot RAM room of an ifs-root image between its unpacked copy and its compressed copy at the top of RAM."""
import struct
import sys

RAM_END = 0x10000000


def main():
    if len(sys.argv) != 2:
        sys.exit("usage: ifs_room.py <ifs-root.ifs>")
    d = open(sys.argv[1], "rb").read()
    image_paddr, = struct.unpack_from("<I", d, 0x14)
    ram_size, = struct.unpack_from("<I", d, 0x1c)
    stored = (RAM_END - len(d)) & ~0xfffff
    room = stored - (image_paddr + ram_size)
    print("ifs-root: %.2f MB compressed, %.2f MB unpacked, %.2f MB boot room" % (
        len(d) / 2**20, ram_size / 2**20, room / 2**20))
    if room < 0:
        sys.exit("ifs-root: the unpacked image overlaps the compressed copy")


main()
