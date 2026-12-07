#!/usr/bin/env python3
"""tools/genlistcopyctor.py <out.cc> addr...: CHBList<T>::CHBList(const CHBList &) instances (T with a default
constructor, a copy constructor for m_default, a destructor and a hbListCopy instance) for functions whose code is
that of FUN_09168f4c with another element size; keeps the ones that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

ASM = os.environ.get("ASM_DIR", "out/build/MMI3GApplication/asm/seg0") + "/FUN_%s.S"
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */\n"
BODY = """struct E@A@ {
    E@A@();
    E@A@(const E@A@ &o);
    ~E@A@();
    char m_d[@N@];
};

template CHBList<E@A@>::CHBList(const CHBList &other);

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
        t = re.sub(r"0x[0-9a-f]+", "X", t) if re.match(r"(mov\.l 0x|bt|bf)", t) else t
        t = re.sub(r"#(\d+),r1$", "#N,r1", t) if t.startswith("mov #") and t.endswith(",r1") and t != "mov #-1,r1" else t
        t = re.sub(r"add #\d+,r9$", "add #N,r9", t)
        r.append(t)
    return r


def main():
    ref, _ = load("09168f4c")
    ref = norm(ref)
    out = sys.argv[1]
    items = []
    syms = []
    for a in sys.argv[2:]:
        try:
            ins, lits = load(a)
        except OSError:
            continue
        if norm(ins) != ref or len(lits) != 4:
            continue
        n = next(int(m.group(1)) for t in ins for m in [re.match(r"mov #(\d+),r1$", t)] if m)
        items.append((a, BODY.replace("@A@", a).replace("@N@", str(n)), lits))
    def build(its):
        s = ["_Znaj=0x0807e760", "_ZdaPv=0x0807e79c"]
        for a, b, lits in its:
            s.append("_ZN7CHBListI9E%sEC1ERKS1_=0x%s" % (a, a))
            s.append("_Z10hbListCopyI9E%sEvPT_PKS1_i=0x%s" % (a, lits[3].zfill(8)))
            s.append("_ZN9E%sC1Ev=0x%s" % (a, lits[1].zfill(8)))
            s.append("_ZN9E%sC1ERKS_=0x%s" % (a, lits[2].zfill(8)))
        return HEAD + "/* asmtree-syms: %s */\n#include \"CHBList.h\"\n\n" % " ".join(s) + "".join(b for a, b, l in its)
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
