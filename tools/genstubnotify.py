#!/usr/bin/env python3
"""tools/genstubnotify.py <out.cc> addr...: DSI stub notifiers of the shape of FUN_091cd168 (`if (id == 0xc0000000)`:
state word 2, client lookup, message made from the client entry, one word from this + 108, send); keeps the ones that
match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

ASM = os.environ.get("ASM_DIR", "out/build-hnav/MMI3GApplication/asm/seg0") + "/FUN_%s.S"
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n"
BODY = """struct CL@A@ { int m_0[2]; int m_address; };
struct CLL@A@ { CL@A@ &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct M@A@ {
    char m_raw[56];
    int m_56;
};
struct C@A@ {
    void f(unsigned id) __asm__("FUN_@A@");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    M@A@ *make(CL@A@ &c) __asm__("FUN_@M@");
    void send(int client, M@A@ *msg) __asm__("FUN_0806ed8c");
    char m_0[16];
    CLL@A@ m_clients;
    char m_pad[88];
    int m_108;
    const int &v108() const { return m_108; }
};

void C@A@::f(unsigned id)
{
    if (id == 0xc0000000) {
        *(int *)((char *)this + 64 + 48) = 2;
        int client = findClient(id);
        if (client >= 0) {
            M@A@ *msg = make(m_clients.at(client));
            msg->m_56 = v108();
            send(client, msg);
        }
    }
}

"""


def norm(a):
    ins = []
    lits = []
    for l in open(ASM % a):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! [0-9a-f]+ (.*)", l)
        if not m:
            continue
        t = m.group(1)
        mm = re.match(r"mov\.l 0x[0-9a-f]+,r\d+\s*! ([0-9a-f]+)", t)
        if mm:
            lits.append(mm.group(1))
        t = re.sub(r"\s*!.*", "", t)
        t = re.sub(r"0x[0-9a-f]+", "X", t) if re.match(r"(mov\.l 0x|bt|bf)", t) else t
        ins.append(t)
    return ins, lits


def main():
    ref, _ = norm("091cd168")
    out = sys.argv[1]
    items = []
    for a in sys.argv[2:]:
        try:
            ins, lits = norm(a)
        except OSError:
            continue
        if ins != ref or len(lits) != 5:
            continue
        items.append((a, BODY.replace("@A@", a).replace("@M@", lits[3].zfill(8))))
    open(out, "w").write(HEAD + "".join(b for a, b in items))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
    good = [(a, b) for a, b in items if a not in bad]
    open(out, "w").write(HEAD + "".join(b for a, b in good))
    print("kept", len(good), "of", len(items), "dropped", sorted(bad))


if __name__ == "__main__":
    main()
