"""Generate a source with the list conversion methods (clear the list at this+B, append one virtual getter result per element of the list at this+A, return the output list). Offsets, slot and callees come from the asm tree; keeps only functions that match. Run from the repo root inside nix develop: tools/genlistconv.py <out.cc>"""
import glob, re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    addr = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and addr not in GEN_ONLY:
        continue
    t = open(f).read()
    pool = re.findall(r"\.(?:u)?a?long (\w+)", t)
    if len(pool) != 3 or not all(p.startswith("FUN_") for p in pool):
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) != 56 or ins[0] != "mov.l r8,@-r15" or "add #28,r11" not in ins:
        continue
    m = re.search(r"add #(\d+),r12", " ".join(ins))
    s = re.search(r"mov\.l @\((\d+),r1\),r0", " ".join(ins))
    if not (m and s):
        continue
    feat[addr] = (pool, int(m.group(1)), int(s.group(1)) // 4)


def emit(a):
    (rs, at, ap), off, slot = feat[a]
    S = "084a3a10"
    slots = "".join("    virtual int s%d();\n" % i for i in range(slot + 1))
    return """struct El%(a)s {
%(slots)s    int m[2];
};

struct In%(a)s {
    int m_count;
    int m_cap;
    El%(a)s *m_data;
    El%(a)s m_dflt;
    El%(a)s &at(int i) __asm__("%(at)s");
};

struct Out%(a)s {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
    void resize(int n, const int &fill) __asm__("%(rs)s");
    void append(const int &v) __asm__("%(ap)s");
};

struct Host%(a)s {
    Out%(a)s &convert() __asm__("FUN_%(a)s");
    char m_0[%(off)d];
    In%(a)s m_in;
    Out%(a)s m_out;
};

Out%(a)s &Host%(a)s::convert()
{
    int fill = 0;
    m_out.resize(0, fill);
    int i = 0;
    In%(a)s *in = &m_in;
    for (; i < m_in.m_count; i++) {
        int v = in->at(i).s%(slot)d();
        m_out.append(v);
    }
    return m_out;
}
""" % dict(a=a, slots=slots, at=at, rs=rs, ap=ap, off=off, slot=slot)


items = sorted(feat)
for a in items:
    pass
body = FLAGS + "\n".join(emit(a) for a in items)
open("out/cv_try.cc", "w").write(body)
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/cv_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out and not bad:
    print(out[:1500]); sys.exit(1)
good = [a for a in items if a not in bad]
print("tried", len(items), "ok", len(good), "bad", sorted(bad))
open(sys.argv[1], "w").write(FLAGS + "\n".join(emit(a) for a in good))
