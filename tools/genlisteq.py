#!/usr/bin/env python3
"""tools/genlisteq.py <out.cc> addr...: CHBList equality (`count == count`, empty lists equal, else the element
array comparison with the count in r6) for functions whose code is that of FUN_09142078; keeps the ones that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

ASM = os.environ.get("ASM_DIR", "out/build-hnav/MMI3GApplication/asm/seg0") + "/FUN_%s.S"
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n"
BODY = """struct E@A@ {
    int m_[1];
};

int arrayEq@A@(const E@A@ *a, const E@A@ *b, int n) __asm__("FUN_@C@");

struct L@A@ {
    int m_count;
    int m_capacity;
    E@A@ *m_data;
};

int eq@A@(const L@A@ &a, const L@A@ &b) __asm__("FUN_@A@");

int eq@A@(const L@A@ &a, const L@A@ &b)
{
    int r = 0;
    int n = a.m_count;
    if (n == b.m_count) {
        r = 1;
        if (n != 0)
            r = arrayEq@A@(a.m_data, b.m_data, n);
    }
    return r;
}

"""


def norm(a):
    ins = []
    callee = None
    for l in open(ASM % a):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! [0-9a-f]+ (.*)", l)
        if not m:
            continue
        t = m.group(1)
        mm = re.match(r"mov\.l 0x[0-9a-f]+,r0 ! ([0-9a-f]+)", t)
        if mm:
            callee = mm.group(1)
        t = re.sub(r"0x[0-9a-f]+", "X", t) if re.match(r"(mov\.l 0x|bt|bf)", t) else t
        ins.append(re.sub(r"\s*!.*", "", t))
    return ins, callee


REF = None


def main():
    global REF
    REF, _ = norm("09142078")
    out = sys.argv[1]
    items = []
    for a in sys.argv[2:]:
        try:
            ins, callee = norm(a)
        except OSError:
            continue
        if ins != REF or not callee:
            continue
        items.append((a, BODY.replace("@A@", a).replace("@C@", callee.zfill(8))))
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
