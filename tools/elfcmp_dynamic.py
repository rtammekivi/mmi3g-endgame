#!/usr/bin/env python3
import struct
import subprocess
import sys
import tempfile

PT_LOAD = 1
PT_DYNAMIC = 2
DT_NULL = 0
DT_HASH = 4
DT_STRTAB = 5
DT_SYMTAB = 6
DT_STRSZ = 10
DT_SYMENT = 11
SHT_SYMTAB = 2
STT_FUNC = 2
STT_OBJECT = 1


def parse(path):
    data = open(path, "rb").read()
    if data[:6] != b"\x7fELF\x01\x01":
        raise ValueError("expected ELF32 little-endian input: " + path)
    phoff = struct.unpack_from("<I", data, 0x1c)[0]
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    phentsize, phnum = struct.unpack_from("<HH", data, 0x2a)
    shentsize, shnum = struct.unpack_from("<HH", data, 0x2e)
    segments = []
    dynamic = []
    for i in range(phnum):
        p_type, off, va, _, filesz, memsz, flags, align = struct.unpack_from("<8I", data, phoff + phentsize * i)
        if p_type == PT_LOAD:
            segments.append((va, filesz, memsz, off, flags))
        elif p_type == PT_DYNAMIC:
            dynamic.append((off, filesz))

    def v2o(addr, size=1):
        for va, filesz, _, off, _ in segments:
            if va <= addr and addr + size <= va + filesz:
                return off + addr - va
        raise ValueError("virtual range %#x+%#x is not file-backed in %s" % (addr, size, path))

    dyn = {}
    for off, size in dynamic:
        for pos in range(off, off + size, 8):
            tag, value = struct.unpack_from("<iI", data, pos)
            if tag == DT_NULL:
                break
            dyn[tag] = value
    symbols = {}
    if DT_SYMTAB in dyn and DT_STRTAB in dyn and DT_SYMENT in dyn:
        if DT_HASH in dyn:
            _, nchain = struct.unpack_from("<2I", data, v2o(dyn[DT_HASH], 8))
            symoff = v2o(dyn[DT_SYMTAB], nchain * dyn[DT_SYMENT])
        else:
            symoff = v2o(dyn[DT_SYMTAB])
            end = min(off + size for _, size, _, off, _ in segments if off <= symoff < off + size)
            nchain = (end - symoff) // dyn[DT_SYMENT]
        stroff = v2o(dyn[DT_STRTAB], dyn[DT_STRSZ])
        for i in range(nchain):
            nameoff, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", data, symoff + i * dyn[DT_SYMENT])
            if not nameoff:
                continue
            end = data.find(b"\0", stroff + nameoff, stroff + dyn[DT_STRSZ])
            if end < 0:
                continue
            name = data[stroff + nameoff:end].decode(errors="replace")
            typ = info & 0xf
            if name and typ in (STT_FUNC, STT_OBJECT):
                symbols[name] = (typ, value, size)
    for i in range(shnum):
        section = struct.unpack_from("<10I", data, shoff + shentsize * i)
        if section[1] != SHT_SYMTAB:
            continue
        strings = struct.unpack_from("<10I", data, shoff + shentsize * section[6])
        for pos in range(section[4], section[4] + section[5], section[9]):
            nameoff, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", data, pos)
            if not nameoff or not shndx:
                continue
            end = data.find(b"\0", strings[4] + nameoff, strings[4] + strings[5])
            if end < 0:
                continue
            name = data[strings[4] + nameoff:end].decode(errors="replace")
            typ = info & 0xf
            if name and typ in (STT_FUNC, STT_OBJECT) and size:
                symbols[name] = (typ, value, size)
    return data, segments, symbols, dyn, v2o


def disassemble(blob, addr, objdump):
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(blob)
        f.flush()
        result = subprocess.run([objdump, "-D", "-b", "binary", "-m", "sh4", "-EL",
                                 "--adjust-vma=%#x" % addr, f.name], capture_output=True, text=True, check=True).stdout
    return [line.split(":", 1)[1].strip() for line in result.splitlines() if line.startswith(" ") and ":" in line]


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit("usage: elfcmp_dynamic.py <original> <rebuilt> [objdump]")
    objdump = sys.argv[3] if len(sys.argv) == 4 else "sh4-unknown-linux-gnu-objdump"
    original, _, symbols_a, _, v2o_a = parse(sys.argv[1])
    rebuilt, _, symbols_b, _, v2o_b = parse(sys.argv[2])
    functions_a = {name: value for name, value in symbols_a.items()
                   if value[0] == STT_FUNC and value[1] and value[2]}
    functions_b = {name: value for name, value in symbols_b.items()
                   if value[0] == STT_FUNC and value[1] and value[2]}
    identical = 0
    missing = 0
    for name, (_, address_a, size_a) in sorted(functions_a.items(), key=lambda item: item[1][1]):
        if name not in functions_b:
            print("%s: missing from rebuilt ELF" % name)
            missing += 1
            continue
        _, address_b, size_b = functions_b[name]
        code_a = original[v2o_a(address_a, size_a):v2o_a(address_a, size_a) + size_a]
        code_b = rebuilt[v2o_b(address_b, size_b):v2o_b(address_b, size_b) + size_b]
        if address_a == address_b and size_a == size_b and code_a == code_b:
            identical += 1
            print("%s: byte-identical (%d bytes, at %#x vs %#x)" % (name, size_a, address_a, address_b))
            continue
        print("%s: differs (%#x/%d vs %#x/%d)" % (name, address_a, size_a, address_b, size_b))
        lines_a = disassemble(code_a, address_a, objdump)
        lines_b = disassemble(code_b, address_b, objdump)
        for i in range(max(len(lines_a), len(lines_b))):
            left = lines_a[i] if i < len(lines_a) else ""
            right = lines_b[i] if i < len(lines_b) else ""
            if left != right:
                print("  * %08x %-44s | %s" % (address_a + i * 2, left, right))
                if i > 50:
                    break
    imports_a = {name for name, (typ, value, size) in symbols_a.items() if typ == STT_FUNC and size == 0 and value == 0}
    imports_b = {name for name, (typ, value, size) in symbols_b.items() if typ == STT_FUNC and size == 0 and value == 0}
    print("functions byte-identical: %d of %d original functions (%d missing)" %
          (identical, len(functions_a), missing))
    print("imports same: %s (%d original, %d rebuilt)" %
          ("yes" if imports_a == imports_b else "no", len(imports_a), len(imports_b)))
    print("sizes: %d/%d bytes" % (len(original), len(rebuilt)))
    if original == rebuilt:
        print("files identical")
    else:
        print("files differ")


if __name__ == "__main__":
    main()
