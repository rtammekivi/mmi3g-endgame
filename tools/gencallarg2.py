"""Generate Call_X(const T &a, const T &b, int c) request functions of the CSGTelDev*Api classes (trace, message object, lookup, two argument checks with the same checker, send) for the asm functions listed in GEN_ONLY with the 13-entry pool; tries each body variant and keeps only functions that match. Run from the repo root inside nix develop: GEN_ONLY=<addr list> gencallarg2.py <out.cc>"""
import re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else set()
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */\n"
CHECKS = {"FUN_08f716c8": ("checkInt", "int"), "FUN_08f71680": ("checkStr", "CHBString")}
feat = {}
for addr in sorted(GEN_ONLY):
    f = d + "FUN_%s.S" % addr
    if not os.path.exists(f):
        continue
    t = open(f).read()
    pool = re.findall(r"\.u?a?long (\S+)", t)
    if len(pool) != 13 or pool[0] != "FUN_08079758" or pool[2] != "FUN_08079ddc" or pool[6] != "FUN_08f71c00" \
            or pool[11] != "FUN_08f735c8" or not pool[8].startswith("FUN_") or not pool[9].startswith(("s_", "0x")) or not pool[10].startswith(("s_", "0x")):
        continue
    nm = lambda s: s if not s.startswith("0x") else "d_" + s[2:]
    snm = lambda s: s if not s.startswith("0x") else "s_" + s[2:]
    feat[addr] = dict(trace="d_" + pool[1][2:].zfill(8), msg=pool[3], id=nm(pool[4]), ctor=pool[5][4:], name=pool[7],
                      chk=pool[8], arg=snm(pool[9]), arg2=snm(pool[10]))

BODIES = {
    "ok": """    int ok = 0;
    if (handle != 0 && {c1}g{a}, a))
        ok = 1;
    int good = ok != 0;
    if (!good || {c2}g2{a}, b) == 0) {{
        delete handle;
        handle = 0;
    }}
""",
    "ok2": """    int ok = 0;
    if (handle != 0) {{
        if ({c1}g{a}, a))
            ok = 1;
        if (!ok || {c2}g2{a}, b) == 0) {{
            delete handle;
            handle = 0;
        }}
    }}
""",
    "ok3": """    if (handle != 0) {{
        int ok = 0;
        if ({c1}g{a}, a))
            ok = 1;
        if (!ok || {c2}g2{a}, b) == 0) {{
            delete handle;
            handle = 0;
        }}
    }}
""",
    "ok4": """    if (handle != 0) {{
        int ok = 0;
        if ({c1}g{a}, a))
            ok = 1;
        int good = ok != 0;
        if (!good || {c2}g2{a}, b) == 0) {{
            delete handle;
            handle = 0;
        }}
    }}
""",
    "and": """    if (handle != 0 && ({c1}g{a}, a) == 0 || {c2}g2{a}, b) == 0)) {{
        delete handle;
        handle = 0;
    }}
""",
}


def emit(a, ft, body):
    check, typ = CHECKS.get(ft["chk"], ("chk" + ft["chk"][4:], "int"))
    if ft["chk"] not in CHECKS:
        ft = dict(ft, decl="int %s(CBSSHandleT *h, const char *name, const int &a) __asm__(\"%s\");\n" % (check, ft["chk"]))
        c1 = "%s(handle, " % check
    else:
        ft = dict(ft, decl="")
        c1 = "handle->%s(" % check
    b = BODIES[body].format(a=a, c1=c1, c2=c1)
    head = ("""extern const CHBTraceInfo t{a} __asm__("{trace}");
extern const char m{a}[] __asm__("{msg}");
extern const CBSSMessageId i{a} __asm__("{id}");
extern const char n{a}[] __asm__("{name}");
extern const char g{a}[] __asm__("{arg}");
extern const char g2{a}[] __asm__("{arg2}");
{decl}int call{a}(void *self, const {typ} &a, const {typ} &b, int c) __asm__("FUN_{a}");

int call{a}(void *self, const {typ} &a, const {typ} &b, int c)
{{
    CHBTrace trace(&t{a});
    trace.info(m{a});
    M{ctor} msg(self, i{a});
    CBSSHandleT *handle = lookup(self, n{a});
""").format(a=a, typ=typ, **ft)
    return head + b + "    return send(self, handle, c, &msg);\n}\n"


def build(items, path):
    ctors = sorted(set(feat[a]["ctor"] for a in items))
    syms = " ".join("_ZN%dM%sC1EPv13CBSSMessageId=0x%s" % (len(c) + 1, c, c) for c in ctors)
    body = HEAD + "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c %s */\n" % syms
    body += '#include "CHBTrace.h"\n#include "CHBString.h"\n#include "CTelDevApi.h"\n\n'
    for c in ctors:
        body += "struct M%s {\n    M%s(void *api, CBSSMessageId id);\n    int m_0[4];\n};\n\n" % (c, c)
    body += ("CBSSHandleT *lookup(void *self, const char *name) __asm__(\"FUN_08f71c00\");\n"
             "int send(void *self, CBSSHandleT *handle, int a, void *msg) __asm__(\"FUN_08f735c8\");\n\n")
    body += "\n".join(emit(a, feat[a], v) for a, v in sorted(items.items()))
    open(path, "w").write(body)


remaining = set(feat)
matched = {}
for v in (os.environ.get("BODY_ONLY", "").split() or BODIES):
    if not remaining:
        break
    build({a: v for a in remaining}, "out/c2_try.cc")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/c2_try.cc", None, True)
    out = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
    if "rror" in out and not bad:
        print(v, out[:1500])
        continue
    for a in sorted(remaining - bad):
        matched[a] = v
    remaining = bad & remaining
    print(v, "matched so far", len(matched))
print("remaining", sorted(remaining))
build({a: matched[a] for a in matched}, sys.argv[1])
