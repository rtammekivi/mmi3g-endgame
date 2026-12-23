#!/usr/bin/env python3
"""genevt9p.py <out.cc> <addresses file or comma list>: event builders that bump a counter at self+16 and call FUN_08094130 first:
`seq = self[16] + 1; self[16] = seq; send(self, LIT, seq, a); e = mk(self, K); q = e + 56; stores; e[52] = self[16]; post(self, e);
return self[16]`, traced symbolically from the asm. Keeps functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n")
NOISE = re.compile(r"^(mov\.l r\d+,@-r15|mov\.l @r15\+,r\d+|sts\.l pr,@-r15|lds\.l @r15\+,pr|mov r15,r14|mov r14,r15|nop|add #-?\d+,r15|add #-?\d+,r14)$")


def trace(a):
    t = open(D + "FUN_%s.S" % a).read()
    full = [m.group(1).strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]
    reg = {4: ("arg", 0), 5: ("arg", 1), 6: ("arg", 2), 7: ("arg", 3)}
    stores = []
    selfst = []
    calls = []

    def doins(sf):
        s = sf.split(" !")[0].strip()
        m = re.match(r"mov r(\d+),r(\d+)$", s)
        if m:
            reg[int(m.group(2))] = reg.get(int(m.group(1)))
            return True
        m = re.match(r"mov #(-?\d+),r(\d+)$", s)
        if m:
            reg[int(m.group(2))] = ("imm", int(m.group(1)))
            return True
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", sf)
        if m:
            reg[int(m.group(1))] = ("lit", int(m.group(2), 16))
            return True
        m = re.match(r"add #(-?\d+),r(\d+)$", s)
        if m:
            v = reg.get(int(m.group(2)))
            if v is None:
                return False
            k = int(m.group(1))
            if v[0] in ("load",):
                reg[int(m.group(2))] = ("addi", v, k)
            elif v[0] == "ptr":
                reg[int(m.group(2))] = ("ptr", v[1], v[2] + k)
            else:
                reg[int(m.group(2))] = ("ptr", v, k)
            return True
        m = re.match(r"mov\.([bl]) @(?:\((\d+),r(\d+)\)|r(\d+)),r(\d+)$", s)
        if m:
            w, d, b1, b2, dst = m.groups()
            base = reg.get(int(b1 or b2))
            if base is None or base[0] != "arg":
                return False
            reg[int(dst)] = ("load", w, base[1], int(d or 0))
            return True
        m = re.match(r"mov\.([bl]) r(\d+),@(?:\((\d+),r(\d+)\)|r(\d+))$", s)
        if m:
            w, src, d, b1, b2 = m.groups()
            d = int(d or 0)
            base = reg.get(int(b1 or b2))
            sv = reg.get(int(src))
            if base is None or sv is None:
                return False
            if base == ("arg", 0):
                selfst.append((w, d, sv))
                return True
            bb, off = (base[1], base[2]) if base[0] == "ptr" else (base, 0)
            if bb != ("ret",):
                return False
            stores.append((w, off + d, sv, off if base[0] == "ptr" else None))
            return True
        return False

    i = 0
    n = len(full)
    retv = None
    while i < n:
        s = full[i]
        s0 = s.split(" !")[0].strip()
        if NOISE.match(s0):
            i += 1
            continue
        m = re.match(r"jsr @r(\d+)$", s0)
        if m:
            fn = reg.get(int(m.group(1)))
            nxt = full[i + 1] if i + 1 < n else "nop"
            if not NOISE.match(nxt.split(" !")[0].strip()) and not doins(nxt):
                return None
            if fn is None or fn[0] != "lit":
                return None
            calls.append((fn[1], dict(reg), len(selfst)))
            reg[0] = ("ret",)
            i += 2
            continue
        if s0 == "rts":
            i += 1
            continue
        if not doins(s):
            return None
        i += 1
    retv = reg.get(0)
    if len(calls) != 3 or calls[0][0] != 0x8094130 or calls[2][0] != 0x8093164 or calls[1][1].get(5, (None,))[0] != "imm":
        return None
    send, mk, post = calls
    if send[1].get(5, (None,))[0] != "lit" or send[1].get(4) != ("arg", 0) or mk[1].get(4) != ("arg", 0) or post[1].get(4) != ("arg", 0):
        return None
    return send, mk, selfst, stores, retv


def expr(v, params):
    if v[0] == "arg":
        params.setdefault(v[1], "int")
        return "p%d" % v[1]
    if v[0] == "addi":
        return "%s + %d" % (expr(v[1], params), v[2])
    if v[0] == "load":
        w, ai, d = v[1], v[2], v[3]
        if ai == 0:
            return "*(int *)(self + %d)" % d
        if w == "b":
            params[ai] = "const char *"
            return "*(p%d + %d)" % (ai, d) if d else "*p%d" % ai
        params[ai] = "const int *"
        return "p%d[%d]" % (ai, d // 4)
    return None


items = []
for a in addrs:
    try:
        r = trace(a)
    except (OSError, IndexError, KeyError):
        r = None
    if not r:
        continue
    send, mk, selfst, stores, retv = r
    params = {}
    sv6 = send[1].get(6)
    sv7 = send[1].get(7)
    if sv6 is None or sv7 is None or len(selfst) != 1 or selfst[0][0] != "l" or selfst[0][2] != sv6:
        continue
    seq = expr(sv6, params)
    p7 = expr(sv7, params)
    if seq is None or p7 is None:
        continue
    body = "    int seq = %s;\n    *(int *)(self + %d) = seq;\n    send%s(self, 0x%08x, seq, %s);\n" % (seq, selfst[0][1], a, send[1][5][1], p7)
    body += "    char *e = mk%s(self, %d);\n" % (a, mk[1][5][1])
    usebase = [st for st in stores if st[3] is not None]
    bases = {st[3] for st in usebase}
    if len(bases) > 1:
        continue
    if usebase:
        base = bases.pop()
        body += "    int *q = (int *)(e + %d);\n" % base
    ok = True
    for w, off, sv, bs in stores:
        e = expr(sv, params)
        if e is None or w != "l":
            ok = False
            break
        if bs is not None:
            body += "    q[%d] = %s;\n" % ((off - bs) // 4, e)
        else:
            body += "    *(int *)(e + %d) = %s;\n" % (off, e)
    if not ok:
        continue
    body += "    post%s(self, e);\n" % a
    if retv is not None and retv[0] == "load" and retv[2] == 0:
        ret = "int"
        body += "    return *(int *)(self + %d);\n" % retv[3]
    else:
        ret = "void"
    plist = ", ".join(["char *self"] + [("%s%sp%d" % (params.get(i, "int"), "" if params.get(i, "int").endswith("*") else " ", i)) for i in range(1, 4)
                                          if i in params])
    s = ('void send%s(char *, int, int, int) __asm__("FUN_08094130");\nchar *mk%s(char *, int) __asm__("FUN_%08x");\n'
         'void post%s(char *, char *) __asm__("FUN_08093164");\n%s f%s(%s) __asm__("FUN_%s");\n%s f%s(%s)\n{\n%s}\n\n') % (
        a, a, mk[0], a, ret, a, plist, a, ret, a, plist, body)
    items.append((a, s))
open(out, "w").write(HEAD + "".join(s for _, s in items))
if items:
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    res = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
    if "rror" in res and not bad:
        print(res[:2500])
        sys.exit(1)
    open(out, "w").write(HEAD + "".join(s for a, s in items if a not in bad))
    print(out, "items", len(items), "bad", sorted(bad))
