#!/usr/bin/env python3
"""Clone matched generated blocks onto still-asm functions with the same instructions.
twinblock.py <asm-seg0> <defined.txt> <full-seg0> <outdir> [--lo X] [--hi X] [--nonleaf] [--imm] [--only FILE]
Like twinclone.py, for twins defined by a multi-line block of a generated source: the blank-line separated paragraphs
that name the twin's address (or the address in an asmtree-syms key mapped to it) and their asmtree-syms entries are
copied with the twin's address, its pool addresses and its other member names replaced by the candidate's. Outputs
are grouped by the twin's source; only matching clones that define no address outside the candidates are kept."""
import argparse
import collections
import glob
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck
import twinclone

HEX = re.compile(r"(?<![0-9])0[89][0-9a-f]{6}(?![0-9a-f])")


def ident_hexes(par):
    s = re.sub(r'"[^"\n]*"', '""', par)
    return set(m.group(1) for m in re.finditer(r"\b[A-Za-z_]\w*?(0[89][0-9a-f]{6})\b", s))


class Src:
    def __init__(self, f):
        t = open(f, errors="replace").read()
        self.cflags = re.search(r"^/\* (?:asmtree-)?cflags: .* \*/$", t, re.M)
        self.cflags = self.cflags.group(0) if self.cflags else ""
        m = re.search(r"/\* asmtree-syms: (.*?) \*/", t, re.S)
        self.syms = m.group(1).split() if m else []
        body = re.sub(r"^/\* (?:asmtree-)?cflags: .* \*/\n?", "", t, flags=re.M)
        body = re.sub(r"/\* asmtree-syms: .*? \*/\n?", "", body, flags=re.S)
        self.pars = [p for p in re.split(r"\n\s*\n", body) if p.strip()]
        self.hexes = [ident_hexes(p) for p in self.pars]
        first = next((i for i, h in enumerate(self.hexes) if h), len(self.pars))
        self.pre = self.pars[:first]
        self.gsyms = [s for s in self.syms if not HEX.search(s.split("=")[0])]

    def block(self, t):
        ids = set(h for s in self.syms if s.endswith("=0x" + t) for h in HEX.findall(s.split("=")[0]))
        if any('"FUN_%s"' % t in p for p in self.pars):
            ids.add(t)
        if not ids:
            return None
        pars = [p for p, h in zip(self.pars, self.hexes) if h & ids and p not in self.pre]
        syms = [s for s in self.syms if (set(HEX.findall(s.split("=")[0])) & ids) or s.endswith("=0x" + t)]
        if not pars or sum(p.count("\n") + 1 for p in pars) > 200:
            return None
        return ids, pars, syms


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("pruned")
    ap.add_argument("defined")
    ap.add_argument("full")
    ap.add_argument("outdir")
    ap.add_argument("--lo", default="0")
    ap.add_argument("--hi", default="ffffffff")
    ap.add_argument("--nonleaf", action="store_true")
    ap.add_argument("--imm", action="store_true")
    ap.add_argument("--only")
    a = ap.parse_args()
    lo, hi = int(a.lo, 16), int(a.hi, 16)
    defined = set(l.strip()[4:] for l in open(a.defined) if l.startswith("FUN_"))
    pr = set(os.path.basename(f)[4:12] for f in glob.glob(a.pruned + "/FUN_*.S")) - defined
    excl = set()
    for t in open("research/MMI3GApplication.md"):
        excl.update(re.findall(r"\b0[0-9a-f]{7}\b", t))
    keep = set(open(a.only).read().split()) if a.only else None
    cands = set(x for x in pr if lo <= int(x, 16) < hi and x not in excl and (keep is None or x in keep))
    reg = [l.split()[1] for l in open("layout/MMI3GApplication.hnav.cobjects") if l.startswith("split ")]
    owner = {}
    for f in reg:
        if not os.path.exists(f):
            continue
        t = open(f, errors="replace").read()
        for x in set(re.findall(r'"FUN_(0[89][0-9a-f]{6})"\)', t)) | set(re.findall(r"=0x(0[89][0-9a-f]{6})\b", t)):
            if x in defined:
                owner.setdefault(x, f)
    info = {}
    for f in glob.glob(a.full + "/FUN_*.S"):
        x = os.path.basename(f)[4:12]
        if x not in cands and x not in owner:
            continue
        p = twinclone.load(f)
        if p:
            info[x] = p
    bysig = collections.defaultdict(list)
    for x, (ins, pool) in info.items():
        if x in owner:
            bysig[tuple(i.split()[0] for i in ins)].append(x)
    srcs = {}
    groups = collections.defaultdict(dict)
    for c in sorted(cands):
        if c not in info:
            continue
        ins, pool = info[c]
        ops = [i.split()[0] for i in ins]
        if a.nonleaf and not any(o in twinclone.CALL for o in ops):
            continue
        cn = [twinclone.norm(i) for i in ins]
        for t in sorted(bysig.get(tuple(ops), [])):
            tins, tpool = info[t]
            tn = [twinclone.norm(i) for i in tins]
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
            f = owner[t]
            if f not in srcs:
                srcs[f] = Src(f)
            b = srcs[f].block(t)
            if not b:
                continue
            ids, pars, syms = b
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
            allids = set(h for p in pars for h in ident_hexes(p)) | ids
            for k, h in enumerate(sorted(allids - set(smap))):
                smap[h] = "%x" % (10 + k % 6) + c[1:]
            sub = lambda s: HEX.sub(lambda m: smap.get(m.group(0), m.group(0)), s)
            text = "\n\n".join(sub(p) for p in pars)
            if nmap:
                text = re.sub(r"(?<![\w.])(-?\d+)\b(?!\.)", lambda m: str(nmap.get(int(m.group(1)), m.group(1))), text)
            groups[f][c] = (text, [sub(s) for s in syms])
            break
    os.makedirs(a.outdir, exist_ok=True)
    total = 0
    for f, mem in sorted(groups.items()):
        s = srcs[f]
        name = "%s/blk_%s.cc" % (a.outdir, f[len("src/MMI3GApplication/"):].replace("/", "_").rsplit(".", 1)[0])

        def write(good):
            ss = s.gsyms + [y for x in sorted(good) for y in good[x][1]]
            head = [s.cflags] + (["/* asmtree-syms: %s */" % " ".join(ss)] if ss else [])
            open(name, "w").write("\n".join(head) + "\n" + "\n\n".join(s.pre + [good[x][0] for x in sorted(good)]) + "\n")

        def failing(good):
            write(good)
            try:
                res = genfamily_check(name)
            except SystemExit:
                if len(good) == 1:
                    return set(good)
                ks = sorted(good)
                h = len(ks) // 2
                return failing({k: good[k] for k in ks[:h]}) | failing({k: good[k] for k in ks[h:]})
            bad = set()
            for x in good:
                if "FUN_" + x in res[0] or x not in res[1]:
                    bad.add(x)
            for y in res[1]:
                if y not in cands:
                    owners = set(x for x in good if y in good[x][0] or any(y in z for z in good[x][1]))
                    bad |= owners or set(good)
            return bad

        good = dict(mem)
        for rnd in range(5):
            if not good:
                break
            bad = failing(good)
            if not bad:
                break
            for x in bad:
                good.pop(x, None)
        if good and failing(good):
            base = name
            for x in sorted(good):
                name = base[:-3] + "_" + x + ".cc"
                if not failing({x: good[x]}):
                    write({x: good[x]})
                    total += 1
                    print(name, 1, "of", len(mem), x, flush=True)
            name = base
            if os.path.exists(name):
                os.remove(name)
        elif good:
            write(good)
            total += len(good)
            print(name, len(good), "of", len(mem), " ".join(sorted(good)), flush=True)
        elif os.path.exists(name):
            os.remove(name)
    print("total", total)


def genfamily_check(path):
    import io
    import contextlib
    buf = io.StringIO()
    keep = path + ".s"
    with contextlib.redirect_stdout(buf):
        try:
            ok = clscheck.check(path, keep, True)
        except Exception:
            sys.exit(1)
    t = buf.getvalue()
    if "error" in t or (not ok and "differs" not in t):
        print(t[:1500])
        sys.exit(1)
    secs = set(re.findall(r"\.section\t\.text\.FUN_(0[0-9a-f]{7}),", open(keep).read())) if os.path.exists(keep) else set()
    return set(re.findall(r"differs: (FUN_[0-9a-f]{8})", t)), secs


if __name__ == "__main__":
    main()
