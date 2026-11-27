#!/usr/bin/env python3
"""Rewrite constant .uleb128/.sleb128 directives as .byte lists, as GCC writes them without HAVE_AS_LEB128."""
import re
import sys


def uleb(v):
    out = []
    while True:
        b = v & 0x7F
        v >>= 7
        if v:
            b |= 0x80
        out.append(b)
        if not v:
            return out


def sleb(v):
    out = []
    while True:
        b = v & 0x7F
        v >>= 7
        done = (v == 0 and not b & 0x40) or (v == -1 and b & 0x40)
        out.append(b if done else b | 0x80)
        if done:
            return out


def main():
    path = sys.argv[1]
    pat = re.compile(r"^\t\.(u|s)leb128 (-?(?:0x[0-9a-f]+|\d+))$")
    lines = []
    for line in open(path).read().split("\n"):
        m = pat.match(line)
        if m:
            v = int(m.group(2), 0)
            line = "\t.byte\t" + ",".join("0x%x" % b for b in (uleb(v) if m.group(1) == "u" else sleb(v)))
        lines.append(line)
    open(path, "w").write("\n".join(lines))


if __name__ == "__main__":
    main()
