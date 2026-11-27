#!/usr/bin/env python3
"""Merge C object lines into a link description in .text order and print the link line's input order: units and
objects alternate. An object named @X stands for whatever the build script links there (a library, say)."""
import sys


def main():
    base, extra, members, out = sys.argv[1:5]
    lines = open(base).read().splitlines()
    objs = [l for l in lines if l.startswith("object ")]
    objs += [l for l in open(extra).read().splitlines() if l.startswith("object ")]

    def text_start(line):
        p = line.split()
        spans = dict(zip(p[2::3], p[3::3]))
        return int(spans.get(".text", p[3]), 16)

    objs.sort(key=text_start)
    with open(out, "w") as f:
        done = False
        for l in lines:
            if l.startswith("object "):
                continue
            if not done and not l.startswith(("#", "section ")):
                f.write("\n".join(objs) + "\n")
                done = True
            f.write(l + "\n")
    member = {}
    for l in open(members):
        p = l.split()
        member[p[0]] = p[1:]
    order = ["units/unit0.o"]
    for i, l in enumerate(objs, 1):
        name = l.split()[1]
        order += [name] if name.startswith("@") else member[name]
        order.append("units/unit%d.o" % i)
    print(" ".join(order))


if __name__ == "__main__":
    main()
