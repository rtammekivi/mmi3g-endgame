/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t084aa25c __asm__("d_09cddca4");
extern const char m084aa25c[] __asm__("s_0952feb4");
void f084aa25c(char *self, int *a, int c) __asm__("FUN_084aa25c");
void f084aa25c(char *self, int *a, int c)
{
    CHBTrace trace(&t084aa25c);
    trace.info(m084aa25c, *a, c);
    if (!c) {
        char *s = self + 20;
        (*(void (**)(char *, int *))(*(char **)s + 16))(s, a);
    }
}

extern const CHBTraceInfo t084aa2d0 __asm__("d_09cddca4");
extern const char m084aa2d0[] __asm__("s_0952fefc");
void f084aa2d0(char *self, int *a, int c) __asm__("FUN_084aa2d0");
void f084aa2d0(char *self, int *a, int c)
{
    CHBTrace trace(&t084aa2d0);
    trace.info(m084aa2d0, *a, c);
    if (!c) {
        char *s = self + 20;
        (*(void (**)(char *, int *))(*(char **)s + 36))(s, a);
    }
}

extern const CHBTraceInfo t084aa4dc __asm__("d_09cddca4");
extern const char m084aa4dc[] __asm__("s_09530000");
void f084aa4dc(char *self, int *a, int c) __asm__("FUN_084aa4dc");
void f084aa4dc(char *self, int *a, int c)
{
    CHBTrace trace(&t084aa4dc);
    trace.info(m084aa4dc, *a, c);
    if (!c) {
        char *s = self + 20;
        (*(void (**)(char *, int *))(*(char **)s + 44))(s, a);
    }
}

extern const CHBTraceInfo t084aabb0 __asm__("d_09cddca4");
extern const char m084aabb0[] __asm__("s_09530484");
void f084aabb0(char *self, int *a, int c) __asm__("FUN_084aabb0");
void f084aabb0(char *self, int *a, int c)
{
    CHBTrace trace(&t084aabb0);
    trace.info(m084aabb0, *a, c);
    if (!c) {
        char *s = self + 20;
        (*(void (**)(char *, int *))(*(char **)s + 60))(s, a);
    }
}

extern const CHBTraceInfo t084aa7b8 __asm__("d_09cddca4");
extern const char m084aa7b8[] __asm__("s_09530190");
extern const char e084aa7b8[] __asm__("s_095301b4");
void f084aa7b8(char *self, int *a, int c) __asm__("FUN_084aa7b8");
void f084aa7b8(char *self, int *a, int c)
{
    CHBTrace trace(&t084aa7b8);
    trace.info(m084aa7b8);
    if (!c) {
        char *s = self + 20;
        (*(void (**)(char *, int *))(*(char **)s + 324))(s, a);
    } else
        trace.error(e084aa7b8);
}

extern const CHBTraceInfo t084aa840 __asm__("d_09cddca4");
extern const char m084aa840[] __asm__("s_095301e0");
extern const char e084aa840[] __asm__("s_095300a4");
void f084aa840(char *self, int *a, int c) __asm__("FUN_084aa840");
void f084aa840(char *self, int *a, int c)
{
    CHBTrace trace(&t084aa840);
    trace.info(m084aa840);
    if (!c) {
        char *s = self + 20;
        (*(void (**)(char *, int *))(*(char **)s + 332))(s, a);
    } else
        trace.error(e084aa840);
}

extern const CHBTraceInfo t084aa8c8 __asm__("d_09cddca4");
extern const char m084aa8c8[] __asm__("s_09530204");
extern const char e084aa8c8[] __asm__("s_095300a4");
void f084aa8c8(char *self, int *a, int c) __asm__("FUN_084aa8c8");
void f084aa8c8(char *self, int *a, int c)
{
    CHBTrace trace(&t084aa8c8);
    trace.info(m084aa8c8);
    if (!c) {
        char *s = self + 20;
        (*(void (**)(char *, int *))(*(char **)s + 336))(s, a);
    } else
        trace.error(e084aa8c8);
}

extern const CHBTraceInfo t084aa950 __asm__("d_09cddca4");
extern const char m084aa950[] __asm__("s_09530228");
extern const char e084aa950[] __asm__("s_095300a4");
void f084aa950(char *self, int *a, int c) __asm__("FUN_084aa950");
void f084aa950(char *self, int *a, int c)
{
    CHBTrace trace(&t084aa950);
    trace.info(m084aa950);
    if (!c) {
        char *s = self + 20;
        (*(void (**)(char *, int *))(*(char **)s + 340))(s, a);
    } else
        trace.error(e084aa950);
}

extern const CHBTraceInfo t084aac24 __asm__("d_09cddca4");
extern const char m084aac24[] __asm__("s_095304d4");
void f084aac24(char *self, int *a, int c) __asm__("FUN_084aac24");
void f084aac24(char *self, int *a, int c)
{
    CHBTrace trace(&t084aac24);
    trace.info(m084aac24, *a, c);
    if (!c) {
        char *s = self + 20;
        (*(void (**)(char *, int *))(*(char **)s + 64 + 0))(s, a);
    }
}

extern const CHBTraceInfo t084aad10 __asm__("d_09cddca4");
extern const char m084aad10[] __asm__("s_09530528");
void f084aad10(char *self, int *a, int c) __asm__("FUN_084aad10");
void f084aad10(char *self, int *a, int c)
{
    CHBTrace trace(&t084aad10);
    trace.info(m084aad10, *a, c);
    if (!c) {
        char *s = self + 20;
        (*(void (**)(char *, int *))(*(char **)s + 64 + 4))(s, a);
    }
}

