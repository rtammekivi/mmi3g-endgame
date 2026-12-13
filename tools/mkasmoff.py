#!/usr/bin/env python3
"""Write openQNX's asmoff.def from the assembly of an asmoff.c compiled against <mkasmoff.h>, in mkasmoff's gas
format: COMMENT() strings as '#' lines, VALUE() words as .set lines."""
import argparse
import re


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("asm")
    ap.add_argument("out")
    args = ap.parse_args()
    lines = open(args.asm).read().splitlines()
    out = []
    for i, line in enumerate(lines):
        m = re.match(r"^comment\d+_:$", line)
        if m:
            s = re.match(r'\s*\.(?:ascii|string)\s+"(.*)"', lines[i + 1]).group(1)
            out.append("# %s\n" % s.replace("\\0", ""))
            continue
        m = re.match(r"^value\d+____(\w+):$", line)
        if m:
            v = int(re.match(r"\s*\.long\s+(-?\w+)", lines[i + 1]).group(1), 0)
            out.append(".set %s, 0x%8.8x\n" % (m.group(1), v & 0xffffffff))
    open(args.out, "w").write("".join(out))


if __name__ == "__main__":
    main()
