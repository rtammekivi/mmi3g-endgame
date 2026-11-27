#!/usr/bin/env python3
import argparse
import os
import stat
import struct
import sys
import zlib

STARTUP_SIGNATURE = b"\xeb\x7e\xff\x00"
COMPRESS_MASK = 0x1C
COMPRESS_ZLIB = 0x04
COMPRESS_LZO = 0x08
COMPRESS_UCL = 0x0C
LZO_CHUNK_MAX = 16 << 20


def nrv2b_decompress(src):
    dst = bytearray()
    ilen = 0
    bb = 0
    last_m_off = 1

    def getbit():
        nonlocal bb, ilen
        if bb & 0x7F:
            bb = (bb * 2) & 0x1FF
        else:
            bb = src[ilen] * 2 + 1
            ilen += 1
        return (bb >> 8) & 1

    while True:
        while getbit():
            dst.append(src[ilen])
            ilen += 1
        m_off = 1
        while True:
            m_off = m_off * 2 + getbit()
            if getbit():
                break
        if m_off == 2:
            m_off = last_m_off
        else:
            m_off = ((m_off - 3) * 256 + src[ilen]) & 0xFFFFFFFF
            ilen += 1
            if m_off == 0xFFFFFFFF:
                break
            m_off += 1
            last_m_off = m_off
        m_len = getbit()
        m_len = m_len * 2 + getbit()
        if m_len == 0:
            m_len = 1
            while True:
                m_len = m_len * 2 + getbit()
                if getbit():
                    break
            m_len += 2
        m_len += 1 if m_off > 0xD00 else 0
        start = len(dst) - m_off
        for i in range(m_len + 1):
            dst.append(dst[start + i])
    return bytes(dst)


def decompress(data):
    if data[:4] != STARTUP_SIGNATURE:
        return data
    flags1 = data[6]
    startup_size, = struct.unpack_from("<I", data, 0x20)
    method = flags1 & COMPRESS_MASK
    if method == 0:
        return data
    if method not in (COMPRESS_LZO, COMPRESS_ZLIB, COMPRESS_UCL):
        sys.exit(f"unknown compression flags 0x{flags1:02x}")

    out = bytearray(data[:startup_size])
    pos = startup_size
    if method == COMPRESS_ZLIB:
        out += zlib.decompressobj(zlib.MAX_WBITS | 32).decompress(data[pos:])
        return bytes(out)

    if method == COMPRESS_LZO:
        import lzo
        chunk = lambda b: lzo.decompress(b, False, LZO_CHUNK_MAX)
    else:
        chunk = nrv2b_decompress
    while pos + 2 <= len(data):
        length = (data[pos] << 8) | data[pos + 1]
        pos += 2
        if length == 0:
            break
        out += chunk(data[pos:pos + length])
        pos += length
    return bytes(out)


def find_image_header(data):
    if data[:4] == STARTUP_SIGNATURE:
        startup_size, = struct.unpack_from("<I", data, 0x20)
        if data[startup_size:startup_size + 7] == b"imagefs":
            return startup_size
    pos = data.find(b"imagefs")
    if pos < 0:
        sys.exit("imagefs header not found")
    return pos


def iter_dirents(data, hdr):
    dir_offset, = struct.unpack_from("<I", data, hdr + 16)
    pos = hdr + dir_offset
    while True:
        size, extattr, ino, mode, gid, uid, mtime = struct.unpack_from("<HHIIIII", data, pos)
        if size == 0:
            return
        body = pos + 24
        kind = stat.S_IFMT(mode)
        if kind == stat.S_IFREG:
            offset, fsize = struct.unpack_from("<II", data, body)
            path = data[body + 8:data.index(b"\0", body + 8)].decode("latin-1")
            yield "file", path, mode, mtime, (hdr + offset, fsize)
        elif kind == stat.S_IFDIR:
            path = data[body:data.index(b"\0", body)].decode("latin-1")
            yield "dir", path, mode, mtime, None
        elif kind == stat.S_IFLNK:
            sym_offset, sym_size = struct.unpack_from("<HH", data, body)
            path = data[body + 4:data.index(b"\0", body + 4)].decode("latin-1")
            target = data[body + sym_offset:body + sym_offset + sym_size].decode("latin-1")
            yield "link", path, mode, mtime, target
        else:
            path = data[body + 8:data.index(b"\0", body + 8)].decode("latin-1")
            yield "dev", path, mode, mtime, None
        pos += size


def extract(data, out, log):
    out = os.path.realpath(out)
    hdr = find_image_header(data)
    for kind, path, mode, mtime, extra in iter_dirents(data, hdr):
        if not path:
            continue
        dest = os.path.realpath(os.path.join(out, path))
        if not dest.startswith(out + os.sep):
            print(f"skip unsafe path {path!r}", file=sys.stderr)
            continue
        if kind == "dir":
            os.makedirs(dest, exist_ok=True)
        elif kind == "file":
            off, size = extra
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            with open(dest, "wb") as f:
                f.write(data[off:off + size])
            os.chmod(dest, 0o644)
            os.utime(dest, (mtime, mtime))
            log.write(f"{size:10d}  {path}\n")
        elif kind == "link":
            log.write(f"{'link':>10}  {path} -> {extra}\n")
        else:
            log.write(f"{'dev':>10}  {path}\n")


def main():
    ap = argparse.ArgumentParser(description="Unpack a QNX IFS image (LZO/zlib compressed or raw)")
    ap.add_argument("image")
    ap.add_argument("outdir", nargs="?", help="extract files here; omit to only list")
    ap.add_argument("--raw", help="also write the decompressed image to this path")
    args = ap.parse_args()

    with open(args.image, "rb") as f:
        data = decompress(f.read())
    if args.raw:
        with open(args.raw, "wb") as f:
            f.write(data)
    if args.outdir:
        os.makedirs(args.outdir, exist_ok=True)
        extract(data, args.outdir, sys.stdout)
    else:
        for kind, path, mode, mtime, extra in iter_dirents(data, find_image_header(data)):
            size = extra[1] if kind == "file" else kind
            print(f"{size:>10}  {path}" + (f" -> {extra}" if kind == "link" else ""))


if __name__ == "__main__":
    main()
