"""Generate Call_X(const T &a, int b) request functions of the CSGTelDev*Api classes (trace, message object, lookup, argument
check, send) for the asm functions listed in GEN_ONLY, reading trace info, strings, message constructor and checker from
the pool (same shape as the functions in bt/CSGTelDevApiCallArg.cc); keeps only functions that match. Run from the repo
root inside nix develop: GEN_ONLY=<addr list> gencallarg.py <out.cc>"""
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
    if len(pool) < 12 or pool[0] != "FUN_08079758" or pool[2] != "FUN_08079ddc" or pool[6] != "FUN_08f71c00" \
            or pool[10] != "FUN_08f735c8" or not re.match(r"FUN_08f71[0-9a-f]{3}$", pool[8]):
        continue
    if not pool[3].startswith("s_") or not pool[7].startswith("s_") or not pool[9].startswith("s_"):
        continue
    nm = lambda s: s if not s.startswith("0x") else "d_" + s[2:]
    feat[addr] = dict(trace="d_" + pool[1][2:].zfill(8), msg=pool[3], id=nm(pool[4]), ctor=pool[5][4:], name=pool[7],
                      chk=pool[8], arg=pool[9])


def emit(a, ft):
    check, typ = CHECKS.get(ft["chk"], ("chk" + ft["chk"][4:], "int"))
    if ft["chk"] not in CHECKS:
        ft = dict(ft, decl="int %s(CBSSHandleT *h, const char *name, const int &a) __asm__(\"%s\");\n" % (check, ft["chk"]))
        callee = "%s(handle, " % check
    else:
        ft = dict(ft, decl="")
        callee = "handle->%s(" % check
    return ("""extern const CHBTraceInfo t{a} __asm__("{trace}");
extern const char m{a}[] __asm__("{msg}");
extern const CBSSMessageId i{a} __asm__("{id}");
extern const char n{a}[] __asm__("{name}");
extern const char g{a}[] __asm__("{arg}");
{decl}int call{a}(void *self, const {typ} &a, int b) __asm__("FUN_{a}");

int call{a}(void *self, const {typ} &a, int b)
{{
    CHBTrace trace(&t{a});
    trace.info(m{a});
    M{ctor} msg(self, i{a});
    CBSSHandleT *handle = lookup(self, n{a});
    if (handle != 0 && {callee}g{a}, a) == 0) {{
        delete handle;
        handle = 0;
    }}
    return send(self, handle, b, &msg);
}}
""").format(a=a, typ=typ, callee=callee, **ft)


def build(items, path):
    ctors = sorted(set(ft["ctor"] for _, ft in items))
    syms = " ".join("_ZN%dM%sC1EPv13CBSSMessageId=0x%s" % (len(c) + 1, c, c) for c in ctors)
    body = HEAD + "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c %s */\n" % syms
    body += '#include "CHBTrace.h"\n#include "CHBString.h"\n#include "CTelDevApi.h"\n\n'
    body += ("class CBSSHandleT2 : public CBSSHandleT {};\n" if False else "")
    for c in ctors:
        body += "struct M%s {\n    M%s(void *api, CBSSMessageId id);\n    int m_0[4];\n};\n\n" % (c, c)
    body += ("CBSSHandleT *lookup(void *self, const char *name) __asm__(\"FUN_08f71c00\");\n"
             "int send(void *self, CBSSHandleT *handle, int a, void *msg) __asm__(\"FUN_08f735c8\");\n\n")
    body += "\n".join(emit(a, ft) for a, ft in items)
    open(path, "w").write(body)


items = sorted(feat.items())
build(items, "out/ca_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/ca_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out and not bad:
    print(out[:2500])
good = [(a, v) for a, v in items if a not in bad]
print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
build(good, sys.argv[1])
