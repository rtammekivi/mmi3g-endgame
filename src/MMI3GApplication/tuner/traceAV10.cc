/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbLog(int a, int level, const char *fmt, ...) __asm__("FUN_08082e60");

extern const CHBTraceInfo trace0835ed74 __asm__("d_09cd9054");
extern const char fmt0835ed74[] __asm__("s_094936b0");
extern const char log0835ed74[] __asm__("s_094936c8");
void a0835ed74(char *p) __asm__("FUN_08347b78");
void b0835ed74(char *p) __asm__("FUN_08364cc4");
void f0835ed74(char *self) __asm__("FUN_0835ed74");
void f0835ed74(char *self)
{
    CHBTrace trace(&trace0835ed74);
    trace.info(fmt0835ed74);
    hbLog(0, 5, log0835ed74);
    a0835ed74(*(char **)(self + 4));
    b0835ed74(*(char **)(self + 8));
    char *o = *(char **)(self + 8);
    int v;
    (*(void (**)(char *, int *))(*(char **)o + 60))(o, &(v = 1));
}
