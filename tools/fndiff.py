#!/usr/bin/env python3
"""Show where a compiled function first differs from the firmware: fndiff.py <renamed.s from clscheck -s> <FUN_xxxxxxxx>.
Prints both instruction streams (original from the asm tree) side by side around the first difference."""
import os
import re
import subprocess
import sys
import tempfile

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")


def ours(s_path, name):
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run(["sh4-unknown-linux-gnu-as", "-little", "--isa=sh4", "-o", tmp + "/r.o", s_path], check=True)
        out = subprocess.run(["sh4-unknown-linux-gnu-objdump", "-d", "-r", "--section=.text." + name, tmp + "/r.o"],
                             capture_output=True, text=True).stdout
    ins = []
    for l in out.splitlines():
        m = re.match(r"\s+[0-9a-f]+:\t[0-9a-f]{2} [0-9a-f]{2}\s+\t(.*)", l)
        if m:
            ins.append(re.sub(r"\s+", " ", m.group(1).split("!")[0].strip()))
    return ins


def orig(name):
    t = open(D + name + ".S").read()
    return [re.sub(r"\s+", " ", m.group(1).split("!")[0].strip()) for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]


def norm(s):
    s = s.replace("/", ".")
    s = re.sub(r"^(bt|bf|bra|bt\.s|bf\.s)\s+\S+.*$", r"\1 L", s)
    s = re.sub(r"^mov\.([lw]) .*,(r\d+)$", r"mov.\1 P,\2", s)
    return s


def main():
    a, b = ours(sys.argv[1], sys.argv[2]), orig(sys.argv[2])
    n = min(len(a), len(b))
    k = next((i for i in range(n) if norm(a[i]) != norm(b[i])), n)
    print("ours %d insns, original %d, first diff at %d" % (len(a), len(b), k))
    for i in range(max(0, k - 6), min(max(len(a), len(b)), k + 10)):
        x = a[i] if i < len(a) else ""
        y = b[i] if i < len(b) else ""
        print("%4d %s %-34s %s" % (i, "*" if norm(x) != norm(y) else " ", x, y))


if __name__ == "__main__":
    main()
