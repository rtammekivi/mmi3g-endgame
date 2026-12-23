"""Generate Call_X(int b) request functions of the CSGTelDev*Api classes without arguments (trace, message object, lookup, send) for the asm functions listed in GEN_ONLY with the 49-instruction shape; keeps only functions that match. Run from the repo root inside nix develop: GEN_ONLY=<addr list> gencallplain.py <out.cc>"""
import re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else set()
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */\n"
feat = {}
for addr in sorted(GEN_ONLY):
    f = d + "FUN_%s.S" % addr
    if not os.path.exists(f):
        continue
    t = open(f).read()
    pool = re.findall(r"\.u?a?long (\S+)", t)
    if len(pool) != 10 or pool[0] != "FUN_08079758" or pool[2] != "FUN_08079ddc" or pool[6] != "FUN_08f71c00" \
            or pool[8] != "FUN_08f735c8" or pool[9] != "FUN_0807970c":
        continue
    nm = lambda s: s if not s.startswith("0x") else "d_" + s[2:]
    feat[addr] = dict(trace="d_" + pool[1][2:].zfill(8), msg=pool[3], id=nm(pool[4]), ctor=pool[5][4:], name=pool[7])


def emit(a, ft):
    return """extern const CHBTraceInfo t{a} __asm__("{trace}");
extern const char m{a}[] __asm__("{msg}");
extern const CBSSMessageId i{a} __asm__("{id}");
extern const char n{a}[] __asm__("{name}");
int call{a}(void *self, int b) __asm__("FUN_{a}");

int call{a}(void *self, int b)
{{
    CHBTrace trace(&t{a});
    trace.info(m{a});
    M{ctor} msg(self, i{a});
    return send(self, lookup(self, n{a}), b, &msg);
}}
""".format(a=a, **ft)


def build(items, path):
    ctors = sorted(set(ft["ctor"] for _, ft in items))
    syms = " ".join("_ZN%dM%sC1EPv13CBSSMessageId=0x%s" % (len(c) + 1, c, c) for c in ctors)
    body = HEAD + "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c %s */\n" % syms
    body += '#include "CHBTrace.h"\n#include "CHBString.h"\n#include "CTelDevApi.h"\n\n'
    for c in ctors:
        body += "struct M%s {\n    M%s(void *api, CBSSMessageId id);\n    int m_0[4];\n};\n\n" % (c, c)
    body += ("CBSSHandleT *lookup(void *self, const char *name) __asm__(\"FUN_08f71c00\");\n"
             "int send(void *self, CBSSHandleT *handle, int a, void *msg) __asm__(\"FUN_08f735c8\");\n\n")
    body += "\n".join(emit(a, ft) for a, ft in items)
    open(path, "w").write(body)


items = sorted(feat.items())
build(items, "out/cp_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/cp_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out and not bad:
    print(out[:2500])
good = [(a, v) for a, v in items if a not in bad]
print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
build(good, sys.argv[1])
