"""Generate the SA responders `trace; assert(p); short v = p->m_36; msg.a = op0(); msg.b = v; if (v == C) { p->opK(&xK); if (lock != -1) return 0; msg.f = xK; ... goto ok; } trace.error(fmt, name(), v); return 0; ok: msg.send(); return 1;`: genresp.py <out.cc> <address file or comma list>; keeps functions that match."""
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


def load(a):
    t = open(D + "FUN_%s.S" % a).read()
    return [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]


def norm(ins):
    ins = list(ins)
    i = 0
    while i < len(ins) - 1:
        mj = re.match(r"jsr @(r\d+)$", ins[i])
        if re.match(r"(jsr @r|bt\.s|bf\.s|bra )", ins[i]) and ins[i + 1] != "nop" and not (mj and ins[i + 1].endswith("," + mj.group(1))):
            ins[i], ins[i + 1] = ins[i + 1], ins[i]
            i += 1
        i += 1
    return ins


def parse(a):
    raw = load(a)
    txt = "\n".join(raw)
    if "tst r9,r9" not in txt or "mov r5,r9" not in txt or "mov r4,r10" not in txt:
        return None
    ins = norm(raw)
    fr = re.search(r"add #-(\d+),r15", txt)
    if not fr:
        return None
    frame = int(fr.group(1))
    regs = {"15": ("fp", 0)}
    calls = []
    locs = {}
    pairs = []
    for l in ins:
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            regs[m.group(1)] = ("pool", m.group(2).zfill(8))
            continue
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m:
            regs[m.group(2)] = regs.get(m.group(1), ("r", m.group(1)))
            continue
        m = re.match(r"add #(\d+),r(\d+)$", l)
        if m and regs.get(m.group(2)) and regs[m.group(2)][0] == "fp":
            regs[m.group(2)] = ("fp", regs[m.group(2)][1] + int(m.group(1)))
            continue
        m = re.match(r"mov\.l @\((\d+),r14\),r(\d+)$", l)
        if m:
            locs[m.group(2)] = int(m.group(1))
            continue
        m = re.match(r"mov\.l r(\d+),@\((\d+),r14\)$", l)
        if m:
            if m.group(1) in locs:
                pairs.append((locs[m.group(1)], int(m.group(2))))
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            c = regs.get(m.group(1))
            if not c or c[0] != "pool":
                return None
            calls.append((c[1], regs.get("5")))
            for r in "4567":
                regs.pop(r, None)
            continue
        if l == "mov r14,r5":
            regs["5"] = ("fp", 0)
        if l == "mov r15,r14":
            regs["14"] = ("fp", 0)
    cs = [c[0] for c in calls]
    if os.environ.get("DBG"):
        print(cs)
    if len(cs) < 9 or cs[0] != "08079758" or cs[1] != "08084cfc" or cs[2] != "086fcf76":
        return None
    ops = []
    i = 3
    while i + 2 < len(cs) and cs[i + 1] == "086fb6d4" and cs[i + 2] == "0807970c":
        if not calls[i][1] or calls[i][1][0] != "fp":
            return None
        ops.append((cs[i], calls[i][1][1]))
        i += 3
    if not ops or cs[i:i + 3] != ["086fcfd8", "08079c54", "0807970c"] or len(cs) != i + 5 or cs[i + 4] != "0807970c":
        return None
    send = cs[i + 3]
    pl = re.findall(r"mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)", txt)
    pl = [x.zfill(8) for x in pl]
    trace, file = pl[1], pl[3]
    lk = [m.zfill(8) for m in re.findall(r"mov\.l 0x[0-9a-f]+,r4 ! (9cf5e04)", txt)]
    if not lk:
        return None
    fmt = [x for x in pl if x not in ("08079758", "08084cfc", "086fcf76", "086fb6d4", "0807970c", "086fcfd8", "08079c54", "09cf5e04", send, trace, file) and x not in [o[0].zfill(8) for o in ops]]
    if len(fmt) != 1:
        return None
    ln = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", txt)
    cm = re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)\n", txt)
    cm = re.search(r"! ([0-9a-f]+)\ncmp/eq r1,r8|mov #(\d+),r1\ncmp/eq r1,r8", txt)
    off = re.search(r"add #(\d+),r1\n(?:mov r\d+,r4\n)?mov\.w @r1,r8", txt)
    if not (ln and cm and off):
        return None
    st = dict(pairs)
    st = {L: F for L, F in st.items() if any(L == o[1] for o in ops)}
    stored = [o[1] for o in ops if o[1] in st]
    first = min(stored) if stored else frame
    if not stored and ops:
        first = min(frame, min(o[1] for o in ops) + 4 * len(ops))
    return dict(a=a, frame=frame, trace=trace, file=file, line=int(ln.group(1), 16), fmt=fmt[0], send=send, cmp=int(cm.group(1) or cm.group(2), 16 if cm.group(1) else 10), voff=int(off.group(1)), ops=ops, st=st, msize=first - 4)


def build(its):
    s = HEAD
    for a, r in its:
        s += 'extern char lock%s __asm__("d_09cf5e04");\nextern const CHBTraceInfo trace%s __asm__("d_%s");\n' % (a, a, r["trace"])
        s += 'extern const char file%s[] __asm__("s_%s");\nextern const char msg%s[] __asm__("s_%s");\n\n' % (a, r["file"], a, r["fmt"])
        flds = {0: "short", 2: "short"}
        for L, F in r["st"].items():
            flds[F - 4] = "int"
        for c, L in r["ops"]:
            if L not in r["st"]:
                flds[L - 4] = "int"
        ms = "struct M%s {\n" % a
        pos = 0
        for o in sorted(flds):
            if o > pos:
                ms += "    char m_pad%d[%d];\n" % (pos, o - pos)
            ms += "    %s m_%d;\n" % (flds[o], o)
            pos = o + (2 if flds[o] == "short" else 4)
        if r["msize"] > pos:
            ms += "    char m_pad%d[%d];\n" % (pos, r["msize"] - pos)
        ms += '    void send() __asm__("FUN_%s");\n};\n\n' % r["send"]
        s += ms
        names = {}
        for c, L in r["ops"]:
            names.setdefault(c, "get%d" % len(names))
        s += "struct P%s {\n    char m_pad[%d];\n    short m_%d;\n" % (a, r["voff"], r["voff"])
        for c, n in names.items():
            s += '    void %s(int *x) __asm__("FUN_%s");\n' % (n, c)
        s += "};\n\n"
        s += "struct S%s {\n    short op0() __asm__(\"FUN_086fcf76\");\n    int name() __asm__(\"FUN_086fcfd8\");\n    int f(P%s *p) __asm__(\"FUN_%s\");\n};\n\n" % (a, a, a)
        s += "int S%s::f(P%s *p)\n{\n    CHBTrace trace(&trace%s);\n    if (!p)\n        hbAssertFailed(%d, file%s);\n" % (a, a, a, r["line"], a)
        s += "    short v = p->m_%d;\n    M%s m;\n    M%s *pm = &m;\n" % (r["voff"], a, a)
        s += "    pm->m_0 = op0();\n    pm->m_2 = v;\n    if (v == %d) {\n" % r["cmp"]
        for k, (c, L) in enumerate(r["ops"]):
            if L in r["st"]:
                s += "        int x%d;\n" % k
        for k, (c, L) in enumerate(r["ops"]):
            s += "        p->%s(&%s);\n        if (lockStatus(&lock%s) != -1)\n            return 0;\n" % (names[c], "x%d" % k if L in r["st"] else "pm->m_%d" % (L - 4), a)
            if L in r["st"]:
                s += "        pm->m_%d = x%d;\n" % (r["st"][L] - 4, k)
        s += "        goto ok;\n    }\n    trace.error(msg%s, name(), v);\n    return 0;\nok:\n    pm->send();\n    return 1;\n}\n\n" % a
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
    open(out[:-3] + "_all.cc", "w").write(build(items))
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items), "bad", sorted(bad))
