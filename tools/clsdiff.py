#!/usr/bin/env python3
"""tools/clsdiff.py <source> [FUN_xxxxxxxx...]: clscheck, then for each differing function a side-by-side
disassembly (ours | firmware) with the first diverging line marked '*'."""
import difflib
import os
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck
import liftstraight as ls
from classdb import fw, off

OBJDUMP = "sh4-unknown-linux-gnu-objdump"


def dis(data):
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(data)
        f.flush()
        out = subprocess.run([OBJDUMP, "-D", "-b", "binary", "-m", "sh", "-EL", f.name], capture_output=True,
                             text=True).stdout
    lines = []
    for l in out.split("\n"):
        m = re.match(r"\s*([0-9a-f]+):\t(?:[0-9a-f]{2} )+\s*\t(.*)", l)
        if m:
            lines.append((int(m.group(1), 16), m.group(2).replace("\t", " ")))
    return lines


def main():
    src = sys.argv[1]
    only = set(sys.argv[2:])
    with tempfile.TemporaryDirectory() as tmp:
        keep = tmp + "/k.s"
        clscheck.check(src, keep, False)
        s = open(keep).read()
        subprocess.run(["sh4-unknown-linux-gnu-as", "-little", "--isa=sh4", "-o", tmp + "/r.o", keep], check=True)
        secs = ls.sections(tmp + "/r.o", OBJDUMP)
    for n in re.findall(r"\.section\t\.text\.(FUN_[0-9a-f]{8}),", s):
        if only and n not in only:
            continue
        a = int(n[4:], 16)
        got = secs.get(n)
        if got is None:
            print('missing', n)
            continue
        want = fw[off(a):off(a) + len(got) + 2]
        if ls.same(got, want) or got == want[:len(got)]:
            print("match", n)
            continue
        g = dis(bytes(got))
        w = dis(bytes(want))
        print("==", n, len(got), "bytes")
        sm = difflib.SequenceMatcher(None, [x[1] for x in g], [x[1] for x in w], autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            for k in range(max(i2 - i1, j2 - j1)):
                l = g[i1 + k][1] if i1 + k < i2 else ""
                r = w[j1 + k][1] if j1 + k < j2 else ""
                print("%s %-34s | %s" % (" " if tag == "equal" else "*", l, r))


if __name__ == "__main__":
    main()
