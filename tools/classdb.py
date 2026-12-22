#!/usr/bin/env python3
"""Recover MMI3GApplication classes from the firmware: vtables, their constructors and destructors, base classes and
names from Class::method trace strings. Writes layout/MMI3GApplication.classes."""
import collections
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/apps/MMI3GApplication")
BODIES = os.path.join(ROOT, "layout/MMI3GApplication.hnav.bodies")
TEXT = (0x08040000, 0x08040000 + 0x19e9cd4, 0x08040000)
DATA = (0x09a2acd4, 0x09a2acd4 + 0x37fc4c, 0x08041000)
RODATA = 0x093caf60
QUAL = re.compile(r"\b([A-Za-z_]\w*)::(~?[A-Za-z_]\w*|operator\W+)")
TRACE = re.compile(r"^[a-z0-9]+(?:_[a-z0-9]+)*_([A-Z][A-Za-z0-9]*)_([a-z]\w*)$")
SRCFILE = re.compile(r"^(?:.*/)?([A-Z][A-Za-z0-9_]*)\.cpp$")

fw = open(BIN, "rb").read()


def off(a):
    for lo, hi, base in (TEXT, DATA):
        if lo <= a < hi:
            return a - base
    return None


def word(a):
    return struct.unpack_from("<I", fw, off(a))[0]


def cstr(a):
    o = off(a)
    if o is None:
        return None
    e = fw.find(b"\0", o, o + 400)
    if e < 0 or not re.fullmatch(rb"[\x20-\x7e\t\n\r]*", fw[o:e]):
        return None
    return fw[o:e].decode()


def bodies():
    funcs = {}
    cur = None
    for l in open(BODIES):
        k, a, b = l.split()
        if k == "F":
            cur = funcs.setdefault(int(a, 16), [b, []])
        else:
            cur[1].append((int(a, 16), int(b, 16)))
    return funcs


def poolrefs(ranges):
    out = set()
    for lo, hi in ranges:
        if not TEXT[0] <= lo < RODATA:
            continue
        for pc in range(lo, hi - 1, 2):
            op = struct.unpack_from("<H", fw, off(pc))[0]
            if op >> 12 == 0xD:
                out.add(word((pc & ~3) + 4 + (op & 0xFF) * 4))
    return out


def vtables(starts):
    words = []
    for lo, hi in ((RODATA, TEXT[1]), DATA[:2]):
        for a in range(lo, hi - 3, 4):
            words.append((a, word(a)))
    def code(v):
        return TEXT[0] <= v < RODATA and not v & 1

    res = []
    i = 0
    while i < len(words) - 2:
        a, v = words[i]
        if v == 0 and words[i + 1][1] == 0 and words[i + 2][1] in starts:
            group = []
            j = i
            while j < len(words) - 2 and words[j + 1][1] == 0 and code(words[j + 2][1]):
                top = words[j][1] - (1 << 32) if words[j][1] >> 31 else words[j][1]
                if group and not -0x10000 < top < 0:
                    break
                k = j + 2
                while k < len(words) and code(words[k][1]):
                    k += 1
                group.append((-top, words[j + 2][0], [words[x][1] for x in range(j + 2, k)]))
                j = k
            res.append((a, group))
            i = j
        else:
            i += 1
    return res


def main():
    funcs = bodies()
    starts = set(funcs)
    refs = {f: poolrefs(r) for f, (_, r) in funcs.items()}
    groups = vtables(starts)
    vts = [(g[0][1], g[0][2]) for _, g in groups]
    byp = dict(vts)
    sub = {p: g[0][1] for _, g in groups for _, p, _ in g}

    names = {}
    for f, rs in refs.items():
        hits = set()
        for s in filter(None, map(cstr, rs)):
            for pat in (QUAL, TRACE, SRCFILE):
                m = pat.search(s)
                if m:
                    hits.add((m.group(1), m.group(2) if pat.groups > 1 else None))
                    break
        classes = {c for c, _ in hits}
        if len(classes) == 1:
            methods = {m for _, m in hits if m}
            names[f] = (classes.pop(), methods.pop() if len(methods) == 1 else None)

    owner = collections.defaultdict(set)
    uses = collections.defaultdict(set)
    for f, rs in refs.items():
        for a in rs:
            if a in sub:
                owner[sub[a]].add(f)
                uses[f].add(sub[a])

    slots = collections.Counter(f for _, fns in vts for f in set(fns))
    parent = {}
    cls = {}
    for p, fns in vts:
        cands = collections.Counter()
        for f in owner[p]:
            for callee in refs[f]:
                for q in uses.get(callee, ()):
                    b = byp[q]
                    if q == p or len(b) > len(fns):
                        continue
                    share = sum(1 for i in range(2, len(b)) if b[i] == fns[i])
                    if share or len(b) == 2:
                        cands[q] += 1 + share
        best = cands.most_common(2)
        if best and (len(best) == 1 or best[0][1] > best[1][1]):
            parent[p] = best[0][0]
        votes = collections.Counter()
        for f in owner[p]:
            if f in names:
                votes[names[f][0]] += 3
        for f in fns:
            if slots[f] == 1 and f in names:
                votes[names[f][0]] += 1
        best = votes.most_common(2)
        if best and (len(best) == 1 or best[0][1] > best[1][1]):
            cls[p] = best[0][0]

    out = open(sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "layout/MMI3GApplication.classes"), "w")
    for start, group in groups:
        p = group[0][1]
        line = "vtable %08x %s %08x" % (p, cls.get(p, "-"), start)
        if p in parent:
            line += " : %08x" % parent[p]
        out.write(line + "\n")
        out.write("  ctor " + " ".join("%08x" % f for f in sorted(owner[p])) + "\n")
        for top, q, fns in group:
            out.write("  slots %d %08x " % (top, q) + " ".join("%08x" % f for f in fns) + "\n")
    for f in sorted(names):
        c, m = names[f]
        out.write("name %08x %s::%s\n" % (f, c, m or "?"))
    print(len(vts), "vtables,", len(cls), "named,", len(parent), "with base,", len(names), "functions named")


if __name__ == "__main__":
    main()
