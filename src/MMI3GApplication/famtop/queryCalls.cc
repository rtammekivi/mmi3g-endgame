/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc */
#include "CHBTrace.h"
extern "C" void *memset(void *, int, unsigned);
struct Q {
    const char *name;
    int kind;
    int value;
    const void *ptr;
};
extern const CHBTraceInfo trace __asm__("d_09d83528");
int query(int a, int b, const char *t, Q *q, int n) __asm__("FUN_09229adc");
extern const char s82f0[] __asm__("s_099e82f0");
extern const char s8308[] __asm__("s_099e8308");
extern const char s85a8[] __asm__("s_099e85a8");
extern const char s8310[] __asm__("s_099e8310");
extern const char s84f8[] __asm__("s_099e84f8");
extern const char s8540[] __asm__("s_099e8540");
extern const char s8554[] __asm__("s_099e8554");
extern const char t754c[] __asm__("d_099e754c");
extern const char t755c[] __asm__("s_099e755c");
extern const char t7644[] __asm__("s_099e7644");
extern const char t76c8[] __asm__("s_099e76c8");
extern const char t76e0[] __asm__("s_099e76e0");
extern const char t75cc[] __asm__("s_099e75cc");
extern const char t76f8[] __asm__("s_099e76f8");
int f09229d14(int a, int b, int c) __asm__("FUN_09229d14");
int f09229d14(int a, int b, int c)
{
    CHBTrace t(&trace);
    if (c)
        return query(a, b, t754c, 0, 0);
    return query(a, b, t755c, 0, 0);
}
int f09229f2c(int a, int b, const void *p) __asm__("FUN_09229f2c");
int f09229f2c(int a, int b, const void *p)
{
    Q q;
    memset(&q, 0, sizeof q);
    q.name = s8310;
    q.kind = 3;
    q.ptr = p;
    CHBTrace t(&trace);
    return query(a, b, t7644, &q, 1);
}
int f0922a9c4(int a, int b, int *x, int *y) __asm__("FUN_0922a9c4");
int f0922a9c4(int a, int b, int *x, int *y)
{
    Q q[2];
    memset(&q[0], 0, sizeof q[0]);
    q[0].name = s82f0;
    q[0].kind = 2;
    memset(&q[1], 0, sizeof q[1]);
    q[1].name = s8308;
    q[1].kind = 2;
    q[0].value = *x + 17;
    q[1].value = *y + 17;
    CHBTrace t(&trace);
    return query(a, b, t76e0, q, 2);
}
int f0922ab08(int a, int b, int *x, int *y) __asm__("FUN_0922ab08");
int f0922ab08(int a, int b, int *x, int *y)
{
    Q q[2];
    memset(&q[0], 0, sizeof q[0]);
    q[0].name = s82f0;
    q[0].kind = 2;
    memset(&q[1], 0, sizeof q[1]);
    q[1].name = s85a8;
    q[1].kind = 2;
    q[0].value = *x + 17;
    q[1].value = *y + 17;
    CHBTrace t(&trace);
    return query(a, b, t75cc, q, 2);
}
int f0922a634(int a, int b, int *x, int c) __asm__("FUN_0922a634");
int f0922a634(int a, int b, int *x, int c)
{
    Q q[2];
    memset(&q[0], 0, sizeof q[0]);
    q[0].name = s82f0;
    q[0].kind = 2;
    memset(&q[1], 0, sizeof q[1]);
    q[1].name = s84f8;
    q[1].kind = 1;
    q[0].value = *x + 17;
    q[1].value = (int)(c ? s8540 : s8554);
    CHBTrace t(&trace);
    return query(a, b, t76c8, q, 2);
}
int f0922aa84(int a, int b, int *x) __asm__("FUN_0922aa84");
int f0922aa84(int a, int b, int *x)
{
    CHBTrace t(&trace);
    Q q;
    memset(&q, 0, sizeof q);
    q.name = s82f0;
    q.kind = 2;
    q.value = *x + 17;
    return query(a, b, t76f8, &q, 1);
}
extern const char s84e0[] __asm__("s_099e84e0");
extern const char s84e8[] __asm__("s_099e84e8");
extern const char s8500[] __asm__("s_099e8500");
extern const char s8520[] __asm__("s_099e8520");
extern const char t7618[] __asm__("s_099e7618");
int f0922a390(int a, int b, int *x, int *y, int c, int d) __asm__("FUN_0922a390");
int f0922a390(int a, int b, int *x, int *y, int c, int d)
{
    Q q[4];
    memset(&q[0], 0, sizeof q[0]);
    q[0].name = s84e0;
    q[0].kind = 2;
    memset(&q[1], 0, sizeof q[1]);
    q[1].name = s82f0;
    q[1].kind = 2;
    memset(&q[2], 0, sizeof q[2]);
    q[2].name = s84e8;
    q[2].kind = 1;
    memset(&q[3], 0, sizeof q[3]);
    q[3].name = s84f8;
    q[3].kind = 1;
    q[0].value = *x + 17;
    q[1].value = *y + 17;
    q[2].value = (int)(c ? s8500 : s8520);
    q[3].value = (int)(d ? s8540 : s8554);
    CHBTrace t(&trace);
    return query(a, b, t7618, q, 4);
}
