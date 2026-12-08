import os, re, struct, subprocess, sys
sys.path.insert(0, "tools")
import clscheck
from gensphsetter import dis, parse, FLAGS


def accesses(ins):
    alias = {}
    r0 = None
    res = []
    for l in ins:
        m = re.match(r"mov (r\d+),(r\d+)$", l)
        if m:
            if m.group(1) == "r4":
                alias[m.group(2)] = 0
            else:
                alias.pop(m.group(2), None)
            continue
        m = re.match(r"add #(-?\d+),(r\d+)$", l)
        if m and m.group(2) in alias:
            alias[m.group(2)] += int(m.group(1))
            continue
        m = re.match(r"mov\.w 0x[0-9a-f]+,r0 = ([0-9a-f]+)", l)
        if m:
            r0 = int(m.group(1), 16)
            alias.pop("r0", None)
            continue
        m = re.match(r"mov\.([lwb]) @\(r0,r4\),(r\d+)", l)
        if m:
            res.append((0, r0, m.group(1), "ld"))
            alias.pop(m.group(2), None)
            continue
        m = re.match(r"mov\.([lwb]) (r\d+),@\(r0,r4\)", l)
        if m:
            res.append((0, r0, m.group(1), "st"))
            continue
        m = re.match(r"mov\.([lwb]) @\((\d+),(r\d+)\),(r\d+)", l)
        if m:
            b = alias.get(m.group(3))
            if b is not None:
                res.append((b, int(m.group(2)), m.group(1), "ld"))
            alias.pop(m.group(4), None)
            continue
        m = re.match(r"mov\.([lwb]) (r\d+),@\((\d+),(r\d+)\)", l)
        if m:
            b = alias.get(m.group(4))
            if b is not None:
                res.append((b, int(m.group(3)), m.group(1), "st"))
            continue
        m = re.match(r".* (r\d+)$", l)
        if m and ("," in l):
            dst = l.split(",")[-1].strip()
            if dst in alias and not l.startswith(("cmp", "tst")):
                alias.pop(dst, None)
    return res


def sub_acc(i, B, d, T):
    if B == 0:
        return "    %s &a%d() { return *(%s *)((char *)this + %d); }\n" % (T, i, T, d), "a%d()" % i
    s = "    struct Sub%d { char m_pad[%d]; %s m_v; };\n    Sub%d &sub%d() { return *(Sub%d *)((char *)this + %d); }\n" % (i, d, T, i, i, i, B)
    return s, "sub%d().m_v" % i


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
        if not (20 <= len(ins) <= 27):
            continue
        txt = "\n".join(ins)
        if "cmp/eq #2,r0" not in txt or not txt.rstrip().endswith("mov.l @r15+,r14"):
            continue
        loads, ident, notify = parse(ins)
        if ident is None or notify is None or ident >> 28 not in (0xc, 0x8):
            continue
        acc = accesses(ins)
        keys = []
        for B, d, sz, k in acc:
            if (B, d, sz) not in keys:
                keys.append((B, d, sz))
        if len(keys) < 2:
            continue
        nc += 1
        (B1, d1, _), (B2, d2, sz2) = keys[0], keys[1]
        found = None
        elems = {"l": ["int", "unsigned"], "w": ["unsigned short", "short"], "b": ["unsigned char", "char"]}[sz2]
        for elem in elems:
            for ref in (False, True):
                p = ("const %s &" % elem) if ref else elem
                s1, e1 = sub_acc(1, B1, d1, "int")
                s2, e2 = sub_acc(2, B2, d2, elem)
                body = "struct S%s {\n    void set(%s v) __asm__(\"FUN_%s\");\n    void notify(unsigned id) __asm__(\"FUN_%08x\");\n%s%s};\n\n" % (a, p, a, notify, s1, s2)
                body += "void S%s::set(%s v)\n{\n    if (%s != 2 || %s != v) {\n        %s = v;\n        notify(0x%08x);\n    }\n}\n" % (a, p, e1, e2, e2, ident)
                open("out/set_try.cc", "w").write(FLAGS + "\n" + body)
                if clscheck.check("out/set_try.cc", None, False):
                    found = body
                    break
            if found:
                break
        if found:
            good.append(found)
        else:
            print("FAIL", a, keys)
    open(out, "w").write(FLAGS + "\n" + "\n".join(good))
    print(len(good), "of", nc)


main()
