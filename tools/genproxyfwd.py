"""Generate the proxy forwarders `if (m_proxy) return m_proxy->req(this, a...); hbAssertFailed(line, file); return 0;` (and the void form) of the Bluetooth presentation controllers for the asm functions in GEN_ONLY with that shape (stub at this + 20, assert line and file string from the pool); tries each argument count and keeps only functions that match. Run from the repo root inside nix develop: GEN_ONLY=<addr list> genproxyfwd.py <out.cc>"""
import re, os, sys, io, contextlib, glob
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */\n"
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    addr = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and addr not in GEN_ONLY:
        continue
    t = open(f).read()
    if "FUN_08084cfc" not in t:
        continue
    pool = re.findall(r"\.u?a?long (\S+)", t)
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) > 40 or "mov.l @(20,r4),r4" not in ins:
        continue
    line = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", t)
    strs = [p for p in pool if p.startswith("s_")]
    tg = [p for p in pool if p.startswith("FUN_") and p not in ("FUN_08084cfc",)]
    if not line or len(strs) != 1 or len(tg) != 1:
        continue
    feat[addr] = (int(line.group(1), 16), strs[0], tg[0])


def emit(a, n, kind):
    line, s, tg = feat[a]
    args = "".join(", int a%d" % i for i in range(n))
    call = "".join(", a%d" % i for i in range(n))
    P, C = "P" + a, "C" + a
    if kind == "int":
        body = "    if (m_proxy)\n        return m_proxy->req(this%s);\n    hbAssertFailed(%d, file%s);\n    return 0;\n" % (call, line, a)
        ret = "int"
    elif kind == "vbare":
        body = "    if (m_proxy == 0)\n        hbAssertFailed(%d, file%s);\n    else\n        m_proxy->req(%s);\n" % (line, a, call[2:])
        ret = "void"
    else:
        body = "    if (m_proxy == 0)\n        hbAssertFailed(%d, file%s);\n    else\n        m_proxy->req(this%s);\n" % (line, a, call)
        ret = "void"
    return """extern const char file%(a)s[] __asm__("%(s)s");

struct %(C)s;

struct %(P)s {
    %(ret)s req(%(reqargs)s) __asm__("%(tg)s");
};

struct %(C)s {
    %(ret)s fwd(%(args2)s) __asm__("FUN_%(a)s");
    char m_0[20];
    %(P)s *m_proxy;
};

%(ret)s %(C)s::fwd(%(args2)s)
{
%(body)s}
""" % dict(a=a, s=s, C=C, P=P, ret=ret, args=args, reqargs=(args[2:] if kind == 'vbare' else C + ' *l' + args), args2=args[2:], tg=tg, body=body)


def build(sel, path):
    body = HEAD + '#include "CHBTrace.h"\nvoid hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");\n\n'
    body += "\n".join(emit(a, n, k) for a, (n, k) in sorted(sel.items()))
    open(path, "w").write(body)


VARS = [(n, k) for k in ("int", "void", "vbare") for n in (0, 1, 2, 3, 4)]
remaining = set(feat)
matched = {}
for v in VARS:
    if not remaining:
        break
    build({a: v for a in remaining}, "out/pf_try.cc")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/pf_try.cc", None, True)
    out = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
    if "rror" in out and not bad:
        print(v, out[:1200]); continue
    for a in sorted(remaining - bad):
        matched[a] = v
    remaining = bad & remaining
    print(v, "matched so far", len(matched))
print("remaining", sorted(remaining))
build(matched, sys.argv[1])
