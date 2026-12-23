"""Generate the SA notifiers `trace; assert(p); id = p->m_0; info(fmt, name(), id, flag ? A : B); msg[2] = 0x9000 + (flag == 0); msg[4] = p; msg[0] = op0(); send(msg);` (message is a frame buffer, optionally constructed and destroyed by out-of-line functions): gensamsg.py <out.cc> <address file or comma list>; tries a few statement orders and keeps functions that match."""
import re, sys, os, io, contextlib, subprocess
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c{syms} */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

"""


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    if "FUN_086fcf76" not in t or "FUN_08079ddc" not in t or "9000" not in t:
        return None
    pool = re.findall(r"\t\.ualong (\S+)\t", t)
    pool = [p for p in pool if p != "0x00099000"]
    if not pool or pool[0] != "FUN_08079758" or "FUN_0807970c" != pool[-1]:
        return None
    pool = pool[1:-1]
    if len(pool) < 10 or pool[1] != "FUN_08084cfc" or pool[3] != "FUN_086fcfd8" or pool[6] != "FUN_08079ddc":
        return None
    r = dict(trace=pool[0], file=pool[2], sa=pool[4], sb=pool[5], msg=pool[7])
    rest = pool[8:]
    if len(rest) == 4 and rest[1] == "FUN_086fcf76":
        r.update(ctor=rest[0], send=rest[2], dtor=rest[3])
    elif len(rest) == 2 and rest[0] == "FUN_086fcf76":
        r.update(send=rest[1])
    else:
        return None
    ln = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", t)
    if not ln:
        return None
    r["line"] = int(ln.group(1), 16)
    fr = re.search(r"add #-(\d+),r15", t)
    if fr and "mov r15,r14" in t.split("jsr @r1")[0]:
        r["frame"] = int(fr.group(1))
    else:
        fw = re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)\n\tmov\.l 0x[0-9a-f]+,r5", t.replace("\t.short 0x", "\t.short 0x"))
        m = re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)", t)
        if not m or "sub r1,r15" not in t:
            return None
        r["frame"] = int(m.group(1), 16)
    r["a"] = a
    return r


def sym(x, kind):
    if re.match(r"[ds]_[0-9a-f]{8}$", x):
        return x
    if x.startswith("FUN_"):
        return x
    return "%s_%s" % (kind, x[2:] if x.startswith("0x") else x)


def src(r, variant):
    a = r["a"]
    msize = r["frame"] - 4
    ctor = "ctor" in r
    s = ""
    s += 'extern const CHBTraceInfo trace%s __asm__("%s");\n' % (a, sym(r["trace"], "d"))
    s += 'extern const char file%s[] __asm__("%s");\n' % (a, sym(r["file"], "s"))
    s += 'extern const char strA%s[] __asm__("%s");\n' % (a, sym(r["sa"], "s"))
    s += 'extern const char strB%s[] __asm__("%s");\n' % (a, sym(r["sb"], "s"))
    s += 'extern const char msg%s[] __asm__("%s");\n\n' % (a, sym(r["msg"], "s"))
    s += "struct P%s {\n    int m_0;\n};\n\n" % a
    if ctor:
        s += "struct Msg%s {\n    char b[%d];\n    Msg%s();\n    ~Msg%s();\n    void send() __asm__(\"%s\");\n};\n\n" % (a, msize, a, a, r["send"])
    elif variant == "struct":
        s += "struct Msg%s {\n    short m_0;\n    short m_2;\n    int m_4;\n    void send() __asm__(\"%s\");\n};\n\n" % (a, r["send"])
    else:
        s += 'void send%s(void *m) __asm__("%s");\n\n' % (a, r["send"])
    s += "struct S%s {\n    short op0() __asm__(\"FUN_086fcf76\");\n    int name() __asm__(\"FUN_086fcfd8\");\n    void f(P%s *p, int b) __asm__(\"FUN_%s\");\n};\n\n" % (a, a, a)
    s += "void S%s::f(P%s *p, int b)\n{\n    CHBTrace trace(&trace%s);\n    if (!p)\n        hbAssertFailed(%d, file%s);\n" % (a, a, a, r["line"], a)
    s += "    int id = p->m_0;\n    trace.info(msg%s, name(), id, b ? strA%s : strB%s);\n" % (a, a, a)
    if variant == "struct":
        s += "    Msg%s m;\n    int k = b == 0;\n    m.m_2 = 0x9000 + k;\n    m.m_4 = (int)p;\n    m.m_0 = op0();\n    m.send();\n}\n" % a
        return s
    kind, order = variant
    if ctor:
        s += "    Msg%s m;\n" % a
        base = "m.b"
        end = "    Msg%s *pm = &m;\n    *(short *)pm->b = op0();\n    pm->send();\n}\n" % a
    else:
        s += "    char m[%d];\n" % msize
        base = "m"
        end = "    char *pm = m;\n    *(short *)pm = op0();\n    send%s(pm);\n}\n" % a
    K = "    int k = b == 0;\n"
    if kind in ("pd", "ps"):
        K = '    register int k __asm__("r1") = b == 0;\n'
    if kind in ("s", "ps"):
        B = "    short s = 0x9000 + k;\n"
        D = "    *(short *)(%s + 2) = s;\n" % base
    else:
        B = ""
        D = "    *(short *)(%s + 2) = 0x9000 + k;\n" % base
    C = "    *(int *)(%s + 4) = (int)p;\n" % base
    seq = [K] + ([B] if B else []) + [D]
    seq.insert(order, C)
    return s + "".join(seq) + end


def syms(rs):
    return "".join(" _ZN4Msg%sC1Ev=0x%s _ZN4Msg%sD1Ev=0x%s" % (r["a"], r["ctor"][4:], r["a"], r["dtor"][4:]) for r in rs if "ctor" in r)


def check(text, r):
    open(out + ".tmp.cc", "w").write(HEAD.format(syms=syms([r])) + text)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ok = clscheck.check(out + ".tmp.cc", None, True)
    return ok


items = []
for a in addrs:
    try:
        r = parse(a)
    except (OSError, IndexError):
        continue
    if not r:
        continue
    variants = []
    if "ctor" not in r and r["frame"] == 12:
        variants.append("struct")
    for kind in ("d", "s", "pd", "ps"):
        for order in range(0, 4 if kind in ("s", "ps") else 3):
            variants.append((kind, order))
    done = None
    for v in variants:
        t = src(r, v)
        if check(t, r):
            done = t
            break
    print(a, "MATCH" if done else "no", flush=True)
    if done:
        items.append((a, r, done))

if os.path.exists(out + ".tmp.cc"):
    os.remove(out + ".tmp.cc")
open(out, "w").write(HEAD.format(syms=syms([x[1] for x in items])) + "".join(x[2] + "\n" for x in items))
print("matched", len(items), "of", len(addrs))
