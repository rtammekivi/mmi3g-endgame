import os, re, struct, subprocess, sys
sys.path.insert(0, "tools")
import clscheck
from classdb import fw, off

A = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
B = "firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/apps/MMI3GApplication"
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"


def word(a):
    return struct.unpack_from("<I", fw, off(a))[0]


def half(a):
    return struct.unpack_from("<H", fw, off(a))[0]


def dis(a):
    t = open(A + "FUN_%08x.S" % a).read()
    n = t.count("\t.short")
    out = subprocess.run(["python3", "-I", "tools/disasm.py", B, "%x" % a, "%x" % (a + 2 * n)], capture_output=True, text=True).stdout
    res = []
    for l in out.splitlines():
        m = re.match(r"^\s*([0-9a-f]+):\t[0-9a-f ]+\t(.*)", l)
        t = re.sub(r"\s+", " ", m.group(2).strip())
        mm = re.search(r"mov\.([lw]) 0x([0-9a-f]+),(r\d+)", t)
        if mm:
            ad = int(mm.group(2), 16)
            v = word(ad) if mm.group(1) == "l" else half(ad)
            t = "mov.%s #%d,%s" % (mm.group(1), v, mm.group(3)) if False else t + " = %x" % v
        res.append(t)
    return res


def parse(ins):
    st = val = None
    notify = ident = None
    r0 = None
    loads = []
    for i, l in enumerate(ins):
        m = re.match(r"mov\.w 0x[0-9a-f]+,r0 = ([0-9a-f]+)", l)
        if m:
            r0 = int(m.group(1), 16)
        m = re.match(r"mov\.l @\((\d+),r4\),r0", l)
        if m:
            loads.append(int(m.group(1)))
        if re.match(r"mov\.l @\(r0,r4\),r0", l) and r0 is not None:
            loads.append(r0)
        m = re.match(r"mov\.l 0x[0-9a-f]+,r5 = ([0-9a-f]+)", l)
        if m:
            ident = int(m.group(1), 16)
        m = re.match(r"mov\.l 0x[0-9a-f]+,r1 = (0[0-9a-f]{7}|[0-9a-f]{7,8})", l)
        if m and i + 6 < len(ins) + 6:
            cand = int(m.group(1), 16)
            if 0x8000000 <= cand < 0x93ca000:
                notify = cand
    return loads, ident, notify


def main():
    out = sys.argv[1]
    addrs = open(sys.argv[2]).read().split()
    items = []
    for a in addrs:
        ai = int(a, 16)
        try:
            ins = dis(ai)
        except Exception:
            continue
        if not (20 <= len(ins) <= 27):
            continue
        txt = "\n".join(ins)
        if "cmp/eq #2,r0" not in txt or not txt.rstrip().endswith("mov.l @r15+,r14"):
            continue
        loads, ident, notify = parse(ins)
        if ident is None or notify is None or ident >> 28 not in (0xc, 0x8):
            continue
        items.append((a, ins, notify, ident))
    print(len(items), "candidates")
    good = []
    for a, ins, notify, ident in items:
        txt = "\n".join(ins)
        offs = []
        for m in re.finditer(r"mov\.w 0x[0-9a-f]+,r0 = ([0-9a-f]+)", txt):
            offs.append(int(m.group(1), 16))
        for m in re.finditer(r"@\((\d+),r4\)", txt):
            offs.append(int(m.group(1)))
        for m in re.finditer(r"@\((\d+),r1\)", txt):
            pass
        found = None
        # offsets: state is the first, value the second distinct one
        seq = []
        for m in re.finditer(r"(?:mov\.w 0x[0-9a-f]+,r0 = ([0-9a-f]+)|mov\.[lwb] @\((\d+),r4\),r\d+|mov\.[lwb] r\d+,@\((\d+),r4\))", txt):
            v = m.group(1) and int(m.group(1), 16) or m.group(2) and int(m.group(2)) or m.group(3) and int(m.group(3))
            seq.append(v)
        distinct = []
        for v in seq:
            if v not in distinct:
                distinct.append(v)
        if len(distinct) < 2:
            print('FAIL', a)
            continue
        S, V = distinct[0], distinct[1]
        for elem in ("int", "unsigned short", "short", "unsigned char", "char", "unsigned"):
            for ref in (False, True):
                p = ("const %s &" % elem) if ref else elem
                body = "struct S%s {\n    void set(%s v) __asm__(\"FUN_%s\");\n    void notify(unsigned id) __asm__(\"FUN_%08x\");\n    int &word(int off) { return *(int *)((char *)this + off); }\n    %s &val(int off) { return *(%s *)((char *)this + off); }\n};\n\n" % (a, p, a, notify, elem, elem)
                body += "void S%s::set(%s v)\n{\n    if (word(%d) != 2 || val(%d) != v) {\n        val(%d) = v;\n        notify(0x%08x);\n    }\n}\n" % (a, p, S, V, V, ident)
                open("out/set_try.cc", "w").write(FLAGS + "\n" + body)
                if clscheck.check("out/set_try.cc", None, False):
                    found = body
                    break
            if found:
                break
        if found:
            good.append(found)
        else:
            print('FAIL', a)
    open(out, "w").write(FLAGS + "\n" + "\n".join(good))
    print(len(good), "of", len(items))


if __name__ == "__main__":
    main()
