#!/usr/bin/env python3
"""tools/genchain3.py <out.cc> addr...: DSI owner chains `A(ref(self->m_F), arg); B(ref(self->m_F)); C(ref(self->m_F));`
(three calls on the object `ref` returns, the last a sibling call to FUN_08c6d43a) with the argument forms of the
asm (`*p`, `*p` as unsigned char, `*p + 1`, a value, `*p ^ 1`); keeps the functions that match. ASM_DIR names the asm."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

ASM = os.environ.get("ASM_DIR", "out/build-hnav/MMI3GApplication/asm/seg0") + "/FUN_%s.S"
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop */\n\nstruct Ref;\nstruct Owner@A@ {\n    char m_0[@F@];\n    int m_f;\n};\n\n")

PRE = """struct Ref;
struct O@A@ {
    char m_0[@F@];
    int m_f;
};
Ref *ref@A@(int v) __asm__("FUN_@H@");
int a@A@(Ref *r@AT@) __asm__("FUN_@FA@");
@BDECL@void c@A@(Ref *r) __asm__("FUN_08c6d43a");
void f@A@(O@A@ *self, @PT@) __asm__("FUN_@A@");
void f@A@(O@A@ *self, @PT@)
{
    a@A@(ref@A@(self->m_f), @AX@);
@BCALL@    c@A@(ref@A@(self->m_f));
}

"""


def parse(a):
    ins = []
    pool = []
    for l in open(ASM % a):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! [0-9a-f]+ (.*)", l)
        if m:
            ins.append(m.group(1).split("!")[0].strip())
            mm = re.search(r"! ([0-9a-f]+)$", m.group(1))
            if mm and ins[-1].startswith(("mov.l 0x", "mov.w 0x")):
                pool.append(mm.group(1))
    return ins, pool


def build(a):
    try:
        ins, pool = parse(a)
        txt = "; ".join(ins)
        f = int(re.search(r"mov\.l @\((\d+),r4\),r4", txt).group(1))
        if len(pool) not in (3, 4):
            return None
        h = pool[0]
        fa = pool[1]
        if len(pool) == 4:
            fb = pool[2]
            bd = 'int b@A@(Ref *r) __asm__("FUN_%s");\n' % fb.zfill(8)
            bc = "    b@A@(ref@A@(self->m_f));\n"
        else:
            bd = bc = ""
        kind = None
        if "mov.l @r10,r5" in txt:
            kind = ("int *p", "int v", "*p")
        elif "mov.b @r10,r5; add #1" in txt or "mov.b @r10,r5; mov r0,r4;" in txt and "add #1,r5" in txt:
            kind = ("unsigned char *p", "unsigned char v", "*p + 1")
        elif "mov.b @r10,r5" in txt:
            kind = ("unsigned char *p", "unsigned char v", "*p")
        elif "mov r10,r5" in txt:
            kind = ("int p", "int v", "p")
        else:
            return None
    except Exception:
        return None
    t = PRE.replace("@AT@", ", " + kind[1]).replace("@PT@", kind[0]).replace("@AX@", kind[2]).replace("@BDECL@", bd).replace(
        "@BCALL@", bc)
    for k, v in dict(A=a, F=str(f - 4 if False else f), H=h.zfill(8), FA=fa.zfill(8)).items():
        t = t.replace("@%s@" % k, v)
    return t.replace("char m_0[%d];\n    int m_f;" % f, "char m_0[%d];\n    int m_f;" % f)


def main():
    out = sys.argv[1]
    items = [(a, build(a)) for a in sys.argv[2:]]
    items = [(a, b) for a, b in items if b]
    open(out, "w").write(HEAD.split("struct Ref;")[0] + "".join(b for a, b in items))
    if os.environ.get("KEEPBAD"):
        return
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
    good = [(a, b) for a, b in items if a not in bad]
    open(out, "w").write(HEAD.split("struct Ref;")[0] + "".join(b for a, b in good))
    print("kept", len(good), "of", len(items), "dropped", sorted(bad))
    if not good:
        print(buf.getvalue()[:1500])


if __name__ == "__main__":
    main()
