#!/usr/bin/env python3
"""tools/genreq0853.py <out.cc> addr...: HDD manager request builders: `s = self->m_224; if (s == 0) { report error (s or a
constant, 5) through a vtable slot } else { key = Key(2, f()); m = new Msg(key, kind, p, q0, 0); send(self->m_250, m); }`
with the vtable offset, slot, kind and argument forms read from the asm; keeps the functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

ASM = os.environ.get("ASM_DIR", "out/build-hnav/MMI3GApplication/asm/seg0") + "/FUN_%s.S"
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void *operator new(unsigned) __asm__("FUN_0807e738");
struct Key0853 {
    int m_a;
    int m_b;
};
struct Msg0853 {
    char m_pad[84];
};
int f06fb00() __asm__("FUN_0806fb00");
void keyctor0853(Key0853 *k, const int *mode, int v) __asm__("FUN_08533930");
void msgctor0853(Msg0853 *m, const Key0853 *k, int kind, int p, int z1, int z2) __asm__("FUN_08533ad4");
void send0853(char *target, Msg0853 *m) __asm__("FUN_08533a14");

"""

BODY = """void f@A@(char *self@PARAMS@) __asm__("FUN_@A@");
void f@A@(char *self@PARAMS@)
{
    int s = *(int *)(self + 0x224);
    if (s == 0) {
        char *vt = *(char **)self + @V@;
        Key0853 err;
        err.m_a = @E@;
        err.m_b = 5;
        (*(void (**)(char *, int *, int *))(vt + @D@))(self, &err.m_a, &err.m_b);
    } else {
        Key0853 key;
        int v = f06fb00();
        int mode = 2;
        keyctor0853(&key, &mode, v);
        Msg0853 *m = (Msg0853 *)operator new(84);
        if (m)
            msgctor0853(m, &key, @K@, @P@, @Q@, 0);
        send0853(*(char **)(self + 0x250), m);
    }
}

"""


def parse(a):
    ins = []
    pool = []
    for l in open(ASM % a):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! [0-9a-f]+ (.*)", l)
        if m:
            t = m.group(1).split("!")[0].strip()
            ins.append(t)
            mm = re.search(r"! ([0-9a-f]+)$", m.group(1))
            pool.append(mm.group(1) if mm else None)
    return ins, pool


def build(a):
    try:
        ins, pool = parse(a)
        txt = "; ".join(ins)
        if "mov.l 0x" not in txt or "add #-20,r15" not in txt:
            return None
        pregs = {}
        for t in ins[:10]:
            m = re.match(r"mov r([56]),r(\d+)$", t)
            if m:
                pregs[int(m.group(1))] = int(m.group(2))
        v = int(re.search(r"add #(\d+),r[12](?!\d)", txt).group(1))
        d = int(re.search(r"mov\.l @\((\d+),r[12]\),r1(?!\d)", txt).group(1))
        k = int(re.search(r"mov #(\d+),r6; jsr @r1; mov (?:r\d+|#\d+),r7", txt).group(1))
        e = "s"
        for t, pv in zip(ins[:24], pool[:24]):
            if t.startswith("mov.w 0x") and pv == "204":
                e = "0x204"
        m7 = re.search(r"mov (r\d+|#\d+),r7; add #8,r15|jsr @r1; mov (r\d+|#\d+),r7", txt)
        p7 = m7.group(1) or m7.group(2)
        params = ""
        pname = {}
        for rr in (5, 6):
            if rr in pregs:
                pname[pregs[rr]] = "a" if rr == 5 else "b"
        if 5 in pregs:
            params += ", int a"
        if 6 in pregs:
            params += ", int *b"
        if p7 == "#0":
            p = "0"
        else:
            p = pname.get(int(p7[1:]))
            if p is None:
                return None
        q = "0"
        if re.search(r"mov\.l @r\d+,r1; add #-8,r15", txt):
            q = "*b"
        t = BODY
        for kk, x in dict(A=a, PARAMS=params, V=str(v), D=str(d), E=e, K=str(k), P=p, Q=q).items():
            t = t.replace("@%s@" % kk, x)
        return t
    except Exception:
        return None


def main():
    out = sys.argv[1]
    items = [(a, build(a)) for a in sys.argv[2:]]
    items = [(a, b) for a, b in items if b]
    open(out, "w").write(HEAD + "".join(b for a, b in items))
    if os.environ.get("KEEPBAD"):
        return
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
    good = [(a, b) for a, b in items if a not in bad]
    open(out, "w").write(HEAD + "".join(b for a, b in good))
    print("kept", len(good), "of", len(items), "dropped", sorted(bad))
    if not good:
        print(buf.getvalue()[:1500])


if __name__ == "__main__":
    main()
