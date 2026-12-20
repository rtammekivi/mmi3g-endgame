#!/usr/bin/env python3
"""Copy of a jxe without rom.classes: the resources lsd-j2c reads through -jxe."""
import sys
import zipfile


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: jxe_res.py <in.jxe> <out.jxe>")
    with zipfile.ZipFile(sys.argv[1]) as z, zipfile.ZipFile(sys.argv[2], "w") as o:
        for i in z.infolist():
            if i.filename != "rom.classes":
                o.writestr(i, z.read(i), compress_type=i.compress_type)


main()
