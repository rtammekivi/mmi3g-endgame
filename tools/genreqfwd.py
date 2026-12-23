"""Generate the request wrappers `CHBTrace trace(&t); Call_X(this + base[, a], 0)` of the CSGTelDev*Api owners for the asm
functions in GEN_ONLY with that shape (trace constructor, one call through r0, trace destructor); keeps only functions
that match. Run from the repo root inside nix develop: GEN_ONLY=<addr list> genreqfwd.py <out.cc>"""
import re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else set()
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
feat = {}
for addr in sorted(GEN_ONLY):
    try:
        t = open(d + "FUN_%s.S" % addr).read()
    except OSError:
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    pool = [x for x in re.findall(r"\.u?a?long (\S+)", t) if x.startswith(("FUN_", "0x09"))]
    if len(pool) < 4 or pool[0] != "FUN_08079758" or pool[3] != "FUN_0807970c":
        continue
    j = "\n".join(ins)
    if len(ins) == 25 and ins[1] == "mov r4,r8" and ins[2] == "mov.l r14,@-r15":
        kind = 0
    elif len(ins) == 29 and ins[1] == "mov r4,r8" and ins[3] == "mov r5,r9":
        kind = 1
    else:
        continue
    base = re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)", t)
    if not base:
        continue
    tr = pool[1]
    feat[addr] = dict(kind=kind, trace="d_" + tr[2:], target=pool[2][4:], base=int(base.group(1), 16))


def emit(a, ft):
    if ft["kind"] == 0:
        return """extern const CHBTraceInfo t{a} __asm__("{trace}");
int target{a}(char *self, int b) __asm__("FUN_{target}");
void req{a}(char *self) __asm__("FUN_{a}");

void req{a}(char *self)
{{
    CHBTrace trace(&t{a});
    target{a}(self + {base}, 0);
}}
""".format(a=a, **ft)
    return """extern const CHBTraceInfo t{a} __asm__("{trace}");
int target{a}(char *self, const int &a, int b) __asm__("FUN_{target}");
void req{a}(char *self, const int &a) __asm__("FUN_{a}");

void req{a}(char *self, const int &a)
{{
    CHBTrace trace(&t{a});
    target{a}(self + {base}, a, 0);
}}
""".format(a=a, **ft)


def build(items, path):
    body = HEAD + "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */\n"
    body += '#include "CHBTrace.h"\n\n' + "\n".join(emit(a, ft) for a, ft in items)
    open(path, "w").write(body)


items = sorted(feat.items())
build(items, "out/rq_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/rq_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out:
    print(out[:2500])
good = [(a, v) for a, v in items if a not in bad]
print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
build(good, sys.argv[1])
