#!/usr/bin/env python3
import os
import stat
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ifs_extract import decompress

INO_PROCESSED_ELF = 0x80000000
INO_RUNONCE_ELF = 0x40000000
INO_BOOTSTRAP_EXE = 0x20000000
STARTUP_HDR_SIZE = 0x100
SCRIPT_FLAGS_SESSION = 0x02
SCRIPT_FLAGS_SCHED_SET = 0x04
SCRIPT_FLAGS_CPU_SET = 0x08
SCRIPT_FLAGS_BACKGROUND = 0x20
SCRIPT_FLAGS_KDEBUG = 0x40


def cstr(b, pos):
    return b[pos:b.index(b"\0", pos)].decode("latin-1")


def dirents(raw, hdr):
    dir_offset, = struct.unpack_from("<I", raw, hdr + 16)
    pos = hdr + dir_offset
    while True:
        size, _, ino, mode, gid, uid, mtime = struct.unpack_from("<HHIIIII", raw, pos)
        if size == 0:
            return
        body = pos + 24
        e = dict(ino=ino, mode=mode, gid=gid, uid=uid, mtime=mtime, dirent_size=size)
        if stat.S_ISREG(mode):
            e["offset"], e["size"] = struct.unpack_from("<II", raw, body)
            e["path"] = cstr(raw, body + 8)
        elif stat.S_ISLNK(mode):
            sym_offset, sym_size = struct.unpack_from("<HH", raw, body)
            e["path"] = cstr(raw, body + 4)
            e["target"] = raw[body + 4 + sym_offset:body + 4 + sym_offset + sym_size].decode("latin-1")
        elif stat.S_ISDIR(mode):
            e["path"] = cstr(raw, body)
        else:
            sys.exit(f"unsupported dirent mode {mode:o}")
        yield e
        pos += size


def quote(s):
    return '"%s"' % s if any(c in s for c in ' \t[]{}="#') else s


def script_text(s):
    lines = []
    pos = 0
    while pos < len(s):
        size = s[pos] | s[pos + 1] << 8
        if size == 0:
            break
        kind = s[pos + 2]
        b = s[pos:pos + size]
        if kind == 0:
            cpu, flags, e0, e1, policy, pri, argc, envc = b[4:12]
            strs = [x.decode("latin-1") for x in b[12:].split(b"\0")[:argc + 1 + envc]]
            path, argv0, args, env = strs[0], strs[1], strs[2:argc + 1], strs[argc + 1:]
            attrs = []
            if flags & SCRIPT_FLAGS_SESSION:
                attrs.append("+session")
            if flags & SCRIPT_FLAGS_KDEBUG:
                attrs.append("+debug")
            if flags & SCRIPT_FLAGS_CPU_SET:
                attrs.append(f"cpu={cpu}")
            if flags & SCRIPT_FLAGS_SCHED_SET:
                attrs.append(f"pri={pri}" + {0: "", 1: "f", 2: "r", 3: "o"}[policy])
            if argv0 != os.path.basename(path):
                attrs.append(f"argv0={argv0}")
            if flags & ~(SCRIPT_FLAGS_SESSION | SCRIPT_FLAGS_KDEBUG | SCRIPT_FLAGS_CPU_SET | SCRIPT_FLAGS_SCHED_SET |
                         SCRIPT_FLAGS_BACKGROUND) or e0 or e1:
                sys.exit(f"script: unsupported command flags {flags:#x}")
            words = [quote(x) for x in env + [path] + args]
            if flags & SCRIPT_FLAGS_BACKGROUND:
                words.append("&")
            lines.append((f"[{' '.join(attrs)}] " if attrs else "") + " ".join(words))
        elif kind in (1, 2):
            checks = b[4] | b[5] << 8
            word = "waitfor" if kind == 1 else "reopen"
            lines.append(f"{word} {quote(cstr(b, 6))} {checks // 10}.{checks % 10}")
        elif kind == 3:
            msg = cstr(b, 4)
            if not msg.endswith("\n") or "  " in msg or "\t" in msg:
                sys.exit(f"script: message not reproducible: {msg!r}")
            lines.append("display_msg " + " ".join(quote(w) for w in msg[:-1].split(" ")))
        elif kind == 4:
            src = cstr(b, 4)
            lines.append(f"procmgr_symlink {quote(src)} {quote(cstr(b, 4 + len(src) + 1))}")
        else:
            sys.exit(f"script: unsupported command type {kind}")
        pos += size
    return lines


def startup_elf(code, run_addr, entry):
    phoff = 52
    hdr = phoff + 32
    vaddr = run_addr - hdr
    ehdr = struct.pack("<16sHHIIIIIHHHHHH", b"\x7fELF\x01\x01\x01" + b"\0" * 9, 2, 42, 1, entry, phoff, 0, 0,
                       52, 32, 1, 40, 0, 0)
    phdr = struct.pack("<IIIIIIII", 1, 0, vaddr, vaddr, hdr + len(code), hdr + len(code), 5, 4)
    return ehdr + phdr + code


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: ifs_tree.py <image.ifs> <outdir>")
    data = open(sys.argv[1], "rb").read()
    out = os.path.abspath(sys.argv[2])
    raw = decompress(data)
    (_, _, flags1, _, _, machine, startup_vaddr, paddr_bias, image_paddr, _, _, startup_size, _, _, _,
     preboot) = struct.unpack_from("<IHBBHHIIIIIIIIIH", data, 0)
    if machine != 42 or preboot or flags1 & 0x1C != 0x08:
        sys.exit("expected an LZO compressed SH image without boot header")
    if any(raw[0x40:STARTUP_HDR_SIZE]):
        sys.exit("startup header info[] not empty")
    hdr = startup_size
    image_addr = (image_paddr + paddr_bias) & 0xFFFFFFFF
    mountpoint = cstr(raw, hdr + 0x58)
    entries = list(dirents(raw, hdr))
    root, entries = entries[0], entries[1:]
    root_size = root["dirent_size"]

    boot, tree = os.path.join(out, "boot"), os.path.join(out, "tree")
    os.makedirs(boot)
    os.makedirs(tree)
    startup = os.path.join(boot, "startup")
    with open(startup, "wb") as f:
        f.write(startup_elf(raw[STARTUP_HDR_SIZE:startup_size - 4], image_addr + STARTUP_HDR_SIZE, startup_vaddr))

    lines = [
        f"# root mtime {root['mtime']}",
        f"[image={image_addr:#x} virtual=shle,binary compress=2 mount={mountpoint}]",
        "[uid=0 gid=0 data=copy]",
    ]
    files = {}
    prev_file = None
    for e in entries:
        path, mode, ino = e["path"], e["mode"], e["ino"]
        perms = "0%o" % (stat.S_IMODE(mode) & ~stat.S_ISVTX)
        common = f"uid={e['uid']} gid={e['gid']} mtime={e['mtime']}"
        if stat.S_ISLNK(mode) and ino & INO_PROCESSED_ELF:
            if not (prev_file and e["target"] == os.path.basename(prev_file["path"])
                    and ino & ~0xFFFFFF == prev_file["ino"] & ~0xFFFFFF):
                sys.exit(f"{path}: link with ELF inode bits that is not a soname link")
            continue
        if stat.S_ISDIR(mode):
            lines.append(f"[type=dir {common} dperms={perms}] /{quote(path)}")
        elif stat.S_ISLNK(mode):
            lines.append(f"[type=link {common} perms={perms}] /{quote(path)}={quote(e['target'])}")
        elif ino & INO_BOOTSTRAP_EXE:
            host = os.path.join(boot, os.path.basename(path))
            if not path.startswith("proc/boot/") or os.path.exists(host):
                sys.exit(f"{path}: unexpected bootstrap file")
            with open(host, "wb") as f:
                f.write(raw[hdr + e["offset"]:hdr + e["offset"] + e["size"]])
            lines[1:1] = [
                f"{lines.pop(1)} .bootstrap = {{",
                f"[linker=\"(42;2)cp %i %o\" perms=0755] {startup}",
                f"[{common} perms={perms}] {host}",
                "}",
            ]
        elif path == "proc/boot/.script":
            body = raw[hdr + e["offset"]:hdr + e["offset"] + e["size"]]
            lines.append(f"[+script {common} perms={perms} +page_align] /{path} = {{")
            lines += script_text(body)
            lines.append("}")
        else:
            host = os.path.join(tree, path)
            os.makedirs(os.path.dirname(host), exist_ok=True)
            body = raw[hdr + e["offset"]:hdr + e["offset"] + e["size"]]
            with open(host, "wb") as f:
                f.write(body)
            os.utime(host, (e["mtime"], e["mtime"]))
            if body[:4] != b"\x7fELF":
                align = " +page_align"
            elif struct.unpack_from("<H", body, 16)[0] == 2 and ino & INO_RUNONCE_ELF:
                align = " data=uip"
            else:
                align = ""
            lines.append(f"[{common} perms={perms}{align}] /{quote(path)}={quote(host)}")
            files[path] = host
        if stat.S_ISREG(mode):
            prev_file = e
    dir_offset, = struct.unpack_from("<I", raw, hdr + 16)
    fixups = [(0x30, raw[0x30:0x40]), (hdr + 0x58, raw[hdr + 0x58:hdr + dir_offset]),
              (hdr + dir_offset + 24, raw[hdr + dir_offset + 24:hdr + dir_offset + root_size])]
    with open(os.path.join(out, "ifs.fixups"), "w") as f:
        f.write("".join(f"{off:#x} {b.hex()}\n" for off, b in fixups))
    with open(os.path.join(out, "ifs.build"), "w") as f:
        f.write("\n".join(lines) + "\n")
    print(f"{out}/ifs.build: {len(entries)} entries, {len(files)} files")


if __name__ == "__main__":
    main()
