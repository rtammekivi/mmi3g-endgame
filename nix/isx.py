"""Unpack the files of an InstallShield setup.exe overlay: isx.py <setup.exe> <outdir>."""
import os
import struct
import sys

SEED = b"\x13\x35\x86\x07"


def overlay(d):
    pe = struct.unpack_from("<I", d, 0x3c)[0]
    n = struct.unpack_from("<H", d, pe + 6)[0]
    opt = struct.unpack_from("<H", d, pe + 20)[0]
    sec = pe + 24 + opt
    return max(sum(struct.unpack_from("<II", d, sec + 40 * i + 16)) for i in range(n))


def main():
    d = open(sys.argv[1], "rb").read()
    out = sys.argv[2]
    os.makedirs(out, exist_ok=True)
    p = overlay(d)
    if d[p:p + 14] != b"InstallShield\0":
        sys.exit("no InstallShield overlay")
    count = struct.unpack_from("<H", d, p + 14)[0]
    p += 46
    for _ in range(count):
        name = d[p:p + 260].split(b"\0")[0]
        flags, _, size = struct.unpack_from("<III", d, p + 260)
        p += 312
        data = d[p:p + size]
        p += size
        if flags & 4:
            sys.exit("%s: chunked encoding not handled" % name.decode())
        if flags & 2:
            key = bytes(c ^ SEED[i % 4] for i, c in enumerate(name))
            buf = bytearray(size)
            for j, k in enumerate(key):
                table = bytes(~(k ^ ((x << 4 | x >> 4) & 0xff)) & 0xff for x in range(256))
                buf[j::len(key)] = data[j::len(key)].translate(table)
            data = bytes(buf)
        with open(os.path.join(out, name.decode()), "wb") as f:
            f.write(data)


main()
