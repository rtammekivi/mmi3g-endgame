"""Generate hb/traceOnlyAll.cc: functions that only build a CHBTrace and log constant strings (constructor with an info object, one or more trace method calls with a string, destructor). Keeps only functions that match. Run in nix develop: gentraceonly.py <out.cc>"""
import glob, os, re, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
        "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */\n"
        "#include \"CHBTrace.h\"\n\n")
METH = {"FUN_08079c54": "error", "FUN_08079d18": "warning", "FUN_08079ddc": "info", "FUN_08079b9c": "debug"}


def cand(path, a):
    t = open(path).read()
    if t.count(".section") != 2:
        return None
    pool = [("d_%08x" % int(x, 16)) if x.startswith("0x") else x for x in re.findall(r"\.(?:u)?a?long (\S+)\t", t)]
    if not pool or "FUN_08079758" not in pool or "FUN_0807970c" not in pool:
        return None
    calls = [p for p in pool if p.startswith("FUN_")]
    if calls[0] != "FUN_08079758" or calls[-1] != "FUN_0807970c" or any(c not in METH for c in calls[1:-1]):
        return None
    ins = [l for l in t.split("\n") if l.startswith("\t.short")]
    if any("r4" in l and ("@r4" in l or "(r4" in l) for l in ins):
        return None
    data = [p for p in pool if not p.startswith("FUN_")]
    if len(data) != 1 + len(calls) - 2:
        return None
    L = ['extern const CHBTraceInfo info%s __asm__("%s");' % (a, data[0])]
    for k, s in enumerate(data[1:]):
        L.append('extern const char str%s_%d[] __asm__("%s");' % (a, k, s))
    L.append("")
    L.append('void trace%s() __asm__("FUN_%s");' % (a, a))
    L.append("")
    L.append("void trace%s()" % a)
    L.append("{")
    L.append("    CHBTrace trace(&info%s);" % a)
    for k, c in enumerate(calls[1:-1]):
        L.append("    trace.%s(str%s_%d);" % (METH[c], a, k))
    L.append("}")
    return "\n".join(L) + "\n"


items = []
for f in sorted(glob.glob(d + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    try:
        c = cand(f, a)
    except Exception:
        c = None
    if c:
        items.append((a, c))
print(len(items), "candidates")
good = []
for a, t in items:
    open("out/to_try.cc", "w").write(HEAD + t)
    if clscheck.check("out/to_try.cc", None, False):
        good.append(t)
        print("ok", a)
open(sys.argv[1], "w").write(HEAD + "\n".join(good))
print(len(good), "of", len(items))
