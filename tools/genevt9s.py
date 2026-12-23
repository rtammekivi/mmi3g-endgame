#!/usr/bin/env python3
"""genevt9s.py <out-prefix> <addresses file or comma list>: straight-line event builders `e = mk(self, K); stores...; post(self, e)`
traced symbolically from the asm (stores in asm order, arguments dereferenced as the loads show). Writes <prefix>.cc (tail post) and
<prefix>_ns.cc (-fno-optimize-sibling-calls); keeps functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
prefix = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping %s-fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n")
NOISE = re.compile(r"^(mov\.l r\d+,@-r15|mov\.l @r15\+,r\d+|sts\.l pr,@-r15|lds\.l @r15\+,pr|mov r15,r14|mov r14,r15|nop|add #-?\d+,r15|add #-?\d+,r14)$")


def trace(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [m.group(1).strip().split(" !")[0].strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]
    lits = [m.group(1) for m in re.finditer(r"mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)", t)]
    full = [m.group(1).strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]
    reg = {4: ("arg", 0), 5: ("arg", 1), 6: ("arg", 2), 7: ("arg", 3)}
    stores = []
    uses = {}
    calls = []
    i = 0
    n = len(full)
    tail = False

    def val(r):
        return reg.get(r)

    def doins(s):
        sf = s
        s = s.split(" !")[0].strip()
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
            if v[0] == "ptr":
                reg[int(m.group(2))] = ("ptr", v[1], v[2] + int(m.group(1)))
            else:
                reg[int(m.group(2))] = ("ptr", v, int(m.group(1)))
            return True
        m = re.match(r"mov\.([bl]) @(?:\((\d+),r(\d+)\)|r(\d+)),r(\d+)$", s)
        if m:
            w, d, b1, b2, dst = m.groups()
            b = int(b1 or b2)
            d = int(d or 0)
            base = reg.get(b)
            if base is None or base[0] != "arg":
                return False
            reg[int(dst)] = ("load", w, base[1], d)
            return True
        m = re.match(r"mov\.([bl]) r(\d+),@(?:\((\d+),r(\d+)\)|r(\d+))$", s)
        if m:
            w, src, d, b1, b2 = m.groups()
            b = int(b1 or b2)
            d = int(d or 0)
            base = reg.get(b)
            if base is None:
                return False
            if base[0] == "ptr":
                bb, off = base[1], base[2]
            else:
                bb, off = base, 0
            if bb != ("ret",):
                return False
            sv = reg.get(int(src))
            if sv is None:
                return False
            stores.append((w, off + d, sv))
            return True
        return False

    while i < n:
        s = full[i]
        if NOISE.match(s.split(" !")[0].strip()) or s.startswith("mov.l r") and "@-r15" in s:
            i += 1
            continue
        s0 = s.split(" !")[0].strip()
        m = re.match(r"jsr @r(\d+)$", s0) or re.match(r"jmp @r(\d+)$", s0)
        if m:
            fn = reg.get(int(m.group(1)))
            istail = s0.startswith("jmp")
            nxt = full[i + 1] if i + 1 < n else "nop"
            if not NOISE.match(nxt.split(" !")[0].strip()):
                if nxt != "nop" and not doins(nxt):
                    if os.environ.get('DBG'):
                        print('FAILSLOT', a, nxt)
                    return None
            if fn is None or fn[0] != "lit":
                return None
            calls.append((fn[1], dict(reg)))
            reg[0] = ("ret",)
            i += 2
            if istail:
                tail = True
                break
            continue
        if s0 == "rts":
            i += 1
            continue
        if not doins(s):
            if os.environ.get('DBG'):
                print('FAIL', a, s0)
            return None
        i += 1
    if len(calls) != 2 or calls[1][0] != 0x8093164 or calls[0][1].get(5, (None,))[0] != "imm" or calls[0][1].get(4) != ("arg", 0):
        return None
    c1, c2 = calls
    if c2[1].get(5) != ("ret",) and c2[1].get(5) != ("ptr", ("ret",), 0):
        pass
    if c2[1].get(4) != ("arg", 0):
        return None
    return c1[0], c1[1][5][1], stores, tail


def expr(v, params):
    if v[0] == "arg":
        params.setdefault(v[1], "int")
        return "p%d" % v[1]
    if v[0] == "load":
        w, ai, d = v[1], v[2], v[3]
        if w == "b":
            params[ai] = "const char *"
            return "*(p%d + %d)" % (ai, d) if d else "*p%d" % ai
        params[ai] = "const int *"
        return "p%d[%d]" % (ai, d // 4)
    return None


results = {"": [], "ns": []}
for a in addrs:
    try:
        r = trace(a)
    except (OSError, IndexError, KeyError):
        r = None
    if not r:
        continue
    mk, k, stores, tail = r
    params = {}
    body = ""
    ok = True
    merged = []
    j = 0
    while j < len(stores):
        w, off, sv = stores[j]
        if (j + 1 < len(stores) and w == "l" and stores[j + 1][0] == "l" and stores[j + 1][1] == off + 4 and sv[0] == "load"
                and stores[j + 1][2][0] == "load" and sv[1] == "l" and stores[j + 1][2][1] == "l" and stores[j + 1][2][2] == sv[2]
                and stores[j + 1][2][3] == sv[3] + 4 and sv[3] % 8 == 0):
            merged.append(("q", off, sv))
            j += 2
            continue
        merged.append((w, off, sv))
        j += 1
    for w, off, sv in merged:
        if w == "q":
            params[sv[2]] = "const long long *"
            body += "    *(long long *)(e + %d) = *(const long long *)((const char *)p%d + %d);\n" % (off, sv[2], sv[3])
            continue
        e = expr(sv, params)
        if e is None:
            ok = False
            break
        if w == "b":
            body += "    e[%d] = %s;\n" % (off, e)
        else:
            body += "    *(int *)(e + %d) = %s;\n" % (off, e)
    if not ok or not stores:
        continue
    plist = ", ".join(["char *self"] + [("%s%sp%d" % (params.get(i, "int"), "" if params.get(i, "int").endswith("*") else " ", i)) for i in range(1, 4) if i in params])
    s = ('char *mk%s(char *, int) __asm__("FUN_%08x");\nvoid post%s(char *, char *) __asm__("FUN_08093164");\n'
         'void f%s(%s) __asm__("FUN_%s");\nvoid f%s(%s)\n{\n    char *e = mk%s(self, %d);\n%s    post%s(self, e);\n}\n\n') % (
        a, mk, a, a, plist, a, a, plist, a, k, body, a)
    results["" if tail else "ns"].append((a, s))
for key, items in results.items():
    out = prefix + ("_ns" if key else "") + ".cc"
    head = HEAD % ("-fno-optimize-sibling-calls " if key else "")
    open(out, "w").write(head + "".join(s for _, s in items))
    if not items:
        continue
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    res = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
    if "rror" in res and not bad:
        print(res[:2500])
        sys.exit(1)
    open(out, "w").write(head + "".join(s for a, s in items if a not in bad))
    print(out, "items", len(items), "bad", sorted(bad))
