#!/usr/bin/env python3
"""Write the original's .comment bytes, less the given counts at the head and tail (the real objects' own
.comment), as an assembly unit: comment_unit.py <original> <head> <tail> <out.s>"""
import struct
import sys


def main():
    path, head, tail, out = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
    d = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, shstr = struct.unpack_from("<HH", d, 0x30)
    sh = [struct.unpack_from("<10I", d, shoff + 40 * i) for i in range(shnum)]
    name = lambda n: d[sh[shstr][4] + n:d.index(b"\0", sh[shstr][4] + n)]
    c = next(h for h in sh if name(h[0]) == b".comment")
    body = d[c[4] + head:c[4] + c[5] - tail]
    with open(out, "w") as f:
        f.write("\t.section .comment\n")
        for i in range(0, len(body), 16):
            f.write("\t.byte %s\n" % ",".join("0x%02x" % x for x in body[i:i + 16]))


if __name__ == "__main__":
    main()
