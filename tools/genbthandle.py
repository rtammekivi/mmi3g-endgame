"""Generate the HandleResp/HandleEvnt functions of the Bluetooth APIs that fetch a chain of arguments (getInt, getString
and the object getters, then an argument object) and call a virtual Resp/Evnt with them, for the asm functions in
GEN_ONLY; keeps only functions that match. Run from the repo root inside nix develop:
GEN_ASM=<asm dir> GEN_ONLY=<addr file> genbthandle.py <out.cc>"""
import contextlib
import io
import itertools
import os
import re
import sys

sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
only = set(open(os.environ["GEN_ONLY"]).read().split())

CFLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
INT, STR, ARG = "08f71190", "08f711dc", "08f71230"
VALUE, ARGCTOR, ARGDTOR, STRDTOR = "0849400c", "08493fc4", "08493fec", "08077774"


def decode_ascii(s):
    out = bytearray()
    i = 0
    while i < len(s):
        c = s[i]
        if c == "\\":
            i += 1
            if s[i] in "01234567":
                j = i
                while j < len(s) and j < i + 3 and s[j] in "01234567":
                    j += 1
                out.append(int(s[i:j], 8))
                i = j
                continue
            out.append({"n": 10, "t": 9, "r": 13, "b": 8, "f": 12, "\\": 92, '"': 34}.get(s[i], ord(s[i])))
            i += 1
            continue
        out.append(ord(c))
        i += 1
    return bytes(out)


def blobs(t):
    cur = None
    res = {}
    for l in t.split("\n"):
        m = re.match(r"\t\.section \.r([0-9a-f]{8}),", l)
        if m:
            cur = int(m.group(1), 16)
            continue
        if cur is None:
            continue
        m = re.match(r'\t\.ascii "(.*)"$', l)
        if m:
            b = decode_ascii(m.group(1))
            for k, x in enumerate(b):
                res[cur + k] = x
            cur += len(b)
            continue
        m = re.match(r"\t\.byte ([0-9a-fx,]+)", l)
        if m:
            vals = [int(x, 0) for x in m.group(1).split(",")]
            for k, x in enumerate(vals):
                res[cur + k] = x
            cur += len(vals)
            continue
        if re.match(r"\t\.(?:u?a?long)", l):
            cur += 4
    return res


def load(a):
    t = open(d + "FUN_%s.S" % a).read()
    ins = []
    pool = {}
    bm = blobs(t)
    for addr in list(bm):
        if addr % 4 == 0 and all(addr + k in bm for k in range(4)):
            pool[addr] = "0x%08x" % int.from_bytes(bytes(bm[addr + k] for k in range(4)), "little")
    for l in t.split("\n"):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! ([0-9a-f]+) (.*)$", l)
        if m:
            ins.append((int(m.group(1), 16), re.sub(r"\s*!.*", "", m.group(2))))
            continue
        m = re.match(r"\t\.(?:u?a?long|word|byte)\s+(\S+?)\t! ([0-9a-f]+)", l)
        if m:
            pool[int(m.group(2), 16)] = m.group(1)
    return t, ins, pool


def sym(v):
    if re.match(r"(FUN|s|d)_", v):
        return v
    if v.startswith("0x") and "," not in v:
        n = int(v, 16)
        if n >= 0x09a00000:
            return "d_%08x" % n
        if n >= 0x093caf60:
            return "s_%08x" % n
        return "FUN_%08x" % n
    return v


def walk(ins, pool):
    regs = {"r4": "p0", "r5": "p1", "r6": "p2", "r7": "p3"}
    out = []

    def val(x):
        return regs.get(x, "?" + x)

    def step(t):
        m = re.match(r"mov\.l (0x[0-9a-f]+),(r\d+)$", t)
        if m:
            regs[m.group(2)] = sym(pool.get(int(m.group(1), 16), "?"))
            return
        m = re.match(r"mov\.w (0x[0-9a-f]+),(r\d+)$", t)
        if m:
            regs[m.group(2)] = "W"
            return
        m = re.match(r"mov (r\d+),(r\d+)$", t)
        if m:
            regs[m.group(2)] = val(m.group(1))
            return
        m = re.match(r"mov #(-?\d+),(r\d+)$", t)
        if m:
            regs[m.group(2)] = "#" + m.group(1)
            return
        m = re.match(r"add #(-?\d+),(r\d+)$", t)
        if m:
            v = val(m.group(2))
            n = int(m.group(1))
            regs[m.group(2)] = "fp%d" % (int(v[2:]) + n) if v.startswith("fp") else "%s+%d" % (v, n)
            return
        m = re.match(r"mov\.l (r\d+),@\((\d+),r14\)$", t)
        if m:
            out.append(("st", int(m.group(2)), val(m.group(1))))
            return
        m = re.match(r"mov\.l (r\d+),@(r\d+)$", t)
        if m and val(m.group(2)).startswith("fp"):
            out.append(("st", int(val(m.group(2))[2:]), val(m.group(1))))
            return
        m = re.match(r"mov\.l @\(r0,r14\),(r\d+)$", t)
        if m and val("r0").startswith("#"):
            regs[m.group(1)] = "fr%s" % val("r0")[1:]
            return
        m = re.match(r"mov\.l @\((\d+),r14\),(r\d+)$", t)
        if m:
            regs[m.group(2)] = "fr%s" % m.group(1)
            return
        m = re.match(r"mov\.l @\((\d+),(r\d+)\),(r\d+)$", t)
        if m:
            regs[m.group(3)] = "ld(%s+%s)" % (val(m.group(2)), m.group(1))
            return
        m = re.match(r"mov\.l @(r\d+),(r\d+)$", t)
        if m:
            regs[m.group(2)] = "ld(%s)" % val(m.group(1))
            return
        m = re.match(r"add (r\d+),(r\d+)$", t)
        if m:
            x, y = val(m.group(2)), val(m.group(1))
            if x.startswith("#") and y.startswith("fp"):
                regs[m.group(2)] = "fp%d" % (int(x[1:]) + int(y[2:]))
            elif y.startswith("#") and x.startswith("fp"):
                regs[m.group(2)] = "fp%d" % (int(y[1:]) + int(x[2:]))
            else:
                regs[m.group(2)] = "%s+%s" % (x, y)

    skip = False
    for k, (addr, t) in enumerate(ins):
        if skip:
            skip = False
            continue
        if t == "mov r15,r14":
            regs["r14"] = "fp0"
            continue
        if re.match(r"add #-?\d+,r15$", t):
            continue
        m = re.match(r"jsr @(r\d+)$", t)
        if m:
            tgt = val(m.group(1))
            if k + 1 < len(ins):
                step(ins[k + 1][1])
            out.append(("call", tgt, [val("r4"), val("r5"), val("r6"), val("r7")]))
            skip = True
            continue
        if re.match(r"(bt|bf|bra|rts|jmp|tst|cmp)", t):
            continue
        step(t)
    return out




def feat(a):
    t, ins, pool = load(a)
    o = walk(ins, pool)
    calls = [x for x in o if x[0] == "call"]
    if len(calls) < 6 or calls[0][1] != "FUN_08079758" or calls[1][1] != "FUN_08079ddc":
        return None
    if calls[-1][1] != "FUN_0807970c":
        return None
    f = dict(a=a, trace=calls[0][2][1][2:], msg=calls[1][2][1][2:])
    body = calls[2:-1]
    vi = [i for i, c in enumerate(body) if c[1].startswith("ld(")]
    if len(vi) != 1:
        return None
    vc = body[vi[0]]
    pre, post = body[:vi[0]], body[vi[0] + 1:]
    GET = ("08f71190", "08f711dc", "08f71230", "08f71a28", "08f71964", "08f71a84", "08f71310")
    idx = [i for i, c in enumerate(pre) if c[1][4:] in GET]
    if not idx or idx != list(range(idx[0], idx[-1] + 1)):
        return None
    fg, lg = idx[0], idx[-1]
    ctors = []
    for c in pre:
        if not c[1].startswith("FUN_"):
            return None
    for c in pre[:fg]:
        if not re.match(r"fp\d+$", c[2][0]):
            return None
        ctors.append((c[1][4:], int(c[2][0][2:])))
    getters = [(c[1][4:], c[2][2], c[2][1]) for c in pre[fg:lg + 1]]
    posts = {}
    for c in pre[lg + 1:]:
        off = fpoff(c[2][0])
        if off is None or off in posts:
            return None
        posts[off] = c[1][4:]
    if any(not re.match(r"[sd]_[0-9a-f]{8}$", g[2]) for g in getters):
        return None
    f["posts"] = posts
    f["temps"] = {}
    for off, fn in posts.items():
        sts = [x[1] for x in o if x[0] == "st" and x[2] == "FUN_" + fn]
        f["temps"][off] = sts[-1] if sts else None
    f["dtors"] = [c[1][4:] for c in post]
    f["dtoff"] = {fpoff(c[2][0]): c[1][4:] for c in post if fpoff(c[2][0]) is not None}
    m = re.match(r"ld\(ld\((?:fr\d+|p0)\)((?:\+(?:W|\d+))+)\)$", vc[1])
    if not m:
        return None
    terms = m.group(1).split("+")[1:]
    base = 0
    for p in terms[:-1]:
        if p == "W":
            w = re.search(r"mov\.w \S+,r\d+ ! ([0-9a-f]+)", t)
            base += int(w.group(1), 16)
        else:
            base += int(p)
    m = re.match(r"\d+$", terms[-1])
    if not m:
        return None
    f["base"], f["slot"] = base, int(terms[-1])
    f["getters"] = getters
    f["ctors"] = ctors
    f["vargs"] = vc[2]
    f["inits"] = [x[1] for x in o if x[0] == "st" and x[2] == "#0"]
    return f


STUBS = ("08f71a28", "08f71964", "08f71a84", "08f71310")


def fpoff(x):
    m = re.match(r"(?:#(\d+)\+)?fp(\d+)$", x)
    return int(m.group(2)) + (int(m.group(1)) if m.group(1) else 0) if m else None


def plan(f):
    getters = f["getters"]
    offs = sorted(set(fpoff(g[1]) for g in getters) | set(v for v in f["temps"].values() if v is not None) | set(f["inits"]))
    ctors = list(f["ctors"])
    if not f["dtors"]:
        return None
    locs = []
    for g, off, nm in getters:
        o = fpoff(off)
        if g == "08f71190":
            locs.append(dict(kind="int", off=o, nm=nm))
        elif g == "08f711dc":
            locs.append(dict(kind="str", off=o, nm=nm))
        else:
            c = [x for x in ctors if x[1] == o]
            if not c:
                return None
            ctors.remove(c[0])
            nxt = [x for x in offs if x > o]
            l = dict(kind="arg" if g == ARG else "obj", off=o, nm=nm, ctor=c[0][0], getter=g,
                     size=(nxt[0] - o) if nxt else 0, dtor=f["dtoff"].get(o))
            if l["dtor"] is None:
                return None
            locs.append(l)
    if ctors:
        return None
    for l in locs:
        if l["kind"] == "arg" and l["off"] not in f["posts"]:
            return None
        if l["off"] in f["posts"]:
            if l["kind"] in ("int", "str"):
                return None
            l["fn"] = f["posts"][l["off"]]
    if len(f["posts"]) != len([l for l in locs if "fn" in l]):
        return None
    f["locs"] = locs
    resp = []
    for l in locs:
        if "fn" in l:
            resp.append(("tmp" if f["temps"][l["off"]] is not None else "conv", l))
        else:
            resp.append(("loc", l))
    for v, r in zip(f["vargs"][1:], resp):
        l = r[1]
        if r[0] == "conv":
            if v != "FUN_" + l["fn"]:
                return None
            continue
        o = fpoff(v)
        if o is None:
            break
        if r[0] == "tmp":
            if o != f["temps"][l["off"]]:
                return None
        elif l["off"] != o:
            return None
    f["resp"] = resp
    return f


def cname(l):
    return ("CArg_" if l["kind"] == "arg" else "CObj_") + l["ctor"]


def typ(l):
    return {"int": "int", "str": "CHBString", "obj": None, "arg": None}[l["kind"]] or cname(l)


def respt(r):
    if r[0] == "tmp":
        return "const int &"
    if r[0] == "conv":
        return "int"
    return "const %s &" % typ(r[1])


def body(f, style):
    a = f["a"]
    locs = f["locs"]
    L = []
    nsel = len(locs) - 1
    ints = [l for l in locs if l["kind"] == "int"]
    others = [l for l in locs if l["kind"] != "int"]
    order = ints + others if style["intfirst"] else locs
    var = {}
    for i, l in enumerate(locs):
        var[id(l)] = "x%d" % i
    names = ""
    for i, l in enumerate(locs):
        names += "extern const char n%s_%d[] __asm__(\"%s\");\n" % (a, i, l["nm"])
    L.append("extern const CHBTraceInfo t%s __asm__(\"d_%s\");" % (a, f["trace"]))
    L.append("extern const char m%s[] __asm__(\"s_%s\");" % (a, f["msg"]))
    L.append(names.rstrip("\n"))
    L.append("void handle%s(char *self, CBSSArgsB *msg, int gcf, int x) __asm__(\"FUN_%s\");" % (a, a))
    L.append("")
    L.append("void handle%s(char *self, CBSSArgsB *msg, int gcf, int x)\n{" % a)
    L.append("    CHBTrace trace(&t%s);" % a)
    L.append("    trace.info(m%s, gcf);" % a)
    for l in order:
        v = var[id(l)]
        if l["kind"] == "int":
            L.append("    int %s = 0;" % v if l["off"] in f["inits"] else "    int %s;" % v)
        elif l["kind"] == "arg":
            L.append("    %s %s;" % (cname(l), v))
        else:
            L.append("    %s %s;" % (typ(l), v))
    L.append("    if (gcf == 0) {")
    calls = []
    for i, l in enumerate(locs):
        v = var[id(l)]
        if l["kind"] == "int":
            calls.append("msg->getInt(n%s_%d, &%s)" % (a, i, v))
        elif l["kind"] == "str":
            calls.append("msg->getString(n%s_%d, &%s)" % (a, i, v))
        elif l["kind"] == "arg":
            calls.append("msg->getArg(n%s_%d, &%s)" % (a, i, v))
        else:
            calls.append("msg->get%s(n%s_%d, &%s)" % (l["getter"], a, i, v))
    n = len(calls)
    if n == 1:
        L.append("        if (!%s)" % calls[0])
        L.append("            gcf = 1;")
    else:
        for i in range(n - 1):
            if i == 0:
                L.append("        int ok0 = 0;")
                L.append("        if (%s)" % calls[0])
                L.append("            ok0 = 1;")
            else:
                L.append("        int ok%d = 0;" % i)
                L.append("        if (ok%d && %s)" % (i - 1, calls[i]))
                L.append("            ok%d = 1;" % i)
        last = "ok%d" % (n - 2)
        if style["good"]:
            L.append("        int good = %s != 0;" % last)
            last = "good"
        L.append("        if (!%s || !%s)" % (last, calls[-1]))
        L.append("            gcf = 1;")
    L.append("    }")
    args = []
    for r in f["resp"]:
        if r[0] in ("tmp", "conv"):
            args.append("%s.f%s()" % (var[id(r[1])], r[1]["fn"]))
        else:
            args.append(var[id(r[1])])
    L.append("    (*(Resp%s *)(*(char **)self + %d + %d))(self, %s, gcf, x);" % (a, f["base"], f["slot"], ", ".join(args)))
    L.append("}\n")
    return "\n".join(L) + "\n", "typedef void (*Resp%s)(void *, %s, int, int);\n" % (a, ", ".join(respt(r) for r in f["resp"]))


def header(fs):
    objs = {}
    for f in fs:
        for l in f["locs"]:
            if l["kind"] in ("obj", "arg"):
                o = objs.setdefault(cname(l), dict(c=l["ctor"], size=l["size"], dtor=l["dtor"], getters=set(), fns=set()))
                if l["kind"] == "obj":
                    o["getters"].add(l["getter"])
                if "fn" in l:
                    o["fns"].add(l["fn"])
    syms = ["_ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758", "_ZN8CHBTraceD1Ev=0x0807970c", "_ZN9CHBStringD1Ev=0x08077774"]
    H = ['#include "CHBTrace.h"', '#include "CHBString.h"', '#include "CTelDevApi.h"', ""]
    G = []
    for nm, o in sorted(objs.items()):
        v = ""
        for cv in sorted(o["fns"]):
            v += "    int f%s() __asm__(\"FUN_%s\");\n" % (cv, cv)
        H.append("class %s {\npublic:\n    %s();\n    ~%s();\n%s\nprivate:\n    char m_0[%d];\n};\n" % (nm, nm, nm, v, o["size"]))
        syms.append("_ZN%d%sC1Ev=0x%s" % (len(nm), nm, o["c"]))
        syms.append("_ZN%d%sD1Ev=0x%s" % (len(nm), nm, o["dtor"]))
        for g in sorted(o["getters"]):
            G.append("    int get%s(const char *name, %s *value) __asm__(\"FUN_%s\");" % (g, nm, g))
    H.append("class CBSSArgsB : public CBSSArgs {\npublic:\n" + "\n".join(G) + "\n};\n")
    return CFLAGS + "/* asmtree-syms: " + " ".join(syms) + " */\n" + "\n".join(H) + "\n", objs


STYLES = [dict(intfirst=i, good=g) for i in (True, False) for g in (False, True)]


def main():
    out = sys.argv[1]
    fs = {}
    for a in sorted(only):
        try:
            f = feat(a)
        except (OSError, ValueError, IndexError):
            continue
        if f:
            f = plan(f)
        if f:
            fs[a] = f
    done = {}
    final = {}
    for style in STYLES:
        todo = [a for a in fs if a not in final]
        if not todo:
            break
        hdr, objs = header([fs[a] for a in todo])
        text = hdr
        bodies = {}
        for a in todo:
            b, ty = body(fs[a], style)
            bodies[a] = (ty, b)
            text += ty + b
        open("src/MMI3GApplication/bt/zzgen.cc", "w").write(text)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check("src/MMI3GApplication/bt/zzgen.cc", None, True)
        res = buf.getvalue()
        bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
        if "differs" not in res and "match" not in res:
            print(res[:3000])
            return
        for a in todo:
            if a not in bad:
                final[a] = (style, bodies[a])
    if final:
        hdr, objs = header([fs[a] for a in final])
        text = hdr
        for a in sorted(final):
            text += final[a][1][0] + final[a][1][1]
        open(out, "w").write(text)
    print("kept", " ".join(sorted(final)), "dropped", " ".join(sorted(set(fs) - set(final))), "skipped", " ".join(sorted(only - set(fs))))


if __name__ == "__main__":
    main()
