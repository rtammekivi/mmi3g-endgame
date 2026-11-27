#!/usr/bin/env python3
"""jar2jxe and jxe2jar against real class files: classes a firmware jar ships that its lsd.jxe also holds, romized
and unpacked again, each step compared with the other side.
usage: jxe_roundtrip.py [-v] [class ...]"""
import argparse
import difflib
import os
import shutil
import struct
import subprocess
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import jar2jxe
from jxe_romcmp import diff as rom_diff
from lsd import JXE2JAR, dump, fetch_jxe2jar, rom_classes, set_pos_independent

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FW = os.path.join(ROOT, "firmware/3gp-k0942")
IMAGE = os.path.join(FW, "MU9498_ifs-root_41/mnt/ifs-root/lsd/lsd.jxe")
JAR = os.path.join(FW, "MU9498_efs-system_41/scripts/Connectivity/myaudiconnect_nodataconnect.jar")
OUT = os.path.join(ROOT, "out/roundtrip")
ACC_STATIC, ACC_SYNTHETIC = 0x0008, 0x1000
INSN_SIZE = [1] * 256
for _op in (0x10, 0x12, 0x15, 0x16, 0x17, 0x18, 0x19, 0x36, 0x37, 0x38, 0x39, 0x3a, 0xa9, 0xbc):
    INSN_SIZE[_op] = 2
for _op in [0x11, 0x13, 0x14, 0x84, 0xbb, 0xbd, 0xc0, 0xc1, 0xc6, 0xc7] + list(range(0x99, 0xa9)) + list(range(0xb2, 0xb9)):
    INSN_SIZE[_op] = 3
for _op, _n in ((0xc5, 4), (0xb9, 5), (0xc8, 5), (0xc9, 5)):
    INSN_SIZE[_op] = _n
CP_INDEX = set(range(0xb2, 0xba)) | {0xbb, 0xbd, 0xc0, 0xc1, 0xc5}


def jxe2jar(jxe, jar):
    subprocess.run([sys.executable, os.path.join(JXE2JAR, "src/jxe2jar.py"), jxe, jar], check=True, stdout=subprocess.DEVNULL)


def subset(src, dst, names):
    with zipfile.ZipFile(src) as zi, zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED) as zo:
        for n in names:
            zo.writestr(n + ".class", zi.read(n + ".class"))


def romize(jar, name, build):
    work = os.path.join(OUT, "work", name)
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(os.path.join(work, "in"))
    os.makedirs(os.path.join(work, "out"))
    shutil.copy(jar, os.path.join(work, "in", "in.jar"))
    mounts = {"\\in": os.path.join(work, "in"), "\\out": os.path.join(work, "out")}
    rc = jar2jxe.run(["-q", "-le", "-verify", "-nog", "-o", "\\out\\out", "\\in\\in.jar"], mounts, build=build)
    if rc:
        sys.exit("jar2jxe failed on %s (%d)" % (name, rc))
    out = os.path.join(OUT, name + ".jxe")
    shutil.copy(os.path.join(work, "out", "out.jxe"), out)
    set_pos_independent(out)
    return out


def rom(jxe):
    with zipfile.ZipFile(jxe) as z:
        data = z.read("rom.classes")
    return data, rom_classes(data)


def rom_status(a, b, name):
    (ra, ca), (rb, cb) = a, b
    if name not in cb:
        return "missing"
    d = rom_diff(ra, ca[name][0], ca[name][1], rb, cb[name][0], cb[name][1])
    return "equal" if not d else d[0] if isinstance(d[0], str) else "%d words" % len(d)


def vm_view(d, present):
    """What the VM runs from a class file: members in order with flags (Synthetic as the flag), code, max stack and
    locals, handlers, throws, static constant values, inner classes among those present. Constant pool order, debug
    attributes, Deprecated and the class file version left out."""
    n, p, cp, i = struct.unpack_from(">H", d, 8)[0], 10, {}, 1
    while i < n:
        t = d[p]
        if t == 1:
            ln = struct.unpack_from(">H", d, p + 1)[0]
            cp[i], p = ("utf", d[p + 3:p + 3 + ln]), p + 3 + ln
        elif t in (3, 4):
            cp[i], p = (t, d[p + 1:p + 5]), p + 5
        elif t in (5, 6):
            cp[i], p, i = (t, d[p + 1:p + 9]), p + 9, i + 1
        elif t in (7, 8):
            cp[i], p = (t, struct.unpack_from(">H", d, p + 1)), p + 3
        else:
            cp[i], p = (t, struct.unpack_from(">HH", d, p + 1)), p + 5
        i += 1

    def res(k):
        if not k:
            return None
        t, v = cp[k]
        return v.decode("latin-1") if t == "utf" else (t, v.hex()) if t in (3, 4, 5, 6) else (t,) + tuple(map(res, v))

    def attrs(p):
        out = {}
        for _ in range(struct.unpack_from(">H", d, p)[0]):
            nm, ln = struct.unpack_from(">HI", d, p + 2)
            out[res(nm)] = d[p + 8:p + 8 + ln]
            p += 6 + ln
        return out, p + 2

    def code(c):
        stack, locals_, ln = struct.unpack_from(">HHI", c)
        insns, pc = [], 0
        while pc < ln:
            op, at = c[8 + pc], 8 + pc
            if op == 0xc4:
                sub = c[at + 1]
                size, ops = (6, (sub, struct.unpack_from(">Hh", c, at + 2))) if sub == 0x84 else (4, (sub, struct.unpack_from(">H", c, at + 2)))
                insns.append((pc, op, ops, ()))
            elif op in (0xaa, 0xab):
                q = at + 1 + (3 - pc % 4)
                if op == 0xaa:
                    dflt, lo, hi = struct.unpack_from(">iii", c, q)
                    offs = struct.unpack_from(">%di" % (hi - lo + 1), c, q + 12)
                    keys, size = list(range(lo, hi + 1)), q + 12 + 4 * len(offs) - at
                else:
                    dflt, npairs = struct.unpack_from(">ii", c, q)
                    pairs = struct.unpack_from(">%di" % (2 * npairs), c, q + 8)
                    keys, offs, size = pairs[0::2], pairs[1::2], q + 8 + 8 * npairs - at
                insns.append((pc, op, tuple(keys), tuple(pc + o for o in (dflt,) + tuple(offs))))
            else:
                size = INSN_SIZE[op]
                if op in (0x12, 0x13, 0x14):
                    insns.append((pc, 0x12, res(c[at + 1] if op == 0x12 else struct.unpack_from(">H", c, at + 1)[0]), ()))
                elif op in CP_INDEX:
                    insns.append((pc, op, (res(struct.unpack_from(">H", c, at + 1)[0]),) + tuple(c[at + 3:at + size]), ()))
                elif 0x99 <= op <= 0xa8 or op in (0xc6, 0xc7):
                    insns.append((pc, {0xa7: 0xc8, 0xa8: 0xc9}.get(op, op), (), (pc + struct.unpack_from(">h", c, at + 1)[0],)))
                elif op in (0xc8, 0xc9):
                    insns.append((pc, op, (), (pc + struct.unpack_from(">i", c, at + 1)[0],)))
                else:
                    insns.append((pc, op, bytes(c[at + 1:at + size]), ()))
            pc += size
        index = {p: k for k, (p, *_) in enumerate(insns)}
        index[ln] = len(insns)
        body = [(op, ops, tuple(index.get(t, -1) for t in targets)) for _, op, ops, targets in insns]
        q = 8 + ln
        handlers = [(index.get(s, -1), index.get(e, -1), index.get(h, -1), res(t)) for s, e, h, t in
                    (struct.unpack_from(">4H", c, q + 2 + 8 * k) for k in range(struct.unpack_from(">H", c, q)[0]))]
        return stack, locals_, body, handlers

    def members(p):
        out = []
        for _ in range(struct.unpack_from(">H", d, p)[0]):
            acc, nm, ds = struct.unpack_from(">HHH", d, p + 2)
            at, p = attrs(p + 8)
            p -= 2
            m = [acc | (ACC_SYNTHETIC if "Synthetic" in at else 0), res(nm), res(ds)]
            if "ConstantValue" in at and acc & ACC_STATIC:
                m.append(res(struct.unpack(">H", at["ConstantValue"])[0]))
            if "Exceptions" in at:
                b = at["Exceptions"]
                m.append(sorted(map(res, struct.unpack_from(">%dH" % struct.unpack_from(">H", b)[0], b, 2))))
            if "Code" in at:
                m.append(code(at["Code"]))
            out.append(m)
        return out, p + 2

    acc, this, sup, ni = struct.unpack_from(">HHHH", d, p)
    ifaces = [res(x) for x in struct.unpack_from(">%dH" % ni, d, p + 8)]
    fields, p = members(p + 8 + 2 * ni)
    methods, p = members(p)
    at, _ = attrs(p)
    inner = []
    if "InnerClasses" in at:
        b = at["InnerClasses"]
        inner = [e for e in ((res(a), res(o), res(nm), fl) for a, o, nm, fl in
                             (struct.unpack_from(">4H", b, 2 + 8 * k) for k in range(struct.unpack_from(">H", b)[0])))
                 if e[0][1] in present]
    return acc & ~0x0020, res(this), res(sup), ifaces, fields, methods, inner


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("-v", "--verbose", action="store_true", help="print the javap diff of each differing class")
    ap.add_argument("classes", nargs="*")
    args = ap.parse_args()
    fetch_jxe2jar()
    os.makedirs(OUT, exist_ok=True)

    unpacked = os.path.join(OUT, "image.jar")
    if not os.path.exists(unpacked) or os.path.getmtime(unpacked) < os.path.getmtime(IMAGE):
        jxe2jar(IMAGE, unpacked)
    image = rom(IMAGE)
    with zipfile.ZipFile(IMAGE) as z:
        build = dict(l.split("\0")[:2] for l in z.read("META-INF/JXE.MF").decode().split("\n") if "\0" in l)["buildDate"]
    with zipfile.ZipFile(JAR) as z:
        shipped = {n[:-6] for n in z.namelist() if n.endswith(".class")}
    names = [n for n, _ in sorted(image[1].items(), key=lambda kv: kv[1][0]) if n in shipped]
    if args.classes:
        names = [n for n in names if n in {c.replace(".", "/") for c in args.classes}]

    vendor, image_sub = os.path.join(OUT, "vendor.jar"), os.path.join(OUT, "image-sub.jar")
    subset(JAR, vendor, names)
    subset(unpacked, image_sub, names)
    rv = romize(vendor, "vendor", build)
    ri = romize(image_sub, "image-sub", build)
    back = os.path.join(OUT, "vendor-back.jar")
    jxe2jar(rv, back)

    rom_v, rom_i = rom(rv), rom(ri)
    cls_v, cls_i, cls_b = dump(vendor, names), dump(image_sub, names), dump(back, names)
    present = set(names)
    with zipfile.ZipFile(vendor) as zv, zipfile.ZipFile(back) as zb:
        vm_same = {n: vm_view(zv.read(n + ".class"), present) == vm_view(zb.read(n + ".class"), present) for n in names}
    cols = ("jar2jxe(jar)~image", "jar2jxe(jxe2jar(image))~image", "jxe2jar(image)~jar", "jxe2jar(jar2jxe(jar))~jar",
            "vm(jxe2jar(jar2jxe(jar)))~vm(jar)", "jxe2jar(jar2jxe(jar))~jxe2jar(image)")
    same = lambda a, b: "same" if a == b else "differ"
    rows = [(n, rom_status(image, rom_v, n), rom_status(image, rom_i, n), same(cls_i[n], cls_v[n]), same(cls_b.get(n), cls_v[n]),
             "same" if vm_same[n] else "differ", same(cls_b.get(n), cls_i[n])) for n in names]
    w = max(len(n) for n in names)
    print("%-*s  %s" % (w, "class", "  ".join(cols)))
    for r in rows:
        print("%-*s  %s" % (w, r[0], "  ".join("%-*s" % (len(c), v) for c, v in zip(cols, r[1:]))))
    print()
    for i, c in enumerate(cols):
        print("%s: %d of %d" % (c, sum(r[i + 1] in ("equal", "same") for r in rows), len(rows)))
    print("%d classes the jar ships that the image lacks: %s" % (len(shipped - set(image[1])), " ".join(sorted(shipped - set(image[1])))))
    if args.verbose:
        for n in names:
            for (la, a), (lb, b) in ((("jar", cls_v), ("jxe2jar(image)", cls_i)), (("jar", cls_v), ("jxe2jar(jar2jxe(jar))", cls_b)),
                                     (("jxe2jar(jar2jxe(jar))", cls_b), ("jxe2jar(image)", cls_i))):
                if a.get(n) != b.get(n):
                    sys.stdout.writelines(difflib.unified_diff([l + "\n" for l in a.get(n, [])], [l + "\n" for l in b.get(n, [])],
                                                               la + "/" + n, lb + "/" + n, n=2))


if __name__ == "__main__":
    main()
