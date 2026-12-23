"""Generate the message senders `void f(self, payload...) { msg = newMsg(self, kind); <stores>; send(self, msg); }` that end
in a call of FUN_08093164: genproxysend.py <out.cc> <address file>; interprets the stores after the factory call; keeps
functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split()
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing " + os.environ.get("EXTRA_FLAGS", "") + " "
        "-fno-rerun-cse-after-loop */\n\nstruct CHBProxy {\n    char m_0[16];\n    int m_16;\n};\n\n"
        "void proxySend(CHBProxy *self, char *msg) __asm__(\"FUN_08093164\");\n\n"
        "static inline void putB(char *p, const char &v) { *p = v; }\n"
        "static inline void putW(char *p, const short &v) { *(short *)p = v; }\n\n")


def interp(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    regs = {4: ("self",), 5: ("p", 1), 6: ("p", 2), 7: ("p", 3)}
    stack = {}
    ops = []
    calls = []
    stream = []
    i = 0
    while i < len(ins):
        l = ins[i]
        if l.startswith(("jsr", "jmp", "rts")):
            stream.append((l, ins[i + 1] if i + 1 < len(ins) else "nop"))
            i += 2
        else:
            stream.append((l, None))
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
            return
        m = re.match(r"mov\.l @r(\d+),r(\d+)$", l)
        if m:
            regs[int(m.group(2))] = ("deref", regs.get(int(m.group(1))))
            return
        m = re.match(r"mov\.([bwl]) r(\d+),@r14$", l)
        if m:
            stack[0] = (m.group(1), regs.get(int(m.group(2))))
            return
        m = re.match(r"mov\.([bwl]) @r14,r(\d+)$", l)
        if m and 0 in stack:
            regs[int(m.group(2))] = ("sp", stack[0][1], m.group(1))
            return
        m = re.match(r"mov\.([bwl]) r(\d+),@\((\d+),r(\d+)\)$", l)
        if m:
            b = regs.get(int(m.group(4)))
            if b and b[0] == "msg":
                ops.append(("store", m.group(1), b[1], int(m.group(3)), regs.get(int(m.group(2)))))
            return
        m = re.match(r"add r(\d+),r(\d+)$", l)
        if m:
            va, vb = regs.get(int(m.group(1))), regs.get(int(m.group(2)))
            if va and vb and va[0] == "msg" and vb[0] == "c":
                regs[int(m.group(2))] = ("msg", va[1] + vb[1])
            elif va and vb and va[0] == "c" and vb[0] == "msg":
                regs[int(m.group(2))] = ("msg", va[1] + vb[1])
            return
        m = re.match(r"mov\.([bwl]) r(\d+),@\(r0,r(\d+)\)$", l)
        if m:
            b, k = regs.get(0), regs.get(int(m.group(3)))
            if b and b[0] == "msg" and k and k[0] == "c":
                ops.append(("store", m.group(1), b[1], k[1], regs.get(int(m.group(2)))))
            return
        m = re.match(r"mov\.([bwl]) r(\d+),@r(\d+)$", l)
        if m:
            b = regs.get(int(m.group(3)))
            if b and b[0] == "msg":
                ops.append(("store", m.group(1), b[1], 0, regs.get(int(m.group(2)))))
            return

    n = 0
    for l, ds in stream:
        if ds is None:
            step(l)
            continue
        if l.startswith("rts"):
            break
        step(ds)
        m = re.match(r"j(?:sr|mp) @r(\d+)$", l)
        tgt = regs.get(int(m.group(1))) if m else None
        n += 1
        if n == 1:
            if not tgt or tgt[0] != "c":
                return None
            k = regs.get(5)
            if not k or k[0] != "c" or regs.get(4) != ("self",):
                return None
            calls.append(("new", tgt[1], k[1]))
            regs[0] = ("msg", 0)
            continue
        if not tgt or tgt[0] != "c":
            return None
        if tgt[1] == 0x8093164:
            if regs.get(4) != ("self",) or regs.get(5) != ("msg", 0):
                return None
            return calls[0], ops
        a4 = regs.get(4)
        if a4 and a4[0] == "msg":
            ops.append(("assign", a4[1], tgt[1], regs.get(5)))
            regs[0] = ("ret",)
        else:
            return None
    return None


def emit(a, r):
    (kw, newaddr, kind), ops = r
    plist = {}

    def note(v, ty):
        if v and v[0] == "p":
            plist.setdefault(v[1], ty)
            return True
        return False

    for op in ops:
        v = op[-1]
        if op[0] == "assign":
            if not note(v, "const void *"):
                return None
        else:
            w = op[1]
            if v and v[0] == "deref" and v[1] and v[1][0] == "p" and w == "l":
                plist.setdefault(v[1][1], "const int *")
            elif v and v[0] == "sp" and v[1] and v[1][0] == "p":
                plist.setdefault(v[1][1], {"b": "char", "w": "short", "l": "int"}[v[2]])
            elif v and v[0] == "p" and w == "l":
                plist.setdefault(v[1], "int")
            else:
                return None
    if sorted(plist) != list(range(1, max(plist) + 1)) if plist else False:
        return None
    if plist and max(plist) > 3:
        return None
    params = "".join(", %s p%d" % (plist[i], i) for i in sorted(plist))
    L = ['char *newMsg%s(CHBProxy *self, int kind) __asm__("FUN_0%x");' % (a, newaddr)]
    for op in ops:
        if op[0] == "assign":
            L.append('int assign%s_%x(void *dst, const void *src) __asm__("FUN_0%x");' % (a, op[2], op[2]))
    L.append('void send%s(CHBProxy *self%s) __asm__("FUN_%s");\n' % (a, params, a))
    body = "void send%s(CHBProxy *self%s)\n{\n    char *msg = newMsg%s(self, %d);\n" % (a, params, a, kind)
    bases = {}
    for op in ops:
        if op[0] == "assign":
            body += "    assign%s_%x(msg + %d, p%d);\n" % (a, op[2], op[1], op[3][1])
        else:
            w, base, disp, v = op[1], op[2], op[3], op[4]
            ty = {"b": "char", "w": "short", "l": "int"}[w]
            if v[0] == "deref":
                e = "*p%d" % v[1][1]
            elif v[0] == "sp":
                e = "p%d" % v[1][1]
            else:
                e = "p%d" % v[1]
            if base == 0:
                dst = "msg + %d" % disp
            else:
                if base not in bases:
                    bases[base] = "body%d" % len(bases)
                    body += "    char *%s = msg + %d;\n" % (bases[base], base)
                dst = "%s + %d" % (bases[base], disp)
            if v[0] == "sp" and w != "l":
                body += "    put%s(%s, %s);\n" % ("B" if w == "b" else "W", dst, e)
            else:
                body += "    *(%s *)(%s) = %s;\n" % (ty, dst, e)
    body += "    proxySend(self, msg);\n}\n"
    return "\n".join(L) + "\n" + body


items = []
for a in addrs:
    try:
        r = interp(a)
    except (OSError, StopIteration):
        continue
    if not r:
        continue
    b = emit(a, r)
    if b:
        items.append((a, b))
open(out, "w").write(HEAD + "\n".join(b for _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
open(out + ".all", "w").write(HEAD + "\n".join(b for _, b in items))
good = [x for x in items if x[0] not in bad]
open(out, "w").write(HEAD + "\n".join(b for _, b in good))
open(out + ".bad", "w").write("\n".join(sorted(bad)))
print("parsed", len(items), "matched", len(good), "of", len(addrs))
