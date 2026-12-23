"""Generate the CSGTelDev*Api forwarders that make a handle post object (`new CTelPost(handle(this + 20))`) and hand it to
the base at this + 0x88 with their arguments, for the asm functions in GEN_ONLY with that pool prefix; keeps only
functions that match. Run from the repo root inside nix develop: GEN_ONLY=<addr list> genpost.py <out.cc>"""
import re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else set()
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n"
feat = {}
for addr in sorted(GEN_ONLY):
    try:
        t = open(d + "FUN_%s.S" % addr).read()
    except OSError:
        continue
    pool = [x for x in re.findall(r"\.u?a?long (\S+)", t) if x.startswith(("FUN_", "s_", "d_"))]
    if pool[:3] != ["FUN_0806fb00", "FUN_0807e738", "FUN_0848f314"]:
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if not (ins[0].startswith("mov.l r8,") and "add #20,r4" in ins):
        continue
    first = next(i for i, l in enumerate(ins) if l.startswith("jsr"))
    k = len(set(re.findall(r"^mov (r[567]),r\d+$", "\n".join(ins[:first]), re.M)))
    base = re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)", t)
    if not base:
        continue
    feat[addr] = dict(k=k, base=int(base.group(1), 16), target=pool[3][4:])


def emit(a, ft):
    k = ft["k"]
    params = "".join(", int a%d" % i for i in range(k))
    args = "".join(", a%d" % i for i in range(k))
    return """int telTarget{t}(char *self{params}, CTelPost *post) __asm__("FUN_{t}");
int telPost{a}(char *self{params}) __asm__("FUN_{a}");

int telPost{a}(char *self{params})
{{
    int h = telHandle(self + 20);
    CTelPost *post = new CTelPost(h);
    return telTarget{t}(self + {base}{args}, post);
}}
""".format(a=a, t=ft["target"], params=params, args=args, base=ft["base"])


def build(items, path):
    body = HEAD + "/* asmtree-syms: _Znwj=0x0807e738 _ZN8CTelPostC1Ei=0x0848f314 */\nvoid *operator new(unsigned size) throw();\n\n"
    body += "struct CTelPost {\n    CTelPost(int h);\n    char m_d[8];\n};\n\nint telHandle(char *p) __asm__(\"FUN_0806fb00\");\n\n"
    body += "\n".join(emit(a, ft) for a, ft in items)
    open(path, "w").write(body)


items = sorted(feat.items())
build(items, "out/po_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/po_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out:
    print(out[:2500])
good = [(a, v) for a, v in items if a not in bad]
print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
build(good, sys.argv[1])
