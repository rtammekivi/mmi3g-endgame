"""Generate the CSGExternalMediaPlayerDevCtrl signal delivery functions: genextmediasignal.py <out.cc> <comma separated FUN addresses>."""
import re, sys, os, subprocess
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
ADDRS = sys.argv[2].split(",")
OUT = sys.argv[1]


def ins_of(a):
    t = open(D + "FUN_%s.S" % a).read()
    return [re.sub(r"^0[0-9a-f]{7} ", "", l.split("! ", 1)[1]) for l in t.split("\n") if l.startswith("\t.short")]


def parse(a):
    ins = ins_of(a)
    txt = "\n".join(ins)
    pool = re.findall(r"! ([0-9a-f]+)$", txt, re.M)
    p = {}
    p["trace"] = re.search(r"mov\.l 0x[0-9a-f]+,r5 ! (9d77[0-9a-f]+)", txt).group(1)
    m = re.search(r"mov\.w 0x[0-9a-f]+,r3 ! ([0-9a-f]+)\n(?:.*\n)*?.*add r8,r3", txt)
    first = txt.split("jsr @r1")[1]
    if re.search(r"mov\.w 0x[0-9a-f]+,r3 ! [0-9a-f]+\nmov\.l 0x[0-9a-f]+,r7 ! 9940010", first):
        p["B1"] = int(re.search(r"mov\.w 0x[0-9a-f]+,r3 ! ([0-9a-f]+)\nmov\.l 0x[0-9a-f]+,r7 ! 9940010", first).group(1), 16)
    elif "add #124,r4\nmov.l @(4,r3),r7" in first or re.search(r"mov\.l 0x[0-9a-f]+,r3 ! 9940010\nadd #124,r4", first):
        p["B1"] = 124
    else:
        return None
    offs = re.findall(r"mov\.l @\((\d+),r[34]\),r[12]", first.split("tst")[0])
    offs = [int(x) for x in offs if x != "4"]
    offs = [int(x) for x in re.findall(r"mov\.l @\((\d+),r[34]\),r[12]\n", first.split("tst r1,r1")[0])]
    p["o1"] = min(offs[:3])
    p["ev"] = re.search(r"mov\.l 0x[0-9a-f]+,r1 ! ([0-9a-f]{8})\n(?:mov\.w 0x[0-9a-f]+,r3 ! bc\n)?mov\.l r1,@\(4,r14\)", txt).group(1)
    ls = re.findall(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)\nmov\.l 0x[0-9a-f]+,r5 ! 994001c", txt)
    p["L1"], p["L2"] = int(ls[0], 16), int(ls[1], 16)
    ms = re.findall(r"mov\.l 0x[0-9a-f]+,r5 ! (99[0-9a-f]+)\n(?:mov\.l 0x[0-9a-f]+,r3 ! 804d180|jsr @r1)", txt)
    ms = [x for x in re.findall(r"mov\.l 0x[0-9a-f]+,r5 ! (99[0-9a-f]+)", txt) if x not in ("994001c", "9940010")]
    p["M1"], p["M2"] = ms[0], ms[1]
    p["info"] = ms[2] if len(ms) > 2 else None
    p["pend"] = int(re.findall(r"mov\.w 0x[0-9a-f]+,r9 ! ([0-9a-f]+)", txt)[1], 16)
    if "mov r5,r11" in txt:
        p["ptr"] = True
        seg = txt.split("! 8c75724")[-1].split("jsr @r0")[0] + txt.split("! 8c75724")[-1].split("jsr @r0")[1][:12]
        m1 = re.findall(r"mov #(\d+),r7|mov\.w 0x[0-9a-f]+,r7 ! ([0-9a-f]+)", seg)
        p["len"] = int(m1[0][0]) if m1[0][0] else int(m1[0][1], 16)
    else:
        p["ptr"] = False
        p["len"] = 4
    p["a"] = a
    return p


def emit(p):
    a = p["a"]
    o1 = p["o1"]
    out = []
    out.append("struct CSGExternalMediaPlayerBase%s {\n    char m_0[%d];\n    CSGExternalMediaPlayerKey m_key;\n};\n" % (a, o1))
    return out


def gen(ps):
    head = '''/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

struct CSGExternalMediaPlayerKey {
    long long m_id;
    int m_c;
};

extern const CSGExternalMediaPlayerKey key09940010 __asm__("d_09940010");
extern const char file[] __asm__("s_0994001c");

int deliver(void *target, void *self, const void *a, int len, const int *b) __asm__("FUN_08c75724");

'''
    decl = []
    for p in ps:
        a = p["a"]
        decl.append('extern const CHBTraceInfo trace%s __asm__("d_%s");' % (a, "0" + p["trace"]))
        for k in ("M1", "M2", "info"):
            if p[k]:
                decl.append('extern const char msg%s[] __asm__("s_0%s");' % (p[k], p[k]))
    decl = sorted(set(decl))
    body = head + "\n".join(decl) + "\n\n"
    body += '''struct CSGExternalMediaPlayerBasebc {
    char m_0[48];
    CSGExternalMediaPlayerKey m_key;
};

'''
    for p in ps:
        if p["o1"] == 0:
            continue
        body += "struct CSGExternalMediaPlayerBase%s {\n%s    CSGExternalMediaPlayerKey m_key;\n};\n\n" % (p["a"], ("    char m_0[%d];\n" % p["o1"]) if p["o1"] else "")
    body += "class CSGExternalMediaPlayerDevCtrl {\npublic:\n"
    for p in ps:
        a = p["a"]
        body += '    void signal%s(%s a, const int *b) __asm__("FUN_%s");\n' % (a, "const int *" if p["ptr"] else "int", "0" + a if len(a) == 7 else a)
    body += '    void enqueue(int ev) __asm__("FUN_08f920ec");\n\nprivate:\n'
    body += "    char m_0[144];\n    void *m_target90;\n    void *m_target94;\n"
    zero = sorted({p["B1"] for p in ps if p["o1"] == 0})
    pos = 152
    for z in zero:
        body += "    char m_pad%d[%d];\n    CSGExternalMediaPlayerKey m_p%d;\n" % (z, z - pos, z)
        pos = z + 12
    body += "    CSGExternalMediaPlayerBasebc &basebc() { return *(CSGExternalMediaPlayerBasebc *)((char *)this + 0xbc); }\n"
    for p in ps:
        if p["o1"] == 0:
            continue
        body += "    CSGExternalMediaPlayerBase%s &base%s() { return *(CSGExternalMediaPlayerBase%s *)((char *)this + %d); }\n" % (p["a"], p["a"], p["a"], p["B1"])
    body += "};\n\n"
    for p in ps:
        a = p["a"]
        arg = "a" if p["ptr"] else "&a"
        body += "void CSGExternalMediaPlayerDevCtrl::signal%s(%s a, const int *b)\n{\n" % (a, "const int *" if p["ptr"] else "int")
        body += "    CHBTrace trace(&trace%s);\n" % a
        if p["o1"] == 0:
            body += "    if (key09940010.m_id == m_p%d.m_id && key09940010.m_c == m_p%d.m_c) {\n" % (p["B1"], p["B1"])
        else:
            body += "    if (key09940010.m_id == base%s().m_key.m_id && key09940010.m_c == base%s().m_key.m_c) {\n" % (a, a)
        body += "        if (m_target94 == 0) {\n            hbAssertFailed(%d, file);\n        } else {\n" % p["L1"]
        body += "            int ev = 0x%s;\n" % p["ev"]
        body += "            if (key09940010.m_id == basebc().m_key.m_id && key09940010.m_c == basebc().m_key.m_c) {\n"
        body += "                enqueue(0x%s);\n            } else {\n" % p["ev"]
        body += "                if (deliver(m_target94, (char *)this + 0xec, &ev, 4, b) < 0)\n                    trace.error(msg%s);\n" % p["M1"]
        body += "                *(CSGExternalMediaPlayerKey *)((char *)this + 0xec) = key09940010;\n            }\n        }\n"
        body += "    } else {\n        if (m_target90 == 0) {\n            hbAssertFailed(%d, file);\n        } else {\n" % p["L2"]
        body += "            if (deliver(m_target90, (char *)this + %d, %s, %d, b) < 0)\n                trace.error(msg%s);\n" % (p["pend"], arg, p["len"], p["M2"])
        body += "            *(CSGExternalMediaPlayerKey *)((char *)this + %d) = key09940010;\n" % p["pend"]
        if p["info"]:
            body += "            trace.info(msg%s, *a);\n" % p["info"]
        body += "        }\n    }\n}\n\n"
    return body


ps = []
for a in ADDRS:
    p = parse(a)
    if p is None:
        print("skip", a)
        continue
    ps.append(p)
good = []
for p in ps:
    open(OUT, "w").write(gen([p]))
    ok = clscheck.check(OUT, None, False)
    print(p["a"], ok)
    if ok:
        good.append(p)
open(OUT, "w").write(gen(good if not os.environ.get("ONE") else ps))
print(len(good), "of", len(ps))
