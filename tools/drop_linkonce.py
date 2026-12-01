#!/usr/bin/env python3
"""Drop the .gnu.linkonce sections of a GCC assembly file except the listed ones, leaving their symbols undefined
weak references, for inline functions, vtables and typeinfo whose kept copy came from an earlier object."""
import argparse
import re


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("asm")
    ap.add_argument("keep", nargs="?", default="",
                    help="comma-separated section suffixes to keep, old=new to keep one under another symbol name")
    args = ap.parse_args()
    keep = dict(k.split("=", 1) if "=" in k else (k, None) for k in filter(None, args.keep.split(",")))
    out, drop, rename = [], False, None
    for line in open(args.asm):
        m = re.match(r"\s*\.section\s+([^,\s]+)", line)
        if m or re.match(r"\s*\.(text|data)\s*$", line):
            lo = re.match(r"\.gnu\.linkonce\.[a-z]+\.(.+)", m.group(1) if m else "")
            drop = bool(lo) and lo.group(1) not in keep
            rename = (lo.group(1), keep[lo.group(1)]) if lo and keep.get(lo.group(1)) else None
            if drop:
                continue
            if rename:
                line = line.replace(m.group(1), m.group(1)[:-len(rename[0])] + rename[1], 1)
        if drop and not re.match(r"\s*\.(weak|local|comm|lcomm)\s", line):
            continue
        if rename and not m:
            if re.match(r"\s*\.weak\s", line):
                out.append(line)
            line = re.sub(r"(?<![\w.$])%s(?![\w.$])" % re.escape(rename[0]), rename[1], line)
        out.append(line)
    open(args.asm, "w").writelines(out)


if __name__ == "__main__":
    main()
