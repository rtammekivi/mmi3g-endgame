#!/usr/bin/env python3
"""Write the HB framework's generated *ClientBase classes (MOST service broker clients) as C++ under
src/MMI3GApplication/hb/ from a classdb.py listing, keeping each only if tools/clscheck.py matches every function."""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from classdb import ROOT, bodies, cstr, fw, off, poolrefs
from clscheck import check

STUB = 0x08089a64
EMPTY = 0x08089c8c
OUT = os.path.join(ROOT, "src/MMI3GApplication/hb")


def classes(path):
    res = []
    cur = None
    for line in open(path):
        p = line.split()
        if p[0] == "vtable":
            cur = {"point": int(p[1], 16), "name": p[2], "start": int(p[3], 16), "ctor": [], "slots": []}
            res.append(cur)
        elif p[0] == "ctor":
            cur["ctor"] = [int(x, 16) for x in p[1:]]
        elif p[0] == "slots":
            cur["slots"].append((int(p[1]), [int(x, 16) for x in p[3:]]))
    return res


def imm_r4(funcs, f):
    for lo, hi in funcs[f][1]:
        for pc in range(lo, hi - 1, 2):
            op = struct.unpack_from("<H", fw, off(pc))[0]
            if op >> 8 == 0xE4:
                return op & 0xFF
    return None


def pool(funcs, f):
    words = {}
    for lo, hi in funcs[f][1]:
        for pc in range(lo, hi - 1, 2):
            op = struct.unpack_from("<H", fw, off(pc))[0]
            if op >> 12 == 0xD:
                a = (pc & ~3) + 4 + (op & 0xFF) * 4
                words[a] = struct.unpack_from("<I", fw, off(a))[0]
    return [words[a] for a in sorted(words)]


def same_bytes(a, b, n):
    return fw[off(a):off(a) + n] == fw[off(b):off(b) + n]


def generate(c, funcs, starts):
    name = c["name"]
    if len(c["ctor"]) != 4 or len(c["slots"]) != 2 or c["slots"][1][0] != 16:
        return None
    c2, d2, d1, d0 = c["ctor"]
    prim = c["slots"][0][1]
    thunks = c["slots"][1][1]
    if prim[:2] != [d1, d0] or len(thunks) != 4 or len(prim) < 6:
        return None
    disp, stubs, n1, n2 = prim[2], prim[3:-2], prim[-2], prim[-1]
    nxt = starts[starts.index(d0) + 1]
    req = nxt if nxt not in prim else None
    src = [s for s in (cstr(a) for a in poolrefs(funcs[c2][1])) if s and s.endswith(".cpp")]
    srcaddr = [a for a in poolrefs(funcs[c2][1]) if (cstr(a) or "").endswith(".cpp")]
    lines = [imm_r4(funcs, f) for f in (c2, d2)] + [imm_r4(funcs, req) if req else 0]
    if not srcaddr or None in lines:
        return None
    cp, dp = pool(funcs, c2), pool(funcs, d2)
    rp = pool(funcs, req) if req else [0, 0, 0, 0]
    if len(cp) != 7 or len(dp) != 8 or len(rp) != 4 or cp[1] != 0x08071044 or dp[6] != 0x0807105c:
        return None
    actor, attach, detach, remove, adtor = cp[0], cp[3], dp[4], dp[5], dp[7]
    breq, bcancel = rp[2], rp[3]
    base = "CHBClient_%08x" % actor
    broker = name + "Broker"
    n = "%d%s" % (len(name), name)
    syms = [("_ZN%sC2EPv" % n, c2), ("_ZN%sD2Ev" % n, d2), ("_ZN%sD1Ev" % n, d1), ("_ZN%sD0Ev" % n, d0),
            ("_ZThn16_N%sD1Ev" % n, thunks[0]), ("_ZThn16_N%sD0Ev" % n, thunks[1]),
            ("_ZThn16_N%s7notify1Ev" % n, thunks[2]), ("_ZThn16_N%s7notify2Ev" % n, thunks[3]),
            ("_ZTV%s" % n, c["start"]), ("_ZN%d%sC2Ev" % (len(base), base), actor),
            ("_ZN%d%sD2Ev" % (len(base), base), adtor), ("_ZN20CHBListener_093d4d2cC2Ev", 0x08071044),
            ("_ZN20CHBListener_093d4d2cD2Ev", 0x0807105c), ("_ZdlPv", 0x0807e414)]
    h = ["#pragma interface", "", '#include "CHBClientBase.h"', "",
         "class %s;" % base, "",
         "class %s {" % broker, "public:",
         '    static %s *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_%08x");' % (broker, attach),
         '    void detach(%s *client) __asm__("FUN_%08x");' % (base, detach),
         '    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_%08x");' % remove]
    if req:
        h += ['    void request(int id, %s *client) __asm__("FUN_%08x");' % (base, breq),
              '    void cancel(int id, %s *client) __asm__("FUN_%08x");' % (base, bcancel)]
    h += ["};", "",
         "class %s {" % base, "public:", "    %s();" % base, "    virtual ~%s();" % base,
         "    virtual void onMessage(CHBMessage *msg) = 0;", "", "private:", "    int m_4;", "    int m_8;",
         "    int m_12;", "};", "",
         "class %s : public %s, public CHBListener_093d4d2c {" % (name, base), "public:",
         "    %s(void *context);" % name, "    virtual ~%s();" % name,
         '    virtual void onMessage(CHBMessage *msg) __asm__("FUN_%08x");' % disp]
    body = []
    for i, s in enumerate(stubs):
        h.append('    virtual int vf%d() __asm__("FUN_%08x");' % (i + 3, s))
        if same_bytes(s, STUB, 16):
            body.append("int %s::vf%d() { return hbNotSupported(); }" % (name, i + 3))
    for k, f in (("notify1", n1), ("notify2", n2)):
        h.append('    virtual void %s() __asm__("FUN_%08x");' % (k, f))
        if same_bytes(f, EMPTY, 14):
            body.append("void %s::%s() {}" % (name, k))
    if req:
        h += ["", '    void request(int id, bool start) __asm__("FUN_%08x");' % req]
    h += ["", "private:", "    %s *m_broker;" % broker, "    int m_24;", "};", ""]
    cc = ["/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */",
          "/* asmtree-syms: %s */" % " ".join("%s=0x%08x" % kv for kv in syms),
          '#include "%s.h"' % name, "",
          'extern const char sourceFile[] __asm__("s_%08x");' % srcaddr[0], "",
          "%s::%s(void *context)" % (name, name), "{", "    m_broker = 0;", "    m_24 = 0;",
          "    m_broker = %s::attach(context, this);" % broker, "    if (m_broker == 0)",
          "        hbAssertFailed(%d, sourceFile);" % lines[0], "}", "",
          "%s::~%s()" % (name, name), "{", "    if (m_broker == 0) {",
          "        hbAssertFailed(%d, sourceFile);" % lines[1], "    } else {", "        m_broker->detach(this);",
          "        m_broker->removeListener(this);", "        m_broker = 0;", "    }", "}", ""]
    if req:
        cc += ["void %s::request(int id, bool start)" % name, "{", "    if (m_broker == 0) {",
               "        hbAssertFailed(%d, sourceFile);" % lines[2], "        return;", "    }", "    if (start)",
               "        m_broker->request(id, this);", "    else", "        m_broker->cancel(id, this);", "}", ""]
    cc += body + [""]
    return "\n".join(h), "\n".join(cc)


def main():
    funcs = bodies()
    starts = sorted(funcs)
    kept = []
    for c in classes(sys.argv[1]):
        if not c["name"].endswith("ClientBase"):
            continue
        g = generate(c, funcs, starts)
        if not g:
            print("shape", c["name"])
            continue
        base = os.path.join(OUT, c["name"])
        new = not os.path.exists(base + ".cc")
        if not new:
            kept.append(c["name"])
            continue
        open(base + ".h", "w").write(g[0])
        open(base + ".cc", "w").write(g[1])
        if check(base + ".cc", verbose=False):
            kept.append(c["name"])
        else:
            print("differs", c["name"])
            os.rename(base + ".cc", base + ".cc.bad")
            os.rename(base + ".h", base + ".h.bad")
    print(len(kept), "classes")
    for k in kept:
        print("split src/MMI3GApplication/hb/%s.cc" % k, file=sys.stderr)


if __name__ == "__main__":
    main()
