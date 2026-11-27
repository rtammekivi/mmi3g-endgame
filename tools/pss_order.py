#!/usr/bin/env python3
"""Merge C object lines into the PSSBSSProcess link description in address order and print the link line's input
order: units and objects alternate; the libraries go in before the unit that follows qnx-static, libc before the one
that follows qnx-static2."""
import sys


def main():
    base, extra, members, out = sys.argv[1:5]
    lines = open(base).read().splitlines()
    objs = [l for l in lines if l.startswith("object ")]
    rest = [l for l in lines if not l.startswith("object ")]
    objs += [l for l in open(extra).read().splitlines() if l.startswith("object ")]
    def text_start(line):
        p = line.split()
        spans = dict(zip(p[2::3], p[3::3]))
        return int(spans.get(".text", p[3]), 16)

    objs.sort(key=text_start)
    with open(out, "w") as f:
        f.write("\n".join(rest[:4] + objs + rest[4:]) + "\n")
    member = {}
    for l in open(members):
        p = l.split()
        member[p[0]] = p[1:]
    order = ["units/unit0.o"]
    for i, l in enumerate(objs, 1):
        name = l.split()[1]
        if name == "qnx-static":
            order.append("@LIBS")
        elif name == "qnx-static2":
            order.append("@LIBC")
        else:
            order += member[name]
        order.append("units/unit%d.o" % i)
    print(" ".join(order))


if __name__ == "__main__":
    main()
