"""Generate the HandleResp/HandleEvnt functions of the CSGTelDev*Api classes with a getInt and a getArg fetch (trace, one argument
object, the callback table entry at *(this) + base + slot) for the asm functions in GEN_ONLY that have the shape of
FUN_08496080; keeps only functions that match. Run from the repo root inside nix develop:
GEN_ONLY=<addr list> genhandle.py <out.cc>"""
import re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else set()
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */\n"


def parse(addr):
    t = open(d + "FUN_%s.S" % addr).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    return t, ins


def norm(ins):
    out = []
    for i in ins:
        i = re.sub(r"0x[0-9a-f]+", "A", i)
        i = re.sub(r"! [0-9a-f]+", "", i)
        i = re.sub(r"#-?\d+", "#N", i)
        i = re.sub(r"\(\d+,", "(N,", i)
        out.append(i)
    return tuple(out)


REFS = [norm(parse(a)[1]) for a in "08495ec0 08494888".split()]
feat = {}
for addr in sorted(GEN_ONLY):
    try:
        t, ins = parse(addr)
    except OSError:
        continue
    if norm(ins) not in REFS:
        continue
    pool = [x for x in re.findall(r"\.u?a?long (\S+)", t) if x.startswith(("FUN_", "s_", "d_", "0x09"))]
    if len(pool) < 10 or pool[0] != "FUN_08079758" or pool[2] != "FUN_08079ddc" or pool[5] != "FUN_08f71190":
        continue
    base = re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)", t)
    slot = re.search(r"mov\.l @\((\d+),r8\),r1", t)
    adj = [l for l in ins if re.fullmatch(r"add #\d+,r8", l)]
    if not slot:
        continue
    tr = pool[1]
    feat[addr] = dict(trace="d_" + (tr[2:] if tr.startswith("0x") else tr[2:]), msg=pool[3], ctor=pool[4][4:], name=pool[6],
                      name1=pool[8], value=pool[9][4:], dtor=pool[10][4:], base=int(base.group(1), 16) if base else (int(adj[0][5:-3]) if adj else 0), slot=int(slot.group(1)))


def emit(a, ft):
    return """extern const CHBTraceInfo t{a} __asm__("{trace}");
extern const char m{a}[] __asm__("{msg}");
extern const char n{a}[] __asm__("{name}");
extern const char g{a}[] __asm__("{name1}");
void handle{a}(char *self, CBSSArgs *msg, int gcf, int x) __asm__("FUN_{a}");

void handle{a}(char *self, CBSSArgs *msg, int gcf, int x)
{{
    CHBTrace trace(&t{a});
    trace.info(m{a}, gcf);
    int v0 = 0;
    CArg{ctor} a0;
    if (gcf == 0) {{
        int ok0 = 0;
        if (msg->getInt(n{a}, &v0))
            ok0 = 1;
        int good0 = ok0 != 0;
        if (!good0 || !msg->getArg(g{a}, &a0))
            gcf = 1;
    }}
    (*(HandleFn *)(*(char **)self + {base} + {slot}))(self, v0, a0.value(), gcf, x);
}}
""".format(a=a, **ft)


def build(items, path):
    keys = sorted(set((ft["ctor"], ft["value"], ft["dtor"]) for _, ft in items))
    syms = " ".join("_ZN%dCArg%sC1Ev=0x%s _ZN%dCArg%sD1Ev=0x%s" % (len(c) + 4, c, c, len(c) + 4, c, dt) for c, v, dt in keys)
    body = HEAD + "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c %s */\n" % syms
    body += '#include "CHBTrace.h"\n#include "CTelDevApi.h"\n\n'
    for c, v, dt in keys:
        body += "class CArg%s {\npublic:\n    CArg%s();\n    ~CArg%s();\n    int value() __asm__(\"FUN_%s\");\n\nprivate:\n    char m_0[12];\n};\n\n" % (c, c, c, v)
    body += "typedef void (*HandleFn)(void *self, const int &v0, const int &v1, int gcf, int x);\n\n"
    body += "\n".join(emit(a, ft) for a, ft in items)
    open(path, "w").write(body)


items = sorted(feat.items())
build(items, "out/hd_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/hd_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out:
    print(out[:2500])
good = [(a, v) for a, v in items if a not in bad]
print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
build(good, sys.argv[1])
