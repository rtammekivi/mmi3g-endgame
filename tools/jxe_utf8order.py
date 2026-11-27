"""Utf8 constants of each class in the order of the vendor's class files: jar2jxe lays out the shared string area as
the class names in reverse jar order, then, walking the classes in reverse jar order, each class's constant pool Utf8
entries in reverse that its ROM class references and no later class placed. The image's string area thus gives the
order of the strings a class introduces; they are permuted among the class's Utf8 slots, other entries keep their
index.
usage: jxe_utf8order.py in.jar out.jar image.jxe|out/lsd/ref/lsd.strings"""
import os
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import jxe_cporder
from jxe_cporder import read_pool, write
import lsd
from lsd import rom_classes


def area_used(r):
    """the string area in address order and, per class, the strings of it the class references"""
    classes = rom_classes(r)
    first = min(o for o, _ in classes.values())
    t = min(o + 8 + struct.unpack_from("<i", r, o + 8)[0] for o, _ in classes.values())
    area = {}
    while t < first:
        n = struct.unpack_from("<H", r, t)[0]
        area[t] = r[t + 2:t + 2 + n]
        t += 2 + n + (n & 1)
    used = {}
    for k, (o, s) in classes.items():
        got = set()
        for i in range(o, o + s - 3, 2):
            x = i + struct.unpack_from("<i", r, i)[0]
            if x in area:
                got.add(area[x])
        used[k] = got
    return [area[t] for t in sorted(area)], used


def string_area(r):
    area, used = area_used(r)
    return {s: i for i, s in enumerate(area)}, used


def utf8_slots(pool):
    return [i for i in range(1, len(pool)) if pool[i] is not None and pool[i][0] == 1]


def permute(d, introduced, rank):
    pool, p = read_pool(d, 8)
    slots = utf8_slots(pool)
    moving = [i for i in slots if pool[i][1] in introduced]
    want = sorted(moving, key=lambda i: -rank[pool[i][1]])
    if moving == want:
        return d
    m = {0: 0}
    for i in range(1, len(pool)):
        if pool[i] is not None:
            m[i] = i
    for slot, i in zip(moving, want):
        m[i] = slot
    order = [i for i in range(1, len(pool)) if pool[i] is not None]
    at = {m[i]: i for i in order}
    order = [at[j] for j in sorted(at)]
    return write(d, p, pool, order, m, len(pool))


def main():
    src, dst, jxe = sys.argv[1:4]
    if jxe.endswith(".jxe"):
        with zipfile.ZipFile(jxe) as z:
            rank, used = string_area(z.read("rom.classes"))
    else:
        rank, used = lsd.ref_strings()
    with zipfile.ZipFile(src) as zi:
        infos = zi.infolist()
        data = {i.filename: zi.read(i.filename) for i in infos}
    names = [i.filename for i in infos if i.filename.endswith(".class")]
    seen = {n[:-6].encode() for n in names}
    out = {}
    for n in reversed(names):
        pool, _ = read_pool(data[n], 8)
        u = used.get(n[:-6], set())
        introduced = {pool[i][1] for i in utf8_slots(pool) if pool[i][1] in u and pool[i][1] not in seen and pool[i][1] in rank}
        seen |= {pool[i][1] for i in utf8_slots(pool) if pool[i][1] in u}
        out[n] = permute(data[n], introduced, rank)
    with zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED) as zo:
        for i in infos:
            zo.writestr(i, out.get(i.filename, data[i.filename]))


if __name__ == "__main__":
    main()
