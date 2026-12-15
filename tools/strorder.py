#!/usr/bin/env python3
"""Put the string literals GCC emits for a parked function (tools/parkfn.py, tools/splicefn.py) in the original's
order, which the parked body's raw `@GOTOFF` pool words assume and the C version's block layout does not give.

strorder.py <file.s> <original> <dir>: for every <dir>/<function>.s that <file.s> defines, sorts the `.LC` entries
of the `.rodata.str1.4` (or plain `.rodata`) run right before the function by where their bytes, NUL-delimited, sit
in <original> (of several places, the one nearest the run's unique strings). An <original> named `*.strings` is a text list of the literals in the original's order, one C-escaped
string a line."""
import os
import re
import sys

ESC = {"n": 10, "t": 9, "r": 13, "f": 12, "b": 8, "v": 11, "a": 7, "\\": 92, "\"": 34, "'": 39}


def decode(text):
    out = bytearray()
    i = 0
    while i < len(text):
        c = text[i]
        if c != "\\":
            out.append(ord(c))
            i += 1
        elif text[i + 1] in "01234567":
            m = re.match(r"[0-7]{1,3}", text[i + 1:])
            out.append(int(m.group(), 8) & 0xff)
            i += 1 + len(m.group())
        else:
            out.append(ESC[text[i + 1]])
            i += 2
    return bytes(out)


def main():
    path, orig, folder = sys.argv[1:4]
    if orig.endswith(".strings"):
        data = b"\0" + b"\0".join(decode(l) for l in open(orig).read().split("\n")[:-1]) + b"\0"
    else:
        data = open(orig, "rb").read()
    lines = open(path).read().split("\n")
    for entry in sorted(os.listdir(folder)) if os.path.isdir(folder) else []:
        name = entry[:-2]
        if not entry.endswith(".s") or "%s:" % name not in lines:
            continue
        at = lines.index("%s:" % name)
        sec = at
        while sec > 0 and not lines[sec].startswith(("\t.section\t.rodata.str1.4", "\t.size\t")):
            sec -= 1
        if not lines[sec].startswith("\t.section\t.rodata.str1.4"):
            sec = at
            while sec > 0 and not lines[sec].startswith(("\t.section", "\t.size\t")):
                sec -= 1
            if lines[sec] != "\t.section\t.rodata":
                continue
        start = sec + 1
        stop = start
        while stop < len(lines) and not lines[stop].startswith(("\t.section", "\t.text", "\t.data")):
            stop += 1
        ents = []
        for line in lines[start:stop]:
            if re.fullmatch(r"\t\.align\s+\d+", line):
                ents.append([line])
            else:
                ents[-1].append(line)
        if not all(len(e) > 2 and re.fullmatch(r"\.LC\d+:", e[1]) and all(
                l.startswith(("\t.string", "\t.ascii")) for l in e[2:]) for e in ents):
            continue

        def places(e):
            s = b"".join(decode(re.fullmatch(r"\t\.(?:string|ascii)\t\"(.*)\"", l).group(1)) for l in e if
                         l.startswith(("\t.string", "\t.ascii")))
            found = [m.start() for m in re.finditer(re.escape(b"\0" + s + b"\0"), data)]
            if not found:
                sys.exit("strorder.py: %s: %r not in %s" % (name, s, orig))
            return found

        found = [places(e) for e in ents]
        unique = sorted(f[0] for f in found if len(f) == 1)
        anchor = unique[len(unique) // 2] if unique else 0
        keys = [min(f, key=lambda a: abs(a - anchor)) for f in found]
        ents = [e for _, e in sorted(zip(keys, ents), key=lambda t: t[0])]
        lines[start:stop] = [l for e in ents for l in e]
    open(path, "w").write("\n".join(lines))


if __name__ == "__main__":
    main()
