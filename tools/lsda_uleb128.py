#!/usr/bin/env python3
"""Set each LSDA's call-site format byte to DW_EH_PE_uleb128 (0x01), as GCC with HAVE_AS_LEB128 writes it; the
entries themselves are the same bytes either way: lsda_uleb128.py <file.s>"""
import re
import sys


def main():
    path = sys.argv[1]
    lines = open(path).read().split("\n")
    byte = re.compile(r"^\t\.byte\t(0x[0-9a-f]+)$")
    i = 0
    while i < len(lines):
        if re.match(r"^\.LLSDA\d+:$", lines[i]):
            vals = []
            j = i + 1
            while len(vals) < 4:
                m = byte.match(lines[j])
                if not m:
                    sys.exit("%s:%d: unexpected LSDA header line %r" % (path, j + 1, lines[j]))
                vals.append((j, int(m.group(1), 16)))
                j += 1
            k = 2 if vals[1][1] == 0xff else 3
            line, value = vals[k]
            if value != 0x03:
                sys.exit("%s:%d: call-site format 0x%x, expected 0x3" % (path, line + 1, value))
            lines[line] = "\t.byte\t0x1"
            i = j
        else:
            i += 1
    open(path, "w").write("\n".join(lines))


if __name__ == "__main__":
    main()
