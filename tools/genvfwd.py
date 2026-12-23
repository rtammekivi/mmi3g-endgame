"""Generate argument-less forwarders `if (!(p = this[16])) hbAssertFailed(line, file); else p->slot()` (the
CGTelMainActionHandlerImpl handler calls) for the asm functions in GEN_ONLY with that shape; keeps only functions that
match. Run from the repo root inside nix develop: GEN_ONLY=<addr list> genvfwd.py <out.cc>"""
import re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else set()
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n"
SHAPE = ("mov.l r14,@-r15", "sts.l pr,@-r15", "mov.l @(16,r4),r4", "tst r4,r4", "bf.s", "mov r15,r14")
feat = {}
for addr in sorted(GEN_ONLY):
    try:
        t = open(d + "FUN_%s.S" % addr).read()
    except OSError:
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) not in (20, 22) or tuple(i.split(" 0x")[0] for i in ins[:6]) != SHAPE:
        continue
    pool = [x for x in re.findall(r"\.u?a?long (\S+)", t) if x.startswith(("FUN_", "s_", "d_"))]
    if pool[1:] != ["FUN_08084cfc"] and pool[:2] != ["s_0950bb94", "FUN_08084cfc"]:
        continue
    m = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", t)
    base = re.search(r"add #(\d+),r1", t)
    slot = re.search(r"mov\.l @\((\d+),r1\),r1", t)
    wide = re.findall(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)", t)
    if "mov.l @(r0,r1),r1" in ins:
        if len(wide) != 1 or not m:
            continue
        feat[addr] = dict(line=int(m.group(1), 16), base=0, slot=int(wide[0], 16), file=pool[0])
        continue
    if not (m and slot):
        continue
    feat[addr] = dict(line=int(m.group(1), 16), base=int(base.group(1)) if base else 0, slot=int(slot.group(1)), file=pool[0])


def emit(a, ft):
    return """extern const char f{a}[] __asm__("{file}");
void fwd{a}(char *self) __asm__("FUN_{a}");

void fwd{a}(char *self)
{{
    char *p = *(char **)(self + 16);
    if (p == 0)
        hbAssertFailed({line}, f{a});
    else
        (*(VFn *)(*(char **)p + {base} + {slot}))(p);
}}
""".format(a=a, **ft)


def build(items, path):
    body = HEAD + "void hbAssertFailed(int line, const char *file) __asm__(\"FUN_08084cfc\");\n\ntypedef void (*VFn)(char *p);\n\n"
    body += "\n".join(emit(a, ft) for a, ft in items)
    open(path, "w").write(body)


items = sorted(feat.items())
build(items, "out/vf_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/vf_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out:
    print(out[:2500])
good = [(a, v) for a, v in items if a not in bad]
print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
build(good, sys.argv[1])
