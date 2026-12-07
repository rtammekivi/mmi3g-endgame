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
        if form == "g":
            tail = "" if nxt else " { r = %d; goto out; }" % g.s32(r)
        else:
            tail = "" if nxt else " return %d;" % g.s32(r)
        out.append("        case %d:%s" % (g.s32(v), tail))
    return out


def emit(a, spec, lab, grouped=False, form=""):
    cases, dflt, obj, line = spec
    on, ooff = g.symfor(lab, obj)
    form = {"goto": "gg", "": "rr"}.get(form, form)
    anyg = "g" in form
    body = ["    int r;\n    if (flag) {\n        switch (v) {"] if anyg else ["    if (flag) {\n        switch (v) {"]
    body += arms(cases[1], grouped, form[0])
    body.append("        }\n    } else {\n        switch (v) {")
    body += arms(cases[0], grouped, form[1])
    body.append("        }\n    }")
    body.append("    enumFail(o%s%s, %d);" % (on[2:], "" if not ooff else " + %d" % ooff, line))
    if anyg:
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
    specs = {}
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
            specs[a] = spec
    print(len(specs), "candidates")
    allgood = {}
    for form in os.environ.get("GEN_FORM", "rr,gr,rg,gg").split(","):
        good = {a: emit(a, specs[a], lab, bool(os.environ.get("GEN_GROUP")), form) for a in specs if a not in allgood}
        for rnd in range(3):
            if not good:
                break
            if os.environ.get("GEN_DUMP") and rnd == 0:
                dt = g.HEAD + 'void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");\n'
                dt += "\n".join(sorted({d for a in good for d in good[a][0]})) + "\n\n"
                for a in sorted(good):
                    dt += 'class CN%s {\npublic:\n    int name(int v, bool flag) __asm__("FUN_%s");\n};\n\n' % (a, a)
                dt += "\n".join(good[a][1] for a in sorted(good))
                open("out/dump_%s.cc" % form, "w").write(dt)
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
            if not badn:
                break
            for a in badn:
                del good[a]
        allgood.update(good)
        print(form, "kept", len(good))
    text = g.HEAD + 'void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");\n'
    text += "\n".join(sorted({d for a in allgood for d in allgood[a][0]})) + "\n\n"
    for a in sorted(allgood):
        text += 'class CN%s {\npublic:\n    int name(int v, bool flag) __asm__("FUN_%s");\n};\n\n' % (a, a)
    text += "\n".join(allgood[a][1] for a in sorted(allgood))
    open(out, "w").write(text)
    print("kept", len(allgood), "of", len(specs))
    print(" ".join(sorted(allgood)))
    print("failed", " ".join(sorted(set(specs) - set(allgood))))


if __name__ == "__main__":
    main()
