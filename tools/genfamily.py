#!/usr/bin/env python3
"""Generate one source from a template for every still-asm function that has the same instruction sequence as the
template's family address. Run in nix develop: genfamily.py <template.cc.in> <out.cc> [--keep-all].
The template starts with `//@family <addr>` lines (one or more families), `//@head <text>` lines for the generated file head,
then the member body; `@@expr@@` is a Python expression over A (address), I<k> (first integer of instruction k), P<k> (pool
entry k, `FUN_`/`d_`/`s_` form) and `S` (list of all pool entries). Only functions that match are kept.
`//@only <addr>...` limits the members to the listed addresses."""
import glob
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb %s*/\n"
        "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c %s*/\n")


def parse(path):
    t = open(path).read()
    if "@function" not in t:
        return None
    ins = []
    for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t):
        ins.append(m.group(1).strip())
    pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)
    pool = [("d_%08x" % int(x, 16)) if x.startswith("0x") else x for x in pool]
    return ins, pool


def sig(ins):
    return tuple(i.split()[0] for i in ins)


def hexcomment(s):
    m = re.search(r"! ([0-9a-f]+)$", s)
    return int(m.group(1), 16) if m else 0


def first_int(s):
    m = re.search(r"-?\d+", re.sub(r"\br\d+\b", "", re.sub(r"0x[0-9a-f]+", "", s.split("!")[0])))
    return int(m.group(0)) if m else 0


def main():
    tpl = open(sys.argv[1]).read()
    out = sys.argv[2]
    fams = re.findall(r"^//@family (\w+)", tpl, re.M)
    extra = "".join(l[len("//@head "):] + " " for l in tpl.split("\n") if l.startswith("//@head "))
    msyms = [l[len("//@msyms "):] for l in tpl.split("\n") if l.startswith("//@msyms ")]
    syms = "".join(l[len("//@syms "):] + " " for l in tpl.split("\n") if l.startswith("//@syms "))
    lines = tpl.split("\n")
    shared = []
    rest = []
    inshared = False
    for l in lines:
        if l.startswith("//@shared-begin"):
            inshared = True
        elif l.startswith("//@shared-end"):
            inshared = False
        elif l.startswith("//@"):
            pass
        elif inshared:
            shared.append(l)
        else:
            rest.append(l)
    body = "\n".join(rest)
    info = {}
    for f in sorted(glob.glob(D + "FUN_*.S")):
        a = os.path.basename(f)[4:12]
        p = parse(f)
        if p:
            info[a] = p
    want = set(sig(info[f][0]) for f in fams)
    rng = [tuple(int(x, 16) for x in r.split("-")) for r in os.environ.get("GEN_RANGES", "0-ffffffff").split(",")]
    members = [a for a in sorted(info) if sig(info[a][0]) in want and any(lo <= int(a, 16) < hi for lo, hi in rng)]
    print(len(members), "members")
    lst = os.environ.get("GEN_LST")
    if lst:
        fresh = set(l.split()[0] for l in open(lst) if len(l.split()) == 2)
        members = [a for a in members if a in fresh]
    only = os.environ.get("GEN_ONLY")
    if only:
        keep = set(open(only).read().split())
        members = [a for a in members if a in keep]
    tonly = re.findall(r"^//@only (.*)", tpl, re.M)
    if tonly:
        keep = set(" ".join(tonly).split())
        members = [a for a in members if a in keep]
    chunks = {}
    for a in members:
        ins, pool = info[a]
        env = {"A": a}
        for k, i in enumerate(ins):
            env["I%d" % k] = first_int(i)
            env["H%d" % k] = hexcomment(i)
        for k, x in enumerate(pool):
            env["P%d" % k] = x
        env["S"] = pool
        env["INS"] = ins
        try:
            chunks[a] = re.sub(r"@@(.*?)@@", lambda m: str(eval(m.group(1), env)), body)
        except Exception:
            continue
    good = dict(chunks)
    msyms_by = {}
    for a in list(good):
        ins, pool = info[a]
        env = {"A": a}
        for k, i in enumerate(ins):
            env["I%d" % k] = first_int(i)
            env["H%d" % k] = hexcomment(i)
        for k, x in enumerate(pool):
            env["P%d" % k] = x
        env["S"] = pool
        env["INS"] = ins
        try:
            msyms_by[a] = " ".join(re.sub(r"@@(.*?)@@", lambda m: str(eval(m.group(1), env)), x) for x in msyms)
        except Exception:
            del good[a]
    head = HEAD % (extra, syms) + "\n".join(shared) + "\n"
    if os.environ.get("KEEPALL"):
        open(out, "w").write(headfor(head, msyms_by, good) + "\n".join(good[a] for a in sorted(good)))
        return
    tmp = os.environ.get("GEN_TMP", "out/to_try.cc")
    for rnd in range(3):
        if not good:
            break
        open(tmp, "w").write(headfor(head, msyms_by, good) + "\n".join(good[a] for a in sorted(good)))
        res = clscheck_names(tmp)
        bad = [a for a in good if "FUN_" + a in res]
        if not bad:
            break
        for a in bad:
            del good[a]
    open(out, "w").write(headfor(head, msyms_by, good) + "\n".join(good[a] for a in sorted(good)))
    print("kept", len(good), "of", len(chunks))
    print(" ".join(sorted(good)))
    print("failed", " ".join(sorted(set(chunks) - set(good))))


def headfor(head, msyms_by, good):
    extra = " ".join(msyms_by[a] for a in sorted(good) if a in msyms_by)
    return head.replace(" */\n", " " + extra + " */\n", 2) if False else head.replace("asmtree-syms: ", "asmtree-syms: " + extra + " ", 1)


def clscheck_names(path):
    import io
    import contextlib
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ok = clscheck.check(path, None, True)
    t = buf.getvalue()
    if "error" in t or (not ok and "differs" not in t):
        print(t[:2000])
        sys.exit(1)
    return set(re.findall(r"differs: (FUN_[0-9a-f]{8})", t))


if __name__ == "__main__":
    main()
