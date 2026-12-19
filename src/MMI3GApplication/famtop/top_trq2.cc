/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc */
#include "CHBTrace.h"
extern "C" void *memset(void *, int, unsigned);
struct Q {
    const char *name;
    int kind;
    int value;
    int pad;
};
extern const char name09229fc0[] __asm__("s_099e8320");
extern const char tbl09229fc0[] __asm__("d_099e89f4");
extern const CHBTraceInfo trace09229fc0 __asm__("d_09d83528");
extern const char tag09229fc0[] __asm__("s_099e7660");
int h09229fc0(void *p, const char *t, int n) __asm__("FUN_092294ec");
int g09229fc0(int a, int b, const char *t, Q *q, int one) __asm__("FUN_09229adc");
int f09229fc0(int a, int b, void *p) __asm__("FUN_09229fc0");
int f09229fc0(int a, int b, void *p)
{
    Q q;
    memset(&q, 0, sizeof q);
    q.name = name09229fc0;
    q.kind = 1;
    q.value = h09229fc0(p, tbl09229fc0, 3);
    CHBTrace t(&trace09229fc0);
    return g09229fc0(a, b, tag09229fc0, &q, 1);
}

extern const char name0922a068[] __asm__("s_099e8330");
extern const char tbl0922a068[] __asm__("d_099e89d4");
extern const CHBTraceInfo trace0922a068 __asm__("d_09d83528");
extern const char tag0922a068[] __asm__("s_099e767c");
int h0922a068(void *p, const char *t, int n) __asm__("FUN_092294ec");
int g0922a068(int a, int b, const char *t, Q *q, int one) __asm__("FUN_09229adc");
int f0922a068(int a, int b, void *p) __asm__("FUN_0922a068");
int f0922a068(int a, int b, void *p)
{
    Q q;
    memset(&q, 0, sizeof q);
    q.name = name0922a068;
    q.kind = 1;
    q.value = h0922a068(p, tbl0922a068, 4);
    CHBTrace t(&trace0922a068);
    return g0922a068(a, b, tag0922a068, &q, 1);
}

extern const char name0922a114[] __asm__("s_099e8340");
extern const char tbl0922a114[] __asm__("d_099e89bc");
extern const CHBTraceInfo trace0922a114 __asm__("d_09d83528");
extern const char tag0922a114[] __asm__("s_099e76ac");
int h0922a114(void *p, const char *t, int n) __asm__("FUN_092294ec");
int g0922a114(int a, int b, const char *t, Q *q, int one) __asm__("FUN_09229adc");
int f0922a114(int a, int b, void *p) __asm__("FUN_0922a114");
int f0922a114(int a, int b, void *p)
{
    Q q;
    memset(&q, 0, sizeof q);
    q.name = name0922a114;
    q.kind = 1;
    q.value = h0922a114(p, tbl0922a114, 3);
    CHBTrace t(&trace0922a114);
    return g0922a114(a, b, tag0922a114, &q, 1);
}
