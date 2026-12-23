"""Generate src/MMI3GApplication/leaf/<shape>_2.cc: the liftsimple shapes for functions whose asm file has data or padding sections after the code (liftsimple only takes single-section files). Keeps only functions that match. Run in nix develop: genleaf2.py <outdir>"""
import glob, os, re, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck
import liftsimple

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    name = os.path.basename(f)[:-2]
    t = open(f).read().split("\n")
    first = []
    n = 0
    for l in t:
        if l.startswith("\t.section"):
            n += 1
            if n > 1:
                break
        elif l.startswith("\t.short"):
            first.append(re.sub(r"\s+", " ", l.split("! ", 1)[1].split(" ", 1)[1].split(" !")[0]).strip())
    if n < 2:
        continue
    c = liftsimple.lift(name, first)
    if c:
        out.setdefault(c[0], []).append((name, c[1]))
for shape, funcs in sorted(out.items()):
    path = os.path.join(sys.argv[1], shape + "_2.cc")
    keep = funcs
    for _ in range(3):
        with open(path, "w") as fh:
            fh.write(liftsimple.HEAD + 'extern "C" {\n' + "\n".join(c for _, c in keep) + "\n}\n")
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check(path, None, True)
        bad = set(re.findall(r"differs: (FUN_[0-9a-f]{8})", buf.getvalue()))
        if not bad:
            break
        keep = [(n, c) for n, c in keep if n not in bad]
    print(path, len(keep), "of", len(funcs))
