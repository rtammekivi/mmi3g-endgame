#!/usr/bin/env python3
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lzo
from ifs_extract import COMPRESS_LZO, COMPRESS_MASK, STARTUP_SIGNATURE, find_image_header
from patch_ifs import LZO_LEVEL, fix_sum, read_chunks, word_sum


def main():
    if len(sys.argv) != 4:
        sys.exit("usage: ifs_fixup.py <in.ifs> <out.ifs> <fixups>")
    d = open(sys.argv[1], "rb").read()
    if d[:4] != STARTUP_SIGNATURE or d[6] & COMPRESS_MASK != COMPRESS_LZO:
        sys.exit("not an LZO compressed IFS")
    startup_size = struct.unpack_from("<I", d, 0x20)[0]
    chunks = read_chunks(d, startup_size)
    bounds = []
    pos = startup_size
    for _, u in chunks:
        bounds.append((pos, pos + len(u)))
        pos += len(u)
    image = bytearray(d[:startup_size] + b"".join(u for _, u in chunks))
    hdr = find_image_header(image)
    image_size = struct.unpack_from("<I", image, hdr + 8)[0]

    for line in open(sys.argv[3]):
        off, data = line.split()
        off, data = int(off, 0), bytes.fromhex(data)
        image[off:off + len(data)] = data

    fix_sum(image, hdr, hdr + image_size)
    dirty = {k for k, (a, b) in enumerate(bounds) if image[a:b] != chunks[k][1]}

    out = bytearray(image[:startup_size])
    for k, (c, u) in enumerate(chunks):
        a, b = bounds[k]
        if k in dirty:
            c = lzo.compress(bytes(image[a:b]), LZO_LEVEL, False)
        out += struct.pack(">H", len(c)) + c
    out += b"\0\0"
    out += b"\0" * (-len(out) % 4) + b"\0\0\0\0"
    struct.pack_into("<I", out, 0x24, len(out))
    fix_sum(out, 0, startup_size)
    fix_sum(out, 0, len(out))
    if word_sum(out) or word_sum(out[:startup_size]) or word_sum(image[hdr:hdr + image_size]):
        sys.exit("checksums do not verify")
    open(sys.argv[2], "wb").write(out)


if __name__ == "__main__":
    main()
