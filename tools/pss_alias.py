#!/usr/bin/env python3
"""For references by address label (FUN_/d_/s_xxxxxxxx) or by another name to something a C object defines, print
objcopy --redefine-sym arguments per object so they use the defining object's name."""
import subprocess
import sys


def main():
    placement, extern, objs = sys.argv[1], sys.argv[2], sys.argv[3:]
    placed = {}
    for line in open(placement):
        obj, sec, addr = line.split()
        placed[(obj, sec)] = int(addr, 16)
    at = {}
    for o in objs:
        base = o.rsplit("/", 1)[-1]
        out = subprocess.run(["sh4-unknown-linux-gnu-objdump", "-t", o], capture_output=True, text=True).stdout
        for line in out.splitlines():
            p = line.split()
            if len(p) >= 6 and p[1] == "g" and (base, p[-3]) in placed:
                at[placed[(base, p[-3])] + int(p[0], 16)] = p[-1]
    want = {}
    for line in open(extern):
        name, addr = line.split()
        a = int(addr, 16)
        if a in at and at[a] != name:
            want[name] = at[a]
    for o in objs:
        und = subprocess.run(["sh4-unknown-linux-gnu-nm", "-u", o], capture_output=True, text=True).stdout.split()
        args = ["--redefine-sym=%s=%s" % (n, want[n]) for n in und if n in want]
        if args:
            print(o, " ".join(args))


if __name__ == "__main__":
    main()
