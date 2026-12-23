"""Generate CHBProxy request methods (track call FUN_08094130, message factory, payload, send FUN_08093164) from the asm
tree: genproxyreq.py <out.cc> (GEN_ONLY = file of addresses). Kinds: assign (payload copied by an assign function at
msg + N), word (one int stored at msg + 56 + M). Keeps only functions that match."""
import re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = open(os.environ["GEN_ONLY"]).read().split()
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing " + os.environ.get("EXTRA_FLAGS", "") + " "
        "-fno-rerun-cse-after-loop */\n\nstruct CHBProxy {\n    char m_0[16];\n    int m_16;\n};\n\n"
        "void proxyTrack(CHBProxy *self, unsigned flags, int id, int a) __asm__(\"FUN_08094130\");\n"
        "void proxySend(CHBProxy *self, char *msg) __asm__(\"FUN_08093164\");\n\n")


def parse(a):
    t = open(d + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    jsr = [i for i, l in enumerate(ins) if l.startswith("jsr")]
    if len(jsr) != 4 and len(jsr) != 3:
        return None
    vals = []
    for j in jsr:
        v = None
        for k in range(j - 1, max(j - 6, -1), -1):
            m = re.match(r"mov\.l 0x[0-9a-f]+,r[01] ! ([0-9a-f]+)$", ins[k])
            if m:
                v = m.group(1)
                break
        vals.append(v)
    fl = next((re.match(r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)$", l).group(1) for l in ins
               if re.match(r"mov\.l 0x[0-9a-f]+,r5 ! 8000", l)), None)
    kk = re.match(r"mov #(-?\d+),r5$", ins[jsr[1] + 1])
    if vals[0] != "8094130" or vals[-1] != "8093164" or fl is None or kk is None:
        return None
    ft = dict(a=a, flags=int(fl, 16), newmsg=vals[1], kind=int(kk.group(1)), ins=ins, jsr=jsr)
    if len(jsr) == 4:
        ft["assign"] = vals[2]
        m = re.match(r"add #(\d+),r4$", ins[jsr[2] + 1])
        if m:
            ft["off"] = int(m.group(1))
        else:
            m = re.match(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", ins[jsr[2] - 1])
            if not m:
                return None
            ft["off"] = int(m.group(1), 16)
        ft["k"] = "assign"
    else:
        body = " ; ".join(ins[jsr[1] + 2:jsr[2]])
        m = re.match(r"mov\.l @r\d+,r1 ; mov r0,r2 ; add #(\d+),r2 ; mov r0,r5 ; mov\.l r1,@\((\d+),r2\) ; mov\.l @\(16,r\d+\),r1 ; "
                     r"mov\.l r1,@\(52,r0\) ; mov\.l \S+,r1", body + " ; mov.l X,r1")
        if not m:
            return None
        ft["k"] = "word"
        ft["off"] = int(m.group(1)) + int(m.group(2))
        ft["base"] = int(m.group(1))
        ft["disp"] = int(m.group(2))
    return ft


def emit(ft):
    a = ft["a"]
    L = ['char *newMsg%s(CHBProxy *self, int kind) __asm__("FUN_0%s");' % (a, ft["newmsg"])]
    if ft["k"] == "assign":
        L.append('int assign%s(void *dst, const void *src) __asm__("FUN_0%s");' % (a, ft["assign"]))
        L.append('int req%s(CHBProxy *self, int a, const void *p) __asm__("FUN_%s");\n' % (a, a))
        body = ("int req%s(CHBProxy *self, int a, const void *p)\n{\n    proxyTrack(self, 0x%x, ++self->m_16, a);\n"
                "    char *msg = newMsg%s(self, %d);\n    assign%s(msg + %d, p);\n    *(int *)(msg + 52) = self->m_16;\n"
                "    proxySend(self, msg);\n    return self->m_16;\n}\n") % (a, ft["flags"], a, ft["kind"], a, ft["off"])
    else:
        L.append('int req%s(CHBProxy *self, int a, const int *p) __asm__("FUN_%s");\n' % (a, a))
        body = ("int req%s(CHBProxy *self, int a, const int *p)\n{\n    proxyTrack(self, 0x%x, ++self->m_16, a);\n"
                "    char *msg = newMsg%s(self, %d);\n    char *body = msg + %d;\n    *(int *)(body + %d) = *p;\n"
                "    *(int *)(msg + 52) = self->m_16;\n    proxySend(self, msg);\n    return self->m_16;\n}\n") % (
                    a, ft["flags"], a, ft["kind"], ft["base"], ft["disp"])
    return "\n".join(L) + "\n" + body


feats = [f for f in (parse(a) for a in GEN_ONLY) if f]
items = [(f["a"], emit(f)) for f in feats]
path = "out/req_try.cc"
open(path, "w").write(HEAD + "\n".join(t for _, t in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(path, None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "rror" in out and not bad:
    print(out[:1500])
    sys.exit(1)
good = [(a, t) for a, t in items if a not in bad]
print("parsed", len(feats), "of", len(GEN_ONLY), "matched", len(good))

def sym(a):
    t = open(d + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    regs = {4: ("self",), 5: ("a",), 6: ("p", 1), 7: ("p", 2)}
    calls = []
    ops = []
    params = {}
    pending = None
    skip = re.compile(r"(mov\.l r\d+,@-r15|sts\.l pr,@-r15|mov r15,r14|mov r14,r15|lds\.l|mov\.l @r15\+|rts|nop)")
    stream = []
    i = 0
    while i < len(ins):
        l = ins[i]
        if l.startswith("jsr") or l.startswith("rts"):
            stream.append((i, l, ins[i + 1] if i + 1 < len(ins) else "nop"))
            i += 2
        else:
            stream.append((i, l, None))
            i += 1

    def step(l):
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m:
            regs[int(m.group(2))] = regs.get(int(m.group(1)))
            return
        m = re.match(r"mov #(-?\d+),r(\d+)$", l)
        if m:
            regs[int(m.group(2))] = ("c", int(m.group(1)))
            return
        m = re.match(r"mov\.[lw] 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            regs[int(m.group(1))] = ("c", int(m.group(2), 16))
            return
        m = re.match(r"add #(-?\d+),r(\d+)$", l)
        if m:
            v = regs.get(int(m.group(2)))
            if v and v[0] == "msg":
                regs[int(m.group(2))] = ("msg", v[1] + int(m.group(1)))
            elif v and v[0] == "c":
                regs[int(m.group(2))] = ("c", v[1] + int(m.group(1)))
            return
        m = re.match(r"add r(\d+),r(\d+)$", l)
        if m:
            v = regs.get(int(m.group(2)))
            c = regs.get(int(m.group(1)))
            if v and v[0] == "msg" and c and c[0] == "c":
                regs[int(m.group(2))] = ("msg", v[1] + c[1])
            return
        m = re.match(r"mov\.l @r(\d+),r(\d+)$", l)
        if m:
            v = regs.get(int(m.group(1)))
            regs[int(m.group(2))] = ("deref", v)
            return
        m = re.match(r"mov\.l @\((\d+),r(\d+)\),r(\d+)$", l)
        if m and regs.get(int(m.group(2))) == ("self",):
            regs[int(m.group(3))] = ("field", int(m.group(1)))
            return
        m = re.match(r"mov\.l @\((\d+),r14\),r(\d+)$", l)
        if m:
            regs[int(m.group(2))] = ("stk", int(m.group(1)))
            return
        m = re.match(r"mov\.l r(\d+),@\((\d+),r(\d+)\)$", l)
        if m:
            b = regs.get(int(m.group(3)))
            v = regs.get(int(m.group(1)))
            if b and b[0] == "msg" and not (v and v[0] == "field"):
                ops.append(("store", b[1], int(m.group(2)), v))
            return
        m = re.match(r"mov\.l r(\d+),@\(r0,r(\d+)\)$", l)
        if m:
            b = regs.get(int(m.group(2)))
            c = regs.get(0)
            if b and b[0] == "msg" and c and c[0] == "c":
                ops.append(("store", b[1], c[1], regs.get(int(m.group(1)))))
            return

    ncall = 0
    for i, l, ds in stream:
        if ds is not None:
            if l.startswith("rts"):
                break
            step(ds)
            m = re.match(r"jsr @r(\d+)$", l)
            tgt = regs.get(int(m.group(1)))
            ncall += 1
            if ncall == 1:
                continue
            if ncall == 2:
                regs[0] = ("msg", 0)
                continue
            if tgt is None or tgt[0] != "c":
                return None
            if tgt[1] == 0x8093164:
                break
            a4 = regs.get(4)
            if a4 and a4[0] == "msg":
                ops.append(("assign", a4[1], tgt[1], regs.get(5)))
                regs[0] = ("ret",)
            else:
                return None
        else:
            if ncall < 2 and not (l.startswith("mov") or l.startswith("add") or l.startswith("sts") or l.startswith("lds")):
                continue
            step(l)
    return ops


def emit2(a, ops, ft):
    plist = {}
    for op in ops:
        v = op[-1]
        if op[0] == "assign":
            if v and v[0] == "p":
                plist[v[1]] = "const void *"
            else:
                return None
        else:
            if v and v[0] == "deref" and v[1] and v[1][0] == "p":
                plist.setdefault(v[1][1], "const int *")
            elif v and v[0] == "p":
                plist.setdefault(v[1], "int")
            else:
                return None
    if not plist or sorted(plist) != list(range(1, max(plist) + 1)) or max(plist) > 2:
        return None
    params = "".join(", %s p%d" % (plist[i], i) for i in sorted(plist))
    L = ['char *newMsg%s(CHBProxy *self, int kind) __asm__("FUN_0%s");' % (a, ft["newmsg"])]
    asg = [op for op in ops if op[0] == "assign"]
    for op in asg:
        L.append('int assign%s_%x(void *dst, const void *src) __asm__("FUN_0%x");' % (a, op[2], op[2]))
    L.append('int req%s(CHBProxy *self, int a%s) __asm__("FUN_%s");\n' % (a, params, a))
    body = "int req%s(CHBProxy *self, int a%s)\n{\n    proxyTrack(self, 0x%x, ++self->m_16, a);\n    char *msg = newMsg%s(self, %d);\n" % (a, params, ft["flags"], a, ft["kind"])
    bases = {}
    for op in ops:
        if op[0] == "assign":
            body += "    assign%s_%x(msg + %d, p%d);\n" % (a, op[2], op[1], op[3][1])
        else:
            if op[1] not in bases:
                bases[op[1]] = "body%d" % len(bases)
                body += "    char *%s = msg + %d;\n" % (bases[op[1]], op[1])
            v = op[3]
            e = ("*p%d" % v[1][1]) if v[0] == "deref" else "p%d" % v[1]
            body += "    *(int *)(%s + %d) = %s;\n" % (bases[op[1]], op[2], e)
    body += "    *(int *)(msg + 52) = self->m_16;\n    proxySend(self, msg);\n    return self->m_16;\n}\n"
    return "\n".join(L) + "\n" + body


def parse2(a):
    t = open(d + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    jsr = [i for i, l in enumerate(ins) if l.startswith("jsr")]
    if len(jsr) < 3:
        return None
    vals = []
    for j in jsr:
        v = None
        for k in range(j - 1, max(j - 6, -1), -1):
            m = re.match(r"mov\.l 0x[0-9a-f]+,r[01] ! ([0-9a-f]+)$", ins[k])
            if m:
                v = m.group(1)
                break
        vals.append(v)
    fl = next((re.match(r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)$", l).group(1) for l in ins
               if re.match(r"mov\.l 0x[0-9a-f]+,r5 ! 8000", l)), None)
    kk = re.match(r"mov #(-?\d+),r5$", ins[jsr[1] + 1])
    if vals[0] != "8094130" or vals[-1] != "8093164" or fl is None or kk is None:
        return None
    ft = dict(a=a, flags=int(fl, 16), newmsg=vals[1], kind=int(kk.group(1)))
    ops = sym(a)
    if not ops:
        return None
    r = emit2(a, ops, ft)
    return (a, r) if r else None


done = {a for a, _ in items}
rest = [a for a in GEN_ONLY if a not in done]
items2 = [x for x in (parse2(a) for a in rest) if x]
path = "out/req_try2.cc"
open(path, "w").write(HEAD + "\n".join(t for _, t in items2))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(path, None, True)
out2 = buf.getvalue()
bad2 = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out2))
if "rror" in out2 and not bad2:
    print(out2[:1500])
    sys.exit(1)
good2 = [(a, t) for a, t in items2 if a not in bad2]
print("phase2 parsed", len(items2), "matched", len(good2))
good += good2
bad |= bad2
open(sys.argv[1], "w").write(HEAD + "\n".join(t for _, t in good))
open(sys.argv[1] + ".bad", "w").write("\n".join(sorted(bad)))
