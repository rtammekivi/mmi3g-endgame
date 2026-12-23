#!/usr/bin/env python3
import os, re, sys, glob

ASM = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
OUT = "src/MMI3GApplication/hb/messagePostInst.cc"
SKEL = ["mov.l r8,@-r15", "mov r4,r8", "mov.l r9,@-r15", "mov r5,r9", "mov.l r10,@-r15", "mov r6,r10",
        "mov.l r11,@-r15", "mov r7,r11", "mov.l r14,@-r15", "POOL", "sts.l pr,@-r15", "jsr @r0", "mov r15,r14",
        "mov r0,r1", "add #20,r1", "mov.l r11,@(12,r1)", "mov.l r9,@(8,r1)", "mov.l r10,@(4,r1)",
        "mov.l @(24,r14),r1", "mov.l r8,@(20,r0)", "mov.l r1,@(4,r0)", "mov.l @r0,r1", "mov.l @(12,r1),r1",
        "jsr @r1", "mov r0,r4", "mov r14,r15", "lds.l @r15+,pr", "mov.l @r15+,r14", "mov.l @r15+,r11",
        "mov.l @r15+,r10", "mov.l @r15+,r9", "rts", "mov.l @r15+,r8"]


def parse(path):
    ins = []
    create = None
    for line in open(path):
        m = re.search(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", line)
        if not m:
            continue
        t = m.group(1)
        p = re.match(r"mov\.l 0x[0-9a-f]+,r0 ! ([0-9a-f]+)", t)
        if p:
            create = p.group(1)
            t = "POOL"
        ins.append(t)
    return create if ins == SKEL else None


def main():
    out = ["/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */",
           "",
           "struct CMessagePostData {", "    void *m_0;", "    int m_4;", "    int m_8;", "    int m_12;", "};",
           "", "struct CMessagePost {", "    virtual void v0();", "    virtual void v1();", "    virtual void v2();",
           "    virtual void post();", "    int m_4;", "    char m_8[12];", "    CMessagePostData m_data;", "};"]
    for path in sorted(glob.glob(ASM + "FUN_*.S")):
        create = parse(path)
        if not create:
            continue
        a = os.path.basename(path)[4:12]
        out += ["", "struct C%s {" % a,
                "    CMessagePost *create() __asm__(\"FUN_%s\");" % create.rjust(8, "0"),
                "    void f(int b, int c, int d, const int e) __asm__(\"FUN_%s\");" % a, "};", "",
                "void C%s::f(int b, int c, int d, const int e)" % a, "{",
                "    CMessagePost *m = create();", "    m->m_data.m_0 = this;", "    CMessagePostData &s = m->m_data;",
                "    s.m_8 = b;", "    s.m_4 = c;", "    s.m_12 = d;", "    m->m_4 = e;", "    m->post();", "}"]
    open(OUT, "w").write("\n".join(out) + "\n")


main()
