#!/usr/bin/env python3
"""Generate change-notifying setters (`if (state != 2 || cur != v) { cur = v; notify(id); }` and the object form with
eq/assign calls) from the asm and keep those that match. Run in nix develop: gensetter2.py <outdir>. Env GEN_RANGES
limits addresses, GEN_ONLY lists addresses. Writes <outdir>/setterN.cc, one source per matching type variant."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n")
TYPES = {
    "l": ["const int &", "int", "const unsigned &", "unsigned"],
    "w": ["unsigned short", "const unsigned short &", "short", "const short &"],
    "b": ["unsigned char", "const unsigned char &", "char", "const char &", "bool"],
}


def parse(path):
    t = open(path).read()
    if "@function" not in t:
        return None
    ins = [m.group(1).strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]
    pool = {}
    for m in re.finditer(r"\.(?:u)?a?long (\S+)\t! ([0-9a-f]{8})", t):
        pool[int(m.group(2), 16)] = m.group(1)
    return t, ins, pool


def poolval(pool, s, reg):
    m = re.match(r"mov\.l 0x([0-9a-f]+),%s !" % reg, s)
    if not m:
        return None
    return pool.get(int(m.group(1), 16))


def track(ins, pool):
    regs = {"r4": ("t", 0)}
    out = {"state": None, "store": None, "calls": [], "ref": False, "notify": None, "id": None}
    lastload = None
    for k, s in enumerate(ins):
        m = re.match(r"mov r(\d+),r(\d+)$", s)
        if m:
            regs["r" + m.group(2)] = regs.get("r" + m.group(1))
            continue
        m = re.match(r"add #(-?\d+),(r\d+)$", s)
        if m:
            v = regs.get(m.group(2))
            if v and v[0] in ("t", "c"):
                regs[m.group(2)] = (v[0], v[1] + int(m.group(1)))
            continue
        m = re.match(r"mov\.w 0x[0-9a-f]+,(r\d+) ! ([0-9a-f]+)$", s)
        if m:
            regs[m.group(1)] = ("c", int(m.group(2), 16))
            continue
        m = re.match(r"add (r\d+),(r\d+)$", s)
        if m:
            a, b = regs.get(m.group(1)), regs.get(m.group(2))
            if a and b and {a[0], b[0]} == {"c", "t"}:
                regs[m.group(2)] = ("t", a[1] + b[1])
            continue
        m = re.match(r"mov\.([lwb]) @\(r0,(r\d+)\),(r\d+)$", s)
        if m:
            b, c = regs.get(m.group(2)), regs.get("r0")
            if b and c and b[0] == "t" and c[0] == "c":
                lastload = ((0, b[1] + c[1]), m.group(1))
            else:
                lastload = None
            regs[m.group(3)] = None
            if lastload and out["state"] is None:
                out["state"] = lastload[0]
            continue
        m = re.match(r"mov\.([lwb]) @\((\d+),(r\d+)\),(r\d+)$", s)
        if m:
            b = regs.get(m.group(3))
            if b and b[0] == "t":
                lastload = ((b[1], int(m.group(2))), m.group(1))
                if out["state"] is None:
                    out["state"] = lastload[0]
            regs[m.group(4)] = None
            continue
        m = re.match(r"mov\.l @(r\d+),(r\d+)$", s)
        if m:
            b = regs.get(m.group(1))
            if m.group(1) == "r5":
                out["ref"] = True
            elif b and b[0] == "t" and out["state"] is None:
                out["state"] = (b[1], 0)
            regs[m.group(2)] = None
            continue
        m = re.match(r"mov\.([lwb]) (r\d+),@\(r0,(r\d+)\)$", s)
        if m and out["store"] is None:
            b, c = regs.get(m.group(3)), regs.get("r0")
            if b and c and b[0] == "t" and c[0] == "c":
                out["store"] = ((0, b[1] + c[1]), m.group(1))
            continue
        m = re.match(r"mov\.([lwb]) (r\d+),@\((\d+),(r\d+)\)$", s)
        if m and out["store"] is None:
            b = regs.get(m.group(4))
            if b and b[0] == "t":
                out["store"] = ((b[1], int(m.group(3))), m.group(1))
            continue
        m = re.match(r"mov\.([lwb]) (r\d+),@(r\d+)$", s)
        if m and out["store"] is None:
            b = regs.get(m.group(3))
            if b and b[0] == "t":
                out["store"] = ((b[1], 0), m.group(1))
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,(r\d+) !", s)
        if m:
            v = poolval(pool, s, m.group(1))
            if v and v.startswith("FUN_"):
                out["pending"] = v
            elif v and re.match(r"0x[0-9a-f]+$", v):
                x = int(v, 16)
                if x >> 24 == 0xc0 and m.group(1) == "r5":
                    out["id"] = x
            regs[m.group(1)] = None
            continue
        if s.startswith("jsr"):
            r4 = regs.get("r4")
            dm = re.match(r"add (r\d+),r4$", ins[k + 1]) if k + 1 < len(ins) else None
            c = regs.get(dm.group(1)) if dm else None
            if r4 and c and r4[0] == "t" and c[0] == "c":
                r4 = ("t", r4[1] + c[1])
            out["calls"].append((out.get("pending"), r4[1] if r4 and r4[0] == "t" else None, s))
        if s.startswith("jmp"):
            out["notify"] = out.get("pending")
    return out


def access(ty, spec, sub):
    base, disp = spec
    if sub and base and disp:
        return "sub<%s, %d, %d>().m_v" % (ty, base, disp)
    return "at<%s>(%d)" % (ty, base + disp)


def variants(info):
    st, sv = info["state"], info["store"]
    if st is not None and info["id"] is not None and info["notify"] and sv is None and len(info["calls"]) == 2:
        (eq, eo, es), (asg, ao, ass) = info["calls"]
        if eo is None or eo != ao or not eq or not asg or es != "jsr @r0":
            return []
        info["obj"] = (eq, asg, eo, ass == "jsr @r0")
        return [("OBJ", "if (%s != 2 || !obj%s(%d).eq(v)) {\n        obj%s(%d).assign(v);\n        notify(0x%x);\n    }" %
                 (access("int", st, ss), eq[4:], eo, eq[4:], eo, info["id"])) for ss in ((0, 1) if st[0] and st[1] else (0,))]
    if st is None or sv is None or info["id"] is None or not info["notify"] or info["calls"]:
        return []
    (base, disp), w = sv
    cty = {"l": "int", "w": "unsigned short", "b": "unsigned char"}[w]
    res = []
    for ss in ((0, 1) if st[0] and st[1] else (0,)):
        for vs in ((0, 1) if base and disp else (0,)):
            acc = access(cty, sv[0], vs)
            code = "if (%s != 2 || %s != v) {\n        %s = v;\n        notify(0x%x);\n    }" % (
                access("int", st, ss), acc, acc, info["id"])
            res += [(ty, code) for ty in TYPES[w]]
    return res


def emit_file(entries):
    objs = {}
    for a, ty, code, info in entries:
        if ty == "OBJ":
            eq, asg, eo, rv = info["obj"]
            objs[eq] = (asg, rv)
    text = HEAD
    for eq, (asg, rv) in sorted(objs.items()):
        text += ("struct T%s {\n    int eq(const T%s &v) __asm__(\"%s\");\n    %s assign(const T%s &v) __asm__(\"%s\");\n"
                 "    char m_raw[16];\n};\n\n" % (eq[4:], eq[4:], eq, "int" if rv else "void", eq[4:], asg))
    text += "class CS {\npublic:\n"
    for a, ty, code, info in entries:
        pty = "const T%s &" % info["obj"][0][4:] if False else ty
        if ty == "OBJ":
            pty = "const T%s &" % info["obj"][0][4:]
        text += '    void s%s(%s v) __asm__("FUN_%s");\n' % (a, pty, a)
    for n in sorted({e[3]["notify"] for e in entries}):
        text += '    void n%s(unsigned id) __asm__("%s");\n' % (n[4:], n)
    text += ("private:\n    template <class T> T &at(int off) { return *(T *)((char *)this + off); }\n"
             "    template <class T, int B, int D> struct F { char m_pad[D]; T m_v; };\n"
             "    template <class T, int B, int D> F<T, B, D> &sub() { return *(F<T, B, D> *)((char *)this + B); }\n")
    for eq in sorted(objs):
        text += "    T%s &obj%s(int off) { return *(T%s *)((char *)this + off); }\n" % (eq[4:], eq[4:], eq[4:])
    text += "};\n\n"
    for a, ty, code, info in entries:
        pty = ty if ty != "OBJ" else "const T%s &" % info["obj"][0][4:]
        text += "void CS::s%s(%s v)\n{\n    %s\n}\n\n" % (a, pty, code.replace("notify(", "n%s(" % info["notify"][4:]))
    return text


def main():
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    rng = [tuple(int(x, 16) for x in r.split("-")) for r in os.environ.get("GEN_RANGES", "0-ffffffff").split(",")]
    only = set(os.environ.get("GEN_ONLY", "").split())
    if os.environ.get("GEN_CANDS"):
        only |= {l.split()[0] for l in open(os.environ["GEN_CANDS"])}
    cands = {}
    for f in sorted(os.listdir(D)):
        m = re.match(r"FUN_([0-9a-f]{8})\.S$", f)
        if not m:
            continue
        a = m.group(1)
        v = int(a, 16)
        if only and a not in only:
            continue
        if not any(lo <= v < hi for lo, hi in rng):
            continue
        p = parse(D + f)
        if not p:
            continue
        t, ins, pool = p
        if not any(s.startswith("cmp/eq #2,r0") for s in ins):
            continue
        info = track(ins, pool)
        vs = variants(info)
        if vs:
            cands[a] = (info, vs)
    print(len(cands), "candidates")
    good = {}
    nvar = max((len(v[1]) for v in cands.values()), default=0)
    for vi in range(nvar):
        todo = {a: c for a, c in cands.items() if a not in good and len(c[1]) > vi}
        if not todo:
            break
        entries = [(a, c[1][vi][0], c[1][vi][1], c[0]) for a, c in sorted(todo.items())]
        src = os.path.join(out, "try%d.cc" % vi)
        open(src, "w").write(emit_file(entries))
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check(src, None, True)
        t = buf.getvalue()
        if "error" in t and "differs" not in t:
            print(t[:2000])
            continue
        bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", t))
        for a in todo:
            if a not in bad:
                good[a] = (vi, todo[a][1][vi])
    print("kept", len(good), "of", len(cands))
    print(" ".join(sorted(good)))
    entries = [(a, good[a][1][0], good[a][1][1], cands[a][0]) for a in sorted(good)]
    open(os.path.join(out, "setter.cc"), "w").write(emit_file(entries))


if __name__ == "__main__":
    main()
