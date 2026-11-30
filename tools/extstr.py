#!/usr/bin/env python3
"""Point a unit's uses of a string literal at a copy outside it: extstr.py <file.s> <text> <symbol>.

Every `.LC` label whose body is `.string "<text>"` is dropped together with its string, and its uses become
<symbol>. For a literal the original's linker merged into a string in code that is still asm (ld merges only
within `.rodata.str1.4` sections of the C objects)."""
import re
import sys


def main():
    path, text, symbol = sys.argv[1:4]
    lines = open(path).read().split("\n")
    want = '\t.string\t"%s"' % text
    labels = set()
    out = []
    i = 0
    while i < len(lines):
        m = re.fullmatch(r"(\.LC\d+):", lines[i])
        if m and i + 1 < len(lines) and lines[i + 1] == want:
            labels.add(m.group(1))
            if out and re.fullmatch(r"\t\.align\s+\d+", out[-1]):
                out.pop()
            i += 2
            continue
        out.append(lines[i])
        i += 1
    if not labels:
        sys.exit("%s: no literal \"%s\"" % (path, text))
    pat = re.compile(r"(?<![\w.])(%s)(?!\w)" % "|".join(re.escape(l) for l in labels))
    out = [pat.sub(symbol, l) for l in out]
    open(path, "w").write("\n".join(out))


if __name__ == "__main__":
    main()
