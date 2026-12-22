#!/usr/bin/env python3
"""Clone matched one-line definitions onto still-asm functions with the same instructions.
twinclone.py <asm-seg0> <defined.txt> <full-seg0> <outdir> [--lo X] [--hi X] [--nonleaf] [--leaf] [--imm] [--only FILE]
Still-asm functions are the asm tree's minus the build's defined.txt. A twin is a function the build defines in C and whose instructions equal the candidate's
up to pool words and branch targets (--imm: also differing immediates, substituted as numbers). Its one-line
definition is copied with the twin's address and pool symbols replaced by the candidate's; outputs are grouped by the
twin's source (same cflags and asmtree-syms) and only matching clones are kept. Run in nix develop."""
import argparse
import collections
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck
import genfamily

CALL = ("jsr", "jmp", "bsr", "bsrf")
INS = re.compile(r"\.short 0x[0-9a-f]+\t! ([0-9a-f]{8}) (.*)")


def load(path):
    t = open(path).read()
    if "@function" not in t:
        return None
    ins = [m.group(2).strip() for m in INS.finditer(t)]
    pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)
    pool = [("d_%08x" % int(x, 16)) if x.startswith("0x") else x for x in pool]
    return ins, pool


def norm(i):
    i = i.split("!")[0].strip()
    op = i.split()[0]
    if op in ("bt", "bf", "bt/s", "bf/s", "bra", "bsr", "bt.s", "bf.s"):
        return op, []
    if re.match(r"mov\.[lw] 0x[0-9a-f]+,r\d+$", i) or re.match(r"mova 0x[0-9a-f]+,r0$", i):
        return re.sub(r"0x[0-9a-f]+", "P", i), []
    nums = re.findall(r"#?-?\b\d+\b", re.sub(r"\br\d+\b|\bfr\d+\b|\bdr\d+\b|\bxd\d+\b", "", i))
    return re.sub(r"(?<![rd])\b-?\d+\b", "N", i), [int(n.lstrip("#")) for n in nums]


def failing(name, pre, close, good):
    open(name, "w").write("\n".join(pre + [good[x] for x in sorted(good)] + [close, ""]))
    try:
        res = genfamily.clscheck_names(name)
    except SystemExit:
        if len(good) == 1:
            return set(good)
        ks = sorted(good)
        h = len(ks) // 2
        return (failing(name, pre, close, {k: good[k] for k in ks[:h]}) |
                failing(name, pre, close, {k: good[k] for k in ks[h:]}))
    return set(x for x in good if "FUN_" + x in res)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("pruned")
    ap.add_argument("defined")
    ap.add_argument("full")
    ap.add_argument("outdir")
    ap.add_argument("--lo", default="0")
    ap.add_argument("--hi", default="ffffffff")
    ap.add_argument("--nonleaf", action="store_true")
    ap.add_argument("--leaf", action="store_true")
    ap.add_argument("--imm", action="store_true")
    ap.add_argument("--only")
    ap.add_argument("--tag", default="twin")
    a = ap.parse_args()
    lo, hi = int(a.lo, 16), int(a.hi, 16)
    defined = set(l.strip()[4:] for l in open(a.defined) if l.startswith("FUN_"))
    pr = set(os.path.basename(f)[4:12] for f in glob.glob(a.pruned + "/FUN_*.S")) - defined
    excl = set()
    for t in open("research/MMI3GApplication.md"):
        excl.update(re.findall(r"\b0[0-9a-f]{7}\b", t))
    keep = set(open(a.only).read().split()) if a.only else None
    reg = [l.split()[1] for l in open("layout/MMI3GApplication.hnav.cobjects") if l.startswith("split ")]
    defs = {}
    for f in reg:
        if not os.path.exists(f):
            continue
        for i, l in enumerate(open(f, errors="replace")):
            if l.count("{") != l.count("}"):
                continue
            for m in re.finditer(r"\bFUN_(0[0-9a-f]{7})\s*\([^;{]*\)\s*\{", l):
                defs.setdefault(m.group(1), (f, i))
    info = {}
    for f in glob.glob(a.full + "/FUN_*.S"):
        x = os.path.basename(f)[4:12]
        if x in pr and not (lo <= int(x, 16) < hi):
            continue
        if x not in pr and x not in defs:
            continue
        p = load(f)
        if p:
            info[x] = p
    bysig = collections.defaultdict(list)
    for x, (ins, pool) in info.items():
        if x not in pr:
            bysig[tuple(i.split()[0] for i in ins)].append(x)
    srclines = {}
    groups = collections.defaultdict(dict)
    for c in sorted(info):
        if c not in pr or c in excl or (keep is not None and c not in keep):
            continue
        ins, pool = info[c]
        ops = [i.split()[0] for i in ins]
        if a.nonleaf and not any(o in CALL for o in ops):
            continue
        if a.leaf and any(o in CALL for o in ops):
            continue
        cn = [norm(i) for i in ins]
        for t in sorted(bysig.get(tuple(ops), [])):
            tins, tpool = info[t]
            tn = [norm(i) for i in tins]
            if [x[0] for x in tn] != [x[0] for x in cn] or len(tpool) != len(pool):
                continue
            nmap = {}
            ok = True
            for (_, tv), (_, cv) in zip(tn, cn):
                for p, q in zip(tv, cv):
                    if p != q:
                        if nmap.get(p, q) != q:
                            ok = False
                        nmap[p] = q
            if not ok or (nmap and not a.imm):
                continue
            f, li = defs[t]
            if f not in srclines:
                srclines[f] = open(f, errors="replace").read().split("\n")
            line = srclines[f][li]
            smap = {t: c}
            for p, q in zip(tpool, pool):
                m1 = re.match(r"(?:FUN|d|s)_(0[0-9a-f]{7})$", p)
                m2 = re.match(r"(?:FUN|d|s)_(0[0-9a-f]{7})$", q)
                if m1 and m2:
                    if smap.get(m1.group(1), m2.group(1)) != m2.group(1):
                        ok = False
                    smap[m1.group(1)] = m2.group(1)
                elif p != q:
                    ok = False
            if not ok:
                continue
            new = re.sub(r"(?:FUN|d|s)_(0[0-9a-f]{7})(?![0-9a-f])",
                         lambda m: m.group(0)[:-8] + smap.get(m.group(1), m.group(1)), line)
            if nmap:
                new = re.sub(r"(?<![\w.])(-?\d+)\b(?!\.)", lambda m: str(nmap.get(int(m.group(1)), m.group(1))), new)
            if "FUN_" + c not in new:
                continue
            groups[f][c] = new
            break
    os.makedirs(a.outdir, exist_ok=True)
    total = 0
    for f, mem in sorted(groups.items()):
        lines = srclines[f]
        first = next(i for i, l in enumerate(lines) if re.search(r"\bFUN_0[0-9a-f]{7}\s*\([^;{]*\)\s*\{", l))
        pre = lines[:first]
        close = "}" * max(0, sum(l.count("{") - l.count("}") for l in pre))
        name = "%s/%s_%s.cc" % (a.outdir, a.tag, f[len("src/MMI3GApplication/"):].replace("/", "_").rsplit(".", 1)[0])
        good = dict(mem)
        for rnd in range(4):
            if not good:
                break
            bad = failing(name, pre, close, good)
            if not bad:
                break
            for x in bad:
                del good[x]
        if good:
            open(name, "w").write("\n".join(pre + [good[x] for x in sorted(good)] + [close, ""]))
            total += len(good)
            print(name, len(good), "of", len(mem))
        elif os.path.exists(name):
            os.remove(name)
    print("total", total)


if __name__ == "__main__":
    main()
