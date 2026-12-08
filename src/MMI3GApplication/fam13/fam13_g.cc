/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
extern const CHBTraceInfo ti0873a158 __asm__("d_09cf679c");
extern const char s0873a158[] __asm__("s_095da9cc");
void f0873a158(char *self, char *a) __asm__("FUN_0873a158");
void f0873a158(char *self, char *a)
{
    CHBTrace trace(&ti0873a158);
    if (trace.isEnabled(64)) {
        unsigned x = *(unsigned *)(a + 16);
        unsigned y = *(unsigned *)(a + 20);
        trace.debug(s0873a158, x > y ? x - y : 0);
    }
    char *p = self + 0x16c;
    (*(void (**)(char *))(*(char **)p + 32))(p);
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti0873a1dc __asm__("d_09cf6790");
extern const char s0873a1dc[] __asm__("s_095da9f0");
void f0873a1dc(char *self, char *a) __asm__("FUN_0873a1dc");
void f0873a1dc(char *self, char *a)
{
    CHBTrace trace(&ti0873a1dc);
    if (trace.isEnabled(64)) {
        unsigned x = *(unsigned *)(a + 16);
        unsigned y = *(unsigned *)(a + 20);
        trace.debug(s0873a1dc, x > y ? x - y : 0);
    }
    char *p = self + 0x16c;
    (*(void (**)(char *))(*(char **)p + 40))(p);
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti0873a260 __asm__("d_09cf6784");
extern const char s0873a260[] __asm__("s_095daa18");
void f0873a260(char *self, char *a) __asm__("FUN_0873a260");
void f0873a260(char *self, char *a)
{
    CHBTrace trace(&ti0873a260);
    if (trace.isEnabled(64)) {
        unsigned x = *(unsigned *)(a + 16);
        unsigned y = *(unsigned *)(a + 20);
        trace.debug(s0873a260, x > y ? x - y : 0);
    }
    char *p = self + 0x16c;
    (*(void (**)(char *))(*(char **)p + 48))(p);
}
