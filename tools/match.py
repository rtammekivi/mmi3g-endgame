#!/usr/bin/env python3
import argparse
import os
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GCC = os.path.join(os.environ["GCC_3_3_5"], "gcc")
FLAGS = ["-m4", "-ml", "-fno-delayed-branch", "-fno-leading-underscore"]
CROSS = "sh4-unknown-linux-gnu-"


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
        out = subprocess.run([CROSS + "objdump", "-D", "-b", "binary", "-m", "sh4", "-EL",
                              "--adjust-vma=%#x" % addr, f.name], capture_output=True, text=True, check=True).stdout
    return [l.split(":", 1)[1].strip() for l in out.splitlines() if l.startswith(" ") and ":" in l]


def main():
    ap = argparse.ArgumentParser(description="Compile one C function and compare it with the firmware bytes")
    ap.add_argument("binary")
    ap.add_argument("addr", type=lambda s: int(s, 16))
    ap.add_argument("source")
    ap.add_argument("function")
    ap.add_argument("syms", nargs="*", help="name=0xaddr for callees and globals")
    ap.add_argument("--flags", default="", help="extra compiler flags")
    args = ap.parse_args()

    with tempfile.TemporaryDirectory() as tmp:
        s, o, elf, bin_ = (os.path.join(tmp, n) for n in ("f.s", "f.o", "f.elf", "f.bin"))
        gcc, flags = GCC, []
        for f in args.flags.split() or ["-O2"]:
            if f.startswith("-gcc="):
                env, sub = {"3.3": ("GCC_3_3_5", "gcc"), "2.95": ("GCC_2_95_3", "gcc"), "3.4": ("GCC_3_4_4", "gcc"),
                            "q3.3": ("GCC_3_3_QNX", "gcc")}[f[5:]]
                gcc = os.path.join(os.environ[env], sub)
            else:
                flags.append(f)
        subprocess.run([os.path.join(gcc, "xgcc"), "-B" + gcc + "/", *FLAGS, *flags, "-S", "-o", s,
                        args.source], check=True)
        subprocess.run([CROSS + "as", "-little", "-o", o, s], check=True)
        ld = [CROSS + "ld", "-EL", "-e", args.function, "-Ttext=%#x" % args.addr, "-o", elf, o]
        for sym in args.syms:
            ld.append("--defsym=" + sym)
        subprocess.run(ld, check=True)
        subprocess.run([CROSS + "objcopy", "-O", "binary", "-j", ".text", elf, bin_], check=True)
        ours = open(bin_, "rb").read()
        nm = subprocess.run([CROSS + "nm", "-S", elf], capture_output=True, text=True, check=True).stdout
        size = next(int(p[1], 16) for p in (l.split() for l in nm.splitlines())
                    if len(p) == 4 and p[3] == args.function)

    d = open(args.binary, "rb").read()
    o = v2o(d, args.addr)
    pool = len(ours)
    orig = d[o:o + pool]
    if orig == ours:
        print("%s: identical (%d bytes of code, %d with literals/padding)" % (args.function, size, pool))
        return
    a, b = disasm(orig, args.addr), disasm(ours, args.addr)
    print("%s: differs" % args.function)
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else ""
        y = b[i] if i < len(b) else ""
        print("%s %-48s | %s" % (" " if x == y else "*", x, y))
    sys.exit(1)


if __name__ == "__main__":
    main()
