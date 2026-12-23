"""Generate hb/eqAll.cc: operator== bodies (identity test, then word fields compared with cmp/eq+movt, optionally ending in a call on the sub-objects at the same offsets). Keeps only functions that match. Run in nix develop: geneq.py <out.cc>"""
import glob, os, re, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n\n"
LD = r"mov\.l (?:@r(\d)|@\((\d+),r(\d)\)),r([12])$"


def cand(path, a):
    t = open(path).read()
    ins = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            m = re.search(r"! [0-9a-f]{8} (.*)$", l)
            ins.append(re.sub(r"\s+", " ", m.group(1).split(" !")[0]).strip())
    pre = ["mov.l r14,@-r15", "cmp/eq r5,r4", "sts.l pr,@-r15", "mov #1,r0"]
    if ins[:4] != pre or not ins[4].startswith("bt.s ") or ins[5] != "mov r15,r14":
        return None
    i = 6
    steps = []
    callee = None
    while True:
        m1 = re.fullmatch(LD, ins[i]) if i < len(ins) else None
        if not m1:
            break
        m2 = re.fullmatch(LD, ins[i + 1])
        if not m2 or ins[i + 2] != "cmp/eq r1,r2":
            return None
        o1 = int(m1.group(2) or 0)
        o2 = int(m2.group(2) or 0)
        if m1.group(1) is None and m1.group(3) != "4" or m2.group(3) not in ("5", None) and m2.group(1) != "5":
            return None
        if (m1.group(3) or m1.group(1)) != "4" or (m2.group(3) or m2.group(1)) != "5" or o1 != o2 or m1.group(4) != "2" or m2.group(4) != "1":
            return None
        if ins[i + 3].startswith("bf.s "):
            if ins[i + 4] != "movt r0":
                return None
            steps.append(o1)
            i += 5
        elif ins[i + 3] == "movt r0":
            steps.append(o1)
            i += 4
            break
        else:
            return None
    tail = ins[i:]
    if callee is None and tail and tail[0].startswith("mov.l 0x") and tail[0].endswith(",r0"):
        m = re.fullmatch(r"mov\.l 0x[0-9a-f]+,r0 ! ([0-9a-f]+)", " ".join(re.findall(r"mov\.l 0x[0-9a-f]+,r0 ! [0-9a-f]+", " ".join(tail[:1]) + " ! " + "x")) if False else tail[0])
    return steps, tail


def emit(a, steps, tail, path):
    t = open(path).read()
    pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)
    L = []
    call = None
    if tail[:4] and tail[0].startswith("mov.l 0x") and tail[1].startswith("add #") and tail[2].startswith("jsr @r0") and tail[3].startswith("add #"):
        o1 = int(tail[1].split("#")[1].split(",")[0])
        o2 = int(tail[3].split("#")[1].split(",")[0])
        if o1 != o2 or len(pool) != 1 or not pool[0].startswith("FUN_"):
            return None
        call = (o1, pool[0])
        tail = tail[4:]
    if tail != ["mov r14,r15", "lds.l @r15+,pr", "rts", "mov.l @r15+,r14"]:
        return None
    if call:
        L.append('int callee%s(const char *a, const char *b) __asm__("%s");' % (a, call[1]))
    elif pool:
        return None
    L.append('int eq%s(const char *a, const char *b) __asm__("FUN_%s");' % (a, a))
    L.append("")
    L.append("int eq%s(const char *a, const char *b)" % a)
    L.append("{")
    L.append("    if (a == b)")
    L.append("        return 1;")
    exprs = ["*(const int *)(a + %d) == *(const int *)(b + %d)" % (o, o) for o in steps]
    if call:
        exprs.append("callee%s(a + %d, b + %d)" % (a, call[0], call[0]))
    L.append("    int r = %s;" % exprs[0])
    for e in exprs[1:]:
        L.append("    if (r)")
        L.append("        r = %s;" % e)
    L.append("    return r;")
    L.append("}")
    return "\n".join(L) + "\n"


items = []
for f in sorted(glob.glob(d + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if "movt r0" not in open(f).read():
        continue
    try:
        r = cand(f, a)
        c = emit(a, r[0], r[1], f) if r and r[0] else None
    except Exception:
        c = None
    if c:
        items.append((a, c))
print(len(items), "candidates")
good = []
for a, t in items:
    open("out/eq_try.cc", "w").write(HEAD + t)
    if clscheck.check("out/eq_try.cc", None, False):
        good.append(t)
        print("ok", a)
open(sys.argv[1], "w").write(HEAD + "\n".join(good))
print(len(good), "of", len(items))
