"""Generate the browser FSM triggers with a chain of isInState arms, each tracing and calling a slot of the object at this + 32 (state at this + 0xa4, in-action flag at this + 0xa8): GEN_ONLY=<addr list file> genfsmtrigger4.py <out.cc>; keeps functions that match."""
import contextlib
import glob
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n")
R = r"mov\.l 0x[0-9a-f]+,r%s ! ([0-9a-f]+)"


def sym(a):
    a = a.zfill(8)
    return ("s_" if a[:4] in ("096f", "0965", "0966") else "d_") + a


def parse_ins(addr):
    t = open(d + "FUN_%s.S" % addr).read()
    return [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]


def feature(addr):
    ins = parse_ins(addr)
    if "sts.l pr,@-r15" not in ins[:12] or len(ins) < 100 or len(ins) > 180:
        return None
    x = "\n".join(ins)
    m = re.search(r"mov\.l @\(40,r(\d+)\),r0\ncmp/eq #(\d+),r0\nbf [^\n]*\n" + (R % "1") + r"\nmov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)\n" + (R % "5")
                  + r"\njsr @r1\nnop", x)
    if not m:
        return None
    sreg, undef, line1, fileS = m.group(1), int(m.group(2)), int(m.group(4), 16), m.group(5)
    m = re.search(R % "5" + "\n" + R % "6" + r"\njsr @r(?:9|10|11|12)\nmov r14,r4\n", x)
    if not m:
        return None
    fmt, nameA = m.group(1), m.group(2)
    trace = re.search(R % "5", x).group(1)
    m = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)\n" + (R % "5") + r"\njsr @r1\nmov r0,r6", x)
    if not m:
        return None
    line2 = int(m.group(1), 16)
    m = re.search(R % "7" + "\n" + R % "5" + "\n" + R % "6" + r"\njsr @r1\nmov r8,r4", x)
    if not m:
        return None
    nameB, ifmt, cls = m.group(1), m.group(2), m.group(3)
    m = re.search(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)\nmov r8,r4\nmov\.l r1,@\(44,r%s\)\n" % sreg, x)
    if not m:
        return None
    isreg, isin = m.group(1), m.group(2)
    m0 = re.search(r"mov r8,r4\nmov\.l r1,@\(44,r%s\)\nmov #(\d+),r5\njsr @r%s\nmov #1,r(\d+)" % (sreg, isreg), x)
    if not m0:
        return None
    first = int(m0.group(1))
    if not m0:
        return None
    preg = m0.group(2)
    body = x[m0.end():]
    tail = re.search(r"mov #0,r%s\n" % preg + R % "0" + r"\nmov r14,r4\njsr @r0\nmov #8,r5", body)
    if not tail:
        return None
    arms_txt = "mov #%d,r5\n" % first + "\n".join(["x"]) + body[:tail.start()]
    states = [first] + [int(v) for v in re.findall(r"jsr @r%s\nmov #(\d+),r5" % isreg, body)]
    parts = re.split(r"jsr @r%s\nmov #\d+,r5\ntst r0,r0\nbt [^\n]*\n" % isreg, body[:tail.start()])
    first_part = re.split(r"tst r0,r0\nbt\.s [^\n]*\nmov r8,r4\n", parts[0], maxsplit=1)
    arms = []
    texts = [first_part[1]] + parts[1:]
    if len(texts) != len(states):
        return None
    for st, tx in zip(states, texts):
        m = re.search(R % "1" + r"\n(?:" + R % "6" + r"\n)?mov r14,r4\nmov\.l r1,@r15\n" + R % "5" + r"\njsr @r11\nmov r6,r7", tx) or \
            re.search(R % "1" + r"\n" + R % "6" + r"\nmov r14,r4\nmov\.l r1,@r15\n" + R % "5" + r"\njsr @r(?:9|10|11|12)\nmov r6,r7", tx)
        if not m:
            m = re.search(r"mov\.l 0x[0-9a-f]+,r1 ! ([0-9a-f]+)\nadd #-4,r15\nmov\.l 0x[0-9a-f]+,r6 ! ([0-9a-f]+)\nmov r14,r4\nmov\.l r1,@r15\n"
                          r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)\njsr @r\d+\nmov r6,r7", tx)
            if not m:
                m = re.search(r"mov\.l 0x[0-9a-f]+,r1 ! ([0-9a-f]+)\nmov\.l 0x[0-9a-f]+,r6 ! ([0-9a-f]+)\nmov r14,r4\nmov\.l r1,@r15\n"
                              r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)\njsr @r\d+\nmov r6,r7", tx)
            if not m:
                return None
        stack, nm, fm = m.group(1), m.group(2), m.group(3)
        m = re.search(r"mov\.l @\(32,r8\),r4\n(?:add #4,r15\n)?mov\.l @r4,r1\n(?:add #(\d+),r1\n)?mov\.l @\((\d+),r1\),r1\njsr @r1\n(add #4,r15|mov r\d+,r5)?", tx)
        if not m:
            return None
        base = int(m.group(1) or 0)
        slot = int(m.group(2))
        arg = m.group(3) and m.group(3).startswith("mov")
        arms.append(dict(state=st, stack=stack, nm=nm, fm=fm, base=base, slot=slot, arg=bool(arg)))
    names = re.search(R % "1" + r"\nshll2 r0\n" + R % "5", x)
    if not names:
        return None
    param = bool(re.search(r"^mov r5,r1[0-9]$", x, re.M))
    return dict(trace=trace, fmt=fmt, nameA=nameA, nameB=nameB, line1=line1, line2=line2, file=fileS, ifmt=ifmt, cls=cls,
                undef=undef, isin=isin, arms=arms, names=names.group(1), notp=names.group(2), param=param)


feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    addr = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and addr not in GEN_ONLY:
        continue
    try:
        ft = feature(addr)
    except (AttributeError, IndexError):
        ft = None
    if ft:
        feat[addr] = ft
print("shape candidates", len(feat))


def emit(a, ft):
    L = ""
    for k in ("fmt", "nameA", "nameB", "file", "ifmt", "cls", "notp"):
        L += 'extern const char %s%s[] __asm__("%s");\n' % (k, a, sym(ft[k]))
    for i, arm in enumerate(ft["arms"]):
        for k in ("fm", "nm", "stack"):
            L += 'extern const char %s%d%s[] __asm__("%s");\n' % (k, i, a, sym(arm[k]))
    L += "\nvoid FSMBase::trigger%s(%s)\n{\n" % (a, "int a" if ft["param"] else "")
    L += "    CHBTrace trace(&traceTrigger);\n    trace.info(fmt%s, nameA%s);\n" % (a, a)
    L += "    if (m_sub.m_state == %d) {\n        hbAssertFailed(%d, file%s);\n" % (ft["undef"], ft["line1"], a)
    L += "    } else if (m_sub.m_inAction) {\n        CHBFormatString msg(ifmt%s, cls%s, nameB%s);\n" % (a, a, a)
    L += "        hbErrorMsg(%d, file%s, msg.c_str());\n    } else {\n" % (ft["line2"], a)
    L += "        bool done = false;\n        do {\n            m_sub.m_inAction = 1;\n            bool processed = true;\n"
    for i, arm in enumerate(ft["arms"]):
        L += "            %sif (isInState(%d)) {\n" % ("" if i == 0 else "} else ", arm["state"])
        L += "                trace.info(fm%d%s, nm%d%s, nm%d%s, stack%d%s);\n" % (i, a, i, a, i, a, i, a)
        slot = "*(char **)m_32 + %d + %d" % (arm["base"], arm["slot"]) if arm["base"] else "*(char **)m_32 + %d" % arm["slot"]
        if arm["arg"]:
            L += "                (*(VFnA *)(%s))(m_32, a);\n" % slot
        else:
            L += "                (*(VFn *)(%s))(m_32);\n" % slot
    L += "            } else {\n                processed = false;\n            }\n"
    L += "            if (trace.isEnabled(8) && !processed)\n                trace.info(notp%s, stateNames[m_sub.m_state]);\n" % a
    L += "            m_sub.m_inAction = 0;\n            done = true;\n        } while (!done);\n    }\n}\n\n"
    return L


def build(items, path):
    ft0 = feat[items[0]]
    body = HEAD + "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */\n"
    body += '#include "CHBTrace.h"\n#include "CHBString.h"\n\n'
    body += 'void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");\nvoid hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");\n'
    body += 'extern const CHBTraceInfo traceTrigger __asm__("d_%s");\n' % ft0["trace"].zfill(8)
    body += 'extern const char *const stateNames[] __asm__("d_%s");\n\n' % ft0["names"].zfill(8)
    body += "struct FSMSub {\n    char m_0[40];\n    int m_state;\n    int m_inAction;\n};\n\ntypedef void (*VFn)(char *);\ntypedef void (*VFnA)(char *, int);\n\n"
    body += "class FSMBase {\npublic:\n"
    for a in items:
        body += '    void trigger%s(%s) __asm__("FUN_%s");\n' % (a, "int a" if feat[a]["param"] else "", a)
    body += '    int isInState(int s) __asm__("FUN_%s");\n' % ft0["isin"].zfill(8)
    body += "\nprivate:\n    char m_0[32];\n    char *m_32;\n    char m_36[124 - 36];\n    FSMSub m_sub;\n};\n\n"
    body += "".join(emit(a, feat[a]) for a in items)
    open(path, "w").write(body)


items = sorted(feat)
if items:
    build(items, "out/fs4_try.cc")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/fs4_try.cc", None, True)
    out = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
    if "rror" in out and not bad:
        print(out[:2500])
        sys.exit(1)
    good = [a for a in items if a not in bad]
    print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
    if good:
        build(good, sys.argv[1])
