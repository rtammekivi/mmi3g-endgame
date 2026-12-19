/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08fc42b8 __asm__("d_09d78978");
extern const char m108fc42b8[] __asm__("s_099658a0");
extern const char m208fc42b8[] __asm__("s_099658a8");
int cmp08fc42b8(int, const char *, int) __asm__("FUN_08049964");
int f08fc42b8(char *self, int a, int b, int c) __asm__("FUN_08fc42b8");
int f08fc42b8(char *self, int a, int b, int c)
{
    int h;
    CHBTrace t(&ti08fc42b8);
    h = 0;
    h = ((int (*)(char *, int))*(void **)(*(char **)self + 700 + 8))(self, c);
    if (h == 0)
        goto fail;
    if (cmp08fc42b8(h, m108fc42b8, a) != 0) {
        t.error(m208fc42b8);
        goto fail;
    }
    return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 700 + 24))(self, b, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fc4440 __asm__("d_09d7896c");
extern const char m108fc4440[] __asm__("s_099658a0");
extern const char m208fc4440[] __asm__("s_099658a8");
int cmp08fc4440(int, const char *, int) __asm__("FUN_08049964");
int f08fc4440(char *self, int a, int b, int c) __asm__("FUN_08fc4440");
int f08fc4440(char *self, int a, int b, int c)
{
    int h;
    CHBTrace t(&ti08fc4440);
    h = 0;
    h = ((int (*)(char *, int))*(void **)(*(char **)self + 700 + 8))(self, c);
    if (h == 0)
        goto fail;
    if (cmp08fc4440(h, m108fc4440, a) != 0) {
        t.error(m208fc4440);
        goto fail;
    }
    return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 700 + 24))(self, b, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fc4624 __asm__("d_09d78954");
extern const char m108fc4624[] __asm__("s_099646e4");
extern const char m208fc4624[] __asm__("s_099659b8");
int cmp08fc4624(int, const char *, int) __asm__("FUN_08049964");
int f08fc4624(char *self, int a, int b, int c) __asm__("FUN_08fc4624");
int f08fc4624(char *self, int a, int b, int c)
{
    int h;
    CHBTrace t(&ti08fc4624);
    h = 0;
    h = ((int (*)(char *, int))*(void **)(*(char **)self + 700 + 8))(self, c);
    if (h == 0)
        goto fail;
    if (cmp08fc4624(h, m108fc4624, a) != 0) {
        t.error(m208fc4624);
        goto fail;
    }
    return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 700 + 24))(self, b, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}
