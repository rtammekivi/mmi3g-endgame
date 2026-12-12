#!/usr/bin/env python3
"""Define address names (s_/d_/FUN_xxxxxxxx) that fall inside a placed C object's section as globals of that object.

cobjsym.py <placement.txt> <need.txt> <objdir>: for each name in need.txt whose address lies in a section of a placed
object, adds the symbol to that object with objcopy and drops the name from need.txt, so linkasm does not look for it
in the asm units (a literal a C object emitted that another C object reaches by address)."""
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
from objmatch import sections

ADDR_NAME = re.compile(r"^(?:FUN|d|s)_([0-9a-f]{8})$")


def main():
    placement, need, objdir = sys.argv[1:4]
    spans = []
    for line in open(placement):
        obj, sec, addr = line.split()
        secs = {s[0]: s for s in sections(open(os.path.join(objdir, obj), "rb").read())}
        if sec in secs:
            spans.append((int(addr, 16), int(addr, 16) + secs[sec][6], obj, sec))
    keep, add = [], {}
    for line in open(need).read().splitlines():
        m = ADDR_NAME.match(line.split()[0]) if line.split() else None
        hit = None
        if m:
            a = int(m.group(1), 16)
            hit = next((s for s in spans if s[0] <= a < s[1]), None)
        if hit:
            add.setdefault(hit[2], []).append("%s=%s:0x%x,global" % (line.split()[0], hit[3], a - hit[0]))
        else:
            keep.append(line)
    for obj, syms in add.items():
        args = [x for s in syms for x in ("--add-symbol", s)]
        subprocess.run(["sh4-unknown-linux-gnu-objcopy"] + args + [os.path.join(objdir, obj)], check=True)
    open(need, "w").write("".join(l + "\n" for l in keep))


if __name__ == "__main__":
    main()
