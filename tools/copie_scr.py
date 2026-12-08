#!/usr/bin/env python3
import sys


def crypt(data):
    seed = 0x1BE3AC
    out = bytearray()
    for b in data:
        seed = (seed * 1103515245 + 12345) & 0xFFFFFFFF
        out.append(b ^ ((seed >> 16) & 0xFF))
    return bytes(out)


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: copie_scr.py <in> <out>")
    with open(sys.argv[1], "rb") as f:
        data = f.read()
    with open(sys.argv[2], "wb") as f:
        f.write(crypt(data))


if __name__ == "__main__":
    main()
