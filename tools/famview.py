#!/usr/bin/env python3
"""famview.py <asm/seg0> addr...: asm of each function without the prologue/epilogue save/restore noise, pool inline."""
import re
import sys

d = sys.argv[1]
NOISE = re.compile(r"^(mov\.l r\d+,@-r15|mov\.l @r15\+,r\d+|sts\.l pr,@-r15|lds\.l @r15\+,pr|mov r15,r14|mov r14,r15|nop)$")
for a in sys.argv[2:]:
    t = open("%s/FUN_%s.S" % (d, a)).read()
    ins = [m.group(1).strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]
    pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)
    out = []
    for i in ins:
        i = re.sub(r"0x[0-9a-f]+,", ",", i) if "! " not in i else re.sub(r"0x[0-9a-f]+,(r\d+) ! ", r"=\1 ", i)
        if NOISE.match(i.split("!")[0].strip()):
            continue
        out.append(i)
    print("== %s (%d insns) pool: %s" % (a, len(ins), " ".join(pool)))
    print("   " + " | ".join(out))
