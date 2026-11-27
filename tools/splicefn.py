#!/usr/bin/env python3
"""Replace the bodies of functions in GCC assembly output with parked bodies (tools/parkfn.py), keeping the C
version's section, label and `.size` so strings, statics and references stay as GCC emitted them.

splicefn.py <file.s> <dir>: every <dir>/<function>.s replaces that function's body in <file.s>; functions <file.s>
does not define are skipped, so several units can share one <dir>. The C body's `-g` labels (`.LFB`, `.LCFI`,
`.LBB`, `.LBE`, `.LFE`) are kept around the parked body for the debug sections."""
import os
import re
import sys


def main():
    path, folder = sys.argv[1:3]
    lines = open(path).read().split("\n")
    for entry in sorted(os.listdir(folder)) if os.path.isdir(folder) else []:
        if not entry.endswith(".s"):
            continue
        name = entry[:-2]
        if "%s:" % name not in lines:
            continue
        start = lines.index("%s:" % name)
        size = [i for i in range(start, len(lines)) if re.fullmatch(r"\t\.size\t ?%s,\s*(\.-|\.Lfe\d+-)%s" % (
            re.escape(name), re.escape(name)), lines[i])][0]
        lfe = re.search(r"(\.Lfe\d+)-", lines[size])
        end = lines.index(lfe.group(1) + ":", start) if lfe else size
        body = open(os.path.join(folder, entry)).read().rstrip("\n").split("\n")
        old = lines[start + 1:end]
        head = [l for l in old if re.fullmatch(r"\.L(FB|CFI|BB|BE)\d+:", l)]
        tail = [l for l in old if re.fullmatch(r"\.LFE\d+:", l)]
        lines[start + 1:end] = head + body + tail
    open(path, "w").write("\n".join(lines))


if __name__ == "__main__":
    main()
