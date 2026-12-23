#!/usr/bin/env python3
"""Generate static initializers that call any helpers with literal arguments (`priority == 0xffff && initialize ==
1/0` guards): genstaticany.py <out.cc> <address list>. Each call takes the r4-r7 values loaded since the previous
call; a guard is recomputed at every `movt`, initialize == 1 after `cmp/eq #1,r0` and 0 after a `tst`; keeps the
functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop */\n")


def hexv(tok):
    if tok.startswith("0x"):
        return int(tok[2:], 16)
    return int(tok[-8:], 16)


def name(tok):
    if tok.startswith("0x"):
        return "d_%08x" % int(tok, 16)
    return tok


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    if "@function" not in t:
        return None
    pool = {}
    for m in re.finditer(r"\.(?:u)?a?long (\S+)", t):
        tok = m.group(1)
        pool[hexv(tok)] = name(tok)
    if 0xffff not in pool:
        return None
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    first = re.search(r"\.short 0x[0-9a-f]{4}\t! ([0-9a-f]{8}) (.*)", t)
    lab = a if first.group(2).startswith("mov.l r8,@-r15") else "%08x" % (int(a, 16) - 4)
    calls = []
    regs = {}
    kind = None
    cmpk = None
    guard = None
    fresh = False
    skip = -1
    for i, l in enumerate(ins):
        if i == skip:
            continue
        if l == "cmp/eq #1,r0":
            cmpk = 1
        elif re.match(r"tst (r\d+),\1$", l):
            cmpk = 0 if l != guard else None
        elif re.match(r"cmp/eq r\d+,r\d+$", l):
            cmpk = "k"
        elif l.startswith("movt "):
            if cmpk in (0, 1):
                kind = cmpk
                fresh = True
            elif cmpk == "k" and kind is not None:
                fresh = True
        m = re.match(r"and r\d+,(r\d+)$", l)
        if m:
            guard = "tst %s,%s" % (m.group(1), m.group(1))
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d) ! ([0-9a-f]+)$", l)
        if m:
            regs[int(m.group(1))] = ("L", int(m.group(2), 16))
            continue
        m = re.match(r"mov #(-?\d+),r([4-7])$", l)
        if m:
            regs[int(m.group(2))] = ("I", int(m.group(1)))
            continue
        if l in ("jsr @r1", "jmp @r1"):
            fn = regs.get(1)
            if not fn or fn[0] != "L" or kind is None:
                return None
            r2 = dict(regs)
            if i + 1 < len(ins):
                m = re.match(r"mov #(-?\d+),r([4-7])$", ins[i + 1])
                if m:
                    r2[int(m.group(2))] = ("I", int(m.group(1)))
                    skip = i + 1
                m = re.match(r"mov\.l 0x[0-9a-f]+,r([4-7]) ! ([0-9a-f]+)$", ins[i + 1])
                if m:
                    r2[int(m.group(1))] = ("L", int(m.group(2), 16))
                    skip = i + 1
            args = []
            for r in range(4, 8):
                if r not in r2:
                    break
                args.append(r2[r])
            if len(args) != len([r for r in r2 if 4 <= r <= 7]):
                return None
            calls.append((fn[1], args, kind, fresh))
            fresh = False
            regs = {k: v for k, v in regs.items() if k > 7}
    if not calls:
        return None
    return lab, calls, pool


def gen(a, r):
    lab, calls, pool = r
    decl = []
    protos = {}
    vars_ = {}
    body = ""
    for fn, args, kind, fresh in calls:
        if fresh:
            body += "    g = priority == k && initialize == %d;\n" % kind
        al = []
        ty = []
        for knd, v in args:
            if knd == "I":
                al.append(str(v))
                ty.append("int")
            elif not 0x08000000 <= v < 0x0a000000:
                al.append("%#x" % v)
                ty.append("unsigned int")
            else:
                if v not in pool:
                    return None
                if v not in vars_:
                    vars_[v] = "x%s_%d" % (a, len(vars_))
                    decl.append('extern char %s[] __asm__("%s");\n' % (vars_[v], pool[v]))
                al.append(vars_[v])
                ty.append("const void *")
        if fn not in pool:
            return None
        pn = "cb%s_%x_%s" % (a, fn, "".join({"int": "i", "unsigned int": "u"}.get(t, "p") for t in ty))
        protos[pn] = 'void %s(%s) __asm__("%s");\n' % (pn, ", ".join(ty), pool[fn])
        body += "    if (int c = g)\n        %s(%s);\n" % (pn, ", ".join(al))
    text = "".join(decl) + "".join(protos.values())
    text += 'void staticInit%s(int initialize, int priority) __asm__("FUN_%s");\n\n' % (a, lab)
    text += "void staticInit%s(int initialize, int priority)\n{\n    int k = 0xffff;\n    int g;\n%s}\n\n" % (a, body)
    return lab, text


def check(out, items):
    good = items
    for _ in range(3):
        if not good:
            break
        open(out, "w").write(HEAD + "".join(b for _, _, b in good))
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check(out, None, True)
        res = buf.getvalue()
        bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
        if "rror" in res and not bad:
            print(res[:1500])
            sys.exit(1)
        if not bad:
            break
        good = [x for x in good if x[1] not in bad]
    return good


def main():
    out = sys.argv[1]
    addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
    items = []
    parsed = {}
    for a in addrs:
        try:
            r = parse(a)
        except OSError:
            continue
        if not r:
            continue
        parsed[a] = r
        g = gen(a, r)
        if g:
            items.append((a, g[0], g[1]))
    if os.environ.get("KEEPALL"):
        open(out, "w").write(HEAD + "".join(b for _, _, b in items))
        return
    good = check(out, items)
    done = set(x[0] for x in good)
    retry = []
    for a, lab, _ in items:
        if a in done:
            continue
        other = a if lab != a else "%08x" % (int(a, 16) - 4)
        g = gen(a, (other,) + parsed[a][1:])
        if g:
            retry.append((a, g[0], g[1]))
    good += check(out, retry)
    open(out, "w").write(HEAD + "".join(b for _, _, b in sorted(good)))
    print("matched", len(good), "of", len(items))
    print("failed", " ".join(sorted(set(x[0] for x in items) - set(x[0] for x in good))))


if __name__ == "__main__":
    main()
