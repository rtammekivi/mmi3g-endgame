#!/usr/bin/env python3
import sys

REFERENCE = bytes.fromhex(
    "e37f490ac80e60bed77fb5eba8a39317e8dd60479da2c6e3b4dde0e1845a00cc"
    "fd22ef2cd3f97dbb59e8b1c6a1d27c901542c6faebdd1adf36ed16562ea7428c"
)


def crypt(data):
    state = 0x1BE3AC
    out = bytearray()
    for b in data:
        r = ((state >> 1) | (state << 31)) & 0xFFFFFFFF
        r = (r + ((r >> 16) & 0xFF)) & 0xFFFFFFFF
        state = (r - (((r >> 8) & 0xFF) << 16)) & 0xFFFFFFFF
        out.append(b ^ (state & 0xFF))
    return bytes(out)


def main():
    if crypt(bytes(len(REFERENCE))) != REFERENCE:
        sys.exit("copie_scr.py: keystream differs from the reference")
    if len(sys.argv) != 3:
        sys.exit("usage: copie_scr.py <in> <out>")
    with open(sys.argv[1], "rb") as f:
        data = f.read()
    with open(sys.argv[2], "wb") as f:
        f.write(crypt(data))


if __name__ == "__main__":
    main()
