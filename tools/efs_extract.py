#!/usr/bin/env python3
import os
import stat
import struct
import sys

NONE = 0xFFFF


class F3S:
    def __init__(self, data):
        self.data = data
        self.unit_size = 1 << data[4]
        self.units = {}
        for phys in range(len(data) // self.unit_size):
            base = phys * self.unit_size
            if data[base + 2] != 0x4C:
                continue
            info = self.extent_at(base, 1)
            if info is None:
                continue
            logi, = struct.unpack_from("<H", data, info[0] + 2)
            self.units[logi] = base

    def extent_at(self, base, index):
        hdr = base + self.unit_size - 32 * (index + 1)
        if hdr < base:
            return None
        hi = self.data[hdr + 19]
        off, size, n_unit, n_idx, s_unit, s_idx = struct.unpack_from("<HHHHHH", self.data, hdr + 20)
        if off == NONE and size == NONE:
            return None
        start = base + (((hi << 16) | off) << 2)
        nxt = None if n_unit == NONE else (n_unit, n_idx)
        sup = None if s_unit == NONE else (s_unit, s_idx)
        return start, size, nxt, sup

    def extent(self, ptr):
        unit, index = ptr
        return self.extent_at(self.units[unit], index)

    def text(self, ptr):
        start, size, _, _ = self.extent(ptr)
        return self.data[start:start + size]

    def chain(self, ptr):
        seen = set()
        while ptr is not None and ptr not in seen:
            seen.add(ptr)
            ext = self.extent(ptr)
            yield ptr, ext
            ptr = ext[2]

    def root(self):
        for unit in sorted(self.units):
            for index in range(2, 8):
                ext = self.extent_at(self.units[unit], index)
                if ext and self.data[ext[0] + 4:ext[0] + 12] == b"QSSL_F3S":
                    r_unit, r_idx = struct.unpack_from("<HH", self.data, ext[0] + 20)
                    return (r_unit, r_idx)
        sys.exit("QSSL_F3S boot record not found")

    def dirent(self, ptr):
        raw = self.text(ptr)
        dsize, moves, namelen = struct.unpack_from("<HBB", raw, 0)
        f_unit, f_idx = struct.unpack_from("<HH", raw, 4)
        name = raw[dsize:dsize + namelen].split(b"\0")[0].decode("latin-1")
        st = dsize + ((namelen + 3) & ~3)
        ssize, mode, uid, gid, mtime, ctime = struct.unpack_from("<HHIIII", raw, st)
        rest = raw[st + ssize:]
        first = None if f_unit == NONE else (f_unit, f_idx)
        return name, mode, mtime, first, rest

    def file_data(self, first):
        out = bytearray()
        for _, (start, size, _, _) in self.chain(first):
            out += self.data[start:start + size]
        return bytes(out)


def walk(fs, ptr, outdir, prefix, log):
    for p, ext in fs.chain(ptr):
        if ext[1] < 32:
            continue
        name, mode, mtime, first, rest = fs.dirent(p)
        if not name or name in (".", "..") or "/" in name:
            continue
        rel = f"{prefix}/{name}" if prefix else name
        dest = os.path.join(outdir, rel)
        kind = stat.S_IFMT(mode)
        if kind == stat.S_IFDIR:
            os.makedirs(dest, exist_ok=True)
            if first:
                walk(fs, first, outdir, rel, log)
        elif kind == stat.S_IFLNK:
            target = fs.file_data(first).decode("latin-1") if first else rest.split(b"\0")[0].decode("latin-1")
            log.write(f"{'link':>10}  {rel} -> {target}\n")
        elif kind == stat.S_IFREG:
            body = fs.file_data(first) if first else b""
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            with open(dest, "wb") as f:
                f.write(body)
            os.utime(dest, (mtime, mtime))
            log.write(f"{len(body):10d}  {rel}\n")
        else:
            log.write(f"{'special':>10}  {rel} mode={mode:o}\n")


def main():
    if len(sys.argv) != 3:
        sys.exit(f"usage: {sys.argv[0]} <image.efs> <outdir>")
    with open(sys.argv[1], "rb") as f:
        fs = F3S(f.read())
    root = fs.root()
    os.makedirs(sys.argv[2], exist_ok=True)
    _, _, _, first, _ = fs.dirent(root)
    walk(fs, first, sys.argv[2], "", sys.stdout)


if __name__ == "__main__":
    main()
