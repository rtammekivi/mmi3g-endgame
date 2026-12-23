"""Generate `operator=` of frame-pointer structs that assign a sub-object through an out-of-line operator= and then copy
one int field or a second sub-object: genassigncall.py <out.cc>; keeps functions that match. Run from the repo root in nix develop."""
import contextlib
import glob
import io
import os
import re
import sys

sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */\n"
        "/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */\n")
PRO = ["mov.l r8,@-r15", "cmp/eq r5,r4", "mov.l r9,@-r15", "mov r5,r8", "mov.l r14,@-r15", "mov r4,r9", "sts.l pr,@-r15"]
EPI = ["mov r9,r0", "mov r14,r15", "lds.l @r15+,pr", "mov.l @r15+,r14", "mov.l @r15+,r9", "rts", "mov.l @r15+,r8"]

items = []
for f in sorted(glob.glob(D + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and a not in GEN_ONLY:
        continue
    t = open(f).read()
    if "@function" not in t:
        continue
    ins = [re.sub(r"\s*!.*", "", re.sub(r"^.*?! [0-9a-f]+ ", "", l)) for l in t.split("\n") if l.startswith("\t.short")]
    full = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if ins[:7] != PRO or not ins[7].startswith("bt.s") or ins[8] != "mov r15,r14" or ins[-7:] != EPI:
        continue
    body = full[9:-7]
    m = re.match(r"mov\.l 0x[0-9a-f]+,(r\d+) ! ([0-9a-f]+)", body[0]) if body else None
    if not m:
        continue
    c1 = m.group(2)
    if body[1] != "jsr @" + m.group(1) or body[2] != "nop":
        continue
    rest = body[3:]
    if len(rest) == 2 and re.match(r"mov\.l @\((\d+),r8\),r1$", rest[0]) and re.match(r"mov\.l r1,@\((\d+),r9\)$", rest[1]):
        k = int(re.match(r"mov\.l @\((\d+),r8\),r1$", rest[0]).group(1))
        k2 = int(re.match(r"mov\.l r1,@\((\d+),r9\)$", rest[1]).group(1))
        if k != k2 or k % 4:
            continue
        items.append((a, "A", c1, k))
    elif len(rest) == 6:
        m2 = re.match(r"mov\.l 0x[0-9a-f]+,(r\d+) ! ([0-9a-f]+)", rest[0])
        m3 = re.match(r"add #(\d+),r4$", rest[3])
        m4 = re.match(r"add #(\d+),r5$", rest[5])
        if m2 and rest[1:3] == ["mov r9,r4", "mov r8,r5"] and m3 and m4 and m3.group(1) == m4.group(1) and rest[4] == "jsr @" + m2.group(1):
            items.append((a, "B", c1, int(m3.group(1)), m2.group(2)))


def build(its, path):
    body = ""
    for it in its:
        a, kind, c1, k = it[:4]
        body += "struct A%s {\n    char m[%d];\n    A%s &operator=(const A%s &) __asm__(\"FUN_0%s\");\n};\n" % (a, k, a, a, c1)
        if kind == "A":
            body += "struct S%s {\n    A%s a;\n    int f;\n    S%s &operator=(const S%s &o) __asm__(\"FUN_%s\");\n};\n" % (a, a, a, a, a)
            body += "S%s &S%s::operator=(const S%s &o)\n{\n    if (this != &o) {\n        a = o.a;\n        f = o.f;\n    }\n    return *this;\n}\n\n" % (a, a, a)
        else:
            c2 = it[4]
            if c2 == "804d180":
                body += "struct E%s {\n    int x, y, z;\n};\n" % a
            else:
                body += "struct E%s {\n    char m[12];\n    E%s &operator=(const E%s &) __asm__(\"FUN_0%s\");\n};\n" % (a, a, a, c2)
            body += "struct S%s {\n    A%s a;\n    E%s e;\n    S%s &operator=(const S%s &o) __asm__(\"FUN_%s\");\n};\n" % (a, a, a, a, a, a)
            body += "S%s &S%s::operator=(const S%s &o)\n{\n    if (this != &o) {\n        a = o.a;\n        e = o.e;\n    }\n    return *this;\n}\n\n" % (a, a, a)
    open(path, "w").write(HEAD + body)


build(items, "out/ac_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/ac_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "rror" in out and not bad:
    print(out[:1500])
    sys.exit(1)
good = [i for i in items if i[0] not in bad]
print("tried", len(items), "ok", len(good), "bad", sorted(bad))
build(good, sys.argv[1])
