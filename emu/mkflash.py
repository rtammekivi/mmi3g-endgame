#!/usr/bin/env python3
import configparser
import os
import subprocess
import sys
import struct
import tempfile

SIZE = 128 << 20
BIOS = 0x7F00000
BIOS_SIZE = 0x40000
ADJ = 0x1000
BDADDR = "00:1C:D7:3A:00:01"
SECSI_ANCHOR = b"SecSi: overpoll error locking secsi\0"
SECSI_KEY = 128
SECSI_SIZE = 256


def bios_crc(data):
    table = []
    for i in range(256):
        v = i << 24
        for _ in range(8):
            v = ((v << 1) ^ 0x04C11DB7 if v & 0x80000000 else v << 1) & 0xFFFFFFFF
        table.append(v)
    crc = ~struct.unpack(">I", data[:4])[0] & 0xFFFFFFFF
    for b in data[4:]:
        crc = (((crc << 8) | b) & 0xFFFFFFFF) ^ table[crc >> 24]
    return ~crc & 0xFFFFFFFF


def bios_block(bdaddr):
    data = bytearray(64)
    data[8] = 1
    data[12:18] = bytes.fromhex(bdaddr.replace(":", ""))
    struct.pack_into(">I", data, 0, bios_crc(data[4:]))
    adj = struct.pack(">III", 1, len(data), 0xFFFFFFFF) + data
    hdr = bytearray(0x34)
    hdr[:8] = b"BIOSCTRL"
    struct.pack_into(">III", hdr, 8, len(hdr), 0, 0)
    struct.pack_into(">I", hdr, 0x14, ADJ)
    struct.pack_into(">I", hdr, 0x28, BIOS_SIZE)
    struct.pack_into(">I", hdr, 0x30, bios_crc(hdr[:0x18] + hdr[0x28:0x30]))
    return hdr, adj


def secsi(ifs):
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
    from ifs_extract import decompress
    data = decompress(ifs)
    pos = data.find(SECSI_ANCHOR)
    if pos < 0:
        sys.exit("mkflash: no SecSi key in ifs-root")
    pos = (pos + len(SECSI_ANCHOR) + 3) & ~3
    return data[pos:pos + SECSI_KEY] + b"\xff" * (SECSI_SIZE - SECSI_KEY)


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
                 "[<partition>/<path>=<dir> ...] [bdaddr=XX:XX:XX:XX:XX:XX]")
    meta, root, out = sys.argv[1:4]
    args = [a.split("=", 1) for a in sys.argv[4:]]
    bdaddr = dict(args).pop("bdaddr", BDADDR)
    args = [a for a in args if a[0] != "bdaddr"]
    images = {k: v for k, v in args if "/" not in k}
    trees = [(k.split("/", 1), v) for k, v in args if "/" in k]
    cfg = configparser.ConfigParser(interpolation=None, strict=False)
    cfg.read(meta, encoding="latin-1")
    flash = bytearray(b"\xff" * SIZE)
    otp = None
    prefix = os.path.basename(os.path.normpath(root)) + "\\ImageLayout\\"
    for sec in cfg.sections():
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
        size = int(cfg[sec]["ImageSize"].strip('"'))
        if len(data) > size:
            sys.exit(f"mkflash: {src} is {len(data)} bytes, {name} holds {size}")
        flash[start:start + len(data)] = data
        if name == "ifs-root":
            otp = secsi(data)
        print(f"{name:13} {start:#010x} {src} {len(data)}")
    hdr, adj = bios_block(bdaddr)
    flash[BIOS:BIOS + len(hdr)] = hdr
    flash[BIOS + ADJ:BIOS + ADJ + len(adj)] = adj
    print(f"{'adjust data':13} {BIOS:#010x} bdaddr {bdaddr}")
    with open(out, "wb") as f:
        f.write(flash)
    if otp:
        with open(os.path.splitext(out)[0] + ".secsi", "wb") as f:
            f.write(otp)
        print(f"{'secsi':13} {'':10} key {otp[:4].hex()}...")


if __name__ == "__main__":
    main()
