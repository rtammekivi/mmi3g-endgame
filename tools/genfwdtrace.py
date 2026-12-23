#!/usr/bin/env python3
"""tools/genfwdtrace.py <out.cc> addr...: traced forwarders `trace.info(fmt, args); p = this->m_p; if (p) p->slot(args) else this->vslot(&p)` (member pointer by a 16-bit offset, up to three int reference arguments, the first K of them traced); keeps the functions that match. ASM_DIR names the asm tree."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

ASM = os.environ.get("ASM_DIR", "out/build-hnav/MMI3GApplication/asm/seg0") + "/FUN_%s.S"
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

"""

BODY = """extern const CHBTraceInfo ti@A@ __asm__("d_@TI@");
extern const char fmt@A@[] __asm__("s_@FM@");
void f@A@(char *self@PARAMS@) __asm__("FUN_@A@");

struct L@A@ {
    CHBTrace t;
    char *p;
    L@A@() : t(&ti@A@) {}
};

void f@A@(char *self@PARAMS@)
{
    L@A@ l;
    l.t.info(fmt@A@@TARGS@);
    register char *rb __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + @K@);
    if (p)
        (*(void (**)(char *@PTYPES@))(*(char **)p + @S@))(p@ARGS@);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = @V@;
        __asm__ volatile("" : "+r"(k));
        rb += 4;
        __asm__ volatile("" : "+r"(rb));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)rb);
    }
}

"""


def parse(a):
    ins = []
    for l in open(ASM % a):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! [0-9a-f]+ (.*)", l)
        if m:
            ins.append(m.group(1))
    return ins


def build(a, ntr):
    ins = parse(a)
    x = "\n".join(ins)
    lit = lambda pat: re.search(pat, x).group(1)
    z = lambda s: s.zfill(8)
    n = len(re.findall(r"^mov r[567],r(?:9|10|11)$", "\n".join(ins[:8]), re.M))
    ti = lit(r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)")
    fm = re.findall(r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)", x)[1]
    k = int(lit(r"mov\.w 0x[0-9a-f]+,r0 ! ([0-9a-f]+)"), 16)
    s = lit(r"mov\.l @r4,r1\n(?:mov r\d+,r5\n)?mov\.l @\((\d+),r1\),r1")
    v = int(lit(r"mov\.l @r8,r0\nmov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)"), 16)
    names = "abc"[:n]
    d = dict(A=a, TI=z(ti), FM=z(fm), K=str(k), S=s, V=str(v),
             PARAMS="".join(", int &" + c for c in names),
             TARGS="".join(", " + c for c in names[:ntr]),
             PTYPES=", int &" * n, ARGS="".join(", " + c for c in names))
    t = BODY
    for kk, vv in d.items():
        t = t.replace("@%s@" % kk, vv)
    return t


def main():
    out = sys.argv[1]
    items = []
    for a in dict.fromkeys(sys.argv[2:]):
        for ntr in range(4):
            try:
                items.append((a, ntr, build(a, ntr)))
            except Exception:
                break
    good = {}
    for ntr in range(4):
        cur = [(a, b) for a, n, b in items if n == ntr and a not in good]
        if not cur:
            continue
        open(out, "w").write(HEAD + "".join(b for a, b in cur))
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check(out, None, True)
        bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
        for a, b in cur:
            if a not in bad:
                good[a] = b
    open(out, "w").write(HEAD + "".join(good.values()))
    print("kept", len(good), "of", len(sys.argv) - 2, "missing", sorted(set(sys.argv[2:]) - set(good)))


if __name__ == "__main__":
    main()
