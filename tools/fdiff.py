#!/usr/bin/env python3
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from asmtree import disassemble, load_layout


def main():
    ap = argparse.ArgumentParser(description="Compare two builds of a binary per function and string")
    ap.add_argument("gendir")
    ap.add_argument("a")
    ap.add_argument("b")
    ap.add_argument("--dis", action="store_true", help="side-by-side disassembly of differing functions")
    args = ap.parse_args()
    parts, regions, slots = load_layout(args.gendir)
    x, y = open(args.a, "rb").read(), open(args.b, "rb").read()
    if len(x) != len(y):
        sys.exit("sizes differ: %d vs %d" % (len(x), len(y)))
    diff = [i for i in range(len(x)) if x[i] != y[i]] if x != y else []
    if not diff:
        print("identical")
        return
    offsets = {label: (off, base, size) for label, off, base, size in parts}
    owners = []
    for name, (label, a, b) in slots.items():
        off, base, size = offsets[label]
        owners.append((a - base + off, b - base + off, name, label, a))
    owners.sort()
    hits = {}
    for i in diff:
        for s, e, name, label, a in owners:
            if s <= i < e:
                hits.setdefault(name, []).append(i)
                break
        else:
            hits.setdefault("(unattributed)", []).append(i)
    for name, idx in sorted(hits.items(), key=lambda kv: kv[1][0]):
        print("%-40s %5d bytes differ" % (name, len(idx)))
        if args.dis and name in slots and not name.startswith("s_"):
            label, a, b = slots[name]
            off, base, size = offsets[label]
            da = disassemble(x[a - base + off:b - base + off], a)
            db = disassemble(y[a - base + off:b - base + off], a)
            addrs = sorted(set(da) | set(db))
            changed = [k for k, addr in enumerate(addrs) if da.get(addr) != db.get(addr)]
            show = sorted({j for k in changed for j in range(k - 3, k + 4) if 0 <= j < len(addrs)})
            prev = None
            for k in show:
                if prev is not None and k != prev + 1:
                    print("  ...")
                addr = addrs[k]
                l, r = da.get(addr, ""), db.get(addr, "")
                print("  %s %08x %-44s | %s" % (" " if l == r else "*", addr, l, r))
                prev = k


if __name__ == "__main__":
    main()
