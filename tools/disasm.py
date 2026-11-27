#!/usr/bin/env python3
import struct
import subprocess
import sys
import tempfile


def main():
    if len(sys.argv) != 4:
        sys.exit("usage: disasm.py <binary> <start> <end>")
    d = open(sys.argv[1], "rb").read()
    start, end = int(sys.argv[2], 16), int(sys.argv[3], 16)
    ph = struct.unpack_from("<I", d, 0x1C)[0]
    for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
        t, off, va, _, fs, _, _, _ = struct.unpack_from("<8I", d, ph + 32 * i)
        if t == 1 and va <= start < va + fs:
            blob = d[off + start - va:off + end - va]
            break
    else:
        sys.exit("not in a loaded segment")
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(blob)
        f.flush()
        out = subprocess.run(["sh4-unknown-linux-gnu-objdump", "-D", "-b", "binary", "-m", "sh4", "-EL",
                              "--adjust-vma=%#x" % start, f.name], capture_output=True, text=True, check=True).stdout
    for line in out.splitlines():
        if line.startswith(" ") and ":" in line:
            print(line)


if __name__ == "__main__":
    main()
