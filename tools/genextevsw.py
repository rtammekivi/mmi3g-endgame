#!/usr/bin/env python3
"""Write the external-media event switches (FUN_085db51c, FUN_085db234): a trace.info/error plus a handler call per
event id in the firmware's block order, one source per switch. Usage: genextevsw.py <out dir>."""
import sys

CASES = [
    (0x200, "085dad1c"), (0x412, "085d39d8"), (0x413, "085d67e0"), (0x430, "085d3a98"), (0x431, "085d4c80"),
    (0x420, "085d9f44"), (0x452, "085d3b70"), (0x450, "085d3cd8"), (0x451, "085d3e0c"), (0x201, "085d54d8"),
    (0x202, "085d54d8"), (0xd21, "085d4d6c"), (0x104, "085d420c"), (0xc00, "085d52d8"), (0xc04, "085d9a80"),
    (0xc02, "085da7e8"), (0xc06, "085d7e40"),
]
STR51C = [0x8f934, 0x8f968, 0x8f99c, 0x8f9d0, 0x8fa04, 0x8fa38, 0x8fa70, 0x8faa0, 0x8fad0, 0x8fafc, 0x8fb30, 0x8fb68,
          0x8fb98, 0x8fbcc, 0x8fc08, 0x8fc40, 0x8fc74]
STR234 = [0x8f53c, 0x8f574, 0x8f5d8, 0x8f610, 0x8f648, 0x8f680, 0x8f6bc, 0x8f6f0, 0x8f724, 0x8f758, 0x8f794, 0x8f7d0,
          0x8f808, 0x8f840, 0x8f880, 0x8f8c0, 0x8f8f8]
HDR = ('/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing '
       '-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n'
       '/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */\n'
       '#include "CHBTrace.h"\n\n')


def gen(fun, info, trace, base, strs, extra):
    o = [HDR, 'extern const CHBTraceInfo t%s __asm__("d_%s");\n' % (fun, trace)]
    for (v, _), s in zip(CASES, strs):
        o.append('extern const char m%s_%x[] __asm__("s_095%x");\n' % (fun, v, s))
    if extra:
        o.append('extern const char x%s[] __asm__("s_0958f5ac");\n' % fun)
    for f in sorted({f for _, f in CASES}):
        o.append('void h%s_%s(char *self) __asm__("FUN_%s");\n' % (fun, f, f))
    o.append('\nvoid f%s(char *self, const char *ev) __asm__("FUN_%s");\n\n' % (fun, fun))
    o.append('void f%s(char *self, const char *ev)\n{\n    CHBTrace trace(&t%s);\n' % (fun, fun))
    o.append('    switch (*(unsigned short *)(ev + 26)) {\n')
    for (v, f), s in zip(CASES, strs):
        o.append('    case 0x%x:\n        trace.%s(m%s_%x);\n        h%s_%s(self);\n' % (v, info, fun, v, fun, f))
        if extra and v == 0x412:
            o.append('        trace.info(x%s, (unsigned char)self[88] - 1);\n' % fun)
            o.append('        __asm__ volatile("" : : "r"(self));\n')
        o.append('        break;\n')
    o.append('    }\n}\n')
    return "".join(o)


if __name__ == "__main__":
    d = sys.argv[1]
    open(d + "/CExtMed46C.cc", "w").write(gen("085db51c", "info", "09ce1a74", 0, STR51C, False))
    open(d + "/CExtMed46D.cc", "w").write(gen("085db234", "error", "09ce19d8", 0, STR234, True))
