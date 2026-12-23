"""Generate stream writers and readers of counted lists with fixed-size elements (count via FUN_0806232e / FUN_08062310, default element, resize): genstreamlist.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n"
WRITE = """struct E@A@ { char m[@S@]; };
class S@A@ {
public:
    S@A@ &operator<<(const int &v) __asm__("FUN_0806232e");
    S@A@ &operator<<(const E@A@ &v) __asm__("FUN_@F@");
};
struct L@A@ {
    int m_count;
    int m_capacity;
    E@A@ *m_data;
    E@A@ m_default;
};
S@A@ &fn@A@(const L@A@ &l, S@A@ &s) __asm__("FUN_@A@");
S@A@ &fn@A@(const L@A@ &l, S@A@ &s)
{
    int n = l.m_count;
    s << n << l.m_default;
    for (int i = 0; i < l.m_count; i++)
        s << l.m_data[i];
    return s;
}

"""
READ = """struct E@A@ { char m[@S@]; };
class S@A@ {
public:
    S@A@ &operator>>(int &v) __asm__("FUN_08062310");
    S@A@ &operator>>(E@A@ &v) __asm__("FUN_@F@");
};
struct L@A@ {
    int m_count;
    int m_capacity;
    E@A@ *m_data;
    E@A@ m_default;
    void resize(int n) __asm__("FUN_@R@");
};
S@A@ &fn@A@(L@A@ &l, S@A@ &s) __asm__("FUN_@A@");
S@A@ &fn@A@(L@A@ &l, S@A@ &s)
{
    int n = 0;
    s >> n >> l.m_default;
    l.resize(n);
    for (int i = 0; i < n; i++)
        s >> l.m_data[i];
    l.m_count = n;
    return s;
}

"""
items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    m = next((re.match(r"add #(\d+),r[89]$", l) for l in ins if re.match(r"add #(\d+),r[89]$", l)), None)
    if not m or not all(p.startswith("FUN_") for p in pool):
        continue
    stride = int(m.group(1))
    if len(pool) == 2 and pool[0] == "FUN_0806232e":
        b = WRITE.replace("@F@", pool[1][4:])
    elif len(pool) == 3 and pool[0] == "FUN_08062310":
        b = READ.replace("@F@", pool[1][4:]).replace("@R@", pool[2][4:])
    else:
        continue
    b = b.replace("@A@", a).replace("@S@", str(stride))
    items.append((a, b))
open(out, "w").write(HEAD + "".join(b for _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(out, "w").write(HEAD + "".join(b for _, b in good))
print("matched", len(good), "of", len(items))
