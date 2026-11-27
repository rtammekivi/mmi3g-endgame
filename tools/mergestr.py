#!/usr/bin/env python3
"""Move GCC 3.4 string literals from `.rodata` into `.rodata.str1.4,"aMS",@progbits,1`, as a cc1 configured with
assembler section-merge support emits them at -O1 and above, so ld drops a literal another object already has.

mergestr.py <file.s>: rewrites in place every `.LC` label in a `.section .rodata` block whose body is one `.string`;
other pool constants (an 8-byte constant aligned to 4 is not mergeable) and named objects stay in `.rodata`."""
import re
import sys

STR = "\t.section\t.rodata.str1.4,\"aMS\",@progbits,1"
RO = "\t.section\t.rodata"


def entries(block):
    out = []
    for line in block:
        if re.fullmatch(r"\t\.align\s+\d+", line) or not out:
            out.append([line])
        else:
            out[-1].append(line)
    return out


def main():
    path = sys.argv[1]
    lines = open(path).read().split("\n")
    res = []
    i = 0
    while i < len(lines):
        if lines[i] != RO:
            res.append(lines[i])
            i += 1
            continue
        j = i + 1
        while j < len(lines) and not lines[j].startswith(("\t.section", "\t.text", "\t.data")):
            j += 1
        block = lines[i + 1:j]
        ents = entries(block)
        pool = all(any(re.fullmatch(r"\.LC\d+:", l) for l in e) for e in ents if len(e) > 1)
        if not pool:
            res.append(lines[i])
            res += block
        else:
            cur = None
            for e in ents:
                body = [l for l in e if not l.startswith(("\t.global", "\t.local", "\t.weak", "\t.hidden"))]
                kind = STR if len(body) == 3 and re.fullmatch(r"\t\.string\t\".*\"", body[2]) else RO
                if kind != cur:
                    res.append(kind)
                    cur = kind
                res += e
        i = j
    open(path, "w").write("\n".join(res))


if __name__ == "__main__":
    main()
