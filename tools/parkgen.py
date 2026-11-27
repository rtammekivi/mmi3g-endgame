#!/usr/bin/env python3
"""Write parked assembly from a firmware file: parkgen.py <original> <spec> <outdir>. Each `== <name>` section of the
spec becomes <outdir>/<name>.s, its `@half A B`, `@word A` and `@byte A B` lines expanded from the original's bytes
at file offsets A..B. With a directory as <original>, each section reads the file its `== <name> <path>` names under
it."""
import os
import struct
import sys


def main():
    original, spec, outdir = sys.argv[1:4]
    d = None if os.path.isdir(original) else open(original, "rb").read()
    os.makedirs(outdir, exist_ok=True)
    out = None
    for line in open(spec):
        line = line.rstrip("\n")
        if line.startswith("== "):
            if out:
                out.close()
            name, *src = line[3:].split()
            if src:
                d = open(os.path.join(original, src[0]), "rb").read()
            path = os.path.join(outdir, name + ".s")
            os.makedirs(os.path.dirname(path), exist_ok=True)
            out = open(path, "w")
            continue
        p = line.split()
        if p and p[0] == "@half":
            a, b = int(p[1], 16), int(p[2], 16)
            for x in range(a, b, 2):
                out.write("\t.short\t0x%04x\n" % struct.unpack_from("<H", d, x))
        elif p and p[0] == "@word":
            out.write("\t.long\t0x%08x\n" % struct.unpack_from("<I", d, int(p[1], 16)))
        elif p and p[0] == "@byte":
            a, b = int(p[1], 16), int(p[2], 16)
            for x in range(a, b, 16):
                out.write("\t.byte " + ",".join("0x%02x" % c for c in d[x:min(x + 16, b)]) + "\n")
        else:
            out.write(line + "\n")
    if out:
        out.close()


if __name__ == "__main__":
    main()
