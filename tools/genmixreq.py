"""Generate the traced request forwarders `void f(self, const int *a, const int *b [, const T *c])` that look up two names, trace, check a key and call object slot 0 and a sink slot (CAudioMixer 0x838a1a8 family, 78/85/88/90 instructions): genmixreq.py <out.cc> <lo-hi,...>; skips addresses already named in src/ and keeps functions that match."""
import glob, io, contextlib, os, re, subprocess, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
        "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */\n"
        "#include \"CHBTrace.h\"\n\n"
        'extern const CHBTraceInfo infoMix __asm__("d_09cd9620");\n'
        'int nameA(int v) __asm__("FUN_083816d8");\nint nameB(int v) __asm__("FUN_08381cb0");\n'
        'int checkKey(char *self, const char *key) __asm__("FUN_083898f8");\nchar *objOf(char *self) __asm__("FUN_08389564");\n')
ranges = [tuple(int(x, 16) for x in r.split("-")) for r in sys.argv[2].split(",")]
have = set(subprocess.run("grep -rhoE '0[0-9a-f]{7}' src layout/MMI3GApplication.hnav.cobjects", shell=True, capture_output=True,
                          text=True).stdout.split())
KINDS = {78: None, 85: "char", 88: "unsigned char", 90: "neg"}


def cand(path, a):
    t = open(path).read()
    if "FUN_083816d8" not in t or "FUN_083898f8" not in t:
        return None
    raw = [re.sub(r"^.*?! [0-9a-f]{8} ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    kind = KINDS.get(len(raw), "x")
    if kind == "char" and "mov.l @r12,r1" in raw:
        kind = "int"
    if kind == "x":
        return None
    strs = [m for m in re.findall(r"r5 ! (94[0-9a-f]{5})", "\n".join(raw))]
    if len(strs) != 3:
        return None
    slots = [int(m) for m in re.findall(r"mov\.l @\((\d+),r1\),r1", "\n".join(raw))]
    sinks = [i for i, x in enumerate(raw) if re.fullmatch(r"mov\.l @\((\d+),r1\),r1", x) and i > 40]
    if not sinks:
        return None
    slot = int(re.fullmatch(r"mov\.l @\((\d+),r1\),r1", raw[sinks[0]]).group(1))
    if any(x == "add #64,r1" for x in raw[sinks[0] - 2:sinks[0]]):
        slot += 64
    return kind, strs, slot


items = []
for f in sorted(glob.glob(d + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if not any(lo <= int(a, 16) < hi for lo, hi in ranges) or a in have:
        continue
    try:
        c = cand(f, a)
    except Exception:
        c = None
    if c:
        items.append((a, c))
print(len(items), "candidates")


def render(its):
    body = HEAD
    for a, (kind, strs, slot) in its:
        body += '\nextern const char fmt%s[] __asm__("s_0%s");\nextern const char key%s[] __asm__("s_0%s");\nextern const char err%s[] __asm__("s_0%s");\n' % (a, strs[0], a, strs[1], a, strs[2])
        if kind is None:
            params, targ, call = "", "", ""
            sinkt, sinka = "void (*)(char *, int *)", "sink, &r"
            tfmt = ""
        else:
            ct = "char" if kind in ("char", "neg") else kind
            if kind == "neg":
                ct = "unsigned char"
            params = ", const %s *c" % ct
            targ = ", *c"
            if kind == "neg":
                sinkt, sinka = "void (*)(char *, int *, short)", "sink, &r, (short)-*c"
            elif kind == "int":
                sinkt, sinka = "void (*)(char *, int *, short)", "sink, &r, (short)*c"
            else:
                sinkt, sinka = "void (*)(char *, int *, %s)" % ct, "sink, &r, *c"
        body += ('\nvoid f%s(char *self, const int *a, const int *b%s) __asm__("FUN_%s");\n\nvoid f%s(char *self, const int *a, const int *b%s)\n{\n'
                 '    CHBTrace trace(&infoMix);\n%s'
                 '    if (!checkKey(self, key%s))\n        return;\n    char *o = objOf(self);\n'
                 '    int r = ((int (*)(char *, int, int))(*(int **)o)[0])(o, *a, *b);\n    if (r != -1) {\n'
                 '        char *sink = *(char **)(self + 280);\n        ((%s)(*(int **)sink)[%d])(%s);\n    } else {\n        trace.error(err%s);\n    }\n}\n'
                 ) % (a, params, a, a, params, ("    int x = nameA(*a);\n    int y = nameB(*b);\n    trace.info(fmt%s, x, y);\n" % a) if kind is None else ("    trace.info(fmt%s, nameA(*a), nameB(*b)%s);\n" % (a, targ)), a, sinkt, slot // 4, sinka, a)
    return body


open("out/t/mx_all.cc", "w").write(render(items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/t/mx_all.cc", None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(sys.argv[1], "w").write(render(good))
print("matched", len(good), "of", len(items), sorted(bad))
