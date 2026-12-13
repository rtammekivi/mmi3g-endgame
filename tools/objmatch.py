#!/usr/bin/env python3
import argparse
import struct
import subprocess
import tempfile
import sys


def v2o(d, addr):
    ph = struct.unpack_from("<I", d, 0x1C)[0]
    for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
        t, off, va, _, fs, _, _, _ = struct.unpack_from("<8I", d, ph + 32 * i)
        if t == 1 and va <= addr < va + fs:
            return off + addr - va
    sys.exit("%#x is not in a loaded segment" % addr)


def disasm(blob, addr):
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(blob)
        f.flush()
        out = subprocess.run(["sh4-unknown-linux-gnu-objdump", "-D", "-z", "-b", "binary", "-m", "sh4", "-EL",
                              "--adjust-vma=%#x" % addr, f.name], capture_output=True, text=True, check=True).stdout
    return [l.split(":", 1)[1].strip() for l in out.splitlines() if l.startswith(" ") and ":" in l]


def sections(o):
    shoff = struct.unpack_from("<I", o, 0x20)[0]
    shnum, shstrndx = struct.unpack_from("<HH", o, 0x30)
    hdrs = [struct.unpack_from("<10I", o, shoff + 40 * i) for i in range(shnum)]
    strtab = hdrs[shstrndx]
    name = lambda n: o[strtab[4] + n:o.index(b"\0", strtab[4] + n)].decode()
    return [(name(h[0]),) + h for h in hdrs]


def symbols(o, secs):
    for s in secs:
        if s[2] == 2:
            strs = secs[s[7]]
            for i in range(s[6] // 16):
                nm, val, size, info, other, shndx = struct.unpack_from("<IIIBBH", o, s[5] + 16 * i)
                n = o[strs[5] + nm:o.index(b"\0", strs[5] + nm)].decode()
                yield i, n, val, size, info, shndx


def main():
    ap = argparse.ArgumentParser(description="Lay out an object's code sections from an address and compare with the firmware")
    ap.add_argument("binary")
    ap.add_argument("object")
    ap.add_argument("addr", type=lambda s: int(s, 16))
    ap.add_argument("-v", action="store_true", help="list identical functions too")
    ap.add_argument("--dis", action="append", default=[], help="print a side-by-side disassembly of this function")
    ap.add_argument("--bodies", help="layout .bodies file: place each function at the next original function start")
    ap.add_argument("--map", help="append 'object section address size identical' lines for each placed function")
    ap.add_argument("--window", type=int, default=12, help="functions to look ahead for ones the link removed")
    ap.add_argument("--start", help="function placed at addr; earlier sections are skipped")
    args = ap.parse_args()
    d = open(args.binary, "rb").read()
    o = open(args.object, "rb").read()
    secs = sections(o)
    syms = list(symbols(o, secs))
    relocs = {}
    for s in secs:
        if s[2] == 4:
            tgt = s[8]
            for i in range(s[6] // 12):
                off, info, _ = struct.unpack_from("<IIi", o, s[5] + 12 * i)
                relocs.setdefault(tgt, []).append((off, info & 0xff))
    cur = args.addr
    starts = []
    if args.bodies:
        starts = sorted(int(l.split()[1], 16) for l in open(args.bodies) if l.startswith("F "))
    total = same = 0
    funcs = []
    for idx, s in enumerate(secs):
        name, _, typ, flags, _, off, size, _, _, align, _ = s
        if typ != 1 or not flags & 4 or size == 0:
            continue
        fn = [n for _, n, v, sz, info, sh in syms if sh == idx and info & 0xf == 2]
        funcs.append((idx, fn, ",".join(fn) or name, off, size, max(align, 1)))
    if args.start:
        funcs = funcs[next(i for i, f in enumerate(funcs) if args.start in f[1]):]

    def compare(f, at):
        idx, fn, label, off, size, align = f
        ours = bytearray(o[off:off + size])
        orig = bytearray(d[v2o(d, at):v2o(d, at) + size])
        for roff, rtype in relocs.get(idx, []):
            for i in range(roff, min(roff + (4 if rtype in (1, 2, 160, 161, 166, 167) else 2), size)):
                ours[i] = orig[i] = 0
        return ours, orig, sum(1 for i in range(0, size, 2) if ours[i:i + 2] != orig[i:i + 2])

    removed = []
    j = 0
    while j < len(funcs):
        if starts and j:
            cur = next((a for a in starts if a > placed), cur)
            best = None
            here = compare(funcs[j], cur)[2] / max(1, funcs[j][4] // 2)
            for k in range(j, min(j + args.window, len(funcs))):
                r = compare(funcs[k], cur)[2] / max(1, funcs[k][4] // 2)
                if best is None or r < best[0]:
                    best = (r, k)
                if r == 0:
                    break
            if best[1] > j and (best[0] == 0 or here > 0.5 and best[0] < 0.2):
                removed += [f[2] for f in funcs[j:best[1]]]
                j = best[1]
        elif j:
            cur = (cur + funcs[j][5] - 1) // funcs[j][5] * funcs[j][5]
        f = funcs[j]
        idx, fn, label, off, size, align = f
        ours, orig, diff = compare(f, cur)
        placed = cur
        total += 1
        if args.map:
            with open(args.map, "a") as m:
                m.write("%s %s %08x %d %d\n" % (args.object, secs[idx][0], cur, size, diff == 0))
        if diff == 0:
            same += 1
            if args.v:
                print("%08x %-40s identical (%d bytes)" % (cur, label, size))
        else:
            first = next(i for i in range(0, size, 2) if ours[i:i + 2] != orig[i:i + 2])
            print("%08x %-40s %d of %d halfwords differ, first at +%#x" % (cur, label, diff, size // 2, first))
        if set(fn) & set(args.dis):
            a, b = disasm(bytes(orig), cur), disasm(bytes(ours), cur)
            for i in range(max(len(a), len(b))):
                x = a[i] if i < len(a) else ""
                y = b[i] if i < len(b) else ""
                print("%s %-44s | %s" % (" " if x == y else "*", x, y))
        cur += size
        j += 1
    if removed:
        print("not in the firmware: " + " ".join(removed))
    print("%d of %d sections identical, end %08x" % (same, total, cur))


if __name__ == "__main__":
    main()
