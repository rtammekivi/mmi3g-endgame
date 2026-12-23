"""Generate the CSGObjectAccessDevice response handlers (assert on msg, resumeRequest, callback through the callbacks vtable, delete msg): genobjaccessresp.py <out.cc> <lo> <hi>."""
import re, sys, os, glob
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
OUT = sys.argv[1]
LO, HI = int(sys.argv[2], 16), int(sys.argv[3], 16)
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file[] __asm__("s_095244e4");

struct CSGObjectAccessDeviceMsg {
    virtual ~CSGObjectAccessDeviceMsg();
    int m_4;
};

struct CSGObjectAccessDeviceCallbacks {
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");
};


"""


def ins_of(a):
    t = open(D + "FUN_%s.S" % a).read()
    return [re.sub(r"^0[0-9a-f]{7} ", "", l.split("! ", 1)[1]) for l in t.split("\n") if l.startswith("\t.short")]


def parse(a):
    ins = ins_of(a)
    n = len(ins)
    txt = "\n".join(ins)
    if "! 806f7f0" not in txt or "! 8084cfc" not in txt:
        return None
    if "! 806fb00" in txt:
        return None
    # saved reg -> param
    first_jsr = next(i for i, l in enumerate(ins) if l.startswith("jsr"))
    pre = ins[:first_jsr]
    r2p = {}
    for l in pre:
        m = re.match(r"mov r([567]),r(\d+)$", l)
        if m and int(m.group(2)) >= 8:
            r2p[int(m.group(2))] = "r" + m.group(1)
        m = re.match(r"mov\.l @\((\d+),r14\),r(\d+)$", l)
        if m:
            r2p[int(m.group(2))] = "s%d" % int(m.group(1))
    # the first-instruction test (tst r7,r7 at pos 2 for 0x848f870): msg
    # assert test
    mt = None
    for i, l in enumerate(ins):
        m = re.match(r"tst r(\d+),r\1$", l)
        if m:
            mt = int(m.group(1))
            break
    if mt is None:
        return None
    # direct param test: tst r7,r7 at start
    msg_param = r2p.get(mt, "r%d" % mt if mt in (5, 6, 7) else None)
    # (the msg is in saved reg mt, which copies a param)
    if msg_param is None:
        return None
    # find the second test (err flag)
    tests = [(i, int(re.match(r"tst r(\d+),r\1$", l).group(1))) for i, l in enumerate(ins) if re.match(r"tst r(\d+),r\1$", l)]
    # err: the test just before 'mov #N,r1' in bf.s
    five = None
    err_param = None
    for i, l in enumerate(ins):
        m = re.match(r"mov #(\d+),r1$", l)
        if m and i > 0 and ins[i - 1].startswith("bf.s"):
            five = int(m.group(1))
            # test before bf.s (maybe a couple of insns back)
            for j in range(i - 2, max(i - 8, 0), -1):
                mm = re.match(r"tst r(\d+),r\1$", ins[j])
                if mm:
                    err_param = r2p.get(int(mm.group(1)))
                    break
                mm = re.match(r"mov\.l @\((\d+),r14\),r1$", ins[j])
                if mm:
                    err_param = "s%d" % int(mm.group(1))
                    break
            break
    val_param = None
    for l in ins:
        m = re.match(r"mov\.l @r(\d+),r1$", l)
        if m and int(m.group(1)) in r2p and r2p[int(m.group(1))] not in (msg_param,):
            val_param = r2p[int(m.group(1))]
    if five is None or err_param is None or val_param is None:
        return None
    line = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", txt)
    if not line:
        return None
    line = int(line.group(1), 16)
    base = re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)\n(?:.*\n)*?.*mov\.l @\(20,r10\),r4", txt)
    base = re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)", txt.split("! 806f7f0")[1])
    base = int(base.group(1), 16)
    slot = None
    for l in ins:
        m = re.match(r"mov\.l @\((\d+),r4\),r1$", l)
        if m:
            slot = int(m.group(1))
    if slot is None:
        slot = 0
        for l in ins:
            if re.match(r"mov\.l @r4,r1$", l):
                slot = 0
    # callback arg setup after the final value store: registers r5,r6,r7
    store = max(i for i, l in enumerate(ins) if l == "mov.l r1,@r14")
    tail = ins[store:]
    cj = next(i for i, l in enumerate(tail) if l.startswith("jsr"))
    setup = tail[:cj + 2]
    args = {}
    for l in setup:
        m = re.match(r"mov r(\d+),r([567])$", l)
        if m:
            args[int(m.group(2))] = m.group(1)
    cb = []
    for r in (5, 6, 7):
        if r in args:
            src = args[r]
            cb.append("code" if src == "14" else r2p.get(int(src), "?"))
    return dict(a=a, msg=msg_param, err=err_param, val=val_param, five=five, line=line, base=base, slot=slot, cb=cb, r2p=r2p)


def emit(p):
    a = p["a"]
    roles = {p["msg"]: "msg", p["err"]: "err", p["val"]: "val"}
    allp = ["r5", "r6", "r7"] + sorted([k for k in set(p["r2p"].values()) if k.startswith("s")], key=lambda s: int(s[1:]))
    used = [x for x in allp if x in roles or x in p["cb"]]
    # parameters in positional order: every param up to the last used one
    nmax = max(allp.index(x) for x in used) + 1
    names = {}
    sig = []
    for i, x in enumerate(allp[:nmax]):
        r = roles.get(x)
        if r == "msg":
            sig.append("CSGObjectAccessDeviceMsg *msg")
            names[x] = "msg"
        elif r == "val":
            sig.append("const int *val")
            names[x] = "val"
        elif r == "err":
            sig.append("int err")
            names[x] = "err"
        else:
            nm = "p%d" % i
            sig.append("int " + nm)
            names[x] = nm
    cbargs = [("&code" if c == "code" else names.get(c, "0")) for c in p["cb"]]
    ptypes = []
    for c in p["cb"]:
        ptypes.append("const int *" if c == "code" else "int")
    off = p["base"] + p["slot"]
    base = p["base"]
    slot = p["slot"]
    body = "typedef void (*Fn%s)(CSGObjectAccessDeviceCallbacks *, %s);\n\n" % (a, ", ".join(ptypes)) + "void CSGObjectAccessDevice::resp%s(%s)\n{\n" % (a, ", ".join(sig))
    body += "    if (msg == 0)\n        hbAssertFailed(%d, file);\n" % p["line"]
    body += "    callbacks()->resumeRequest(msg->m_4);\n"
    body += "    char *vt = *(char **)callbacks() + %d;\n" % base
    body += "    int code = err ? %d : *val;\n" % p["five"]
    body += "    (*(Fn%s *)(vt + %d))(callbacks()%s);\n" % (a, slot, "".join(", " + x for x in cbargs))
    body += "    if (msg)\n        delete msg;\n}\n\n"
    decl = '    void resp%s(%s) __asm__("FUN_%s");\n' % (a, ", ".join(sig), a)
    return decl, body


cands = []
for f in sorted(glob.glob(D + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    v = int(a, 16)
    if not LO <= v < HI:
        continue
    p = parse(a)
    if p:
        cands.append(p)
print(len(cands), "candidates")
good = []
for p in cands:
    decl, body = emit(p)
    src = HEAD + "class CSGObjectAccessDevice {\npublic:\n" + decl + "\nprivate:\n    CSGObjectAccessDeviceCallbacks *callbacks() { return (CSGObjectAccessDeviceCallbacks *)((char *)this + 20); }\n    char m_0[20];\n};\n\n" + body
    open(OUT, "w").write(src)
    ok = clscheck.check(OUT, None, False)
    print(p["a"], ok, p["msg"], p["err"], p["val"], p["cb"])
    if ok:
        good.append((decl, body))
decls = "".join(d for d, b in good)
src = HEAD + "class CSGObjectAccessDevice {\npublic:\n" + decls + "\nprivate:\n    CSGObjectAccessDeviceCallbacks *callbacks() { return (CSGObjectAccessDeviceCallbacks *)((char *)this + 20); }\n    char m_0[20];\n};\n\n" + "".join(b for d, b in good)
if not os.environ.get("KEEP"):
    open(OUT, "w").write(src)
print(len(good), "of", len(cands))
