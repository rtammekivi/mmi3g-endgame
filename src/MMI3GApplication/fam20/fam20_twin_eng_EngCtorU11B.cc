/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBClientBase.h"
#include "CHBTrace.h"

void base0893d4b8(char *) __asm__("FUN_08953b10");
void subA0893d4b8(char *) __asm__("FUN_091b957c");
void subB0893d4b8(char *) __asm__("FUN_091bb240");
char *proxyA0893d4b8(int) __asm__("FUN_091b8d8c");
char *proxyB0893d4b8(int) __asm__("FUN_091babd4");
void init0893d4b8(char *) __asm__("FUN_0893d428");
extern char vt0893d4b8[] __asm__("d_096dd6a4");
extern char vtB0893d4b8[] __asm__("d_096dd6e4");
extern char vtC0893d4b8[] __asm__("d_096dd6f8");
extern int gA0893d4b8 __asm__("d_09a503d8");
extern int gB0893d4b8 __asm__("d_09a503d4");
extern int gC0893d4b8 __asm__("d_09a503dc");
extern const char sA0893d4b8[] __asm__("s_096dd788");
extern const char sB0893d4b8[] __asm__("s_096dd7a8");
extern const CHBTraceInfo i0893d4b8 __asm__("d_09d04a14");

void f0893d4b8(char *self) __asm__("FUN_0893d4b8");
void f0893d4b8(char *self)
{
    base0893d4b8(self);
    subA0893d4b8(self + 100);
    subB0893d4b8(self + 116);
    char *a = self + 100;
    char *b = self + 116;
    *(char **)self = vt0893d4b8;
    *(char **)a = vtB0893d4b8;
    a += 24;
    *(char **)b = vtC0893d4b8;
    *(char **)(a + 8) = proxyA0893d4b8(gA0893d4b8);
    *(char **)(a + 12) = proxyB0893d4b8(gA0893d4b8);
    CHBTrace t(&i0893d4b8);
    if (*(char **)(a + 8) == 0)
        t.error(sA0893d4b8, gB0893d4b8, gC0893d4b8);
    if (*(char **)(a + 12) == 0)
        t.error(sB0893d4b8, gB0893d4b8, gC0893d4b8);
    init0893d4b8(self);
}
