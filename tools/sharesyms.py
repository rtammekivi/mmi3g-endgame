#!/usr/bin/env python3
"""Rename the symbols of a source another component owns to this binary's addresses, before splitfuncs.py.
The map (layout/<name>.shared) has blocks of `<name or address there> <address here>` lines: a `names <dir>` block holds
for every source under that directory, a `source <file>` block for that file only. The `defines` line of a source block
lists the functions (names or addresses there) the binary takes from the file; its other functions and its data are
dropped, and names without an address stay as they are.

usage: sharesyms.py <map> <source> <in.s> <asmtree-syms map> <data start> <out.s>"""
import re
import sys

ADDR = re.compile(r"(?:FUN|d|s|A)_([0-9a-f]{8})$")
LABEL = re.compile(r"^([A-Za-z_$][\w$.]*):")
SECTION = re.compile(r"^\t\.(section\t(\.[^,\s]+)|text\b|data\b|bss\b)")
KEPT = re.compile(r"^\.LC\d+$|^__(FUNCTION|func|PRETTY_FUNCTION)__\.\d+$")


def load(path, source):
    names, defines, state = {}, [], None
    own = {}
    known = False
    for line in open(path):
        p = line.split("#", 1)[0].split()
        if not p:
            continue
        if p[0] == "names":
            state = names if source.startswith(p[1].rstrip("/") + "/") else None
        elif p[0] == "source":
            state = own if p[1] == source else None
            known |= state is not None
        elif state is None:
            continue
        elif p[0] == "defines":
            defines += p[1:]
        else:
            state[p[0]] = p[1]
    if not known:
        return None, None
    names.update(own)
    return names, defines


def main():
    if len(sys.argv) != 7:
        sys.exit(__doc__.strip().splitlines()[-1])
    path, source, src, symfile, data, out = sys.argv[1:]
    names, defines = load(path, source)
    if names is None:
        sys.exit("%s: no source block for %s" % (path, source))
    data = int(data, 16)
    syms = dict(line.split() for line in open(symfile))

    def there(name):
        m = ADDR.match(name)
        return syms.get(name, m.group(1) if m else name)

    def address(name):
        return names.get(there(name))

    def rename(m):
        a = address(m.group(0))
        if a is None:
            return m.group(0) if not ADDR.match(m.group(0)) else "unmapped_" + m.group(0)
        return ("FUN_" if int(a, 16) < data else "d_") + a

    source_text = open(src).read()
    alias = dict(re.findall(r"^\t\.set\t(\.LTHUNK\d+),(\S+)$", source_text, re.M))
    if alias:
        source_text = re.sub(r"^\t\.set\t\.LTHUNK\d+,\S+\n", "", source_text, flags=re.M)
        source_text = re.sub(r"\.LTHUNK\d+\b", lambda m: alias[m.group(0)], source_text)
    token = re.compile(r"(?<![\w$.])[A-Za-z_$][\w$]*(?:\.\d+)?")
    text = []
    keep, literal, missing = True, False, set(defines)
    for line in source_text.split("\n"):
        m = SECTION.match(line)
        if m:
            name = m.group(2) or "." + m.group(1)
            f = re.match(r"\.(?:text|gnu\.linkonce\.t)\.(.+)$", name)
            literal = name.startswith(".rodata")
            keep = literal
            if f:
                n = there(f.group(1))
                keep = n in missing
                missing.discard(n)
                if keep:
                    a = names[n]
                    text.append('\t.section\t.text.FUN_%s,"ax",@progbits' % a)
                continue
            if keep:
                text.append(line)
            continue
        if literal:
            m = LABEL.match(line)
            if m or line.startswith(".LC"):
                keep = bool(KEPT.match(line.split(":")[0]))
        if not keep or re.match(r"^\t\.(local|comm|weak|globl|global|hidden|ident|file)\b", line):
            continue
        if not re.match(r"^\t\.(string|ascii|section)", line):
            line = token.sub(rename, line)
        text.append(line)
    if missing:
        sys.exit("%s does not define %s" % (source, " ".join(sorted(missing))))
    with open(out, "w") as f:
        f.write("\n".join(text))


if __name__ == "__main__":
    main()
