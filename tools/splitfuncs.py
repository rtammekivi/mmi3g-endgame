#!/usr/bin/env python3
"""Split GCC -ffunction-sections assembly of FUN_xxxxxxxx functions into one file per function (c_xxxxxxxx.s), each
hidden unless the exports list names it, so every function links as its own object. References to the FUN_ address
of an import's PLT entry or of an export, and to the d_ address of an imported object, use that name. An optional map of 'symbol address' lines first renames
symbols GCC names itself (constructors, destructors, thunks, vtables) to their FUN_/d_ address; functions left
without an address are dropped as unused. Prints 'name file address' lines for cplace.py."""
import os
import re
import sys

SEC = re.compile(r"^\t\.section\t\.(?:text|gnu\.linkonce\.t)\.([^,]+),|^\.section\t\.(FUN_[0-9a-f]{8}),")
REF = re.compile(r"\bFUN_([0-9a-f]{8})\b")
DREF = re.compile(r"\bd_([0-9a-f]{8})\b")


def main():
    src, outdir, exports, link = sys.argv[1:5]
    syms = {}
    if len(sys.argv) > 5:
        for line in open(sys.argv[5]):
            k, a = line.split()
            syms[k] = ("FUN_%08x" if int(a, 16) < 0x093caf60 else "d_%08x") % int(a, 16)
    exported = set(open(exports).read().split())
    named = {}
    imported = {}
    for line in open(link):
        p = line.split("#", 1)[0].split()
        if len(p) >= 3 and p[0] in ("import", "export"):
            named.setdefault(p[2], p[1])
            if p[0] == "import":
                imported.setdefault(p[2], p[1])
    text = open(src).read()
    if syms:
        text = re.sub(r"(?<![\w$])(" + "|".join(map(re.escape, syms)) + r")\b", lambda r: syms[r.group(1)], text)
        text = re.sub(r"^\t\.(?:local|comm)\t(?:" + "|".join(sorted(set(syms.values()))) + r")\b.*\n", "", text, flags=re.M)
    alias = dict(re.findall(r"^\t\.set\t(\.LTHUNK\d+),(\S+)$", text, re.M))
    if alias:
        text = re.sub(r"^\t\.set\t\.LTHUNK\d+,\S+\n", "", text, flags=re.M)
        text = re.sub(r"\.LTHUNK\d+\b", lambda r: alias[r.group(0)], text)
    head = []
    funcs = []
    for line in text.splitlines():
        m = SEC.match(line)
        if m:
            name = m.group(1) or m.group(2)
            funcs.append((name, ["\t.section\t.text.%s,\"ax\",@progbits" % name]))
        elif line.startswith("\t.ident"):
            continue
        elif funcs:
            line = REF.sub(lambda r: named.get(r.group(1), r.group(0)), line)
            funcs[-1][1].append(DREF.sub(lambda r: imported.get(r.group(1), r.group(0)), line))
        elif not line.startswith("\t.file"):
            head.append(line)
    for sec, body in funcs:
        m = re.match(r"FUN_([0-9a-f]{8})$", sec)
        if not m:
            continue
        addr = m.group(1)
        if any(l.startswith("\t.section") for l in body[1:]):
            sys.exit("%s: FUN_%s switches section; give it its own cobjects line" % (src, addr))
        name = "FUN_" + addr
        path = os.path.join(outdir, "c_%s.s" % addr)
        with open(path, "w") as f:
            f.write("\n".join(head + body) + "\n")
            if not any(l.strip() == ".global\t" + name for l in body):
                f.write("\t.global %s\n" % name)
            if name not in exported:
                f.write("\t.hidden %s\n" % name)
        print("c_%s %s.o %s" % (addr, path[:-2], addr))


if __name__ == "__main__":
    main()
