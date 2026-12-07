#!/usr/bin/env python3
"""Generate `int map(int v, bool flag)` enum-to-enum functions (two switches on v selected by flag, a failure call on
the global enum object and a default value) from the asm and keep those that match. Same driver as genenumname.py; env
GEN_ASM, GEN_ONLY, GEN_CANDS, GEN_RANGES. Run in nix develop: genenumint.py <out.cc>."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck
import genenumname as g


def build(a, lab):
    ins = g.parse(g.D + "FUN_%s.S" % a)
    if not ins or not ins[1][1].startswith("tst r6,r6"):
        return None
    cases = {0: {}, 1: {}}
    dflt = None
    line = None
    obj = None
    try:
        for flag in (0, 1):
            for v in g.probes(ins):
                r0, fail = g.run(ins, v, flag)
                if fail:
                    dflt = r0
                    obj, line = fail
                else:
                    cases[flag][v] = r0
    except (ValueError, KeyError):
        return None
    if dflt is None or not cases[0] or not cases[1]:
        return None
    if any(0x08000000 <= (x & 0xffffffff) < 0x0a000000 for x in [dflt] + [x for c in cases.values() for x in c.values()]):
        return None
    if not 0x09000000 <= (obj & 0xffffffff) < 0x0a000000 or g.symfor(lab, obj & 0xffffffff)[1] > 8:
        return None
    return cases, dflt, obj & 0xffffffff, line


def arms(cs, grouped, form=""):
    out = []
    items = sorted(cs.items())
    for i, (v, r) in enumerate(items):
        nxt = grouped and i + 1 < len(items) and items[i + 1][1] == r
        if form == "goto":
            tail = "" if nxt else " { r = %d; goto out; }" % g.s32(r)
        else:
            tail = "" if nxt else " return %d;" % g.s32(r)
        out.append("        case %d:%s" % (g.s32(v), tail))
    return out


def emit(a, spec, lab, grouped=False, form=""):
    cases, dflt, obj, line = spec
    on, ooff = g.symfor(lab, obj)
    body = ["    int r;\n    if (flag) {\n        switch (v) {"] if form == "goto" else ["    if (flag) {\n        switch (v) {"]
    body += arms(cases[1], grouped, form)
    body.append("        }\n    } else {\n        switch (v) {")
    body += arms(cases[0], grouped, form)
    body.append("        }\n    }")
    body.append("    enumFail(o%s%s, %d);" % (on[2:], "" if not ooff else " + %d" % ooff, line))
    if form == "goto":
        body.append("    r = %d;\nout:\n    return r;" % g.s32(dflt))
    else:
        body.append("    return %d;" % g.s32(dflt))
    decl = ['extern char o%s[] __asm__("%s");' % (on[2:], on)]
    return decl, "int CN%s::name(int v, bool flag)\n{\n%s\n}\n" % (a, "\n".join(body)), on


def main():
    out = sys.argv[1]
    rng = [tuple(int(x, 16) for x in r.split("-")) for r in os.environ.get("GEN_RANGES", "0-ffffffff").split(",")]
    only = set(os.environ.get("GEN_ONLY", "").split())
    if os.environ.get("GEN_CANDS"):
        only |= {l.split()[0] for l in open(os.environ["GEN_CANDS"])}
    lab = g.labels()
    srcs = {}
    for f in sorted(os.listdir(g.D)):
        m = re.match(r"FUN_([0-9a-f]{8})\.S$", f)
        if not m:
            continue
        a = m.group(1)
        v = int(a, 16)
        if (only and a not in only) or not any(lo <= v < hi for lo, hi in rng):
            continue
        if "FUN_086fb7b4" not in open(g.D + f).read():
            continue
        spec = build(a, lab)
        if spec:
            srcs[a] = emit(a, spec, lab, bool(os.environ.get("GEN_GROUP")), os.environ.get("GEN_FORM", ""))
    print(len(srcs), "candidates")
    good = dict(srcs)
    nround = 1 if os.environ.get("GEN_ALL") else 3
    for rnd in range(nround):
        text = g.HEAD + 'void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");\n'
        decls = sorted({d for a in good for d in good[a][0]})
        text += "\n".join(decls) + "\n\n"
        for a in sorted(good):
            text += 'class CN%s {\npublic:\n    int name(int v, bool flag) __asm__("FUN_%s");\n};\n\n' % (a, a)
        text += "\n".join(good[a][1] for a in sorted(good))
        open("out/to_try.cc", "w").write(text)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check("out/to_try.cc", None, True)
        t = buf.getvalue()
        if "error" in t and "differs" not in t:
            print(t[:3000])
            sys.exit(1)
        bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", t))
        badn = [a for a in good if a in bad]
        if not badn or nround == 1:
            break
        for a in badn:
            del good[a]
    open(out, "w").write(text)
    print("kept", len(good), "of", len(srcs))
    print(" ".join(sorted(good)))
    print("failed", " ".join(sorted(set(srcs) - set(good))))


if __name__ == "__main__":
    main()
