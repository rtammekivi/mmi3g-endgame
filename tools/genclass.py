#!/usr/bin/env python3
"""Write a skeleton header for an MMI3GApplication class from a classdb.py listing: its bases (primary and one
secondary) and the class itself with every vtable slot declared in firmware order, named from trace strings where
known, each function the class owns with its FUN_ label. Checks the layout by compiling a copy that emits the
vtables and comparing every slot with the firmware. Signatures are placeholders until a method is written."""
import argparse
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from classdb import RODATA, TEXT, fw, off, word
from genclientbase import classes

PURE = 0x0804aed4


def thunk_target(a):
    for pc in range(a, a + 16, 2):
        op = struct.unpack_from("<H", fw, off(pc))[0]
        if op >> 12 == 0xD:
            v = word((pc & ~3) + 4 + (op & 0xFF) * 4)
            if TEXT[0] <= v < RODATA and v != a:
                return v
    return None


def thunk_adjust(a):
    h = [struct.unpack_from("<H", fw, off(a + 2 * i))[0] for i in range(5)]
    if h[0] == 0xD301 and h[1] == 0x432B and h[2] >> 8 == 0x74:
        return (h[2] & 0xFF) - (0x100 if h[2] & 0x80 else 0)
    if h[0] == 0x9102 and h[1] == 0xD302 and h[2] == 0x432B and h[3] == 0x341C:
        return h[4] - (0x10000 if h[4] & 0x8000 else 0)
    return None


def load(path):
    vts, names = {}, {}
    for c in classes(path):
        vts[c["point"]] = c
    for line in open(path):
        p = line.split()
        if p[0] == "name":
            names[int(p[1], 16)] = p[2].split("::")[1]
        elif p[0] == "vtable" and len(p) > 5:
            vts[int(p[1], 16)]["base"] = int(p[5], 16)
    return vts, names


def find_base(vts, slots):
    best, score = None, 0
    for p, c in vts.items():
        prim = c["slots"][0][1]
        if len(prim) != len(slots):
            continue
        s = sum(1 for a, b in zip(prim[2:], slots[2:]) if a == b)
        if s > score:
            best, score = p, s
    return best


def ident(s):
    return re.sub(r"\W", "_", s)


class Gen:
    def __init__(self, vts, names, base_len=None):
        self.vts, self.names, self.base_len = vts, names, base_len

    def shared(self, f):
        return sum(1 for c in self.vts.values() if any(f in sl for _, sl in c["slots"])) > 1

    def cname(self, p):
        n = self.vts[p]["name"]
        return n if n != "-" else "C_%08x" % p if isinstance(p, int) else "C_" + p

    def decl(self, n, f):
        if f == PURE:
            return "    virtual void %s() = 0;" % n
        return '    virtual void %s() __asm__("FUN_%08x");' % (n, f)

    def fn_name(self, f, fallback):
        n = self.names.get(f)
        return ident(n) if n and n != "?" else fallback

    def run(self, p):
        c = self.vts[p]
        prim = c["slots"][0][1]
        blist = [(0, c["base"], None)] if c.get("base") else []
        if not blist and self.base_len:
            b = "%08x_0" % p
            impl = [f if self.shared(f) else PURE for f in prim[2:self.base_len]]
            self.vts[b] = {"name": "C_%08x_0" % p, "slots": [(0, [0, 0] + impl)]}
            blist = [(0, b, None)]
        for top, sl in c["slots"][1:]:
            b = find_base(self.vts, sl)
            if b is None:
                b = "%08x_%d" % (p, top)
                self.vts[b] = {"name": "C_%08x_%d" % (p, top), "slots": [(0, [0, 0] + [PURE] * (len(sl) - 2))]}
            blist.append((top, b, sl))
        fname, used = {}, set()
        out = ["#pragma interface", ""]
        for k, (top, b, sl) in enumerate(blist):
            own = self.vts[b]["slots"][0][1]
            bname = self.cname(b)
            lines = ["class %s {" % bname, "public:", "    %s();" % bname, "    virtual ~%s();" % bname]
            for i in range(2, len(own)):
                if sl is None:
                    d = prim[i] if prim[i] != own[i] else None
                else:
                    d = thunk_target(sl[i]) if sl[i] != own[i] and thunk_adjust(sl[i]) == -top else None
                if d in fname:
                    n = fname[d]
                else:
                    n = self.fn_name(d, None) if d else None
                    n = n or self.fn_name(own[i], "vf%d_%s" % (i, self.cname(b)[2:]))
                    while n in used:
                        n += "_" + self.cname(b)[2:]
                if d:
                    fname[d] = n
                used.add(n)
                impl = own[i]
                if sl is not None and impl == PURE and d is None:
                    impl = sl[i]
                lines.append(self.decl(n, impl))
            nxt = blist[k + 1][0] if k + 1 < len(blist) else None
            if nxt is not None and nxt - top > 4:
                lines += ["", "protected:", "    int m_data[%d];" % ((nxt - top - 4) // 4)]
            out += lines + ["};", ""]
        b1len = len(self.vts[blist[0][1]]["slots"][0][1]) if blist and blist[0][2] is None else 2
        over = [prim[i] for i in range(2, b1len) if prim[i] in fname]
        order = over + prim[b1len:]
        name = self.cname(p)
        body = ["class %s%s {" % (name, (" : " + ", ".join("public " + self.cname(b) for _, b, _ in blist)) if blist else ""),
                "public:", "    %s(void *context);" % name, "    virtual ~%s();" % name]
        seen = set()
        for i, f in enumerate(order):
            if f in seen and (i < len(over) or f in fname):
                continue
            seen.add(f)
            n = fname.get(f) or self.fn_name(f, "vf_%08x" % f)
            while n in used and f not in fname:
                n += "_"
            used.add(n)
            body.append(self.decl(n, f))
        return out + body + ["};", ""]


def check(header, p, vts):
    """Emit the vtables (no #pragma interface) and compare their slots, by FUN_ label, with the firmware."""
    text = open(header).read().replace("#pragma interface", "")
    with tempfile.TemporaryDirectory() as tmp:
        src = os.path.join(tmp, "t.cc")
        open(src, "w").write(text.replace("(void *context);", "();") + "".join("%s::%s() {}\n%s::~%s() {}\n" % (n, n, n, n)
                                            for n in re.findall(r"^class (\w+)", text, re.M)))
        g = os.environ["GCC_3_4_4"] + "/gcc"
        res = subprocess.run([g + "/xgcc", "-B" + g + "/", "-m4", "-ml", "-fno-leading-underscore", "-Os", "-fno-rtti",
                              "-fno-exceptions", "-S", "-o", "-", src], capture_output=True, text=True)
        if res.returncode:
            print(res.stderr[:3000])
            return False
    asm = res.stdout
    name = vts[p]["name"] if vts[p]["name"] != "-" else "C_%08x" % p
    m = re.search(r"^_ZTV%d%s:\n((?:\t\.long\t.*\n)+)" % (len(name), name), asm, re.M)
    if not m:
        print("no vtable emitted")
        return False
    got = [l.split("\t")[-1] for l in m.group(1).splitlines()]
    want = []
    for top, slots in vts[p]["slots"]:
        want += [str(-top & 0xffffffff) if top else "0", "0"] + ["FUN_%08x" % s for s in slots]
    bad = 0
    for i, (g_, w) in enumerate(zip(got, want)):
        if g_.startswith("FUN_") or g_ == "__cxa_pure_virtual":
            ok = g_ == w or g_ == "__cxa_pure_virtual" and w == "FUN_%08x" % PURE
        elif g_.startswith("_Z"):
            ok = w.startswith("FUN_")
        else:
            ok = int(g_, 0) & 0xffffffff == int(w, 0) & 0xffffffff
        if not ok:
            bad += 1
            print("slot %d: got %s want %s" % (i, g_, w))
    if len(got) != len(want):
        print("length: got %d want %d" % (len(got), len(want)))
        bad += 1
    print("vtable %s: %d words, %d differ" % (name, len(want), bad))
    return bad == 0


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("classes")
    ap.add_argument("vtable")
    ap.add_argument("out")
    ap.add_argument("--base-len", type=int, help="primary base slot count when the base vtable is not in the listing")
    a = ap.parse_args()
    vts, names = load(a.classes)
    p = int(a.vtable, 16)
    open(a.out, "w").write("\n".join(Gen(vts, names, a.base_len).run(p)))
    sys.exit(0 if check(a.out, p, vts) else 1)


if __name__ == "__main__":
    main()
