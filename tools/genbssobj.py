#!/usr/bin/env python3
"""tools/genbssobj.py <out.cc> addr...: BSS API calls that build argument objects before their handle checks
(trace, message, lookup, temporaries constructed from reference parameters, a chain of check calls on the handle,
delete on failure, send, temporaries destroyed). Reads the calls from the asm with genfsmarms.py's data-flow pass and
keeps what matches; ASM_DIR names the asm tree."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import genfsmarms as g

LOOKUP, SEND = "08f71c00", "08f735c8"
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
        "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c %s*/\n"
        "#include \"CHBTrace.h\"\n\nstruct CBSSMessageId {\n    int id;\n    int sub;\n};\n\n")


def mg(n):
    return "%d%s" % (len(n), n)


def build(a):
    ins = g.load("FUN_" + a)
    for n in re.findall(r"\.u?a?long (\S+)\t", open(g.D + "FUN_" + a + ".S").read()):
        if not n.startswith("0x"):
            g.POOL[n.split("_")[-1].zfill(8)] = n
    ev = g.sim(ins)
    calls = [e[2] for e in ev if e[1] == "call"]
    npush = sum(1 for e in ev if e[1] == "push") + 1
    T = calls[0][1][0]
    g.need(g.tgt(calls[0][0]) == g.TRACE_CTOR, "ctor")
    ti = g.tgt(calls[0][1][1])
    g.need(g.tgt(calls[1][0]) == g.INFO, "info")
    msg = g.tgt(calls[1][1][1])
    mc = calls[2]
    g.need(mc[1][1] == "this" and mc[1][2] == ("ld", ("sym", mc[1][2][1][1]), 0), "msg ctor")
    mfn, mid, madr = g.tgt(mc[0]), mc[1][2][1][1], mc[1][0]
    lk = calls[3]
    g.need(g.tgt(lk[0]) == LOOKUP and lk[1][0] == "this", "lookup")
    name = g.tgt(lk[1][1])
    temps, checks, dtors, send = [], [], {}, None
    hret = None
    for k, e in enumerate(ev):
        if e[1] == "call" and e[2] is lk:
            hret = ("ret", e[0])
    off = lambda x: x[2] - T[2]
    params = set()
    for c in calls[4:]:
        f, args, _ = c
        t = g.tgt(f)
        if t == SEND:
            send = c
        elif t and args[0] == hret:
            checks.append((t, g.tgt(args[1]), args[2]))
        elif t and isinstance(args[0], tuple) and args[0][0] == "add" and args[0][1] == "sp" and args[1] is not None:
            temps.append((t, off(args[0]), args[1]))
        elif t and isinstance(args[0], tuple) and args[0][0] == "add" and args[0][1] == "sp":
            dtors[off(args[0])] = t
        elif f == ("ld", ("ld", 0, 0), 4) or (isinstance(f, tuple) and f[0] == "ld" and f[2] == 4):
            pass
        elif t == g.TRACE_DTOR:
            pass
        else:
            raise g.Fail("call %s" % g.S(f))
    g.need(send and send[1][0] == "this" and send[1][3] == madr, "send")
    g.need(off(madr) == 4, "msg off")
    frame = -T[2] - 4 * npush
    for e in ev:
        if e[1] == "call":
            break
        if e[1] == "st" and isinstance(e[2][0], tuple) and e[2][0][0] == "add" and e[2][0][1] == "sp":
            frame = min(frame, e[2][0][2] - T[2])
    def pname(v):
        if isinstance(v, str) and re.match(r"a\d$", v):
            return int(v[1])
        if isinstance(v, tuple) and v[0] == "ld" and v[1] == "sp" and v[2] % 4 == 0:
            return 4 + v[2] // 4
        raise g.Fail("param %s" % g.S(v))
    ptype = {}
    tdecl = []
    for n, (fn, o, src) in enumerate(temps):
        p = pname(src)
        size = (temps[n + 1][1] if n + 1 < len(temps) else frame) - o
        g.need(o in dtors, "dtor")
        ptype[p] = "const X%d%s &" % (n, a)
        tdecl.append((n, fn, dtors[o], size, p, o))
    g.need(temps and temps[0][1] == 20, "temp off")
    sp = pname(send[1][2])
    ptype.setdefault(sp, "int ")
    cl = []
    for fn, nm, arg in checks:
        if isinstance(arg, tuple) and arg[0] == "add" and arg[1] == "sp":
            t = next(x for x in tdecl if x[5] == off(arg))
            cl.append((fn, nm, "const T%d%s *" % (t[0], a), "&t%d" % t[0]))
        else:
            p = pname(arg)
            ptype.setdefault(p, "int ")
            g.need(ptype[p] == "int ", "param kind")
            cl.append((fn, nm, "int", "a%d" % p))
    np = max(ptype)
    g.need(set(ptype) == set(range(1, np + 1)), "params")
    B, M = "B" + a, "M" + a
    syms = "_ZN%sC1EP%s13CBSSMessageId=0x%s " % (mg(M), mg(B), mfn)
    L = []
    sy = lambda v: g.symname(v)
    L.append('extern const CHBTraceInfo trace%s __asm__("%s");' % (a, sy(ti)))
    L.append('extern const char msg%s[] __asm__("%s");' % (a, sy(msg)))
    L.append('extern const CBSSMessageId id%s __asm__("%s");' % (a, sy(mid)))
    L.append('extern const char name%s[] __asm__("%s");' % (a, sy(name)))
    for k, (fn, nm, ty, ex) in enumerate(cl):
        L.append('extern const char arg%d_%s[] __asm__("%s");' % (k, a, sy(nm)))
    for n, fn, dt, size, p, o in tdecl:
        X, Tn = "X%d%s" % (n, a), "T%d%s" % (n, a)
        L.append("struct %s;\nstruct %s {\n    %s(const %s &a);\n    ~%s();\n    char m_d[%d];\n};" % (X, Tn, Tn, X, Tn, size))
        syms += "_ZN%sC1ERK%s=0x%s _ZN%sD1Ev=0x%s " % (mg(Tn), mg(X), fn, mg(Tn), dt)
    L.append("class H%s {\npublic:\n    virtual ~H%s();" % (a, a))
    seen = set()
    for k, (fn, nm, ty, ex) in enumerate(cl):
        if (fn, ty) in seen:
            continue
        seen.add((fn, ty))
        L.append('    int check_%s(const char *name, %s%s) __asm__("FUN_%s");' % (fn, ty, "" if ty.endswith("*") else " ", fn))
    L.append("};")
    pd = ", ".join("%sa%d" % (ptype[k], k) for k in range(1, np + 1))
    L.append("class %s;\nclass %s {\npublic:\n    %s(%s *api, CBSSMessageId id);\nprivate:\n    int m_0[4];\n};" % (B, M, M, B))
    L.append("class %s {\npublic:\n    int call(%s) __asm__(\"FUN_%s\");\nprivate:\n"
             "    H%s *lookup(const char *name) __asm__(\"FUN_%s\");\n"
             "    int send(H%s *handle, int a, %s *msg) __asm__(\"FUN_%s\");\n};" % (B, pd, a, a, LOOKUP, a, M, SEND))
    body = ["int %s::call(%s)\n{" % (B, pd),
            "    CHBTrace trace(&trace%s);" % a,
            "    trace.info(msg%s);" % a,
            "    %s msg(this, id%s);" % (M, a),
            "    H%s *handle = lookup(name%s);" % (a, a),
            "    if (handle != 0) {"]
    for n, fn, dt, size, p, o in tdecl:
        body.append("        T%d%s t%d(a%d);" % (n, a, n, p))
    prev = None
    for k, (fn, nm, ty, ex) in enumerate(cl):
        v = "ok%d" % k
        body.append("        int %s = 0;" % v)
        body.append("        if (%shandle->check_%s(arg%d_%s, %s))" % (prev + " && " if prev else "", fn, k, a, ex))
        body.append("            %s = 1;" % v)
        prev = v
    body += ["        if (!%s) {" % prev, "            delete handle;", "            handle = 0;", "        }", "    }",
             "    return send(handle, a%d, &msg);" % sp, "}", ""]
    return syms, "\n".join(L + body) + "\n"


def main():
    import clscheck
    out = sys.argv[1]
    items = []
    for a in sys.argv[2:]:
        try:
            items.append((a,) + build(a))
        except Exception as ex:
            print("unbuilt", a, repr(ex))
    def write(path, its):
        open(path, "w").write(HEAD % "".join(s for _, s, _ in its) + "\n".join(b for _, _, b in its))
    write(out, items)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ok = clscheck.check(out, None, True)
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
    if not ok and not bad:
        print(buf.getvalue()[:3000])
        sys.exit("compile failed")
    good = [x for x in items if x[0] not in bad]
    write(out, good)
    write(os.path.join("out", os.path.basename(out)[:-3] + "_bad.cc"), [x for x in items if x[0] in bad])
    print("built", len(items), "kept", len(good), "dropped", sorted(bad))


if __name__ == "__main__":
    main()
