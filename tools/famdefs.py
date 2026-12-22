#!/usr/bin/env python3
"""famdefs.py <stale-asm/seg0> <lo> <hi>: candidate list (out/cand.txt) of asm addresses in [lo,hi) that no registered
source defines (asmtree-syms aliases, `__asm__("FUN_x")` definitions with a body, `FUN_x(...) {`) and no parked list names."""
import glob
import os
import re
import sys

d, lo, hi = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
reg = set()
for l in open("layout/MMI3GApplication.hnav.cobjects"):
    p = l.split()
    if len(p) == 2 and p[0] == "split":
        reg.add(p[1])
defs = set()
for f in glob.glob("src/MMI3GApplication/**/*.cc", recursive=True) + glob.glob("src/MMI3GApplication/**/*.c", recursive=True):
    if f not in reg:
        continue
    t = open(f).read()
    for m in re.finditer(r"=0x(0[0-9a-f]{7})", t):
        defs.add(m.group(1))
    lines = t.split("\n")
    names = set()
    for i, l in enumerate(lines):
        s = l.strip()
        sig = None
        if s == "{" and i:
            sig = lines[i - 1]
        elif s.endswith("{") and "(" in s and "=" not in s.split("(")[0]:
            sig = s
        if sig:
            nm = re.match(r"[^(]*?(\w+)\s*\(", sig)
            if nm:
                names.add(nm.group(1))
    for l in lines:
        m = re.search(r"__asm__\(\"FUN_(0[0-9a-f]{7})\"\)\s*(;|\{)", l)
        if m:
            nm = re.match(r"[^(]*?(\w+)\s*\(", l)
            if m.group(2) == "{" or (nm and nm.group(1) in names):
                defs.add(m.group(1))
        for m in re.finditer(r"FUN_(0[0-9a-f]{7})\([^;]*\)\s*\{", l):
            defs.add(m.group(1))
park = set()
for f in glob.glob("src/MMI3GApplication/**/*.park", recursive=True) + glob.glob("src/MMI3GApplication/**/parked*.cc", recursive=True):
    park.update(re.findall(r"\b0[0-9a-f]{7}\b", open(f).read()))
md = open("research/MMI3GApplication.md").read()
for para in re.split(r"\n(?=- )", md):
    if "Parked" in para[:40]:
        park.update(re.findall(r"\b0[0-9a-f]{7}\b", para))
out = []
for f in sorted(glob.glob(d + "/FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if lo <= int(a, 16) < hi and a not in defs and a not in park and "%08x" % (int(a, 16) - 4) not in defs:
        out.append(a)
open(os.environ.get("CAND_OUT", "out/cand.txt"), "w").write("\n".join(out) + "\n")
print(len(out), "candidates;", len(defs), "defs;", len(park), "parked")
