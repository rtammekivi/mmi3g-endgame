import os, re, struct, subprocess, sys
sys.path.insert(0, "tools")
import clscheck
from gensphsetter import dis, parse, FLAGS


def main():
    out = sys.argv[1]
    addrs = open(sys.argv[2]).read().split()
    good = []
    nc = 0
    for a in addrs:
        ai = int(a, 16)
        try:
            ins = dis(ai)
        except Exception:
            continue
        if not (36 <= len(ins) <= 40):
            continue
        txt = "\n".join(ins)
        if "cmp/eq #2,r0" not in txt or "mov.l r9,@-r15" not in txt:
            continue
        S = None
        m = re.search(r"mov\.w 0x[0-9a-f]+,r0 = ([0-9a-f]+)\nmov\.l @\(r0,r4\),r0\ncmp/eq #2,r0", txt)
        if m:
            S = int(m.group(1), 16)
        else:
            m = re.search(r"mov\.l @\((\d+),r4\),r0\ncmp/eq #2,r0", txt)
            if m:
                S = int(m.group(1))
        fns = re.findall(r"mov\.l 0x[0-9a-f]+,r0 = ([0-9a-f]+)", txt)
        offs = re.findall(r"mov\.w 0x[0-9a-f]+,r1 = ([0-9a-f]+)", txt)
        small = re.findall(r"add #(\d+),r4", txt)
        ident = re.search(r"mov\.l 0x[0-9a-f]+,r5 = ([0-9a-f]+)", txt)
        nt = re.search(r"mov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)\nmov r14,r15", txt)
        if S is None or len(fns) < 2 or not ident or not nt or (not offs and not small):
            continue
        O = int(offs[0], 16) if offs else int(small[0])
        eq, asg = int(fns[0], 16), int(fns[1], 16)
        nc += 1
        body = "struct T%s {\n    bool eq(const T%s &v) __asm__(\"FUN_%08x\");\n    int assign(const T%s &v) __asm__(\"FUN_%08x\");\n    char m_raw[16];\n};\n\n" % (a, a, eq, a, asg)
        body += "struct S%s {\n    void set(const T%s &v) __asm__(\"FUN_%s\");\n    void notify(unsigned id) __asm__(\"FUN_%s\");\n    int &word(int off) { return *(int *)((char *)this + off); }\n    T%s &obj(int off) { return *(T%s *)((char *)this + off); }\n};\n\n" % (a, a, a, nt.group(1).zfill(8), a, a)
        body += "void S%s::set(const T%s &v)\n{\n    if (word(%d) != 2 || !obj(%d).eq(v)) {\n        obj(%d).assign(v);\n        notify(0x%s);\n    }\n}\n" % (a, a, S, O, O, ident.group(1))
        open("out/set_try.cc", "w").write(FLAGS + "\n" + body)
        if clscheck.check("out/set_try.cc", None, False):
            good.append(body)
        else:
            print("FAIL", a)
    open(out, "w").write(FLAGS + "\n" + "\n".join(good))
    print(len(good), "of", nc)


main()
