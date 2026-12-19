/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc */
#include "CHBTrace.h"
extern "C" void *memset(void *, int, unsigned);
struct Q {
    const char *name;
    int kind;
    int value;
    int pad;
};
extern const char name09229e94[] __asm__("s_099e8308");
extern const CHBTraceInfo trace09229e94 __asm__("d_09d83528");
extern const char tag09229e94[] __asm__("s_099e762c");
int g09229e94(int a, int b, const char *t, Q *q, int one) __asm__("FUN_09229adc");
int f09229e94(int a, int b, int *p) __asm__("FUN_09229e94");
int f09229e94(int a, int b, int *p)
{
    Q q;
    memset(&q, 0, sizeof q);
    q.name = name09229e94;
    q.kind = 2;
    q.value = *p + 17;
    CHBTrace t(&trace09229e94);
    return g09229e94(a, b, tag09229e94, &q, 1);
}

extern const char name0922a4a4[] __asm__("s_099e82f0");
extern const CHBTraceInfo trace0922a4a4 __asm__("d_09d83528");
extern const char tag0922a4a4[] __asm__("s_099e7728");
int g0922a4a4(int a, int b, const char *t, Q *q, int one) __asm__("FUN_09229adc");
int f0922a4a4(int a, int b, int *p) __asm__("FUN_0922a4a4");
int f0922a4a4(int a, int b, int *p)
{
    Q q;
    memset(&q, 0, sizeof q);
    q.name = name0922a4a4;
    q.kind = 2;
    q.value = *p + 17;
    CHBTrace t(&trace0922a4a4);
    return g0922a4a4(a, b, tag0922a4a4, &q, 1);
}

extern const char name0922a540[] __asm__("s_099e82f0");
extern const CHBTraceInfo trace0922a540 __asm__("d_09d83528");
extern const char tag0922a540[] __asm__("s_099e7740");
int g0922a540(int a, int b, const char *t, Q *q, int one) __asm__("FUN_09229adc");
int f0922a540(int a, int b, int *p) __asm__("FUN_0922a540");
int f0922a540(int a, int b, int *p)
{
    Q q;
    memset(&q, 0, sizeof q);
    q.name = name0922a540;
    q.kind = 2;
    q.value = *p + 17;
    CHBTrace t(&trace0922a540);
    return g0922a540(a, b, tag0922a540, &q, 1);
}

extern const char name0922a730[] __asm__("s_099e82f0");
extern const CHBTraceInfo trace0922a730 __asm__("d_09d83528");
extern const char tag0922a730[] __asm__("s_099e75b4");
int g0922a730(int a, int b, const char *t, Q *q, int one) __asm__("FUN_09229adc");
int f0922a730(int a, int b, int *p) __asm__("FUN_0922a730");
int f0922a730(int a, int b, int *p)
{
    Q q;
    memset(&q, 0, sizeof q);
    q.name = name0922a730;
    q.kind = 2;
    q.value = *p + 17;
    CHBTrace t(&trace0922a730);
    return g0922a730(a, b, tag0922a730, &q, 1);
}
