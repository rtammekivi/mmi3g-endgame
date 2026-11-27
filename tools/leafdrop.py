#!/usr/bin/env python3
"""Drop generated leaf definitions of the functions that the given assembly files (a source's split output) define."""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEF = re.compile(r"(?:^|; )(?:int|void) (FUN_[0-9a-f]{8})\(")


def main():
    names = set()
    for s in sys.argv[1:]:
        names.update(re.findall(r"^\t\.section\t\.text\.(FUN_[0-9a-f]{8}),", open(s).read(), re.M))
    dropped = 0
    for f in sorted(glob.glob(os.path.join(ROOT, "src/MMI3GApplication/leaf/*.cc"))):
        lines = open(f).readlines()
        keep = [l for l in lines if not (DEF.search(l) and DEF.search(l).group(1) in names)]
        if len(keep) != len(lines):
            dropped += len(lines) - len(keep)
            open(f, "w").writelines(keep)
    print(dropped, "leaf definitions dropped")


if __name__ == "__main__":
    main()
