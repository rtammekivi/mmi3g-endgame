#!/usr/bin/env python3
"""genenumint.py with the case arms ordered by return-value group: tries group permutations and ascending or
descending case order inside a group, per switch, and keeps the best function by differing lines. Env GEN_ASM,
GEN_CANDS (address file); genenumint2.py <out.cc>. Run in nix develop."""
import itertools
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck
import genenumint as gi
import genenumname as g

HERE = os.path.dirname(os.path.abspath(__file__))


def orders(cs):
    groups = {}
    for v, r in sorted(cs.items()):
        groups.setdefault(r, []).append(v)
    keys = list(groups)
    perms = list(itertools.permutations(keys)) if len(keys) <= 4 else [tuple(keys), tuple(reversed(keys))]
    res = []
    for p in perms:
        for desc in (False, True):
            items = []
            for k in p:
                vs = sorted(groups[k], reverse=desc)
                items += [(v, k) for v in vs]
            res.append(items)
    return res


def emit(a, spec, lab, oa, ob, form):
    cases, dflt, obj, line = spec
    on, ooff = g.symfor(lab, obj)
    anyg = "g" in form
    body = ["    int r;\n    if (flag) {\n        switch (v) {"] if anyg else ["    if (flag) {\n        switch (v) {"]
    for fm, items in ((form[0], oa), (form[1], ob)):
        if items is ob:
            body.append("        }\n    } else {\n        switch (v) {")
        for v, r in items:
            if fm == "g":
                body.append("        case %d: { r = %d; goto out; }" % (g.s32(v), g.s32(r)))
            else:
                body.append("        case %d: return %d;" % (g.s32(v), g.s32(r)))
    body.append("        }\n    }")
    body.append("    enumFail(o%s%s, %d);" % (on[2:], "" if not ooff else " + %d" % ooff, line))
    if anyg:
        body.append("    r = %d;\nout:\n    return r;" % g.s32(dflt))
    else:
        body.append("    return %d;" % g.s32(dflt))
    decl = 'extern char o%s[] __asm__("%s");' % (on[2:], on)
    text = g.HEAD + 'void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");\n' + decl + "\n\n"
    text += 'class CN%s {\npublic:\n    int name(int v, bool flag) __asm__("FUN_%s");\n};\n\n' % (a, a)
    text += "int CN%s::name(int v, bool flag)\n{\n%s\n}\n" % (a, "\n".join(body))
    return text, decl, "int CN%s::name(int v, bool flag)\n{\n%s\n}\n" % (a, "\n".join(body))


def score(text, a, tmp):
    open(tmp, "w").write(text)
    r = subprocess.run([sys.executable, HERE + "/clsdiff.py", tmp, "FUN_" + a], capture_output=True, text=True)
    if "error" in r.stdout[:400] or not r.stdout.strip():
        return 10 ** 6
    n = sum(1 for l in r.stdout.split("\n") if l.startswith("*"))
    return n


def main():
    out = sys.argv[1]
    only = [l.split()[0] for l in open(os.environ["GEN_CANDS"])]
    lab = g.labels()
    tmp = "out/enum2_%d.cc" % os.getpid()
    keep = {}
    fails = []
    for a in only:
        spec = gi.build(a, lab)
        if not spec:
            continue
        best = None
        for form in ("rr", "gr", "rg", "gg"):
            oa = orders(spec[0][1])
            ob = orders(spec[0][0])
            base_a, base_b = oa[0], ob[0]
            sa = [(score(emit(a, spec, lab, x, base_b, form)[0], a, tmp), i) for i, x in enumerate(oa)]
            ia = min(sa)[1]
            sb = [(score(emit(a, spec, lab, oa[ia], x, form)[0], a, tmp), i) for i, x in enumerate(ob)]
            sc, ib = min(sb)
            if best is None or sc < best[0]:
                best = (sc, form, oa[ia], ob[ib])
                if os.environ.get("GEN_BEST"):
                    open(os.environ["GEN_BEST"] + "_" + a + ".cc", "w").write(emit(a, spec, lab, oa[ia], ob[ib], form)[0])
            if sc == 0:
                break
        print(a, best[0], best[1])
        sys.stdout.flush()
        if best[0] == 0:
            keep[a] = emit(a, spec, lab, best[2], best[3], best[1])
        else:
            fails.append((a, best[0]))
    if keep:
        text = g.HEAD + 'void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");\n'
        text += "\n".join(sorted({keep[a][1] for a in keep})) + "\n\n"
        for a in sorted(keep):
            text += 'class CN%s {\npublic:\n    int name(int v, bool flag) __asm__("FUN_%s");\n};\n\n' % (a, a)
        text += "\n".join(keep[a][2] for a in sorted(keep))
        open(out, "w").write(text)
        clscheck.check(out, None, True)
    if os.path.exists(tmp):
        os.remove(tmp)
    print("kept", len(keep), "near", fails)


if __name__ == "__main__":
    main()
