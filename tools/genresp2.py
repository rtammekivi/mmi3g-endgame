"""Generate multi-case SA responders (genresp.py with an `if (v == C)` ladder): genresp2.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

"""
KNOWN = {"08079758", "08084cfc", "086fcf76", "086fb6d4", "0807970c", "086fcfd8", "08079c54"}
GETTERS = ["086fcf34", "09052b3c", "086fcf04", "09052ae4", "08703df4"]


def load(a):
    t = open(D + "FUN_%s.S" % a).read()
    return [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]


def parse(a):
    raw = load(a)
    txt = "\n".join(raw)
    if "tst r9,r9" not in txt or "mov r5,r9" not in txt:
        return None
    if re.search(r"mov\.[bw] r\d+,@\(\d+,r14\)|mov\.[bw] r\d+,@r1\n", txt.replace("mov.w r8,@r1", "")):
        pass
    frs = re.findall(r"add #-(\d+),r15", txt.split("mov r15,r14")[0])
    if not frs:
        return None
    pool = {}
    calls = []
    cmps = []
    arms = []
    lastc = None
    for i, l in enumerate(raw):
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            pool[m.group(1)] = m.group(2).zfill(8)
            continue
        m = re.match(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", l)
        if m:
            lastc = int(m.group(1), 16)
            continue
        m = re.match(r"mov #(-?\d+),r1$", l)
        if m:
            lastc = int(m.group(1))
            continue
        if l == "cmp/eq r1,r8":
            nxt = raw[i + 1].split()[0]
            cmps.append((lastc, nxt.startswith("bf")))
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            c = pool.get(m.group(1))
            if c is None:
                return None
            k = None
            if c in GETTERS:
                for j in range(max(0, i - 4), min(len(raw), i + 2)):
                    mm = re.match(r"add #(\d+),r5$", raw[j])
                    if mm:
                        k = int(mm.group(1))
            calls.append((c, k))
    cs = [c[0] for c in calls]
    if len(cs) < 7 or cs[0] != "08079758" or cs[1] != "08084cfc":
        return None
    ctor = dtor = None
    h = 3
    if cs[2] != "086fcf76":
        if cs[3] != "086fcf76" or cs[2] in KNOWN or cs[2] in GETTERS:
            return None
        ctor = cs[2]
        h = 4
        if cs[-7:-4] != ["086fcfd8", "08079c54", cs[-5]] or cs[-4] != "0807970c" or cs[-3] in KNOWN or cs[-2] != cs[-5] or cs[-1] != "0807970c":
            return None
        dtor = cs[-5]
        send = cs[-3]
        tail = 7
    else:
        if cs[-5:] != ["086fcfd8", "08079c54", "0807970c", cs[-2], "0807970c"] or cs[-2] in KNOWN or cs[-2] in GETTERS:
            return None
        send = cs[-2]
        tail = 5
    for c in cs:
        if c not in KNOWN and c not in GETTERS and c != send and c != ctor and c != dtor:
            return None
    body = calls[h:-tail]
    ops = []
    i = 0
    while i < len(body):
        step = 4 if ctor else 3
        tailc = [("086fb6d4", None), (dtor, None), ("0807970c", None)] if ctor else [("086fb6d4", None), ("0807970c", None)]
        if body[i][0] not in GETTERS or body[i][1] is None or body[i + 1:i + step] != tailc:
            return None
        ops.append(body[i])
        i += step
    withbody = [c for c in cmps if c[1]]
    if len(withbody) != len(ops) or not ops:
        return None
    if any(c[0] is None for c in cmps):
        return None
    st = {}
    for m in re.finditer(r"add #(\d+),r1\nmov\.l @r1,r1\n(?:bra 0x[0-9a-f]+\n)?mov\.l r1,@\((\d+),r(14|11)\)", txt):
        st[int(m.group(1))] = (int(m.group(2)) - (4 if m.group(3) == "14" else 0), "m." if m.group(3) == "14" else "pm->")
    scratch = bool(os.environ.get("FORCE_SCRATCH")) or bool(ctor)
    if not st or ctor:
        for m in re.finditer(r"mov\.l @\((\d+),r14\),r1\n(?:[^\n]*\n){5,8}?(?:bra 0x[0-9a-f]+\n)?mov\.l r1,@\((\d+),r(14|11)\)", txt):
            st[int(m.group(1)) - 0] = (int(m.group(2)) - (4 if m.group(3) == "14" else 0), "m." if m.group(3) == "14" else "pm->")
            scratch = True
    pl = [x.zfill(8) for x in re.findall(r"mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)", txt)]
    trace, file = pl[1], pl[3]
    fmt = [x for x in pl if x not in KNOWN and x not in GETTERS and x not in ("09cf5e04", send, trace, file, ctor, dtor)]
    if len(fmt) != 1:
        return None
    ln = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", txt)
    off = re.search(r"add #(\d+),r1\n(?:mov r\d+,r4\n)?mov\.w @r1,r8", txt)
    if not (ln and off):
        return None
    return dict(a=a, trace=trace, file=file, line=int(ln.group(1), 16), fmt=fmt[0], send=send, ctor=ctor, dtor=dtor, cmps=cmps, ops=ops, st=st, scratch=scratch, frame=sum(map(int, frs)), voff=int(off.group(1)))


def build(its):
    s = HEAD
    cs = " ".join("_ZN%dM%sC1Ev=0x%s _ZN%dM%sD1Ev=0x%s" % (len(a) + 1, a, r["ctor"], len(a) + 1, a, r["dtor"]) for a, r in its if r["ctor"])
    if cs:
        s = s.replace("0x0807970c */", "0x0807970c " + cs + " */")
    for a, r in its:
        s += 'extern char lock%s __asm__("d_09cf5e04");\nextern const CHBTraceInfo trace%s __asm__("d_%s");\n' % (a, a, r["trace"])
        s += 'extern const char file%s[] __asm__("s_%s");\nextern const char msg%s[] __asm__("s_%s");\n\n' % (a, r["file"], a, r["fmt"])
        flds = {0: "short", 2: "short"}
        for K, L in r["st"].items():
            flds[L[0]] = "int"
        temps = sorted(K for K, L in r["st"].items())
        for c, K in r["ops"]:
            if K not in r["st"]:
                flds[K - 4] = "int"
        msize = min(temps) - 4 if temps and not r["scratch"] else r["frame"] - 4
        if r["scratch"]:
            for K in temps:
                flds[K - 4] = "int"
        ms = "struct M%s {\n" % a
        pos = 0
        for o in sorted(flds):
            if o > pos:
                ms += "    char m_pad%d[%d];\n" % (pos, o - pos)
            ms += "    %s m_%d;\n" % (flds[o], o)
            pos = o + (2 if flds[o] == "short" else 4)
        if msize > pos:
            ms += "    char m_pad%d[%d];\n" % (pos, msize - pos)
        if r["ctor"]:
            ms += "    M%s();\n    ~M%s();\n" % (a, a)
        ms += '    void send() __asm__("FUN_%s");\n};\n\n' % r["send"]
        s += ms
        names = {}
        for c, K in r["ops"]:
            names.setdefault(c, "get%d" % len(names))
        s += "struct P%s {\n    char m_pad[%d];\n    short m_%d;\n" % (a, r["voff"], r["voff"])
        for c, n in names.items():
            s += '    void %s(int *x) __asm__("FUN_%s");\n' % (n, c)
        s += "};\n\n"
        s += "struct S%s {\n    short op0() __asm__(\"FUN_086fcf76\");\n    int name() __asm__(\"FUN_086fcfd8\");\n    int f(P%s *p) __asm__(\"FUN_%s\");\n};\n\n" % (a, a, a)
        s += "int S%s::f(P%s *p)\n{\n    CHBTrace trace(&trace%s);\n    if (!p)\n        hbAssertFailed(%d, file%s);\n" % (a, a, a, r["line"], a)
        s += "    short v = p->m_%d;\n    M%s m;\n    M%s *pm = &m;\n" % (r["voff"], a, a)
        if r["ctor"]:
            s = s.replace("    M%s *pm = &m;\n" % a, "")
            s += "    m.m_0 = op0();\n    m.m_2 = v;\n"
        else:
            s += "    pm->m_0 = op0();\n    pm->m_2 = v;\n"
        for K in sorted(r["st"]):
            if not r["scratch"]:
                s += "    int x%d;\n" % K
        k = 0
        for cv, body in r["cmps"]:
            if not body:
                s += "    if (v == %d)\n        goto ok;\n" % cv
                continue
            c, K = r["ops"][k]
            k += 1
            s += "    if (v == %d) {\n" % cv
            s += "        p->%s(&%s);\n        if (lockStatus(&lock%s) != -1)\n            return 0;\n" % (names[c], "x%d" % K if K in r["st"] and not r["scratch"] else "m.m_%d" % (K - 4), a)
            if K in r["st"]:
                s += "        %sm_%d = %s;\n" % (r["st"][K][1], r["st"][K][0], "m.m_%d" % (K - 4) if r["scratch"] else "x%d" % K)
            s += "        goto ok;\n    }\n"
        s += "    trace.error(msg%s, name(), v);\n    return 0;\nok:\n    m.send();\n    return 1;\n}\n\n" % a
    return s


items = []
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if r:
        items.append((a, r))
open(out, "w").write(build(items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
if os.environ.get("KEEP_ALL"):
    open(out, "w").write(build(items))
else:
    open(out, "w").write(build(good))
print("parsed", [x[0] for x in items])
print("matched", len(good), "of", len(items), "bad", sorted(bad))
