#!/usr/bin/env python3
"""Cluster still-asm functions of an address range by mnemonic signature: famcluster.py <asm/seg0> <lo> <hi> [maxinsns]
Prints clusters (size, insn count, example addresses), largest first; writes out/clusters.txt and the candidate list out/cand.txt."""
import glob
import os
import re
import sys
from collections import defaultdict

d, lo, hi = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
mx = int(sys.argv[4]) if len(sys.argv) > 4 else 10000
excl = set()
for t in open("research/MMI3GApplication.md"):
    excl.update(re.findall(r"\b0[0-9a-f]{7}\b", t))
for f in glob.glob("src/MMI3GApplication/**/*.park", recursive=True) + glob.glob("src/MMI3GApplication/**/parked.cc", recursive=True):
    excl.update(re.findall(r"\b0[0-9a-f]{7}\b", open(f).read()))
defs = set()
for f in glob.glob("src/MMI3GApplication/**/*.cc", recursive=True):
    t = open(f).read()
    defs.update(re.findall(r"=0x(0[0-9a-f]{7})", t))
    defs.update(re.findall(r"FUN_(0[0-9a-f]{7})", t))
fam = defaultdict(list)
n = 0
for f in sorted(glob.glob(d + "/FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if not (lo <= int(a, 16) < hi) or a in excl:
        continue
    t = open(f).read()
    if "@function" not in t:
        continue
    ins = [m.group(1).strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]
    if len(ins) > mx:
        continue
    fam[tuple(i.split()[0] for i in ins)].append((a, a in defs))
    n += 1
print(n, "functions", len(fam), "signatures")
rows = sorted(fam.items(), key=lambda kv: (-len(kv[1]), len(kv[0])))
with open("out/clusters.txt", "w") as o:
    for sig, mem in rows:
        o.write("%d %d %s\n" % (len(mem), len(sig), " ".join(a + ("*" if s else "") for a, s in mem)))
print("clusters >=2:", sum(1 for s, m in rows if len(m) >= 2), "functions in them:", sum(len(m) for s, m in rows if len(m) >= 2))
