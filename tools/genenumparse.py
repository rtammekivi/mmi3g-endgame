"""Generate CTelDevEnum::parse instances (table search by name, value into m_8, name into m_4) for the asm functions in
GEN_ONLY with the 08488efc shape; tries the bound and fallback value read from the asm. Run from the repo root inside
nix develop: GEN_ASM=<asm dir> GEN_ONLY=<addr file> genenumparse.py <out.cc>"""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
only = sorted(set(open(os.environ["GEN_ONLY"]).read().split()))
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

struct CEnumEntry {
    int value;
    const char *name;
};

"""


def feat(a):
    t = open(d + "FUN_%s.S" % a).read()
    pool = re.findall(r"\.u?a?long (\S+)", t)
    if len(pool) != 6 or pool[1:] != ["FUN_08078040", "FUN_0806d7e8", "FUN_08077774", "FUN_080641d0", "FUN_080787e0"] \
            or not pool[0].startswith("0x09"):
        return None
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    s = "\n".join(ins)
    m = re.search(r"mov #(\d+),r(?:1|8)\nbt\.s|mov #(\d+),r1\n.*\nmov #1,r0", s)
    bound = re.search(r"cmp/hi r(\d+),r11", s)
    br = bound.group(1)
    bd = re.search(r"mov #(\d+),r%s$" % br, s, re.M)
    fb = re.search(r"mov #(\d+),r1\nmov\.l r1,@\(8,r9\)\nmov #0,r0", s)
    if bd and not fb and re.search(r"mov\.l r%s,@\(8,r9\)\nmov #0,r0" % br, s):
        return pool[0][2:], int(bd.group(1)), int(bd.group(1))
    if not bd or not fb:
        return None
    return pool[0][2:], int(bd.group(1)), int(fb.group(1))


def text(fs, var):
    out = HEAD
    for a, (tb, n, fb) in fs.items():
        out += 'extern const CEnumEntry enumTable_%s[] __asm__("d_%s");\n' % (a, tb)
    out += "\nclass CTelDevEnumB {\npublic:\n"
    for a in fs:
        out += '    int parse_%s(const CHBString &s) __asm__("FUN_%s");\n' % (a, a)
    out += "\nprivate:\n    int m_0;\n    CHBString m_4;\n    int m_8;\n};\n\n"
    for a, (tb, n, fb) in fs.items():
        out += """int CTelDevEnumB::parse_%s(const CHBString &s)
{
    for (unsigned i = 0; i <= %d; i++) {
        if (CHBString(enumTable_%s[i].name) == s) {
            m_8 = enumTable_%s[i].value;
            m_4 = s;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = %d;
    return 0;
}

""" % (a, n, a, a, fb)
    return out


def main():
    fs = {}
    for a in only:
        try:
            f = feat(a)
        except OSError:
            continue
        if f:
            fs[a] = f
    src = sys.argv[1]
    for _ in range(3):
        open(src, "w").write(text(fs, None))
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check(src, None, True)
        bad = re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue())
        if not bad:
            break
        for b in bad:
            fs.pop(b, None)
    print("kept", " ".join(fs), "other", buf.getvalue()[:300] if not fs else "")


main()
