#!/usr/bin/env python3
"""Layout spec for an assembly file from a firmware file, read back by tools/parkgen.py:
sdkspec.py <as> <original> <name> <file.s> [as flags...]. Instructions and numeric data become `@byte` ranges of
the original where their bytes occur; labels, directives and data naming a symbol stay as written."""
import os
import re
import subprocess
import sys
import tempfile

LINE = re.compile(r"^\s*(\d+)\s+[0-9a-f]{4}\s+((?:[0-9A-F]{2})+)\s")
MORE = re.compile(r"^\s*(\d+)\s+((?:[0-9A-F]{2})+)\s*$")
LABEL = re.compile(r"^(\s*[A-Za-z0-9_.$]+:)(.*)$")
DATA = (".long", ".word", ".short", ".byte")
SYM = re.compile(r"[A-Za-z_.$]")
REG = re.compile(r"\b(?:r\d+|pr|mach|macl|gbr|vbr|sr|fpscr|fpul|[fdx]r\d+|xd\d+|ssr|spc|sgr|dbr)\b")


def listing(asm, src, flags):
    with tempfile.TemporaryDirectory() as work:
        lst = os.path.join(work, "l.txt")
        subprocess.run([asm] + flags + ["-aln=" + lst, "-o", os.path.join(work, "o.o"), src], check=True)
        rows = {}
        last = None
        for l in open(lst, encoding="latin-1"):
            m = LINE.match(l)
            if m:
                last = int(m.group(1))
                rows[last] = rows.get(last, b"") + bytes.fromhex(m.group(2))
                continue
            m = MORE.match(l)
            if m and last == int(m.group(1)):
                rows[last] += bytes.fromhex(m.group(2))
    return rows


def fixed(rest):
    words = rest.split(None, 1)
    if not words or words[0].startswith(".") and words[0] not in DATA:
        return False
    if words[0] in DATA:
        operands = words[1] if len(words) > 1 else ""
        return not SYM.search(re.sub(r"0x[0-9a-fA-F]+", "", operands))
    operands = REG.sub("", words[1]) if len(words) > 1 else ""
    return re.match(r"[a-z]", words[0]) is not None and not SYM.search(re.sub(r"0x[0-9a-fA-F]+", "", operands))


def main():
    asm, original, name, src = sys.argv[1:5]
    orig = open(original, "rb").read()
    rows = listing(asm, src, sys.argv[5:])
    lines = open(src, encoding="latin-1").read().split("\n")
    if lines and lines[-1] == "":
        lines.pop()
    out = ["== " + name]
    run = []

    def flush():
        if not run:
            return
        blob = b"".join(b for _, b in run)
        at = orig.find(blob)
        if at < 0:
            sys.exit("%s: %d bytes from line %r not in %s" % (name, len(blob), run[0][0].strip(), original))
        else:
            out.append("@byte %x %x" % (at, at + len(blob)))
        run.clear()

    for n, text in enumerate(lines, 1):
        m = LABEL.match(text)
        label, rest = (m.group(1), m.group(2)) if m else (None, text)
        if label:
            flush()
            out.append(label)
        if rows.get(n) and fixed(rest.strip()):
            run.append(("\t" + rest.strip(), rows[n]))
        else:
            flush()
            if not label or rest.strip():
                out.append(rest if label else text)
    flush()
    sys.stdout.write("\n".join(out) + "\n")


main()
