#!/usr/bin/env python3
r"""Let a C object that covers only part of an original PIC translation unit use that unit's local data in place.

A unit's statics and string literals are reached `@GOTOFF`, which GCC only emits for symbols the object itself
defines, so the part still in asm cannot be declared `extern`. unitext.py <file.s> <object> <strings file> edits GCC's
assembly:
- a static declared without initializer under a `d_<address>` or `s_<address>` name (`static int d_00018b30;`) loses
  its `.local`/`.comm` and stays an undefined reference, which tools/linkso.py binds to that address;
- a string literal listed for the object in the strings file (`<object> <address> "<text>"`, the text as GCC writes
  it after `.string`, the pieces of a literal with NULs in it joined by `\000`) loses its `.LC` definition with any
  `.zero` fill behind it, and its references go to `s_<address>`.
Every such name is marked `.hidden`, so one that linkso places in another C object stays out of `.dynsym`.
Literals not listed stay the object's own and must lie in its `.rodata` span in order of first use."""
import re
import sys


def literal(lines, i):
    text = lines[i][len("\t.string\t"):]
    i += 1
    while i < len(lines) and lines[i].startswith("\t.string\t"):
        text = text[:-1] + "\\000" + lines[i][len("\t.string\t") + 1:]
        i += 1
    return text, i


def main():
    path, obj, strings = sys.argv[1:4]
    shared = {}
    for line in open(strings):
        p = line.rstrip("\n").split(" ", 2)
        if len(p) == 3 and p[0] == obj:
            shared[p[2]] = "s_%08x" % int(p[1], 16)
    lines = open(path).read().split("\n")
    out, rename, used = [], {}, set()
    i = 0
    while i < len(lines):
        line = lines[i]
        m = re.fullmatch(r"\t\.(?:local|comm)\t((?:d|s)_[0-9a-f]{8})(?:,.*)?", line)
        if m:
            i += 1
            continue
        if (re.fullmatch(r"\t\.align 2", line) and i + 2 < len(lines) and re.fullmatch(r"\.LC\d+:", lines[i + 1])
                and lines[i + 2].startswith("\t.string\t")):
            text, j = literal(lines, i + 2)
            if text in shared:
                rename[lines[i + 1][:-1]] = shared[text]
                used.add(text)
                i = j
                if i < len(lines) and re.fullmatch(r"\t\.zero\t\d+", lines[i]):
                    i += 1
                continue
        out.append(line)
        i += 1
    for text in shared:
        if text not in used:
            sys.exit("%s: no literal %s in %s" % (obj, text, path))
    text = "\n".join(out)
    if rename:
        text = re.sub(r"\.LC\d+\b", lambda m: rename.get(m.group(0), m.group(0)), text)
    names = sorted(set(re.findall(r"\b[ds]_[0-9a-f]{8}\b", text)))
    text += "".join("\t.hidden\t%s\n" % n for n in names)
    open(path, "w").write(text)


if __name__ == "__main__":
    main()
