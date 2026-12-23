#!/usr/bin/env python3
"""genstaticcalls.py <out.cc> <addresses file or comma list>: static initializers whose init and fini parts are plain
guarded calls with literal arguments (one condition recompute per part). Keeps functions that match."""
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


def sym(v):
    if 0x8000000 <= v < 0x93caf60:
        return "FUN_%08x" % v
    return "d_%08x" % v


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if not pool or pool[0] != "0x0000ffff":
        return None
    raw = [l for l in t.split("\n") if l.startswith("\t.short")]
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in raw]
    first = ins[0]
    lab = a if first.startswith("mov.l r8,@-r15") else "%08x" % (int(a, 16) - 4)
    calls = []
    regs = {}
    fini = False
    nm = 0
    pend = None
    i = 0
    while i < len(ins):
        s = ins[i]
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", s)
        if m and int(m.group(1)) in (1, 4, 5, 6):
            regs[int(m.group(1))] = int(m.group(2), 16)
        m = re.match(r"mov #(-?\d+),r(\d+)$", s)
        if m and int(m.group(2)) in (5, 6):
            regs[int(m.group(2))] = int(m.group(1))
        if s == "movt r8":
            nm += 1
            fini = nm >= 2
        if s.startswith("jsr @r1") or s.startswith("jmp @r1"):
            nxt = ins[i + 1]
            m = re.match(r"mov #(-?\d+),r(\d+)$", nxt)
            if m and int(m.group(2)) in (5, 6):
                regs[int(m.group(2))] = int(m.group(1))
            m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", nxt)
            if m and int(m.group(1)) in (4, 5, 6):
                regs[int(m.group(1))] = int(m.group(2), 16)
            fn = regs.get(1)
            args = [regs[r] for r in (4, 5, 6) if r in regs]
            if 6 in regs and 5 not in regs:
                return None
            calls.append((fini, fn, args))
            regs = {}
            if s.startswith("jmp"):
                break
            i += 1
        i += 1
    if not calls or any(c[1] is None for c in calls):
        return None
    return lab, calls


items = []
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if not r:
        continue
    lab, calls = r
    decl = {}
    ext = {}
    body = ""
    for fini, fn, args in calls:
        types = []
        names = []
        for j, v in enumerate(args):
            if j == 0 or (j == 1 and v >= 0x8000000):
                if v < 0x100:
                    types.append("int")
                    names.append(str(v))
                    continue
                n = "x%s_%08x" % (a, v)
                kind = "const char" if v < 0x09a2acd4 else "char"
                ext[n] = 'extern %s %s[] __asm__("%s");\n' % (kind, n, ("s_%08x" % v) if v < 0x09a2acd4 and v >= 0x0950000 else sym(v))
                types.append("const void *")
                names.append(n)
            else:
                types.append("int")
                names.append(str(v))
        f = "c%s_%08x" % (a, fn)
        decl[f] = "void %s(%s) __asm__(\"FUN_%08x\");\n" % (f, ", ".join(types), fn)
        body += "    if (int c = g)\n        %s(%s);\n" % (f, ", ".join(names))
    parts = body
    pre = "".join(ext.values()) + "".join(sorted(decl.values()))
    pre += 'void staticInit%s(int initialize, int priority) __asm__("FUN_%s");\n\n' % (a, lab)
    s = pre + "void staticInit%s(int initialize, int priority)\n{\n    int k = 0xffff;\n" % a
    cur = None
    for (fini, fn, args), chunk in zip(calls, parts.split("    if (int c = g)\n")[1:]):
        if cur != fini:
            s += ("    int g = priority == k && initialize == %d;\n" if cur is None else "    g = priority == k && initialize == %d;\n") % (0 if fini else 1)
            cur = fini
        s += "    if (int c = g)\n" + chunk
    s += "}\n\n"
    items.append((a, lab, s))
open(out, "w").write(HEAD + "".join(b for _, _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = items if os.environ.get("ALL") else [x for x in items if x[1] not in bad]
open(out, "w").write(HEAD + "".join(b for _, _, b in good))
print("matched", len(good), "of", len(items), "bad", sorted(x[0] for x in items if x[1] in bad))
