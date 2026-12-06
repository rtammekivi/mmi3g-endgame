"""Index the asm tree for the generators: asmindex.py <asm/seg0 dir> out/asmindex.pkl writes (string labels, {addr: (insn count, referenced strings, referenced FUN_ addresses)})."""
import glob, os, re, sys, pickle
d = sys.argv[1]
strs = {}
for f in glob.glob(d + "/data_*.S"):
    lab = None
    for l in open(f):
        m = re.match(r"s_([0-9a-f]{8}):", l)
        if m:
            lab = m.group(1)
            continue
        if lab:
            m = re.match(r'\t\.ascii "(.*)"', l)
            if m:
                strs[lab] = m.group(1)
            lab = None
funs = {}
for f in glob.glob(d + "/FUN_*.S"):
    t = open(f).read()
    a = os.path.basename(f)[4:12]
    n = t.count("\t.short")
    ss = re.findall(r"\.(?:u)?a?long s_([0-9a-f]{8})", t)
    cs = re.findall(r"\.(?:u)?a?long FUN_([0-9a-f]{8})", t)
    funs[a] = (n, [strs.get(s, "?") for s in ss], cs)
pickle.dump((strs, funs), open(sys.argv[2], "wb"))
print(len(strs), len(funs))
