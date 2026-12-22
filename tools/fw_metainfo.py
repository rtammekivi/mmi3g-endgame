#!/usr/bin/env python3
import re
import sys
import zlib

BLOCK = 0x80000


def metafile_checksum(text):
    return "%08x" % zlib.crc32(re.sub(r'MetafileChecksum = "[0-9a-f]*"\r\n', "", text).encode("latin-1"))


def update(text, section, image):
    data = open(image, "rb").read()
    start = text.index("\r\n[" + section + "]\r\n") + 2
    end = text.find("\r\n[", start)
    end = len(text) if end < 0 else end
    body = text[start:end]
    lines = [l for l in body.split("\r\n") if not l.startswith("CheckSum")]
    sums = ["%x" % zlib.crc32(data[i:i + BLOCK]) for i in range(0, len(data), BLOCK)]
    out = []
    for l in lines:
        if l.startswith("FileSize"):
            out.append('FileSize = "%d"' % len(data))
            out += ['CheckSum%s = "%s"' % (str(i) if i else "", s) for i, s in enumerate(sums)]
        else:
            out.append(l)
    return text[:start] + "\r\n".join(out) + text[end:], len(data)


def set_layout_size(text, section, size):
    start = text.index("\r\n[" + section + "]\r\n") + 2
    end = text.index("\r\n\r\n", start)
    body = re.sub(r'ImageSize = "\d+"', 'ImageSize = "%d"' % size, text[start:end])
    return text[:start] + body + text[end:]


def main():
    if len(sys.argv) < 4:
        sys.exit("usage: fw_metainfo.py <metainfo2.txt> <unit> <component>=<image>|post:<unit>=<script>|release=<name>|common:<key>=<value>|module:<component>:<key>=<value>|version:<component>=<n>...")
    path, unit = sys.argv[1], sys.argv[2]
    text = open(path, "rb").read().decode("latin-1")
    if metafile_checksum(text) != re.search(r'MetafileChecksum = "([0-9a-f]*)"', text).group(1):
        sys.exit("input MetafileChecksum does not verify")
    for arg in sys.argv[3:]:
        comp, image = arg.split("=", 1)
        if comp.startswith("version:"):
            sect = "\r\n[%s\\%s\\41\\default\\Application]\r\n" % (unit, comp[8:])
            start = text.index(sect)
            end = text.index("\r\n\r\n", start + len(sect))
            text = text[:start] + re.sub(r'Version = "\d+"', 'Version = "%s"' % image, text[start:end]) + text[end:]
            continue
        if comp.startswith("module:"):
            name, key = comp[7:].split(":")
            sect = "\r\n[%s\\%s\\41\\default\\Application]\r\n" % (unit, name)
            start = text.index(sect) + len(sect)
            end = text.index("\r\n\r\n", start)
            body = re.sub(r'(?m)^%s = "[^"]*"\r\n' % re.escape(key), "", text[start:end] + "\r\n")
            text = text[:start] + body + '%s = "%s"' % (key, image) + text[end:]
            continue
        if comp.startswith("common:"):
            key = comp[7:]
            start = text.index("[common]\r\n") + len("[common]\r\n")
            end = text.index("\r\n\r\n", start)
            body = re.sub(r'(?m)^%s = "[^"]*"\r\n' % re.escape(key), "", text[start:end] + "\r\n")
            body = body + '%s = "%s"' % (key, image) if image else body[:-2]
            text = text[:start] + body + text[end:]
            continue
        if comp == "release":
            text = re.sub(r'(?m)^release = "[^"]*"', 'release = "%s"' % image, text, count=1)
            continue
        if comp.startswith("post:"):
            sect = "\r\n[%s]\r\n" % comp[5:]
            start = text.index(sect)
            end = text.index("\r\n\r\n", start + len(sect))
            crc = "%x" % zlib.crc32(open(image, "rb").read())
            text = text[:start] + re.sub(r'scriptPostCRC = "[0-9a-f]*"', 'scriptPostCRC = "%s"' % crc,
                                         text[start:end]) + text[end:]
            continue
        text, size = update(text, "%s\\%s\\41\\default\\Application" % (unit, comp), image)
        for layout in re.findall(r"\[(MU\d+\\ImageLayout\\%s)\]" % re.escape(comp), text):
            text = set_layout_size(text, layout, size)
    text = re.sub(r'MetafileChecksum = "[0-9a-f]*"', 'MetafileChecksum = "%s"' % metafile_checksum(text), text)
    open(path, "wb").write(text.encode("latin-1"))


if __name__ == "__main__":
    main()
