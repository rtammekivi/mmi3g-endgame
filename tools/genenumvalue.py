"""Generate CTelDevEnumValue::fromValue instances (table search by value, name into m_4, value into m_8) for the asm functions in GEN_ONLY with the 42-instruction shape; tries the bound and fallback value variants and keeps only functions that match. Run from the repo root inside nix develop: GEN_ONLY=<addr list> genenumvalue.py <out.cc>"""
import re, os, sys, io, contextlib, glob
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    addr = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and addr not in GEN_ONLY:
        continue
    t = open(f).read()
    pool = re.findall(r"\.u?a?long (\S+)", t)
    if len(pool) != 3 or pool[1] != "FUN_0806a1b8" or pool[2] != "FUN_080787e0" or not pool[0].startswith("0x09"):
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) != 42:
        continue
    m = re.search(r"mov #(\d+),r9", " ".join(ins))
    feat[addr] = (pool[0][2:], int(m.group(1)))


def emit(a, variant):
    tb, n = feat[a]
    bound, fb = variant
    return """    int fromValue_%s(const int &v) __asm__("FUN_%s");
""" % (a, a), """int CTelDevEnumValue::fromValue_%s(const int &v)
{
    for (unsigned i = 0; i <= %d; i++) {
        if (enumTable_%s[i].value == v) {
            m_4 = enumTable_%s[i].name;
            m_8 = v;
            return 1;
        }
    }
    m_4.truncate(0);
    m_8 = %d;
    return 0;
}
""" % (a, n + bound, tb, tb, n + fb)


def build(sel, path):
    items = sorted(sel)
    tabs = sorted(set(feat[a][0] for a in items))
    body = HEAD + '#include "CHBString.h"\n\nstruct CEnumEntry {\n    int value;\n    const char *name;\n};\n\n'
    for t in tabs:
        body += 'extern const CEnumEntry enumTable_%s[] __asm__("d_%s");\n' % (t, t)
    body += "\nclass CTelDevEnumValue {\npublic:\n"
    es = [emit(a, sel[a]) for a in items]
    body += "".join(e[0] for e in es)
    body += "\nprivate:\n    int m_0;\n    CHBString m_4;\n    int m_8;\n};\n\n"
    body += "\n".join(e[1] for e in es)
    open(path, "w").write(body)


VARS = [(0, 1), (0, 0), (-1, 0), (1, 1), (-1, 1), (0, 2)]
remaining = set(feat)
matched = {}
for v in VARS:
    if not remaining:
        break
    build({a: v for a in remaining}, "out/ev_try.cc")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/ev_try.cc", None, True)
    out = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
    if "rror" in out and not bad:
        print(v, out[:1500]); continue
    for a in sorted(remaining - bad):
        matched[a] = v
    remaining = bad & remaining
    print(v, "matched so far", len(matched))
print("remaining", sorted(remaining))
build(matched, sys.argv[1])
