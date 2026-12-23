"""Generate the traced SA attribute requests that build a message on the stack: `trace; if (!p) assert; int value =
p->m_0; info(fmt, name(), value, flag ? on : off); M m; m.m_p = p; m.m_code = flag ? 0x9000 : 0x9001; m.m_id = id();
m.send();`; with a message constructor and destructor the trace and the message are one frame struct `l` with
explicit `init`/`fini` calls, `M &m = l.m;` for the calls and `m.m_id`, and `l.m.m_p`/`l.m.m_code` stores. The unit is
built with -fno-gcse: gensarequest.py <out.cc> <address file or comma list>; keeps functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c@SYMS@ */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct SARequestParam {
    int m_0;
};

struct SARequestTrace {
    void init(const CHBTraceInfo *info) __asm__("FUN_08079758");
    void fini() __asm__("FUN_0807970c");
    void info(const char *fmt, ...) __asm__("FUN_08079ddc");
    int m_0;
};

"""
FIXED = {0: 0x8079758, 2: 0x8084cfc, 4: 0x86fcfd8, 7: 0x8079ddc}


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) not in (71, 77, 79):
        return None
    pool = [int(re.sub(r"^(0x|FUN_|s_|d_)", "", x), 16) for x in re.findall(r"^\t\.u?a?long\s+(\S+)", t, re.M)]
    if not pool:
        return None
    wide = pool[0] >> 28 == 9
    if wide:
        code, pool = pool[0] >> 16, [pool[2], pool[1]] + pool[3:]
    elif pool[0] >> 16 == 9:
        code, pool = pool[0] & 0xffff, pool[1:]
    else:
        return None
    n = len(pool)
    if n not in (12, 14) or any(pool[i] != v for i, v in FIXED.items()) or pool[-1] != 0x807970c:
        return None
    line = next((int(m.group(1), 16) for m in re.finditer(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", t)), None)
    frame = 0
    for l in ins:
        m = re.match(r"add #-(\d+),r15$", l)
        if m:
            frame += int(m.group(1))
        if l == "sub r1,r15":
            frame += int(re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)", t).group(1), 16)
        if l == "mov r15,r14":
            break
    if line is None or frame < 12:
        return None
    r = dict(line=line, code=code, size=frame - 4, info=pool[1], file=pool[3], on=pool[5], off=pool[6], fmt=pool[8])
    if n == 12:
        if pool[9] != 0x86fcf76:
            return None
        r.update(send=pool[10])
    else:
        if pool[10] != 0x86fcf76:
            return None
        r.update(ctor=pool[9], send=pool[11], dtor=pool[12])
    return r


def emit(a, r):
    s = 'extern const CHBTraceInfo t%s __asm__("d_%08x");\nextern const char file%s[] __asm__("d_%08x");\n' % (a, r["info"], a, r["file"])
    s += 'extern const char msg%s[] __asm__("d_%08x");\nextern const char on%s[] __asm__("d_%08x");\nextern const char off%s[] __asm__("d_%08x");\n\n' % (a, r["fmt"], a, r["on"], a, r["off"])
    s += "struct M%s {\n" % a
    if "ctor" in r:
        s += '    void init() __asm__("FUN_%08x");\n    void fini() __asm__("FUN_%08x");\n' % (r["ctor"], r["dtor"])
    s += '    void send() __asm__("FUN_%08x");\n    short m_id;\n    short m_code;\n    const SARequestParam *m_p;\n    char m_8[%d];\n};\n' % (r["send"], r["size"] - 8)
    if "ctor" in r:
        s += "struct L%s {\n    SARequestTrace trace;\n    M%s m;\n};\n" % (a, a)
    s += 'struct C%s {\n    const char *name() __asm__("FUN_086fcfd8");\n    short id() __asm__("FUN_086fcf76");\n    void f(const SARequestParam *p, int flag) __asm__("FUN_%s");\n};\n\n' % (a, a)
    s += "void C%s::f(const SARequestParam *p, int flag)\n{\n" % a
    if "ctor" in r:
        s += "    L%s l;\n    l.trace.init(&t%s);\n    if (!p)\n        hbAssertFailed(%d, file%s);\n" % (a, a, r["line"], a)
        s += "    int value = p->m_0;\n    l.trace.info(msg%s, name(), value, flag ? on%s : off%s);\n" % (a, a, a)
        s += "    M%s &m = l.m;\n    m.init();\n    l.m.m_p = p;\n    l.m.m_code = flag ? 0x%x : 0x%x;\n" % (a, r["code"], r["code"] + 1)
        s += "    m.m_id = id();\n    m.send();\n    m.fini();\n    l.trace.fini();\n}\n\n"
        return s, ""
    s += "    CHBTrace trace(&t%s);\n    if (!p)\n        hbAssertFailed(%d, file%s);\n" % (a, r["line"], a)
    s += "    int value = p->m_0;\n    trace.info(msg%s, name(), value, flag ? on%s : off%s);\n    M%s m;\n    m.m_p = p;\n" % (a, a, a, a)
    s += "    m.m_code = flag ? 0x%x : 0x%x;\n    m.m_id = id();\n    m.send();\n}\n\n" % (r["code"], r["code"] + 1)
    return s, ""


def badset(its):
    parts = [emit(a, r) for a, r in its]
    open(out, "w").write(HEAD.replace("@SYMS@", "".join(p[1] for p in parts)) + "".join(p[0] for p in parts))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    res = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
    if "rror" in res and not bad:
        print(res[:1500])
        sys.exit(1)
    return bad


items = []
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if r:
        items.append((a, r))
bad = badset(items) if items else set()
good = [x for x in items if x[0] not in bad]
badset(good)
print("matched", len(good), "of", len(items), "parsed,", len(addrs), "addresses; differs", sorted(bad)[:40])
