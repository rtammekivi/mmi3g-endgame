"""Generate the HB stubs' notification-request handlers (kind 0x104 drops a disconnected client's registrations,
0x102/0x101 unregister/register one attribute and send its value): genstubnotifyreq.py <out.cc> [addr ...]; without
addresses it takes every function that calls FUN_0806f5a4 and FUN_080616a4. Keeps functions that match."""
import contextlib
import io
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, "tools")
import clscheck
from classdb import fw, off

BODIES = "layout/MMI3GApplication.hnav.bodies"
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: @SYMS@ */

struct CHBProcess {
    CHBProcess();
    CHBProcess(const CHBProcess &p);
    char m_0[8];
};

struct CHBStubClient {
    CHBStubClient(unsigned id, int state, const CHBProcess &process);
    unsigned m_id;
    int m_state;
    CHBProcess m_process;
};

static inline CHBStubClient anyClient(const int *ids, int i)
{
    CHBProcess process;
    return CHBStubClient(ids[i], -1, process);
}

static inline CHBStubClient anyClient(unsigned id)
{
    CHBProcess process;
    return CHBStubClient(id, -1, process);
}

struct CHBStubClientList {
    int find(const CHBStubClient &client) __asm__("FUN_08060c28");
    int insert(const CHBStubClient &client) __asm__("FUN_080615b8");
    void remove(const CHBStubClient &client) __asm__("FUN_080616a4");
    int m_count;
    char m_4[32];
};

struct CHBData {
    ~CHBData();
    char m_0[8];
};

struct CHBMessage {
};

template <class T> struct CHBField {
    T m_value;
    void set(const T &v) { m_value = v; }
};

struct CNotifyRequest {
    char m_0[20];
    CHBProcess m_sender;
    char m_28[16];
    int m_kind;
    unsigned m_attr;
    CHBProcess sender() const { return m_sender; }
};

"""
SYMS = ["_ZN10CHBProcessC1Ev=0x08072630", "_ZN13CHBStubClientC1EjiRK10CHBProcess=0x080604ec",
        "_ZN10CHBProcessC1ERKS_=0x08072692", "_ZN7CHBDataD1Ev=0x08084da2", "memcpy=0x08049910", "__movstrSI12_i4=0x0804d180"]

CLASS = """@TYPES@struct D@A@ {
@MFIELDS@};

struct M@A@ : CHBMessage {
    void set(const CHBData &d) __asm__("FUN_@SET@");
    char m_0[56];
    D@A@ m_data;
};

@FACTS@
class S@A@ {
public:
@VIRT@    void deliver(CHBMessage *msg) __asm__("FUN_0806ebec");
    void attributesOf(const CHBProcess &p, int *ids, int &n) __asm__("FUN_0806f5a4");
    void notify(const CNotifyRequest &msg) __asm__("FUN_@A@");
    char m_4[12];
    CHBStubClientList m_clients;
@SFIELDS@};

void S@A@::notify(const CNotifyRequest &msg)
{
    int kind = msg.m_kind;
    if (kind == 0x104) {
        int ids[@N@];
        int n = @N@;
        attributesOf(msg.m_sender, ids, n);
        for (int i = 0; i < n; i++) {
            if (m_clients.find(anyClient(ids, i)) < 0)
                last(ids[i]);
        }
        return;
    }
    CHBStubClient client(msg.m_attr, 0, msg.sender());
    CHBStubClient any(anyClient(msg.m_attr));
    if (kind == 0x102) {
        if (m_clients.find(client) >= 0) {
            m_clients.remove(client);
            if (m_clients.find(any) < 0) {
                unsigned id = msg.m_attr;
                last(id);
            }
        }
    }
    if (kind == 0x101) {
        if (m_clients.find(any) < 0) {
            unsigned id = msg.m_attr;
            first(id);
        }
        m_clients.insert(client);
        M@A@ *m = 0;
        switch (msg.m_attr) {
@CASES@        }
        if (m)
            deliver(m);
    }
}

"""
VARIANTS = 2
HEADCALLS = [0x806f5a4, 0x8072630, 0x80604ec, 0x8060c28, 0x8072692, 0x80616a4, 0x80615b8]
TYPES = {"l": ("int", 4), "w": ("short", 2), "b": ("char", 1), "f": ("float", 4)}


def funcs():
    starts, ranges, cur = [], {}, None
    for line in open(BODIES):
        p = line.split()
        if p[0] == "F":
            cur = int(p[1], 16)
            starts.append(cur)
        elif p[0] == "R" and cur is not None:
            ranges.setdefault(cur, []).append((int(p[1], 16), int(p[2], 16)))
    starts.sort()
    return starts, ranges


def disasm(a, e):
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(fw[off(a):off(a) + e - a])
        f.flush()
        o = subprocess.run(["sh4-unknown-linux-gnu-objdump", "-D", "-b", "binary", "-m", "sh4", "-EL",
                            "--adjust-vma=%#x" % a, f.name], capture_output=True, text=True, check=True).stdout
    out = {}
    for l in o.splitlines():
        m = re.match(r"^ +([0-9a-f]+):\t(?:[0-9a-f]{2} ){2}\s*\t(.*)$", l)
        if m:
            out[int(m.group(1), 16)] = m.group(2).strip().replace("\t", " ")
    return out


def slots(ins):
    out, this, vt, cst = [], None, {}, {}
    for x in ins:
        x = x.split("!")[0].strip() if not x.startswith("mov.w") else x
        m = re.match(r"mov r4,(r\d+)$", x)
        if m and this is None:
            this = m.group(1)
        m = re.match(r"mov\.l @(r\d+),(r\d+)$", x)
        if m and m.group(1) == this:
            vt[m.group(2)] = 0
            continue
        if m and m.group(1) in vt:
            out.append(vt[m.group(1)] // 4)
            vt.pop(m.group(2), None)
            continue
        m = re.match(r"mov\.l @\((\d+),(r\d+)\),(r\d+)$", x)
        if m and m.group(2) in vt:
            out.append((vt[m.group(2)] + int(m.group(1))) // 4)
            vt.pop(m.group(3), None)
            continue
        m = re.match(r"mov\.l @\(r0,(r\d+)\),(r\d+)$", x)
        if m and "r0" in vt and m.group(1) in cst:
            out.append((vt["r0"] + cst[m.group(1)]) // 4)
            vt.pop(m.group(2), None)
            continue
        if m and m.group(1) in vt and "r0" in cst:
            out.append((vt[m.group(1)] + cst["r0"]) // 4)
            vt.pop(m.group(2), None)
            continue
        m = re.match(r"add #(-?\d+),(r\d+)$", x)
        if m and m.group(2) in vt:
            vt[m.group(2)] += int(m.group(1))
            continue
        m = re.match(r"add (r\d+),(r\d+)$", x)
        if m and m.group(2) in vt and m.group(1) in cst:
            vt[m.group(2)] += cst[m.group(1)]
            continue
        m = re.match(r"mov\.w 0x[0-9a-f]+,(r\d+)\s*! (?:0x)?([0-9a-f]+)", x)
        if m:
            cst[m.group(1)] = int(m.group(2), 16)
            vt.pop(m.group(1), None)
            continue
        m = re.match(r"\S+ .*,(r\d+)$", x)
        if m:
            vt.pop(m.group(1), None)
            cst.pop(m.group(1), None)
    return out


def imm(x):
    m = re.search(r"! (?:0x)?([0-9a-f]+)\s*$", x)
    if not m:
        raise ValueError(x)
    v = int(m.group(1), 16)
    if x.startswith("mov.w") and v >= 0x8000:
        v -= 0x10000
    return v & 0xffffffff


SEED = {}


def tree(code, pc, v):
    r, t = {0: v & 0xffffffff}, False
    res = tree1(code, pc, r, t)
    if res:
        SEED[res] = {k: x for k, x in r.items() if k >= 8}
    return res


def tree1(code, pc, r, t):
    for _ in range(200):
        x = code.get(pc)
        if x is None:
            return None
        op = x.split()[0]
        if re.match(r"mov\.w 0x[0-9a-f]+,r0\b", x) and code.get(pc + 2) == "braf r0" and code.get(pc + 4) == "nop":
            pc = (pc + 6 + imm(x)) & 0xffffffff
            continue
        if op in ("bt", "bf", "bt.s", "bf.s", "bra"):
            dest = int(x.split()[1], 16)
            take = op == "bra" or (op[:2] == "bt") == t
            slot = op.endswith(".s") or op == "bra"
            if slot:
                y = code.get(pc + 2, "")
                if y != "nop":
                    t2 = step(r, y, t)
                    if t2 is None:
                        if not take:
                            return None
                        return (pc + 2, dest)
                    t = t2
            pc = dest if take else pc + (4 if slot else 2)
            continue
        t2 = step(r, x, t)
        if t2 is None:
            return (None, pc)
        t = t2
        pc += 2
    return None


def exits(code, tgt):
    pc = tgt[0] if tgt[0] is not None else tgt[1]
    x = code.get(pc, "")
    if re.match(r"mov\.w 0x[0-9a-f]+,r7", x) and tgt[0] is None:
        return code.get(pc + 2) == "add r7,r14"
    return re.match(r"add #\d+,r1[45]$", x) is not None or x == "add r7,r14"


def step(r, x, t):
    m = re.match(r"mov\.[lw] 0x[0-9a-f]+,r(\d+)", x)
    if m and m.group(1) != "0":
        r[int(m.group(1))] = imm(x)
        return t
    m = re.match(r"add #(-?\d+),r(\d+)$", x)
    if m and int(m.group(2)) in r:
        r[int(m.group(2))] = (r[int(m.group(2))] + int(m.group(1))) & 0xffffffff
        return t
    m = re.match(r"cmp/(eq|hi|hs|gt|ge) r(\d+),r(\d+)$", x)
    if m and int(m.group(2)) in r and int(m.group(3)) in r:
        a, b = r[int(m.group(3))], r[int(m.group(2))]
        sa, sb = a - (a >> 31 << 32), b - (b >> 31 << 32)
        return {"eq": a == b, "hi": a > b, "hs": a >= b, "gt": sa > sb, "ge": sa >= sb}[m.group(1)]
    m = re.match(r"cmp/eq #(-?\d+),r0$", x)
    if m:
        return r[0] == int(m.group(1)) & 0xffffffff
    return None


def body(code, tgt, this):
    """Symbolic walk of one case body: returns (state, fact, copy) or None."""
    r = {k: ("const", x) for k, x in SEED.get(tgt, {}).items()}
    r[this] = ("this", 0)
    ev = {"state": None, "fact": None, "copy": None, "set": False, "assign": None, "copies": []}
    if tgt[0] is not None and not sym(r, code[tgt[0]], ev):
        return None
    pc = tgt[1]
    n = 0
    pending = None
    while n < 40:
        n += 1
        x = code.get(pc)
        if x is None:
            return None
        if x.startswith("bra"):
            y = code.get(pc + 2)
            if y != "nop" and not y.startswith("tst ") and not sym(r, y, ev):
                return None
            break
        if x.startswith("tst "):
            break
        if x.startswith("jsr"):
            fn = r.get(int(x.split("@r")[1]))
            ev["reg"] = int(x.split("@r")[1])
            y = code.get(pc + 2)
            if not sym(r, y, ev):
                return None
            if not call(r, fn, ev):
                return None
            pc += 4
            continue
        if x.startswith("cmp/eq #"):
            if ev["state"] is None or r.get(0, ("",))[0] != "load":
                return None
            ev["state"] = (r[0][1], int(x.split("#")[1].split(",")[0]))
            pc += 2
            continue
        if re.match(r"b[tf](\.s)? ", x):
            y = code.get(pc + 2) if x.split()[0].endswith(".s") else None
            if y and not sym(r, y, ev):
                return None
            pc = int(x.split()[1], 16) if x.startswith("bt") else pc + (4 if y else 2)
            continue
        if not sym(r, x, ev):
            return None
        pc += 2
    return ev, pc


def sym(r, x, ev):
    x = x.strip()
    m = re.match(r"fmov @(?:\(r0,r(\d+)\)|r(\d+)),fr(\d+)$", x)
    if m:
        x = "mov.f @%s,r%d" % ("(r0,r%s)" % m.group(1) if m.group(1) else "r" + m.group(2), 100 + int(m.group(3)))
    m = re.match(r"fmov fr(\d+),@(?:\(r0,r(\d+)\)|r(\d+))$", x)
    if m:
        x = "mov.f r%d,@%s" % (100 + int(m.group(1)), "(r0,r%s)" % m.group(2) if m.group(2) else "r" + m.group(3))
    m = re.match(r"mov r(\d+),r(\d+)$", x)
    if m:
        r[int(m.group(2))] = r.get(int(m.group(1)))
        return True
    m = re.match(r"add #(-?\d+),r(\d+)$", x)
    if m:
        v = r.get(int(m.group(2)))
        r[int(m.group(2))] = (v[0], v[1] + int(m.group(1))) if v and v[0] in ("this", "msg", "const") else None
        return True
    m = re.match(r"mov\.[lw] 0x[0-9a-f]+,r(\d+)", x)
    if m:
        r[int(m.group(1))] = ("const", imm(x))
        return True
    m = re.match(r"mov #(-?\d+),r(\d+)$", x)
    if m:
        r[int(m.group(2))] = ("const", int(m.group(1)))
        return True
    m = re.match(r"add r(\d+),r(\d+)$", x)
    if m:
        a, b = r.get(int(m.group(1))), r.get(int(m.group(2)))
        if a and b and a[0] == "const" and b[0] in ("this", "msg"):
            r[int(m.group(2))] = (b[0], b[1] + a[1])
            return True
        if a and b and b[0] == "const" and a[0] in ("this", "msg"):
            r[int(m.group(2))] = (a[0], a[1] + b[1])
            return True
        r[int(m.group(2))] = None
        return True
    m = re.match(r"mov\.([lwbf]) @(?:\((\d+),r(\d+)\)|\(r0,r(\d+)\)|r(\d+)),r(\d+)$", x)
    if m:
        if m.group(2):
            base, d = r.get(int(m.group(3))), int(m.group(2))
        elif m.group(4):
            base, c = r.get(int(m.group(4))), r.get(0)
            if not c or c[0] != "const":
                return False
            d = c[1]
        else:
            base, d = r.get(int(m.group(5))), 0
        if not base or base[0] != "this":
            r[int(m.group(6))] = None
            return True
        if ev["state"] is None:
            ev["state"] = True
        r[int(m.group(6))] = ("load", base[1] + d, m.group(1))
        return True
    m = re.match(r"mov\.([lwbf]) r(\d+),@\(r0,r(\d+)\)$", x)
    if m:
        c = r.get(0)
        if not c or c[0] != "const":
            return False
        x = "mov.%s r%s,@(%d,r%s)" % (m.group(1), m.group(2), c[1], m.group(3))
    m = re.match(r"mov\.([lwbf]) r(\d+),@r(\d+)$", x)
    if m:
        x = "mov.%s r%s,@(0,r%s)" % m.groups()
    m = re.match(r"mov\.([lwbf]) r(\d+),@\((-?\d+),r(\d+)\)$", x)
    if m:
        v, base = r.get(int(m.group(2))), r.get(int(m.group(4)))
        if not v or v[0] != "load" or not base or base[0] != "msg" or v[2] != m.group(1):
            return False
        ev["copies"].append((v[1], base[1] + int(m.group(3)), m.group(1), base[1]))
        ev["copy"] = ev["copies"][0]
        return True
    return False


def call(r, fn, ev):
    if not fn or fn[0] != "const":
        for i in range(8):
            r[i] = None
        return True
    if fn[1] in (0x806e900, 0x8084da2):
        ev["set"] |= fn[1] == 0x806e900
        return True
    a4, a5 = r.get(4), r.get(5)
    if ev["fact"] is None:
        if a4 != ("this", 0) or not a5 or a5[0] != "frame":
            pass
        ev["fact"] = fn[1]
        r[0] = ("msg", 0)
        return True
    if a4 and a4[0] == "msg" and a5 and a5[0] == "this" and not ev["assign"] and not ev["copy"]:
        a6 = r.get(6)
        if fn[1] == 0x8049910:
            if not a6 or a6[0] != "const":
                return False
            ev["assign"] = (("memcpy", a6[1]), a5[1], a4[1])
        elif fn[1] == 0x804d180:
            ev["assign"] = (("movstr", 12), a5[1], a4[1])
        else:
            ev["assign"] = (fn[1], a5[1], a4[1])
            ev["void"] = ev.get("reg") != 0
        return True
    return False


def params(a, starts, ranges):
    rs = ranges[a]
    nx = starts[starts.index(a) + 1]
    allcode = disasm(a, nx)
    code = {k: v for k, v in allcode.items() if any(lo <= k < hi for lo, hi in rs)}
    pool = []
    for q in range((a + 3) & ~3, nx, 4):
        if not any(lo <= q < hi for lo, hi in rs) and off(q) is not None:
            pool.append(struct.unpack_from("<I", fw, off(q))[0])
    calls = [p for p in pool if 0x8000000 <= p < 0x9400000]
    if calls[:7] != HEADCALLS and (calls[:5] != HEADCALLS[:5] or not set(HEADCALLS) <= set(calls)):
        return None
    seq = [code[k] for k in sorted(code)]
    ins = [x.split("!")[0].strip() for x in seq]
    this = next(re.match(r"mov r4,(r\d+)$", x).group(1) for x in ins if re.match(r"mov r4,(r\d+)$", x))
    n = next((int(m.group(1)) for m in (re.match(r"mov #(\d+),r1$", x) for x in ins[:30]) if m), None)
    if n is None:
        k = next((i for i, x in enumerate(seq[:30]) if re.match(r"mov\.w 0x[0-9a-f]+,r1\s*! 104$", x)), None)
        m = k is not None and next((re.match(r"add #(-\d+),r1$", x) for x in ins[k + 1:k + 6] if x.startswith("add #-")), None)
        if m:
            n = 0x104 + int(m.group(1))
    sl = slots(seq)
    if n is None or len(sl) < 3 or sl[0] != sl[1] or sl[2] != sl[0] - 1:
        return None
    ks = sorted(code)
    start = next((k for k in ks if re.match(r"mov\.l @\(48,r\d+\),r0$", code[k].split("!")[0].strip())), None)
    if start is None:
        return None
    targets = {}
    for v in [-2] + list(range(0xc0000000, 0xc0000100)):
        t = tree(code, start + 2, v)
        if t is None:
            return None
        if not exits(code, t):
            targets.setdefault(t, []).append(v)
    cases = []
    for t in sorted(targets, key=lambda t: t[1]):
        if len(targets[t]) != 1:
            return None
        b = body(code, t, int(this[1:]))
        if not b:
            return None
        ev = b[0]
        cases.append((targets[t][0], ev))
    return dict(n=n, first=sl[2], cases=cases)


def emit(a, p, variant=0):
    a = "%08x" % a
    names = {3: "    virtual CHBData value();\n", p["first"]: "    virtual void first(const unsigned &id);\n",
             p["first"] + 1: "    virtual void last(const unsigned &id);\n"}
    virt = "".join(names.get(i, "    virtual void vf%d();\n" % i) for i in range(max(p["first"] + 2, 4)))
    facts, cs = {}, ""
    sfields, mfields, types, tys, sizes, voids = [], [], {}, {}, {}, {}
    for k, (v, ev) in enumerate(p["cases"]):
        if ev["fact"] is None:
            return None
        if ev["set"]:
            continue
        if ev["state"] in (None, True):
            return None
        sfields.append((ev["state"][0], "int", "m_s%d" % k, 4))
        if ev["assign"]:
            fn, vo, mf = ev["assign"]
            t = "V%s_%s%d" % (a, fn[0][0], fn[1]) if isinstance(fn, tuple) else "V%s_%08x" % (a, fn)
            sfields.append((vo, t, "m_v%d" % k, fn[1] if isinstance(fn, tuple) else None))
            mfields.append((mf - 56, t, "m_f%d" % k, t))
            tys[k] = t
            types[t] = fn
            voids[t] = ev.get("void", False)
        elif len(ev["copies"]) > 1:
            cp = sorted(ev["copies"])
            vo, mf = cp[0][0], cp[0][1]
            if any(c[2] != "l" or c[0] != vo + 4 * i or c[1] != mf + 4 * i for i, c in enumerate(cp)):
                return None
            t = "V%s_w%d" % (a, len(cp))
            sfields.append((vo, t, "m_v%d" % k, 4 * len(cp)))
            mfields.append((mf - 56, t, "m_f%d" % k, 4 * len(cp)))
            tys[k] = t
            types[t] = ("words", 4 * len(cp))
            sizes[t] = 4 * len(cp)
        elif ev["copy"]:
            vo, mf, sz, sb = ev["copy"]
            t, size = TYPES[sz]
            sfields.append((vo, t, "m_v%d" % k, size))
            mfields.append((mf - 56, t, "m_f%d" % k, size))
            tys[k] = t
        else:
            return None
    offs = sorted(o for o, _, _, _ in sfields)
    for o, t, nme, sz in sfields:
        if t in types:
            nxt = [x for x in offs if x > o]
            size = sz if sz is not None else nxt[0] - o if nxt else None
            if size is None or sizes.setdefault(t, size) != size:
                return None
    def lay(fields, base):
        out, pos, i = "", base, 0
        for o, t, nme, sz in sorted(fields):
            sz = sizes[sz] if isinstance(sz, str) else sz if sz is not None else sizes[t]
            if o < pos:
                return None
            if o > pos:
                out += "    char m_pad%d[%d];\n" % (i, o - pos)
                i += 1
            out += "    %s %s;\n" % (t, nme)
            pos = o + sz
        return out
    sf, mf = lay(sfields, 52), lay(mfields, 0)
    if sf is None or mf is None:
        return None
    mf += "".join("    void set%d(const %s &v) { m_f%d = v; }\n" % (k, t, k) for k, t in sorted(tys.items()))
    tdefs = "".join("struct %s {\n    %s operator=(const %s &o) __asm__(\"FUN_%08x\");\n    char m_0[%d];\n};\n\n"
                    % (t, "void" if voids[t] != bool(variant & 1) else t + " &", t, fn, sizes[t]) for t, fn in sorted(types.items()) if not isinstance(fn, tuple))
    tdefs += "".join("struct %s {\n    %s m_0[%d];\n};\n\n" % (t, "char" if fn[0] == "memcpy" else "int", sizes[t] if fn[0] == "memcpy" else sizes[t] // 4)
                     for t, fn in sorted(types.items()) if isinstance(fn, tuple))
    for k, (v, ev) in enumerate(p["cases"]):
        cname = facts.setdefault(ev["fact"], "create%s_%d" % (a, len(facts)))
        if ev["set"]:
            if v not in (-2, 0xfffffffe):
                return None
            cs += "        case -2:\n            m = %s(this, &client);\n            m->set(value());\n            break;\n" % cname
        else:
            cs += ("        case 0x%08x:\n            if (m_s%d == %d) {\n                m = %s(this, &client);\n"
                   "                m->m_data.set%d(m_v%d);\n            }\n            break;\n" % (v, k, ev["state"][1], cname, k, k))
    fs = "".join("M%s *%s(void *x, const CHBStubClient *c) __asm__(\"FUN_%08x\");\n" % (a, nme, f) for f, nme in facts.items())
    return (CLASS.replace("@A@", a).replace("@N@", str(p["n"])).replace("@VIRT@", virt).replace("@TYPES@", tdefs)
            .replace("@SET@", "0806e900").replace("@FACTS@", fs).replace("@SFIELDS@", sf).replace("@MFIELDS@", mf)
            .replace("@CASES@", cs))


def check(path, items):
    open(path, "w").write(HEAD.replace("@SYMS@", " ".join(SYMS)) + "".join(b for _, b in items))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(path, None, True)
    res = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
    if "rror" in res and not bad:
        sys.exit(res[:3000])
    return bad


def main():
    out = sys.argv[1]
    starts, ranges = funcs()
    if len(sys.argv) > 2:
        addrs = [int(x, 16) for x in sys.argv[2:]]
    else:
        want = struct.pack("<I", 0x806f5a4), struct.pack("<I", 0x80616a4)
        addrs = []
        for i, a in enumerate(starts[:-1]):
            if off(a) is None or off(starts[i + 1]) is None:
                continue
            b = fw[off(a):off(starts[i + 1])]
            if all(w in b for w in want):
                addrs.append(a)
    ps = {}
    for a in addrs:
        try:
            p = params(a, starts, ranges)
        except ValueError:
            p = None
        if p:
            ps[a] = p
    good, tried = [], set()
    for variant in range(VARIANTS):
        items = []
        for a, p in ps.items():
            b = "%08x" % a not in [x[0] for x in good] and emit(a, p, variant)
            if b:
                items.append(("%08x" % a, b))
                tried.add(a)
        if items:
            bad = check(out, items)
            good += [x for x in items if x[0] not in bad]
    good.sort()
    check(out, good)
    print("matched", len(good), "of", len(tried), "generated,", len(addrs), "candidates")


if __name__ == "__main__":
    main()
