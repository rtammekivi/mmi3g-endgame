"""Generate hb/dsiDispatchInst.cc from the asm tree (out/build-hnav/MMI3GApplication/asm/seg0): DSI message dispatchers (two casts to message types, one or two handlers), keeping only functions that match. Run from the repo root inside nix develop: genlistdispatch.py <out.cc>"""
import glob, re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
GEN_SKIP = set(open(os.environ["GEN_SKIP"]).read().split()) if os.environ.get("GEN_SKIP") else set()
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\nvoid hbAssertFailed(int line, const char *file) __asm__(\"FUN_08084cfc\");\nstruct CMsg;\nvoid *castTo(CMsg *msg, const void *type) __asm__(\"FUN_080604b4\");\n\n"
EXCL = set(open("out/disp_done.txt").read().split()) if os.path.exists("out/disp_done.txt") else set()
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    t = open(f).read()
    if "FUN_080604b4" not in t or ("FUN_08073cb0" not in t and "FUN_08072604" not in t):
        continue
    addr = os.path.basename(f)[4:12]
    if (GEN_ONLY is not None and addr not in GEN_ONLY) or addr in GEN_SKIP:
        continue
    if addr in EXCL:
        continue
    n = t.count("\t.short")
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    matcher = "FUN_08073cb0" if "FUN_08073cb0" in t else "FUN_08072604"
    lines = [int(m.group(1), 16) for m in (re.match(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)$", l) for l in ins) if m]
    lines += [int(m.group(1)) for m in (re.match(r"mov #(\d+),r4$", l) for l in ins) if m]
    offs = [int(m.group(1)) for m in (re.match(r"add #(\d+),r([45])$", l) for l in ins) if m]
    mi = pool.index(matcher)
    fsym = pool[mi + 1]
    if fsym.startswith("0x"):
        fsym = "d_" + fsym[2:]
    syms = [fsym]
    rest = pool[pool.index("FUN_080604b4") + 1:]
    seq = []
    for p in rest:
        if p.startswith("0x09"):
            seq.append([p, None])
        elif p.startswith("FUN_") and seq and seq[-1][1] is None:
            seq[-1][1] = p
    types = [x[0] for x in seq]
    handlers = [x[1] for x in seq]
    feat[addr] = dict(n=n, matcher=matcher, lines=lines, offs=offs, sym=syms[0] if syms else None, types=types, handlers=handlers, ins=ins)


def emit(a, ft, variant):
    if len(ft["types"]) != 2 or not ft["sym"] or len(ft["offs"]) < 2 or len(ft["lines"]) < 2:
        return None
    if (ft["handlers"][0] is None) != (variant in ("nh", "nhe")) or ft["handlers"][1] is None:
        return None
    moff = [o for o in ft["offs"]][0]
    toff = ft["offs"][1]
    L1, L2 = ft["lines"][0], ft["lines"][1]
    t1, t2 = ["d_" + x[2:] for x in ft["types"]]
    h1, h2 = ft["handlers"]
    s = ft["sym"]
    if ft["ins"][3] == "mov r4,r9":
        pass
    out = []
    out.append("struct M%s { char m_pad[%d]; int m_key[4]; };" % (a, moff))
    out.append("struct D%s {" % a)
    out.append('    void dispatch(M%s *msg) __asm__("FUN_%s");' % (a, a))
    if h1:
        out.append('    void h1(void *m) __asm__("%s");' % h1)
    out.append('    void h2(void *m) __asm__("%s");' % h2)
    out.append("    char m_pad[%d];\n    int m_key;\n};" % toff)
    out.append("bool match%s(void *a, void *b) __asm__(\"%s\");" % (a, ft["matcher"]))
    out.append('extern const char ta%s[] __asm__("%s");' % (a, t1))
    out.append('extern const char tb%s[] __asm__("%s");' % (a, t2))
    out.append("void D%s::dispatch(M%s *msg)" % (a, a))
    out.append("{")
    out.append("    if (!match%s(&msg->m_key, &m_key)) {" % a)
    out.append("        hbAssertFailed(%d, file_%s);" % (L1, s[2:]))
    out.append("        return;")
    out.append("    }")
    if variant == "q":
        out.append("    void *a = msg ? castTo((CMsg *)msg, ta%s) : 0;" % a)
        out.append("    if (a) {\n        h1(a);\n        return;\n    }")
        out.append("    void *b = msg ? castTo((CMsg *)msg, tb%s) : 0;" % a)
        out.append("    if (!b) {\n        hbAssertFailed(%d, file_%s);\n        return;\n    }" % (L2, s[2:]))
        out.append("    h2(b);")
    elif variant == "if":
        out.append("    void *a = 0;\n    if (msg)\n        a = castTo((CMsg *)msg, ta%s);" % a)
        out.append("    if (a) {\n        h1(a);\n        return;\n    }")
        out.append("    void *b = 0;\n    if (msg)\n        b = castTo((CMsg *)msg, tb%s);" % a)
        out.append("    if (!b) {\n        hbAssertFailed(%d, file_%s);\n        return;\n    }" % (L2, s[2:]))
        out.append("    h2(b);")
    elif variant in ("nh", "nhe"):
        out.append("    void *a = msg ? castTo((CMsg *)msg, ta%s) : 0;" % a)
        out.append("    if (a)\n        return;")
        out.append("    void *b = msg ? castTo((CMsg *)msg, tb%s) : 0;" % a)
        out.append("    if (!b) {\n        hbAssertFailed(%d, file_%s);\n        return;\n    }" % (L2, s[2:]))
        out.append("    h2(b);")
    elif variant == "else":
        out.append("    void *a = msg ? castTo((CMsg *)msg, ta%s) : 0;" % a)
        out.append("    if (a) {\n        h1(a);\n        return;\n    }")
        out.append("    void *b = msg ? castTo((CMsg *)msg, tb%s) : 0;" % a)
        out.append("    if (b)\n        h2(b);\n    else\n        hbAssertFailed(%d, file_%s);" % (L2, s[2:]))
    out.append("}")
    return "\n".join(out) + "\n"


def build(items, path):
    syms = sorted({feat[a]["sym"] for a, _ in items})
    body = HEAD + "".join('extern const char file_%s[] __asm__("%s");\n' % (s[2:], s) for s in syms) + "\n"
    body += "\n".join(t for _, t in items)
    open(path, "w").write(body)


remaining = dict(feat)
matched = {}
for variant in ("q", "if", "else", "nh"):
    items = [(a, t) for a, ft in remaining.items() for t in [emit(a, ft, variant)] if t]
    if not items:
        continue
    build(items, "out/dp_try.cc")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/dp_try.cc", None, True)
    out = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
    if "rror" in out and not bad:
        print(variant, "ERR", out[:600])
        continue
    good = [(a, t) for a, t in items if a not in bad]
    print(variant, len(items), len(good))
    for a, t in good:
        matched[a] = t
        del remaining[a]
print("matched", len(matched), "remaining", len(remaining))
build([(a, matched[a]) for a in sorted(matched)], sys.argv[1])
