#!/usr/bin/env python3
"""fam2static37.py <out.cc> <addr>...: single-item event static initializers (08084d7e/08084da2) labelled address - 4."""
import os
import re
import sys

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
text = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
text += 'void evInit(const void *, const void *) __asm__("FUN_08084d7e");\nvoid evFini(const void *) __asm__("FUN_08084da2");\n\n'
for a in sys.argv[2:]:
    t = open(D + "FUN_%s.S" % a).read()
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    pool = [("d_%08x" % int(x, 16)) if x.startswith("0x") else x for x in pool]
    text += 'extern char o%s[] __asm__("%s");\nextern char s%s[] __asm__("%s");\n' % (a, pool[2], a, pool[3])
    text += 'void staticInit%s(int initialize, int priority) __asm__("FUN_%08x");\n\n' % (a, int(a, 16) - 4)
    text += ("void staticInit%s(int initialize, int priority)\n{\n    int k = 0xffff;\n    int g = priority == k && initialize == 1;\n"
             "    if (int c = g)\n        evInit(o%s, s%s);\n    g = priority == k && initialize == 0;\n"
             "    if (int c = g)\n        evFini(o%s);\n}\n\n") % (a, a, a, a)
open(out, "w").write(text)
