#!/usr/bin/env python3
import configparser
import os
import subprocess
import sys
import tempfile

SIZE = 128 << 20


def empty_efs(name, size, trees):
    with tempfile.TemporaryDirectory() as d:
        with open(os.path.join(d, "efs.build"), "w") as f:
            f.write(f"[mount=/mnt/{name} block_size=256k spare_blocks=1 min_size={size // 1024}k]\n")
            for path, src in trees:
                for n in sorted(os.listdir(src)):
                    f.write(f"[type=file perms=0644] {path}/{n}={os.path.abspath(os.path.join(src, n))}\n")
        subprocess.run(["mkefs", "-t", "ffs3", "efs.build", "out.efs"], cwd=d, check=True,
                       stdout=subprocess.DEVNULL)
        return open(os.path.join(d, "out.efs"), "rb").read()


def main():
    if len(sys.argv) < 4:
        sys.exit("usage: mkflash.py <metainfo2.txt> <image dir> <flash.bin> [<partition>=<image> ...] "
                 "[<partition>/<path>=<dir> ...]")
    meta, root, out = sys.argv[1:4]
    args = [a.split("=", 1) for a in sys.argv[4:]]
    images = {k: v for k, v in args if "/" not in k}
    trees = [(k.split("/", 1), v) for k, v in args if "/" in k]
    cfg = configparser.ConfigParser(interpolation=None, strict=False)
    cfg.read(meta, encoding="latin-1")
    flash = bytearray(b"\xff" * SIZE)
    for sec in cfg.sections():
        prefix = "MU9308\\ImageLayout\\"
        if not sec.startswith(prefix):
            continue
        name = sec[len(prefix):]
        start = int(cfg[sec]["ImageStartAddress"].strip('"'), 16)
        d = os.path.join(root, name, "41", "default")
        files = sorted(os.listdir(d)) if os.path.isdir(d) else []
        if name in images:
            src = images[name]
            data = open(src, "rb").read()
        elif files:
            src = files[0]
            data = open(os.path.join(d, src), "rb").read()
        elif cfg[sec]["ImageType"].strip('"').startswith("Efs"):
            mine = [(path, src) for (part, path), src in trees if part == name]
            src = "efs" + "".join(f" {path}" for path, _ in mine) if mine else "empty efs"
            data = empty_efs(name, int(cfg[sec]["ImageSize"].strip('"')), mine)
        else:
            print(f"{name:13} {start:#010x} erased")
            continue
        flash[start:start + len(data)] = data
        print(f"{name:13} {start:#010x} {src} {len(data)}")
    with open(out, "wb") as f:
        f.write(flash)


main()
