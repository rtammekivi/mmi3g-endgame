#!/usr/bin/env python3
"""Write C++ for single-section asm functions of a few fixed shapes built with the HMI flags (empty, constant or
parameter return, one word field load or store), one source per shape, for 'split' lines in a cobjects list.
Functions named in --exclude (exports) are left alone; the build checks the bytes."""
import argparse
import os
import re

HEAD = "/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */\n"
PRO = ["mov.l r14,@-r15", "sts.l pr,@-r15", "mov r15,r14"]
EPI = ["mov r14,r15", "lds.l @r15+,pr", "rts", "mov.l @r15+,r14"]
FIELD = r"(?:@\((\d+),r4\)|@r4())"


def body(ins):
    rest = [i for i in ins if i not in PRO]
    if len(ins) - len(rest) != 3 or rest[-4:] != EPI:
        return None
    return rest[:-4]


def lift(name, ins):
    b = body(ins)
    if b is None:
        return None
    if not b:
        return "empty", "void %s() {}" % name
    if len(b) == 1:
        i = b[0]
        m = re.fullmatch(r"mov #(-?\d+),r0", i)
        if m:
            return "return_const", "int %s() { return %s; }" % (name, m.group(1))
        if i == "mov r4,r0":
            return "return_arg", "void *%s(void *p) { return p; }" % name
        m = re.fullmatch(r"mov\.l %s,r0" % FIELD, i)
        if m:
            return "get_field", "int %s(char *p) { return *(int *)(p + %s); }" % (name, m.group(1) or 0)
        m = re.fullmatch(r"mov\.l r5,%s" % FIELD, i)
        if m:
            return "set_field", "void %s(char *p, int v) { *(int *)(p + %s) = v; }" % (name, m.group(1) or 0)
    if len(b) == 2:
        m = re.fullmatch(r"mov #(-?\d+),r1", b[0])
        n = re.fullmatch(r"mov\.l r1,%s" % FIELD, b[1])
        if m and n:
            return "set_field_const", "void %s(char *p) { *(int *)(p + %s) = %s; }" % (name, n.group(1) or 0, m.group(1))
        m = re.fullmatch(r"add #(-?\d+),r0", b[1])
        if b[0] == "mov r4,r0" and m:
            return "field_addr", "void *%s(char *p) { return p + %s; }" % (name, m.group(1))
    return None


def instructions(path):
    text = open(path).read().split("\n")
    if sum(1 for l in text if l.startswith("\t.section")) != 1:
        return None
    ins = []
    for l in text:
        if l.startswith("\t.short"):
            ins.append(re.sub(r"\s+", " ", l.split("! ", 1)[1].split(" ", 1)[1].split(" !")[0]).strip())
        elif l.startswith("\t.") and not l.startswith(("\t.section", "\t.global", "\t.type")):
            return None
    return ins


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("asm")
    ap.add_argument("outdir")
    ap.add_argument("--exclude", help="file of names to skip")
    args = ap.parse_args()
    skip = set(open(args.exclude).read().split()) if args.exclude else set()
    out = {}
    for seg in sorted(os.listdir(args.asm)):
        d = os.path.join(args.asm, seg)
        if not os.path.isdir(d):
            continue
        for f in sorted(os.listdir(d)):
            name = f[:-2]
            if not f.startswith("FUN_") or name in skip:
                continue
            ins = instructions(os.path.join(d, f))
            c = ins and lift(name, ins)
            if c:
                out.setdefault(c[0], []).append(c[1])
    for shape, funcs in sorted(out.items()):
        path = os.path.join(args.outdir, shape + ".cc")
        old = open(path).read().splitlines()[2:-1] if os.path.exists(path) else []
        lines = sorted(set(old) | set(funcs), key=lambda l: l.split("FUN_")[1])
        with open(path, "w") as f:
            f.write(HEAD + 'extern "C" {\n' + "\n".join(lines) + "\n}\n")
        print(path, len(funcs))


if __name__ == "__main__":
    main()
