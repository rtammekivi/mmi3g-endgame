#!/usr/bin/env python3
"""Drop the listed sections of a GCC assembly file, leaving their symbols undefined: what --gc-sections removed from
a -ffunction-sections -fdata-sections object in the original link."""
import argparse
import re


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("asm")
    ap.add_argument("drop", nargs="*", help="section names")
    args = ap.parse_args()
    drop = set(args.drop)
    seen = set()
    out, skip = [], False
    for line in open(args.asm):
        m = re.match(r"\s*\.section\s+([^,\s]+)", line)
        if m or re.match(r"\s*\.(text|data|bss)\s*$", line):
            name = m.group(1) if m else line.split()[0]
            skip = name in drop
            if skip:
                seen.add(name)
                continue
        if not skip:
            out.append(line)
    missing = drop - seen
    if missing:
        raise SystemExit("%s: no section %s" % (args.asm, " ".join(sorted(missing))))
    open(args.asm, "w").writelines(out)


if __name__ == "__main__":
    main()
