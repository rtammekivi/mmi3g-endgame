#!/usr/bin/env python3
"""Cluster still-asm functions by instruction signature. fam2cluster.py <lo> <hi> [minsize] (hex addresses, asm dir from GEN_ASM)."""
import collections
import glob
import os
import re
import sys

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
mode = os.environ.get("SIGMODE", "mn")

txt = ""
for f in ["research/MMI3GApplication.md"] + glob.glob("src/MMI3GApplication/**/*.park", recursive=True):
    txt += open(f).read()
parked = set(re.findall(r"\b0?8[0-9a-f]{6}\b", txt))
parked = set(("0" + p)[-8:] for p in parked)


excl = set()
if os.environ.get("EXCL"):
    for x in open(os.environ["EXCL"]).read().split():
        excl.add(x)
        excl.add("%08x" % (int(x, 16) + 4))


def norm(s):
    s = s.split("!")[0].strip()
    m = s.split()[0]
    if mode == "mn":
        return m
    ops = s[len(m):].strip()
    ops = re.sub(r"0x[0-9a-f]+", "N", ops)
    ops = re.sub(r"-?\d+", "N", ops)
    return m + " " + ops


clusters = collections.defaultdict(list)
for f in sorted(glob.glob(D + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if not lo <= int(a, 16) < hi or a in parked or a in excl:
        continue
    t = open(f).read()
    ins = [m.group(1).strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]
    if not ins:
        continue
    clusters[tuple(norm(i) for i in ins)].append(a)

rows = sorted(clusters.items(), key=lambda kv: (len(kv[0]), -len(kv[1])))
for sig, ms in rows:
    if len(ms) >= int(sys.argv[3] if len(sys.argv) > 3 else 2):
        print(len(sig), len(ms), " ".join(ms[:int(os.environ.get("NSHOW", "6"))]))
tot = sum(len(v) for v in clusters.values())
print("total", tot, "clusters", len(clusters), file=sys.stderr)
