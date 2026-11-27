#!/usr/bin/env python3
"""Drop the .gcc_except_table of a GCC assembly file and point the listed functions' LSDA words at the given
symbols, for functions whose tables sit ahead of an earlier object's in the image and so stay in the asm."""
import argparse
import re


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("asm")
    ap.add_argument("bind", help="comma-separated function=symbol")
    args = ap.parse_args()
    bind = dict(b.split("=", 1) for b in filter(None, args.bind.split(",")))
    out, drop, fn, seen = [], False, None, set()
    for line in open(args.asm):
        m = re.match(r"\s*\.section\s+([^,\s]+)", line)
        if m or re.match(r"\s*\.(text|data)\s*$", line):
            drop = bool(m) and m.group(1) == ".gcc_except_table"
        if drop:
            continue
        t = re.match(r"\s*\.type\s+([^,\s]+),\s*@function", line)
        if t:
            fn = t.group(1)
        if re.search(r"\.LLSDA\d+", line):
            if fn not in bind:
                raise SystemExit("%s: no LSDA symbol given for %s" % (args.asm, fn))
            line = re.sub(r"\.LLSDA\d+", bind[fn], line)
            seen.add(fn)
        out.append(line)
    if seen != set(bind):
        raise SystemExit("%s: no LSDA word in %s" % (args.asm, " ".join(sorted(set(bind) - seen))))
    open(args.asm, "w").writelines(out)


if __name__ == "__main__":
    main()
