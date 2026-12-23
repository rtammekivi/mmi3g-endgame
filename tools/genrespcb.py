"""Generate the DSI response forwarders of the CSGTelDev*Api listeners (assert on the message, store its handle, map the
result or 5, call a callback table entry at *(this + 20) + base, delete the message) for the asm functions in GEN_ONLY
that have the shape of FUN_0848f574; keeps only functions that match. Run from the repo root inside nix develop:
GEN_ONLY=<addr list> genrespcb.py <out.cc>"""
import re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else set()
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n"


def parse(addr):
    t = open(d + "FUN_%s.S" % addr).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    raw = [l for l in t.split("\n") if l.startswith("\t.short")]
    return t, ins, raw


def norm(ins):
    out = []
    for i in ins:
        i = re.sub(r"0x[0-9a-f]+", "A", i)
        i = re.sub(r"! [0-9a-f]+", "", i)
        i = re.sub(r"#-?\d+", "#N", i)
        i = re.sub(r"\(\d+,", "(N,", i)
        out.append(i)
    return tuple(out)


REFS = {"A": norm(parse("0848f574")[1]), "B": norm(parse("0848f870")[1])}
feat = {}
for addr in sorted(GEN_ONLY):
    try:
        t, ins, raw = parse(addr)
    except OSError:
        continue
    kind = next((k for k, r in REFS.items() if norm(ins) == r), None)
    if kind is None:
        continue
    pool = [x for x in re.findall(r"\.u?a?long (\S+)", t) if x.startswith(("FUN_", "s_", "d_"))]
    if pool[0] != "FUN_08084cfc" or pool[2] != "FUN_0806f7f0" or not pool[1].startswith("s_"):
        continue
    full = [re.sub(r"^.*?! ", "", l) for l in raw]
    def cm(i):
        return int(re.search(r"! ([0-9a-f]+)$", full[i]).group(1), 16)
    line = base = None
    for i, l in enumerate(ins):
        if l.startswith("mov.w") and ",r4 " in l and line is None:
            line = cm(i)
        elif l.startswith("mov.w") and ",r1 " in l and line is not None and base is None:
            base = cm(i)
    m4 = [int(x) for x in re.findall(r"mov\.l @\((\d+),r8\),r5", "\n".join(ins))]
    slot = [int(x) for x in re.findall(r"mov\.l @\((\d+),r4\),r1", "\n".join(ins))]
    dflt = [int(x) for x in re.findall(r"mov #(-?\d+),r1", "\n".join(ins))]
    if None in (line, base) or len(m4) != 1 or len(slot) != 1 or len(dflt) != 1:
        continue
    feat[addr] = dict(line=line, base=base, field=m4[0], slot=slot[0], dflt=dflt[0], file=pool[1], kind=kind)


def emit(a, ft):
    ft = dict(ft, par=", int a" if ft["kind"] == "A" else "", arg=", a" if ft["kind"] == "A" else "", fn="TelCbFn" if ft["kind"] == "A" else "TelCbFn2")
    return """extern const char f{a}[] __asm__("{file}");
void resp{a}(char *self{par}, const int *p, int flag, CTelPostMsg{field} *m) __asm__("FUN_{a}");

void resp{a}(char *self{par}, const int *p, int flag, CTelPostMsg{field} *m)
{{
    if (m == 0)
        hbAssertFailed({line}, f{a});
    telSetHandle(self + 20, m->m_f);
    char *cbs = *(char **)(self + 20) + {base};
    int value = flag ? {dflt} : *p;
    (*({fn} *)(cbs + {slot}))(self + 20, &value{arg});
    if (m)
        delete m;
}}
""".format(a=a, **ft)


def build(items, path):
    fields = sorted(set(ft["field"] for _, ft in items))
    body = HEAD + "void hbAssertFailed(int line, const char *file) __asm__(\"FUN_08084cfc\");\n\n"
    for f in fields:
        body += "class CTelPostMsg%d {\npublic:\n    virtual ~CTelPostMsg%d();\n    char m_4[%d];\n    int m_f;\n};\n\n" % (f, f, f - 4)
    body += "void telSetHandle(char *handle, int v) __asm__(\"FUN_0806f7f0\");\n\ntypedef void (*TelCbFn)(char *handle, int *value, int a);\ntypedef void (*TelCbFn2)(char *handle, int *value);\n\n"
    body += "\n".join(emit(a, ft) for a, ft in items)
    open(path, "w").write(body)


items = sorted(feat.items())
build(items, "out/rc_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    ok = clscheck.check("out/rc_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out:
    print(out[:2500])
good = [(a, v) for a, v in items if a not in bad]
print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
build(good, sys.argv[1])
