"""Generate change-notifying setters with plain members: `if (m_state == 2 && m_value == v) return; m_value = v;
notify(id);`: genplainsetter.py <out.cc> <address file or addresses>. Reads the state and value offsets and the value
width from the firmware code, sweeps the value type, and keeps functions that match."""
import contextlib
import io
import os
import re
import struct
import sys

sys.path.insert(0, "tools")
import clscheck
import clsdiff
from classdb import fw, off

FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n"
TYPES = {4: ["int", "unsigned"], 2: ["unsigned short", "short"], 1: ["unsigned char", "char", "bool"]}
SHAPES = 4


def starts():
    return sorted(int(l.split()[1], 16) for l in open("layout/MMI3GApplication.hnav.bodies") if l.startswith("F "))


def parse(a, end):
    if off(a) is None or end - a > 80:
        return None
    ins = [t.split("!")[0].strip() for _, t in clsdiff.dis(fw[off(a):off(end)])]
    if "cmp/eq #2,r0" not in ins[:12] or "tst r4,r4" in ins[:4]:
        return None
    regs = {"r4": 0}
    acc = []
    ident = notify = None
    if "rts" in ins:
        ins = ins[:ins.index("rts") + 2]
    for i, t in enumerate(ins):
        m = re.match(r"mov\.([wl]) 0x([0-9a-f]+),(r\d+)", t)
        if m:
            ad = a + int(m.group(2), 16)
            v = struct.unpack_from("<I" if m.group(1) == "l" else "<H", fw, off(ad))[0]
            if m.group(1) == "l" and m.group(3) == "r5":
                ident = v
            elif m.group(1) == "l" and 0x8040000 <= v < 0x93ca000 and notify is None:
                notify = v
            regs[m.group(3)] = ("k", v)
            continue
        m = re.match(r"mov (r\d+),(r\d+)$", t)
        if m:
            regs[m.group(2)] = regs.get(m.group(1))
            continue
        m = re.match(r"add #(-?\d+),(r\d+)$", t)
        if m and isinstance(regs.get(m.group(2)), int):
            regs[m.group(2)] += int(m.group(1))
            continue
        m = re.match(r"add (r\d+),(r\d+)$", t)
        if m:
            x, y = regs.get(m.group(1)), regs.get(m.group(2))
            if isinstance(x, int) and isinstance(y, tuple):
                regs[m.group(2)] = x + y[1]
            elif isinstance(y, int) and isinstance(x, tuple):
                regs[m.group(2)] = y + x[1]
            else:
                regs[m.group(2)] = None
            continue
        m = re.match(r"mov\.([bwl]) (@\S+),(r\d+)$", t) or re.match(r"mov\.([bwl]) (r\d+),(@\S+)$", t)
        if m:
            load = m.group(2).startswith("@")
            mem = m.group(2) if load else m.group(3)
            mm = re.match(r"@\((\d+),(r\d+)\)$", mem)
            mr = re.match(r"@\(r0,(r\d+)\)$", mem)
            m1 = re.match(r"@(r\d+)$", mem)
            ad = None
            if mm and isinstance(regs.get(mm.group(2)), int):
                ad = regs[mm.group(2)] + int(mm.group(1))
            elif mr and isinstance(regs.get(mr.group(1)), int) and isinstance(regs.get("r0"), tuple):
                ad = regs[mr.group(1)] + regs["r0"][1]
            elif m1 and isinstance(regs.get(m1.group(1)), int):
                ad = regs[m1.group(1)]
            if ad is not None:
                acc.append((ad, {"b": 1, "w": 2, "l": 4}[m.group(1)], load))
            if load:
                regs[m.group(3)] = None
            continue
        m = re.match(r"\S+ .*,(r\d+)$", t)
        if m and not t.startswith(("cmp", "tst", "mov.l r", "mov.w r", "mov.b r")):
            regs[m.group(1)] = None
    loads = [x for x in acc if x[2]]
    stores = [x for x in acc if not x[2]]
    if len(loads) != 2 or len(stores) != 1 or ident is None or notify is None:
        return None
    (s, ssz, _), (v, vsz, _) = loads
    if ssz != 4 or stores[0][:2] != (v, vsz) or s == v or abs(s - v) < vsz:
        return None
    return s, v, vsz, ident, notify


def emit(a, p, ty, shape):
    s, v, vsz, ident, notify = p
    fields = sorted([(s, "int m_state;", 4), (v, "%s m_value;" % ty, vsz)])
    body, pos = "", 0
    for o, d, z in fields:
        if o > pos:
            body += "    char m_%d[%d];\n" % (pos, o - pos)
        body += "    %s\n" % d
        pos = o + z
    par = ("const %s &" % ty) if shape & 2 else ty + " "
    t = "struct S%08x {\n    void set(%sv) __asm__(\"FUN_%08x\");\n    void notify(unsigned id) __asm__(\"FUN_%08x\");\n%s};\n\n" % (a, par, a, notify, body)
    t += "void S%08x::set(%sv)\n{\n" % (a, par)
    if shape & 1:
        t += "    if (m_state != 2 || m_value != v) {\n        m_value = v;\n        notify(0x%08x);\n    }\n}\n\n" % ident
    else:
        t += "    if (m_state == 2 && m_value == v)\n        return;\n    m_value = v;\n    notify(0x%08x);\n}\n\n" % ident
    return t


def check(path, items):
    open(path, "w").write(FLAGS + "".join(b for _, b in items))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(path, None, True)
    res = buf.getvalue()
    bad = set(int(x, 16) for x in re.findall(r"differs: FUN_([0-9a-f]{8})", res))
    if "rror" in res and not bad:
        sys.exit(res[:3000])
    return bad


def main():
    out = sys.argv[1]
    addrs = []
    for x in sys.argv[2:]:
        addrs += [int(y, 16) for y in (open(x).read().split() if os.path.exists(x) else [x])]
    st = starts()
    nxt = dict(zip(st, st[1:]))
    ps = {}
    for a in addrs:
        p = a in nxt and parse(a, nxt[a])
        if p:
            ps[a] = p
    good = {}
    for shape in range(SHAPES):
        for k in range(3):
            items = [(a, emit(a, p, TYPES[p[2]][k], shape)) for a, p in ps.items() if a not in good and k < len(TYPES[p[2]])]
            if not items:
                continue
            bad = check(out, items)
            good.update((a, b) for a, b in items if a not in bad)
    check(out, sorted(good.items()))
    print("matched", len(good), "of", len(ps), "parsed,", len(addrs), "addresses")
    for a in sorted(set(ps) - set(good)):
        print("differs %08x" % a)


if __name__ == "__main__":
    main()
