/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti083c6564 __asm__("d_09cd9c04");
extern const char m0083c6564[] __asm__("s_094f49a8");
extern const char m1083c6564[] __asm__("s_094f49c8");
int op083c6564(int a, int b, int c) __asm__("FUN_0804af98");
int f083c6564(void *self, int a, int b, int c) __asm__("FUN_083c6564");
int f083c6564(void *self, int a, int b, int c)
{
    CHBTrace t(&ti083c6564);
    t.info(m0083c6564, b, c);
    int r = op083c6564(a, b, c);
    if (r < 0) {
        r = -1;
        t.warning(m1083c6564);
    }
    return r;
}

extern const CHBTraceInfo ti083c65e0 __asm__("d_09cd9bf8");
extern const char m0083c65e0[] __asm__("s_094f49e4");
extern const char m1083c65e0[] __asm__("s_094f4a04");
int op083c65e0(int a, int b, int c) __asm__("FUN_0804a72c");
int f083c65e0(void *self, int a, int b, int c) __asm__("FUN_083c65e0");
int f083c65e0(void *self, int a, int b, int c)
{
    CHBTrace t(&ti083c65e0);
    t.info(m0083c65e0, b, c);
    int r = op083c65e0(a, b, c);
    if (r < 0) {
        r = -1;
        t.warning(m1083c65e0);
    }
    return r;
}
