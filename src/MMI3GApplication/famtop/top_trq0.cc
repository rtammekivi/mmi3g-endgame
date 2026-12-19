/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct Q;
extern const CHBTraceInfo trace09229dbc __asm__("d_09d83528");
extern const char tag09229dbc[] __asm__("s_099e756c");
int g09229dbc(int a, int b, const char *t, Q *q, int one) __asm__("FUN_09229adc");
int f09229dbc(int a, int b) __asm__("FUN_09229dbc");
int f09229dbc(int a, int b)
{
    CHBTrace t(&trace09229dbc);
    return g09229dbc(a, b, tag09229dbc, 0, 0);
}

extern const CHBTraceInfo trace0922a5dc __asm__("d_09d83528");
extern const char tag0922a5dc[] __asm__("s_099e759c");
int g0922a5dc(int a, int b, const char *t, Q *q, int one) __asm__("FUN_09229adc");
int f0922a5dc(int a, int b) __asm__("FUN_0922a5dc");
int f0922a5dc(int a, int b)
{
    CHBTrace t(&trace0922a5dc);
    return g0922a5dc(a, b, tag0922a5dc, 0, 0);
}

extern const CHBTraceInfo trace0922ae7c __asm__("d_09d83528");
extern const char tag0922ae7c[] __asm__("s_099e7710");
int g0922ae7c(int a, int b, const char *t, Q *q, int one) __asm__("FUN_09229adc");
int f0922ae7c(int a, int b) __asm__("FUN_0922ae7c");
int f0922ae7c(int a, int b)
{
    CHBTrace t(&trace0922ae7c);
    return g0922ae7c(a, b, tag0922ae7c, 0, 0);
}
