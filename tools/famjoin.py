#!/usr/bin/env python3
"""famjoin.py <out.cc> <variants.txt> <passing.cc> [<variants.txt> <passing.cc> ...]: join famtry outputs into one source,
dropping each shared head after the first and any line that repeats an earlier line of the joined file when it is an
`extern` declaration."""
import sys

args = sys.argv[2:]
out = []
seen = set()
for i in range(0, len(args), 2):
    head = open(args[i]).read().split("//---\n")[0]
    body = open(args[i + 1]).read()
    assert body.startswith(head)
    text = body[len(head):]
    if i == 0:
        out.append(head)
    for line in text.split("\n"):
        if line.startswith("extern ") and line in seen:
            continue
        seen.add(line)
        out.append(line + "\n")
open(sys.argv[1], "w").write("".join(out).rstrip("\n") + "\n")
