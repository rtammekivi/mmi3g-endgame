#!/usr/bin/env python3
import os
import stat
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from efs_extract import F3S


def entry(fs, ptr):
    raw = fs.text(ptr)
    dsize, _, namelen = struct.unpack_from("<HBB", raw, 0)
    f_unit, f_idx = struct.unpack_from("<HH", raw, 4)
    name = raw[dsize:dsize + namelen].split(b"\0")[0].decode("latin-1")
    st = dsize + ((namelen + 3) & ~3)
    _, mode, uid, gid, mtime, ctime = struct.unpack_from("<HHIIII", raw, st)
    first = None if f_unit == 0xFFFF else (f_unit, f_idx)
    return name, mode, uid, gid, mtime, ctime, first


def walk(fs, ptr, prefix, out):
    for p, ext in fs.chain(ptr):
        if ext[1] < 32:
            continue
        name, mode, uid, gid, mtime, ctime, first = entry(fs, p)
        if not name or name in (".", "..") or "/" in name:
            continue
        rel = f"{prefix}/{name}" if prefix else name
        out.append((rel, mode, uid, gid, mtime, ctime, first))
        if stat.S_ISDIR(mode) and first:
            walk(fs, first, rel, out)


def quote(s):
    return '"%s"' % s if any(c in s for c in ' \t[]="') else s


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: efs_tree.py <image.efs> <outdir>")
    data = open(sys.argv[1], "rb").read()
    out = sys.argv[2]
    fs = F3S(data)
    root = fs.root()
    rname, rmode, _, _, rmtime, _, rfirst = entry(fs, root)
    for unit in sorted(fs.units):
        boot = next((e for e in (fs.extent_at(fs.units[unit], i) for i in range(1, 8))
                     if e and data[e[0] + 4:e[0] + 12] == b"QSSL_F3S"), None)
        if boot:
            break
    _, _, _, _, _, total, spare, align = struct.unpack_from("<HBB8sHHHH", data, boot[0])
    entries = []
    walk(fs, rfirst, "", entries)

    tree, dirs = os.path.join(out, "tree"), os.path.join(out, "dirs")
    os.makedirs(tree)
    os.makedirs(dirs)
    lines = [
        f"# root mtime {rmtime}",
        f"[mount={rname} block_size={fs.unit_size // 1024}k spare_blocks={spare} min_size={len(data) // 1024}k]",
    ]
    for n, (rel, mode, uid, gid, mtime, ctime, first) in enumerate(entries):
        if ctime != mtime:
            sys.exit(f"{rel}: ctime {ctime} != mtime {mtime}")
        perms = "%o" % stat.S_IMODE(mode)
        if stat.S_ISDIR(mode):
            host = os.path.join(dirs, str(n))
            os.mkdir(host)
            lines.append(f"[uid={uid} gid={gid} dperms=0{perms}] {quote(rel)}={quote(host)}")
        elif stat.S_ISLNK(mode):
            target = fs.file_data(first).decode("latin-1")
            lines.append(f"[type=link uid={uid} gid={gid} perms=0{perms}] {quote(rel)}={quote(target)}")
            continue
        elif stat.S_ISREG(mode):
            host = os.path.join(tree, rel)
            os.makedirs(os.path.dirname(host), exist_ok=True)
            with open(host, "wb") as f:
                f.write(fs.file_data(first) if first else b"")
            lines.append(f"[type=file uid={uid} gid={gid} perms=0{perms}] {quote(rel)}={quote(host)}")
        else:
            sys.exit(f"{rel}: unsupported mode {mode:o}")
        os.chmod(host, stat.S_IMODE(mode))
        os.utime(host, (mtime, mtime))
    for n, (rel, mode, *_ , mtime, _, _) in enumerate(entries):
        if stat.S_ISDIR(mode):
            os.utime(os.path.join(dirs, str(n)), (mtime, mtime))
    with open(os.path.join(out, "efs.build"), "w") as f:
        f.write("\n".join(lines) + "\n")
    print(f"{out}/efs.build: {len(entries)} entries, {total} units, {spare} spare, align 2^{align}")


if __name__ == "__main__":
    main()
