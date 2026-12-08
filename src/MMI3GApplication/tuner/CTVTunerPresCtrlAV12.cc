/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti089b9b68 __asm__("d_09d089f8");
extern const char s1089b9b68[] __asm__("s_09719e14");
extern const char s2089b9b68[] __asm__("s_09719e40");
void f089b9b68(char *self) __asm__("FUN_089b9b68");

void f089b9b68(char *self)
{
    CHBTrace trace(&ti089b9b68);
    if (*(int *)(self + 0xc8) == 1)
        trace.info(s1089b9b68);
    else
        trace.info(s2089b9b68);
    (*(void (**)(char *, char *))(*(char **)self + 28))(self, self + 0xc8);
}

extern const CHBTraceInfo ti089ba1c4 __asm__("d_09d089e0");
extern const char s1089ba1c4[] __asm__("s_0971a020");
extern const char s2089ba1c4[] __asm__("s_0971a040");
int a089b9e2c(char *self) __asm__("FUN_089b9e2c");
void f089ba1c4(char *self) __asm__("FUN_089ba1c4");

void f089ba1c4(char *self)
{
    CHBTrace trace(&ti089ba1c4);
    if (a089b9e2c(self) == 1) {
        trace.info(s1089ba1c4);
        (*(void (**)(char *, char *, char *, char *))(*(char **)self + 32))(self, self + 0x98, self + 0xb0, self + 0x80);
    } else {
        trace.info(s2089ba1c4);
    }
}
