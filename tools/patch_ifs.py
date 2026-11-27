#!/usr/bin/env python3
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lzo
from ifs_extract import COMPRESS_LZO, COMPRESS_MASK, STARTUP_SIGNATURE, find_image_header, iter_dirents

LZO_LEVEL = 9


def word_sum(b):
    return sum(struct.unpack_from("<%dI" % (len(b) // 4), b)) & 0xFFFFFFFF


def fix_sum(buf, start, end):
    struct.pack_into("<I", buf, end - 4, 0)
    struct.pack_into("<I", buf, end - 4, (-word_sum(buf[start:end])) & 0xFFFFFFFF)


def read_chunks(d, pos):
    chunks = []
    while True:
        n = (d[pos] << 8) | d[pos + 1]
        pos += 2
        if n == 0:
            return chunks
        c = bytes(d[pos:pos + n])
        chunks.append((c, lzo.decompress(c, False, 1 << 20)))
        pos += n


def main():
    if len(sys.argv) < 4:
        sys.exit("usage: patch_ifs.py <in.ifs> <out.ifs> <path-in-ifs>=<replacement>...")
    src, dst, repl = sys.argv[1], sys.argv[2], sys.argv[3:]
    d = open(src, "rb").read()
    if d[:4] != STARTUP_SIGNATURE or d[6] & COMPRESS_MASK != COMPRESS_LZO:
        sys.exit("not an LZO compressed IFS")
    startup_size = struct.unpack_from("<I", d, 0x20)[0]
    if word_sum(d) or word_sum(d[:startup_size]):
        sys.exit("input checksums do not verify")

    chunks = read_chunks(d, startup_size)
    for c, u in chunks:
        if lzo.compress(u, LZO_LEVEL, False) != c:
            sys.exit("cannot reproduce the original LZO chunks")
    bounds = []
    pos = startup_size
    for _, u in chunks:
        bounds.append((pos, pos + len(u)))
        pos += len(u)
    image = bytearray(d[:startup_size] + b"".join(u for _, u in chunks))
    hdr = find_image_header(image)
    image_size = struct.unpack_from("<I", image, hdr + 8)[0]
    if word_sum(image[hdr:hdr + image_size]):
        sys.exit("imagefs checksum does not verify")

    files = {path: extra for kind, path, _, _, extra in iter_dirents(image, hdr) if kind == "file"}
    dirty = set()
    for r in repl:
        path, new = r.split("=", 1)
        if path not in files:
            sys.exit(f"{path}: not in the image")
        off, size = files[path]
        data = open(new, "rb").read()
        if len(data) != size:
            sys.exit(f"{path}: replacement is {len(data)} bytes, image has {size}")
        changed = [i for i in range(size) if image[off + i] != data[i]]
        image[off:off + size] = data
        for i in changed:
            dirty.update(k for k, (a, b) in enumerate(bounds) if a <= off + i < b)
        print(f"{path}: {len(changed)} bytes changed")

    fix_sum(image, hdr, hdr + image_size)
    dirty.update(k for k, (a, b) in enumerate(bounds) if a <= hdr + image_size - 4 < b)

    out = bytearray(d[:startup_size])
    for k, (c, u) in enumerate(chunks):
        a, b = bounds[k]
        if k in dirty:
            c = lzo.compress(bytes(image[a:b]), LZO_LEVEL, False)
            if lzo.decompress(c, False, 1 << 20) != image[a:b]:
                sys.exit(f"chunk {k}: recompression does not round-trip")
        out += struct.pack(">H", len(c)) + c
    out += b"\0\0"
    out += b"\0" * (-len(out) % 4) + b"\0\0\0\0"
    struct.pack_into("<I", out, 0x24, len(out))
    fix_sum(out, 0, startup_size)
    fix_sum(out, 0, len(out))

    check = read_chunks(out, startup_size)
    if bytes(out[:startup_size]) + b"".join(u for _, u in check) != bytes(out[:startup_size]) + bytes(image[startup_size:]):
        sys.exit("output does not decompress to the patched image")
    if word_sum(out) or word_sum(out[:startup_size]):
        sys.exit("output checksums do not verify")
    open(dst, "wb").write(out)
    print(f"{dst}: {len(dirty)} of {len(chunks)} chunks recompressed, {len(d)} -> {len(out)} bytes")


if __name__ == "__main__":
    main()
