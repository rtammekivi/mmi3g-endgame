#!/usr/bin/env python3
"""tools/genlistctorcap.py <out.cc> addr...: CHBList<T>::CHBList(int capacity) instances (T with a default
constructor and a destructor, `new T[m_capacity]` after `hbListInit`) for functions whose code is that of
FUN_090c79b0 with another element size; keeps the ones that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

ASM = os.environ.get("ASM_DIR", "out/build-hnav/MMI3GApplication/asm/seg0") + "/FUN_%s.S"
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */\n"
BODY = """struct E@A@ {
    int m[@N@];
    E@A@();
    ~E@A@();
};
template <> CHBList<E@A@>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E@A@[m_capacity])), m_default()
{
}

"""


def load(a):
    ins = []
    lits = []
    for l in open(ASM % a):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! [0-9a-f]+ (.*)", l)
        if not m:
            continue
        t = m.group(1)
        ins.append(t)
        mm = re.match(r"mov\.l 0x[0-9a-f]+,r\d+\s*! ([0-9a-f]+)", t)
        if mm:
            lits.append(mm.group(1))
    return ins, lits


def norm(ins):
    r = []
    for t in ins:
        t = re.sub(r"\s*!.*", "", t)
        t = re.sub(r"0x[0-9a-f]+", "X", t) if re.match(r"(mov\.[lw] 0x|bt|bf)", t) else t
        t = re.sub(r"#(\d+),r1$", "#N,r1", t) if t.startswith("mov #") and t.endswith(",r1") and t != "mov #-1,r1" else t
        t = re.sub(r"add #\d+,r9$", "add #N,r9", t)
        r.append(t)
    return r


def main():
    ref, _ = load(os.environ.get("REF", "090c79b0"))
    ref = norm(ref)
    out = sys.argv[1]
    items = []
    for a in sys.argv[2:]:
        try:
            ins, lits = load(a)
        except OSError:
            continue
        if norm(ins) != ref or len(lits) != 4:
            continue
        n = next(int(m.group(1)) if m.lastindex == 1 and not t.startswith("mov.w") else int(m.group(1), 16) for t in ins for m in [re.match(r"mov #(\d+),r1$", t) or re.match(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", t)] if m)
        if n % 4:
            continue
        items.append((a, BODY.replace("@A@", a).replace("@N@", str(n // 4)), lits))

    def build(its):
        s = ["_Znaj=0x0807e760"]
        for a, b, lits in its:
            s.append("_ZN7CHBListI9E%sEC1Ei=0x%s" % (a, a))
            s.append("_ZN9E%sC1Ev=0x%s" % (a, lits[2].zfill(8)))
        return HEAD + "/* asmtree-syms: %s */\n#define CHBLIST_CTOR_OUT_OF_LINE\n#include \"CHBList.h\"\n\n" % " ".join(s) + "".join(b for a, b, l in its)

    open(out, "w").write(build(items))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
    good = [x for x in items if x[0] not in bad]
    open(out, "w").write(build(good))
    print("kept", len(good), "of", len(items), "dropped", sorted(bad))
    if not good:
        print(buf.getvalue()[:800])


if __name__ == "__main__":
    main()
