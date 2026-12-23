"""Generate message-constructor SA responders with several typed getters and stores per arm: genresp3.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

"""
KNOWN = {"08079758", "08084cfc", "086fcf76", "086fb6d4", "0807970c", "086fcfd8", "08079c54"}
GT = {"086fcf04": "short", "09052ae4": "long long"}


def gty(c):
    return GT.get(c, "int")


def load(a):
    t = open(D + "FUN_%s.S" % a).read()
    return [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]


def sim_arm(lines, st, gcount):
    regs = {"r14": ("a", 0), "r10": ("a", 4)}
    regs.pop("r10", None)
    return regs


def NO(a):
    if os.environ.get("DBG"):
        print("fail", a, sys._getframe(1).f_lineno)
    return None


def parse(a):
    raw = load(a)
    txt = "\n".join(raw)
    if "tst r9,r9" not in txt or "mov r5,r9" not in txt:
        return NO(a)
    hd = txt.split("mov r15,r14")[0]
    frs = re.findall(r"add #-(\d+),r15", hd)
    frs += [str(int(x, 16)) for x in re.findall(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)\n(?:[^\n]*\n)?sub r1,r15", hd)]
    if not frs:
        return NO(a)
    pool = {}
    calls = []
    for i, l in enumerate(raw):
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            pool[m.group(1)] = m.group(2).zfill(8)
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            c = pool.get(m.group(1))
            if c is None:
                return NO(a)
            calls.append((c, i))
    cs = [c[0] for c in calls]
    if len(cs) < 9 or cs[0] != "08079758" or cs[1] != "08084cfc" or cs[3] != "086fcf76":
        return NO(a)
    ctor = cs[2]
    if not os.environ.get("FORCE") and (cs[-7:-4] != ["086fcfd8", "08079c54", cs[-5]] or cs[-4] != "0807970c" or cs[-2] != cs[-5] or cs[-1] != "0807970c"):
        return NO(a)
    dtor = cs[-2]
    send = cs[-3]
    body = calls[4:-7]
    if not os.environ.get("FORCE"):
        if len(body) % 4:
            return NO(a)
        for k in range(0, len(body), 4):
            g, l, d, e = body[k:k + 4]
            if g[0] in KNOWN or l[0] != "086fb6d4" or d[0] != dtor or e[0] != "0807970c":
                return NO(a)
    pl = [x.zfill(8) for x in re.findall(r"mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)", txt)]
    r5s = []
    cur5 = None
    for i, l in enumerate(raw):
        m = re.match(r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)$", l)
        if m:
            cur5 = m.group(1).zfill(8)
        if re.match(r"jsr @r\d+$", l):
            r5s.append(cur5)
    trace, file = r5s[0], r5s[1]
    fmt = [x for x in pl if int(x, 16) >= 0x093caf60 and x not in ("09cf5e04", trace, file)]
    if len(set(fmt)) != 1:
        print("fmt", a, set(fmt), trace, file)
        return NO(a)
    fmt = fmt[0]
    ln = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", txt)
    off = re.search(r"add #(\d+),r1\n(?:mov r\d+,r4\n)?mov\.w @r1,r8", txt)
    if not (ln and off):
        print("lnoff", a)
        return NO(a)
    mr = re.match(r"mov r(\d+),r4$", raw[calls[2][1] + 1])
    if not mr:
        return NO(a)
    msgreg = "r" + mr.group(1)
    pool = {}
    lastc = None
    cmps = []
    arms = []
    cur = None
    getters = []
    gi = 0
    k = 0
    regs = {}
    clear_at = jsr_at = -9
    r5base = 0
    jsr_get = False
    start = calls[3][1] + 1
    endl = [ln for c, ln in calls if c == "086fcfd8"][-1]
    for i in range(start, endl):
        l = raw[i]
        if i == clear_at:
            regs = {k: v for k, v in regs.items() if int(k[1:]) > 7}
            regs["r14"] = ("a", 0)
            regs[msgreg] = ("a", 4)
        slot = i - 1 == jsr_at and jsr_get
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            pool[m.group(1)] = m.group(2).zfill(8)
            continue
        m = re.match(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", l)
        if m:
            lastc = int(m.group(1), 16)
            regs["r1"] = ("c", lastc)
            continue
        m = re.match(r"mov #(-?\d+),r1$", l)
        if m:
            lastc = int(m.group(1))
            continue
        m = re.match(r"add #(-?\d+),r1$", l)
        if m and (raw[i + 1] == "cmp/eq r1,r8" or (i >= 2 and raw[i - 1].startswith(("bt.s", "bf.s")) and raw[i - 2] == "cmp/eq r1,r8")):
            lastc += int(m.group(1))
            continue
        if l == "cmp/eq r1,r8":
            body = raw[i + 1].startswith("bf")
            if body and raw[i + 2].startswith("add #") and raw[i + 3].startswith("bra"):
                body = False
            if body and raw[i + 2].startswith("bra"):
                body = False
            cur = dict(c=lastc, body=body, ops=[])
            arms.append(cur)
            regs = {msgreg: ("a", 4), "r14": ("a", 0)}
            continue
        if cur is None or cur.get("special"):
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            c = pool[m.group(1)]
            jsr_at = i
            jsr_get = False
            if c == dtor or c == "0807970c":
                continue
            clear_at = i + 2
            if c == "086fb6d4":
                continue
            kk = None
            best = 99
            for j in range(max(0, i - 6), min(len(raw), i + 2)):
                mm = re.match(r"add #(\d+),r(5|8)$", raw[j])
                if mm and abs(j - i) < best:
                    best = abs(j - i)
                    kk = int(mm.group(1))
                mm = re.match(r"add r1,r5$", raw[j])
                if mm and abs(j - i) < best:
                    for q in range(j - 1, max(0, j - 7), -1):
                        if re.match(r"mov\.w 0x[0-9a-f]+,r1 ! ", raw[q]):
                            best = abs(j - i)
                            kk = int(re.search(r"! ([0-9a-f]+)", raw[q]).group(1), 16)
                            break
            if kk is None:
                for q in range(i, max(0, i - 8), -1):
                    if raw[q] == "add r14,r8":
                        for q2 in range(q - 1, max(0, q - 4), -1):
                            mq = re.match(r"mov\.w 0x[0-9a-f]+,r8 ! ([0-9a-f]+)$", raw[q2])
                            if mq:
                                kk = int(mq.group(1), 16)
                                break
                        break
            if kk is None and os.environ.get("FORCE"):
                cur["special"] = True
                if os.environ.get("DBG"):
                    print("special", cur["c"], raw[max(0, i - 8):i + 3])
                cur["ops"] = []
                continue
            if kk is None:
                if os.environ.get("DBG"):
                    print(raw[max(0, i - 8):i + 3])
                return NO(a)
            kk += r5base
            cur["ops"].append(("g", c, kk))
            jsr_get = True
            continue
        m = re.match(r"mov r(\d+),r(5|8)$", l)
        if m and m.group(1) in ("14", msgreg[1:]):
            r5base = 4 if m.group(1) != "14" else 0
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m and regs.get("r" + m.group(1), ("",))[0] == "a":
            regs["r" + m.group(2)] = regs["r" + m.group(1)]
            continue
        m = re.match(r"add #(-?\d+),r(\d+)$", l)
        if m and ("r" + m.group(2)) in regs and regs["r" + m.group(2)][0] == "a":
            regs["r" + m.group(2)] = ("a", regs["r" + m.group(2)][1] + int(m.group(1)))
            continue
        m = re.match(r"mov\.w 0x[0-9a-f]+,r0 ! ([0-9a-f]+)$", l)
        if m:
            regs["r0"] = ("a", int(m.group(1), 16))
            continue
        m = re.match(r"mov\.([lwb]) @\(r0,r14\),r(\d+)$", l)
        if m and regs.get("r0", ("",))[0] == "a":
            regs["r" + m.group(2)] = ("v", regs["r0"][1], m.group(1))
            continue
        m = re.match(r"mov\.([lwb]) @r(\d+),r(\d+)$", l)
        if m and regs.get("r" + m.group(2), ("",))[0] == "a":
            regs["r" + m.group(3)] = ("v", regs["r" + m.group(2)][1], m.group(1))
            continue
        m = re.match(r"mov\.([lwb]) r(\d+),@\((\d+),r(\d+)\)$", l)
        if m:
            base = regs.get("r" + m.group(4))
            if base and base[0] == "a" and regs.get("r" + m.group(2), ("",))[0] == "v":
                cur["ops"].insert(len(cur["ops"]) - (1 if slot else 0), ("s", base[1] + int(m.group(3)), m.group(1), regs["r" + m.group(2)][1], regs["r" + m.group(2)][2]))
            continue
        m = re.match(r"mov\.([lwb]) r(\d+),@\(r0,r(\d+)\)$", l)
        if m:
            base = regs.get("r" + m.group(3))
            if base and base[0] == "a" and regs.get("r0", ("",))[0] == "a" and regs.get("r" + m.group(2), ("",))[0] == "v":
                cur["ops"].append(("s", base[1] + regs["r0"][1], m.group(1), regs["r" + m.group(2)][1], regs["r" + m.group(2)][2]))
            continue
        m = re.match(r"mov\.([lwb]) r(\d+),@r(\d+)$", l)
        if m:
            base = regs.get("r" + m.group(3))
            if base and base[0] == "a" and regs.get("r" + m.group(2), ("",))[0] == "v":
                cur["ops"].append(("s", base[1], m.group(1), regs["r" + m.group(2)][1], regs["r" + m.group(2)][2]))
            continue
    return dict(a=a, trace=trace, file=file, line=int(ln.group(1), 16), fmt=fmt, send=send, ctor=ctor, dtor=dtor, arms=arms, frame=sum(map(int, frs)), voff=int(off.group(1)), getters=sorted({o[1] for ar in arms for o in ar["ops"] if o[0] == "g"}))


TY = {"l": "int", "w": "short", "b": "char"}


def build(its):
    s = HEAD
    cs = " ".join("_ZN%dM%sC1Ev=0x%s _ZN%dM%sD1Ev=0x%s" % (len(a) + 1, a, r["ctor"], len(a) + 1, a, r["dtor"]) for a, r in its)
    s = s.replace("0x0807970c */", "0x0807970c " + cs + " */")
    for a, r in its:
        s += 'extern char lock%s __asm__("d_09cf5e04");\nextern const CHBTraceInfo trace%s __asm__("d_%s");\n' % (a, a, r["trace"])
        s += 'extern const char file%s[] __asm__("s_%s");\nextern const char msg%s[] __asm__("s_%s");\n\n' % (a, r["file"], a, r["fmt"])
        flds = {0: "short", 2: "short"}
        srcs = {}
        for ar in r["arms"]:
            for o in ar["ops"]:
                if o[0] == "s":
                    srcs[o[3]] = TY[o[4]]
        for ar in r["arms"]:
            for o in ar["ops"]:
                if o[0] == "g" and o[2] in srcs:
                    srcs[o[2]] = gty(o[1])
        for ar in r["arms"]:
            for o in ar["ops"]:
                if o[0] == "g":
                    if o[2] not in srcs:
                        flds[o[2] - 4] = gty(o[1])
                else:
                    flds[o[1] - 4] = TY[o[2]]
        lo = min(srcs) if srcs else 10 ** 6
        for ar in r["arms"]:
            for o in ar["ops"]:
                if o[0] == "g" and o[2] >= lo and o[2] not in srcs:
                    srcs[o[2]] = gty(o[1])
                    flds.pop(o[2] - 4, None)
        r["srcs"] = srcs
        msize = (min(srcs) - 4) if srcs else r["frame"] - 4
        sz = {"short": 2, "int": 4, "char": 1, "long long": 8}
        ms = "struct M%s {\n" % a
        pos = 0
        for o in sorted(flds):
            if o < pos:
                return None
            if o > pos:
                ms += "    char m_pad%d[%d];\n" % (pos, o - pos)
            ms += "    %s m_%d;\n" % (flds[o], o)
            pos = o + sz[flds[o]]
        if msize > pos:
            ms += "    char m_pad%d[%d];\n" % (pos, msize - pos)
        ms += "    M%s();\n    ~M%s();\n" % (a, a)
        ms += '    void send() __asm__("FUN_%s");\n};\n\n' % r["send"]
        s += ms
        names = {}
        for g in r["getters"]:
            names[g] = "get%d" % len(names)
        s += "struct P%s {\n    char m_pad[%d];\n    short m_%d;\n" % (a, r["voff"], r["voff"])
        for c, n in names.items():
            s += '    void %s(%s *x) __asm__("FUN_%s");\n' % (n, gty(c), c)
        s += "};\n\n"
        s += "struct S%s {\n    short op0() __asm__(\"FUN_086fcf76\");\n    int name() __asm__(\"FUN_086fcfd8\");\n    int f(P%s *p) __asm__(\"FUN_%s\");\n};\n\n" % (a, a, a)
        s += "int S%s::f(P%s *p)\n{\n    CHBTrace trace(&trace%s);\n    if (!p)\n        hbAssertFailed(%d, file%s);\n" % (a, a, a, r["line"], a)
        s += "    short v = p->m_%d;\n    M%s m;\n" % (r["voff"], a)
        pos = msize + 4
        for K in sorted(r["srcs"], reverse=bool(os.environ.get("REV"))):
            s += "    %s x%d;\n" % (r["srcs"][K], K)
        s += "    m.m_0 = op0();\n    m.m_2 = v;\n"
        for ar in r["arms"]:
            if ar.get("special"):
                s += "    if (v == %d) {\n        SPECIAL\n        goto ok;\n    }\n" % ar["c"]
                continue
            if not ar["ops"]:
                s += "    if (v == %d)\n        goto ok;\n" % ar["c"]
                continue
            s += "    if (v == %d) {\n" % ar["c"]
            for o in ar["ops"]:
                if o[0] == "g":
                    s += "        p->%s(&%s);\n        if (lockStatus(&lock%s) != -1)\n            return 0;\n" % (names[o[1]], "x%d" % o[2] if o[2] in r["srcs"] else "m.m_%d" % (o[2] - 4), a)
                else:
                    s += "        m.m_%d = x%d;\n" % (o[1] - 4, o[3])
            s += "        goto ok;\n    }\n"
        s += "    trace.error(msg%s, name(), v);\n    return 0;\nok:\n    m.send();\n    return 1;\n}\n\n" % a
    return s


if __name__ == "__main__":
    out = sys.argv[1]
    addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
    items = []
    for a in addrs:
        try:
            r = parse(a)
        except OSError:
            continue
        if r:
            items.append((a, r))
    print("parsed", [x[0] for x in items])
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
    open(out, "w").write(build(items if os.environ.get("KEEP_ALL") else good))
    print("matched", len(good), "of", len(items), "bad", sorted(bad))
