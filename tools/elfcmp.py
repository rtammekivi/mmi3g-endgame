#!/usr/bin/env python3
"""Compare two ELF executables function by function (by .symtab), then the remaining bytes."""
import struct
import subprocess
import sys

OBJDUMP = sys.argv[3] if len(sys.argv) > 3 else "sh4-unknown-linux-gnu-objdump"


def load(path):
    d = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, = struct.unpack_from("<H", d, 0x30)
    sh = [struct.unpack_from("<10I", d, shoff + 40 * i) for i in range(shnum)]
    syms = {}
    for s in sh:
        if s[1] != 2:
            continue
        strtab = sh[s[6]]
        for i in range(s[5] // 16):
            n, v, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, s[4] + 16 * i)
            if info & 15 == 2 and size and 0 < shndx < shnum:
                sec = sh[shndx]
                name = d[strtab[4] + n:d.index(b"\0", strtab[4] + n)].decode()
                syms[name] = (v, d[sec[4] + v - sec[3]:sec[4] + v - sec[3] + size])
    return d, syms


def dis(blob, addr):
    import tempfile
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(blob)
        f.flush()
        out = subprocess.run([OBJDUMP, "-D", "-b", "binary", "-m", "sh4", "-EL", "--adjust-vma=%#x" % addr, f.name],
                             capture_output=True, text=True).stdout
    return [l.split("\t", 1)[1] if "\t" in l else l for l in out.splitlines() if l.startswith(" ") and ":" in l]


def main():
    a, sa = load(sys.argv[1])
    b, sb = load(sys.argv[2])
    same = 0
    for name, (va, ba) in sorted(sa.items(), key=lambda x: x[1][0]):
        if name not in sb:
            print("%s: missing" % name)
            continue
        vb, bb = sb[name]
        if ba == bb and va == vb:
            same += 1
            continue
        print("%s: differs (%#x/%d vs %#x/%d)" % (name, va, len(ba), vb, len(bb)))
        x, y = dis(ba, va), dis(bb, vb)
        for i in range(max(len(x), len(y))):
            p = x[i] if i < len(x) else ""
            q = y[i] if i < len(y) else ""
            print("%s %-50s | %s" % (" " if p == q else "*", p, q))
    print("functions identical: %d of %d" % (same, len(sa)))
    if a == b:
        print("files identical")
    else:
        n = sum(1 for i in range(min(len(a), len(b))) if a[i] != b[i])
        print("files differ: sizes %d/%d, %d differing bytes in common length" % (len(a), len(b), n))


if __name__ == "__main__":
    main()
