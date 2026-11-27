#!/usr/bin/env python3
"""Replace the bodies of some functions in GCC assembly output with the same functions compiled by another compiler.

ccsplice.py <main.s> <alt.s> <function>[,<function>...]: each listed function's body in <main.s> (from its label to
its `.Lfe` label or `.size`) becomes the body from <alt.s>. Jump and pool labels of the spliced body are renamed
`.LS<n>`; its `.LC` constants are mapped to the main file's label with the same contents."""
import re
import sys


def body(lines, name):
    start = lines.index("%s:" % name)
    size = next(i for i in range(start, len(lines)) if re.fullmatch(r"\t\.size\t ?%s,.*" % re.escape(name), lines[i]))
    lfe = re.search(r"(\.Lfe\d+)-", lines[size])
    end = lines.index(lfe.group(1) + ":", start) if lfe else size
    return start + 1, end


def constants(lines):
    out = {}
    for i, l in enumerate(lines):
        m = re.fullmatch(r"(\.LC\d+):", l)
        if m:
            j = i + 1
            while j < len(lines) and not re.match(r"[.\w]+:|\t\.(section|text|data|align)\b|\.section", lines[j]):
                j += 1
            out[m.group(1)] = tuple(lines[i + 1:j])
    return out


def main():
    main_path, alt_path, names = sys.argv[1:4]
    lines = open(main_path).read().split("\n")
    alt = open(alt_path).read().split("\n")
    by_content = {}
    for label, content in constants(lines).items():
        by_content.setdefault(content, label)
    lc = {label: by_content.get(content) for label, content in constants(alt).items()}
    for name in names.split(","):
        a, b = body(alt, name)
        new = []
        for l in alt[a:b]:
            def const(m):
                if not lc.get(m.group(0)):
                    sys.exit("ccsplice: %s in %s has no match in %s" % (m.group(0), name, main_path))
                return lc[m.group(0)]
            l = re.sub(r"\.LC\d+\b", const, l)
            new.append(re.sub(r"\.L(\d+)\b", r".LS\1", l))
        s, e = body(lines, name)
        lines[s:e] = new
    open(main_path, "w").write("\n".join(lines))


if __name__ == "__main__":
    main()
