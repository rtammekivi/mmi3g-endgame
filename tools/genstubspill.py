#!/usr/bin/env python3
"""tools/genstubspill.py <out.cc> addr...: DSI stub senders whose payload is read through spilled parameter pointers
(int, 64-bit, int [, object assigned at +40 and a fourth int]); keeps the functions that match."""
import os
import re
import sys
import contextlib
import io

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__))))
import clscheck

ASM = os.environ.get("ASM_DIR", "out/build-hnav/MMI3GApplication/asm/seg0") + "/FUN_%s.S"
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"

T3 = """struct CL@A@ { int m_0[2]; int m_address; };
struct CLL@A@ { CL@A@ &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M@A@ {
    M@A@(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[@SZ@];
};
struct S@A@ { char m_[1]; };
@OBJ@class C@A@ {
public:
    void post(const int &p0, const long long &p1, @P2@) __asm__("FUN_@A@");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, M@A@ *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CLL@A@ m_clients;
};
void C@A@::post(const int &p0, const long long &p1, @P2@)
{
    int client = findClient(@ID@);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        M@A@ *msg = new M@A@(address, 512, @ID@);
        S@A@ &s = *(S@A@ *)(msg->m_raw + 56);
        *(int *)((char *)&s + 4) = p0;
        *(long long *)((char *)&s + 8) = p1;
@TAIL@        send(client, msg);
    }
}

"""


def ins_of(a):
    t = open(ASM % a).read()
    return [re.sub(r"^0[0-9a-f]{7} ", "", l.split("! ", 1)[1]) for l in t.split("\n") if l.startswith("\t.short")]


def lit(ins, pat):
    for l in ins:
        m = re.search(pat, l)
        if m:
            return m.group(1)
    return None


def build(a):
    try:
        ins = ins_of(a)
    except OSError:
        return None
    n = len(ins)
    if n not in (75, 81, 83):
        return None
    txt = "\n".join(ins)
    ident = lit(ins, r"mov\.l 0x[0-9a-f]+,r5 ! (8[0-9a-f]{7})$")
    ctor = lit(ins, r"mov\.l 0x[0-9a-f]+,r1 ! (871a76c)")
    size = lit(ins, r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)$")
    if not (ident and ctor and size and "! 806f404" in txt and "! 807e738" in txt):
        return None
    d = dict(A=a, SZ=str(int(size, 16)), ID="0x" + ident)
    if n == 75:
        d["OBJ"] = ""
        d["P2"] = "const int &p2"
        d["TAIL"] = "        *(int *)((char *)&s + 16) = p2;\n"
        syms = "_ZN9M%snwEj=0x0807e738 _ZN9M%sC1ERKiij=0x0871a76c" % (a, a)
    elif n == 81:
        d["OBJ"] = ""
        d["P2"] = "const int &p2, const int &p3"
        d["TAIL"] = "        *(int *)((char *)&s + 20) = p2;\n        *(int *)((char *)&s + 16) = p3;\n"
        syms = "_ZN9M%snwEj=0x0807e738 _ZN9M%sC1ERKiij=0x0871a76c" % (a, a)
    else:
        op = lit(ins, r"mov\.l 0x[0-9a-f]+,r0 ! (8[0-9a-f]{6})$") if False else None
        for l in ins:
            m = re.search(r"mov\.l 0x[0-9a-f]+,r0 ! ([0-9a-f]+)$", l)
            if m and m.group(1) not in ("806ee48", "8060c80", "807e738"):
                op = m.group(1)
        if not op:
            return None
        d["OBJ"] = "struct O@A@ { O@A@ &operator=(const O@A@ &) __asm__(\"FUN_%s\"); int m_[1]; };\n" % op.zfill(8)
        d["P2"] = "const O@A@ &p2, const int &p3"
        off = None
        for i, l in enumerate(ins):
            m = re.match(r"add #(\d+),r4$", l)
            if m and any(x.startswith("jsr @r0") for x in ins[i + 1:i + 8]):
                base = next((x for x in reversed(ins[:i]) if re.match(r"mov r\d+,r4$", x)), None)
                off = (base, int(m.group(1)))
        if off is None:
            return None
        if off[0] == "mov r9,r4":
            asg = "(O@A@ *)(msg->m_raw + %d)" % off[1]
        else:
            asg = "(O@A@ *)((char *)&s + %d)" % off[1]
        d["TAIL"] = "        *%s = p2;\n        *(int *)((char *)&s + 16) = p3;\n" % asg
        syms = "_ZN9M%snwEj=0x0807e738 _ZN9M%sC1ERKiij=0x0871a76c" % (a, a)
    t = T3
    for k, v in d.items():
        t = t.replace("@%s@" % k, v)
    t = t.replace("@A@", a)
    return syms, t


def main():
    out = sys.argv[1]
    items = [(a, build(a)) for a in sys.argv[2:]]
    items = [(a, b) for a, b in items if b]
    syms = " ".join(b[0] for a, b in items)
    body = FLAGS + "/* asmtree-syms: %s */\n\n" % syms + "".join(b[1] for a, b in items)
    open(out, "w").write(body)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ok = clscheck.check(out, None, True)
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
    good = [(a, b) for a, b in items if a not in bad]
    syms = " ".join(b[0] for a, b in good)
    body = FLAGS + "/* asmtree-syms: %s */\n\n" % syms + "".join(b[1] for a, b in good)
    open(out, "w").write(body)
    print("kept", len(good), "of", len(items), "dropped", sorted(bad))


if __name__ == "__main__":
    main()
