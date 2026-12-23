"""Generate the DSI stub senders with byte/short/word/operator= payloads: genstubpayload.py <out.cc> <file with FUN addresses>; interprets the code after the message constructor into stores and assigns, tries absolute and sub-object forms and keeps functions that match."""
import re, sys, os, itertools
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
ONLY = open(sys.argv[2]).read().split()
OUT = sys.argv[1]
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"


def ins_of(a):
    t = open(D + "FUN_%s.S" % a).read()
    return [re.sub(r"^0[0-9a-f]{7} ", "", l.split("! ", 1)[1]) for l in t.split("\n") if l.startswith("\t.short")]


def z(h):
    return h.zfill(8)


def parse(a):
    ins = ins_of(a)
    txt = "\n".join(ins)
    ni = next(i for i, l in enumerate(ins) if "! 807e738" in l)
    ci = next(i for i, l in enumerate(ins) if i > ni and l.startswith("jsr @r1"))
    size = None
    for l in ins[ni - 3:ni + 4]:
        m = re.match(r"mov #(\d+),r4$", l)
        if m:
            size = int(m.group(1))
        m = re.match(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)$", l)
        if m:
            size = int(m.group(1), 16)
    kind = None
    for l in ins[ni:ci + 1]:
        m = re.match(r"mov\.w 0x[0-9a-f]+,r6 ! ([0-9a-f]+)$", l)
        if m:
            kind = int(m.group(1), 16)
        m = re.match(r"mov #(\d+),r6$", l)
        if m:
            kind = int(m.group(1))
    ctor = None
    for l in ins[ni:ci + 1]:
        m = re.match(r"mov\.l 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", l)
        if m:
            ctor = z(m.group(1))
    idm = re.search(r"mov\.l 0x[0-9a-f]+,r7 ! ([0-9a-f]+)", txt)
    ident = idm.group(1)
    send = "FUN_0806f404" if "! 806f404" in txt else "FUN_0806f2a0"
    # params
    pre = ins[:next(i for i, l in enumerate(ins) if l.startswith("jsr"))]
    preg = {}
    for l in pre:
        m = re.match(r"mov r([567]),r(\d+)$", l)
        if m and int(m.group(2)) >= 8:
            preg[int(m.group(2))] = int(m.group(1)) - 5
    seg = ins[ci + 2:]
    k = next((q for q, l in enumerate(seg) if re.search(r"! 806f(404|2a0)$", l)), len(seg))
    seg = seg[:k]
    # message register: copied to r4 after ctor... find 'mov r9,r6' pattern: the reg moved into r6 near the end
    msgreg = None
    for l in ins[ci:]:
        m = re.match(r"mov r(\d+),r6$", l)
        if m and int(m.group(1)) >= 8:
            msgreg = int(m.group(1))
    if msgreg is None:
        return None
    # lhs of the ctor call: mov r0,r4; the msg reg is set from r0 at 'mov r0,rN'
    return dict(a=a, size=size, kind=kind, ctor=ctor, ident=ident, send=send, preg=preg, seg=seg, msgreg=msgreg, ins=ins)


def interp(p):
    seg = p["seg"]
    regs = {}
    regs[p["msgreg"]] = ("msg", 0)
    for r, i in p["preg"].items():
        regs[r] = ("param", i)
    stackoffs = sorted({int(x) for x in re.findall(r"@\((\d+),r14\)", "\n".join(seg))} | ({0} if re.search(r"@r14[^+]|@r14$", "\n".join(seg)) else set()))
    plus = bool(re.search(r"@r14\+", "\n".join(seg)))
    nreg = (max(p["preg"].values()) + 1) if p["preg"] else 0
    nreg = max(nreg, 2)
    ops = []
    hints = []
    i = 0
    stackidx = {}

    def stack_param(off):
        if off not in stackidx:
            stackidx[off] = nreg + len(stackidx)
        return stackidx[off]

    def exec_one(l):
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m:
            regs[int(m.group(2))] = regs.get(int(m.group(1)))
            return
        m = re.match(r"add #(-?\d+),r(\d+)$", l)
        if m:
            v = regs.get(int(m.group(2)))
            if v and v[0] == "msg":
                regs[int(m.group(2))] = ("msg", v[1] + int(m.group(1)))
                hints.append(v[1] + int(m.group(1)))
            elif v and v[0] == "const":
                regs[int(m.group(2))] = ("const", v[1] + int(m.group(1)))
            elif int(m.group(2)) in (14, 15):
                pass
            return
        m = re.match(r"add r(\d+),r(\d+)$", l)
        if m:
            a_, b_ = regs.get(int(m.group(1))), regs.get(int(m.group(2)))
            if a_ and b_ and a_[0] == "const" and b_[0] == "msg":
                regs[int(m.group(2))] = ("msg", b_[1] + a_[1])
                hints.append(b_[1] + a_[1])
            elif a_ and b_ and a_[0] == "msg" and b_[0] == "const":
                regs[int(m.group(2))] = ("msg", b_[1] + a_[1])
                hints.append(b_[1] + a_[1])
            return
        m = re.match(r"mov #(-?\d+),r(\d+)$", l)
        if m:
            regs[int(m.group(2))] = ("const", int(m.group(1)))
            return
        m = re.match(r"mov\.w 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            regs[int(m.group(1))] = ("const", int(m.group(2), 16))
            return
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            regs[int(m.group(1))] = ("fn", z(m.group(2)))
            return
        m = re.match(r"mov\.([lbw]) @r(\d+)\+?,r(\d+)$", l)
        if m:
            sz, rs, rd = m.group(1), int(m.group(2)), int(m.group(3))
            if rs == 14:
                regs[rd] = ("param", stack_param(0))
                return
            v = regs.get(rs)
            if v and v[0] == "param":
                regs[rd] = ("val", v[1], sz)
            return
        m = re.match(r"mov\.([lbw]) @\((\d+),r(\d+)\),r(\d+)$", l)
        if m:
            sz, d, rs, rd = m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4))
            if rs == 14:
                regs[rd] = ("param", stack_param(d))
                return
            v = regs.get(rs)
            if v and v[0] == "param":
                regs[rd] = ("valoff", v[1], d)
            return
        m = re.match(r"mov\.([lbw]) r(\d+),@r(\d+)$", l)
        if m:
            v, b = regs.get(int(m.group(2))), regs.get(int(m.group(3)))
            ops.append(("store", b[1], m.group(1), v))
            return
        m = re.match(r"mov\.([lbw]) r(\d+),@\((\d+),r(\d+)\)$", l)
        if m:
            v, b = regs.get(int(m.group(2))), regs.get(int(m.group(4)))
            ops.append(("store", b[1] + int(m.group(3)), m.group(1), v))
            return
        m = re.match(r"mov\.([lbw]) r(\d+),@\(r0,r(\d+)\)$", l)
        if m:
            v, b, c = regs.get(int(m.group(2))), regs.get(int(m.group(3))), regs.get(0)
            ops.append(("store", b[1] + c[1], m.group(1), v))
            return
        m = re.match(r"mov\.([lbw]) @r(\d+),r(\d+)$", l)
        return

    n = len(seg)
    i = 0
    while i < n:
        l = seg[i]
        if l.startswith("jsr @r"):
            f = regs.get(int(re.match(r"jsr @r(\d+)", l).group(1)))
            exec_one(seg[i + 1])
            ops.append(("call", f, regs.get(4), regs.get(5), regs.get(6)))
            i += 2
            continue
        if l.startswith("mov.l @r14+,"):
            exec_one(l.replace("@r14+", "@r14"))
            i += 1
            continue
        if re.match(r"mov\.l @r14,r\d+$", l) and False:
            pass
        exec_one(l)
        i += 1
    p["hints"] = hints
    return ops, nreg, stackidx


def build(p, ops, nreg, stackidx, style):
    a = p["a"]
    nparams = nreg + len(stackidx)
    # param kinds
    kinds = {}
    for op in ops:
        if op[0] == "store":
            v = op[3]
            if v and v[0] in ("val", "valoff"):
                kinds[v[1]] = {"l": "int", "b": "uchar", "w": "ushort"}[op[2]]
        else:
            if op[3] and op[3][0] == "param":
                kinds[op[3][1]] = "obj%s" % op[1][1]
    params = []
    for i in range(nparams):
        k = kinds.get(i, "int")
        params.append(k)
    out = []
    objs = sorted({k for k in params if k.startswith("obj")})
    decl = []
    syms = []
    for o in objs:
        if o[3:] == "0804d180":
            decl.append("struct O0804d180_%s { int m_[3]; };" % a)
            syms.append("__movstrSI12_i4=0x0804d180")
        else:
            decl.append("struct O%s_%s { O%s_%s &operator=(const O%s_%s &) __asm__(\"FUN_%s\"); int m_[1]; };" % (o[3:], a, o[3:], a, o[3:], a, o[3:]))
    ln = len(a) + 1
    syms.append("_ZN%dM%snwEj=0x0807e738 _ZN%dM%sC1ERKiij=0x%s" % (ln, a, ln, a, p["ctor"]))
    ptxt = []
    for i, k in enumerate(params):
        if k == "int":
            ptxt.append("const int &p%d" % i)
        elif k == "uchar":
            ptxt.append("const unsigned char &p%d" % i)
        elif k == "ushort":
            ptxt.append("const unsigned short &p%d" % i)
        else:
            ptxt.append("const O%s_%s &p%d" % (k[3:], a, i))
    body = []
    stores = [op for op in ops if op[0] == "store"]
    base = None
    if style.startswith("sub"):
        offs = [op[1] for op in ops if op[0] == "store"]
        base = min(offs) if offs else 0
        base = base - base % 4
        if style == "sub1" and p["hints"]:
            base = p["hints"][0]
    for op in ops:
        if op[0] == "store":
            off, sz, v = op[1], op[2], op[3]
            if v[0] == "val":
                src = "p%d" % v[1]
            elif v[0] == "valoff":
                src = "p%d.m_[%d]" % (v[1], v[2] // 4)
            else:
                src = str(v[1]) if v and v[0] == "const" else "0"
            ty = {"l": "int", "b": "unsigned char", "w": "unsigned short"}[sz]
            if style == "abs":
                body.append("        *(%s *)(msg->m_raw + %d) = %s;" % (ty, off, src))
            else:
                body.append("        *(%s *)((char *)&s + %d) = %s;" % (ty, off - base, src))
        else:
            f, r4, r5 = op[1], op[2], op[3]
            idx = r5[1]
            o = params[idx]
            if style == "abs":
                body.append("        *(O%s_%s *)(msg->m_raw + %d) = p%d;" % (o[3:], a, r4[1], idx))
            else:
                body.append("        *(O%s_%s *)((char *)&s + %d) = p%d;" % (o[3:], a, r4[1] - base, idx))
    src = []
    src.append("struct CL%s { int m_0[2]; int m_address; };" % a)
    src.append('struct CLL%s { CL%s &at(int i) __asm__("FUN_08060c80"); int m_0; };' % (a, a))
    src.append("struct M%s {\n    M%s(const int &address, int kind, unsigned id);\n    void *operator new(unsigned size) throw();\n    char m_raw[%d];\n};" % (a, a, p["size"]))
    src += decl
    src.append("struct S%s { char m_[1]; };" % a)
    src.append("class C%s {\npublic:\n    void post(%s) __asm__(\"FUN_%s\");\n    int findClient(unsigned id) __asm__(\"FUN_0806ee48\");\n    void send(int client, M%s *msg) __asm__(\"%s\");\n    char m_0[16];\n    CLL%s m_clients;\n};" % (a, ", ".join(ptxt), a, a, p["send"], a))
    fn = "void C%s::post(%s)\n{\n    int client = findClient(0x%s);\n    if (client >= 0) {\n        const int &address = m_clients.at(client).m_address;\n        M%s *msg = new M%s(address, %d, 0x%s);\n" % (a, ", ".join(ptxt), p["ident"], a, a, p["kind"], p["ident"])
    if style.startswith("sub"):
        fn += "        S%s &s = *(S%s *)(msg->m_raw + %d);\n" % (a, a, base)
    fn += "\n".join(body) + "\n        send(client, msg);\n    }\n}\n"
    src.append(fn)
    return "\n".join(src) + "\n", " ".join(syms)


def main():
    good = []
    for a in ONLY:
        try:
            p = parse(a)
            if p is None:
                continue
            ops, nreg, stackidx = interp(p)
        except Exception as e:
            print(a, "parse fail", repr(e))
            continue
        ok = False
        for style in ("abs", "sub", "sub1"):
            try:
                text, syms = build(p, ops, nreg, stackidx, style)
            except Exception as e:
                print(a, "build fail", repr(e))
                break
            open("out/stub2_try.cc", "w").write(FLAGS + "/* asmtree-syms: %s */\n\n" % syms + text)
            if clscheck.check("out/stub2_try.cc", None, False):
                good.append((a, text, syms))
                ok = True
                print(a, "OK", style)
                break
        if not ok:
            print(a, "no")
    body = FLAGS + "/* asmtree-syms: %s */\n\n" % " ".join(s for _, _, s in good) + "\n".join(t for _, t, _ in good)
    open(OUT, "w").write(body)
    print(len(good), "of", len(ONLY))


if __name__ == "__main__":
    main()
