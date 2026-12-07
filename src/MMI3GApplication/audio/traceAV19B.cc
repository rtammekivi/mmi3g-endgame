/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti __asm__("d_09cdc23c");
typedef unsigned char U;
typedef const U &R;
typedef void (*VF4)(char *, R, R, R, R);
typedef void (*VF6)(char *, R, R, R, R, R, R);
extern const char m08437128[] __asm__("s_095180fc");
extern const char m084371c8[] __asm__("s_09518148");
extern const char m08437268[] __asm__("s_09518190");
extern const char m084373c0[] __asm__("s_09518230");
extern const char m08437488[] __asm__("s_09518288");
void f08437128(char *self, U a, U b, U c, U d) __asm__("FUN_08437128");
void f084371c8(char *self, U a, U b, U c, U d) __asm__("FUN_084371c8");
void f08437268(char *self, U a, U b, U c, U d) __asm__("FUN_08437268");
void f084373c0(char *self, U a, U b, U c, U d, U e, U f) __asm__("FUN_084373c0");
void f08437488(char *self, U a, U b, U c, U d, U e, U f) __asm__("FUN_08437488");

void f08437128(char *self, U a, U b, U c, U d)
{
    CHBTrace t(&ti);
    t.info(m08437128, a, b, c, d);
    (*(VF4 *)(*(char **)(self + 20) + 36))(self + 20, c, d, a, b);
}

void f084371c8(char *self, U a, U b, U c, U d)
{
    CHBTrace t(&ti);
    t.info(m084371c8, a, b, c, d);
    (*(VF4 *)(*(char **)(self + 20) + 40))(self + 20, c, d, a, b);
}

void f08437268(char *self, U a, U b, U c, U d)
{
    CHBTrace t(&ti);
    t.info(m08437268, a, b, c, d);
    (*(VF4 *)(*(char **)(self + 20) + 48))(self + 20, c, d, a, b);
}

void f084373c0(char *self, U a, U b, U c, U d, U e, U f)
{
    CHBTrace t(&ti);
    t.info(m084373c0, a, b, c, d, e, f);
    (*(VF6 *)(*(char **)(self + 20) + 52))(self + 20, d, e, f, a, b, c);
}

void f08437488(char *self, U a, U b, U c, U d, U e, U f)
{
    CHBTrace t(&ti);
    t.info(m08437488, a, b, c, d, e, f);
    (*(VF6 *)(*(char **)(self + 20) + 56))(self + 20, d, e, f, a, b, c);
}
