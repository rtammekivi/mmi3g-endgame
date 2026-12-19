/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08fc6c28 __asm__("d_09d78618");
extern const char m108fc6c28[] __asm__("s_09966b1c");
extern const char m208fc6c28[] __asm__("s_09966b3c");
extern const char m308fc6c28[] __asm__("s_09966b78");
int look08fc6c28(void *, int, const char *) __asm__("FUN_08fbdcd4");
int f08fc6c28(char *self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fc6c28");
int f08fc6c28(char *self, int a, int b, int c, int s0, int s1)
{
    int h = 0;
    CHBTrace t(&ti08fc6c28);
    char *vt;
    if (s1 == 0)
        { register int k __asm__("r0") = 144; h = look08fc6c28(self, *(int *)(self + k) + 17, m108fc6c28); }
    else
        h = ((int (*)(char *, int))*(void **)(*(char **)self + 708))(self, s1);
    if (h == 0) {
        t.error(m208fc6c28);
        goto fail;
    }
    int z = (c == 0) & (s1 != 0);
    if (z)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    if (!((int (*)(char *, int, int, int, int))*(void **)(*(char **)self + 692))(self, h, a, b, c)) {
        t.error(m308fc6c28);
        goto fail;
    }
    if (s1 != 0)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fc6d64 __asm__("d_09d78618");
extern const char m108fc6d64[] __asm__("s_09966b1c");
extern const char m208fc6d64[] __asm__("s_09966b3c");
extern const char m308fc6d64[] __asm__("s_09966b78");
int look08fc6d64(void *, int, const char *) __asm__("FUN_08fbdcd4");
int f08fc6d64(char *self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fc6d64");
int f08fc6d64(char *self, int a, int b, int c, int s0, int s1)
{
    int h = 0;
    CHBTrace t(&ti08fc6d64);
    char *vt;
    if (s1 == 0)
        { register int k __asm__("r0") = 144; h = look08fc6d64(self, *(int *)(self + k) + 17, m108fc6d64); }
    else
        h = ((int (*)(char *, int))*(void **)(*(char **)self + 708))(self, s1);
    if (h == 0) {
        t.error(m208fc6d64);
        goto fail;
    }
    int z = (c == 0) & (s1 != 0);
    if (z)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    if (!((int (*)(char *, int, int, int, int))*(void **)(*(char **)self + 696))(self, h, a, b, c)) {
        t.error(m308fc6d64);
        goto fail;
    }
    if (s1 != 0)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fc7014 __asm__("d_09d78600");
extern const char m108fc7014[] __asm__("s_09966c78");
extern const char m208fc7014[] __asm__("s_09966c98");
extern const char m308fc7014[] __asm__("s_09966cd4");
int look08fc7014(void *, int, const char *) __asm__("FUN_08fbdcd4");
int f08fc7014(char *self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fc7014");
int f08fc7014(char *self, int a, int b, int c, int s0, int s1)
{
    int h = 0;
    CHBTrace t(&ti08fc7014);
    char *vt;
    if (s1 == 0)
        { register int k __asm__("r0") = 144; h = look08fc7014(self, *(int *)(self + k) + 17, m108fc7014); }
    else
        h = ((int (*)(char *, int))*(void **)(*(char **)self + 708))(self, s1);
    if (h == 0) {
        t.error(m208fc7014);
        goto fail;
    }
    int z = (c == 0) & (s1 != 0);
    if (z)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    if (!((int (*)(char *, int, int, int, int))*(void **)(*(char **)self + 692))(self, h, a, b, c)) {
        t.error(m308fc7014);
        goto fail;
    }
    if (s1 != 0)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fc7150 __asm__("d_09d78600");
extern const char m108fc7150[] __asm__("s_09966c78");
extern const char m208fc7150[] __asm__("s_09966c98");
extern const char m308fc7150[] __asm__("s_09966cd4");
int look08fc7150(void *, int, const char *) __asm__("FUN_08fbdcd4");
int f08fc7150(char *self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fc7150");
int f08fc7150(char *self, int a, int b, int c, int s0, int s1)
{
    int h = 0;
    CHBTrace t(&ti08fc7150);
    char *vt;
    if (s1 == 0)
        { register int k __asm__("r0") = 144; h = look08fc7150(self, *(int *)(self + k) + 17, m108fc7150); }
    else
        h = ((int (*)(char *, int))*(void **)(*(char **)self + 708))(self, s1);
    if (h == 0) {
        t.error(m208fc7150);
        goto fail;
    }
    int z = (c == 0) & (s1 != 0);
    if (z)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    if (!((int (*)(char *, int, int, int, int))*(void **)(*(char **)self + 696))(self, h, a, b, c)) {
        t.error(m308fc7150);
        goto fail;
    }
    if (s1 != 0)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fc73ac __asm__("d_09d785e8");
extern const char m108fc73ac[] __asm__("s_09966dd8");
extern const char m208fc73ac[] __asm__("s_09966df8");
extern const char m308fc73ac[] __asm__("s_09966e34");
int look08fc73ac(void *, int, const char *) __asm__("FUN_08fbdcd4");
int f08fc73ac(char *self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fc73ac");
int f08fc73ac(char *self, int a, int b, int c, int s0, int s1)
{
    int h = 0;
    CHBTrace t(&ti08fc73ac);
    char *vt;
    if (s1 == 0)
        { register int k __asm__("r0") = 144; h = look08fc73ac(self, *(int *)(self + k) + 17, m108fc73ac); }
    else
        h = ((int (*)(char *, int))*(void **)(*(char **)self + 708))(self, s1);
    if (h == 0) {
        t.error(m208fc73ac);
        goto fail;
    }
    int z = (c == 0) & (s1 != 0);
    if (z)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    if (!((int (*)(char *, int, int, int, int))*(void **)(*(char **)self + 692))(self, h, a, b, c)) {
        t.error(m308fc73ac);
        goto fail;
    }
    if (s1 != 0)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fc74e8 __asm__("d_09d785e8");
extern const char m108fc74e8[] __asm__("s_09966dd8");
extern const char m208fc74e8[] __asm__("s_09966df8");
extern const char m308fc74e8[] __asm__("s_09966e34");
int look08fc74e8(void *, int, const char *) __asm__("FUN_08fbdcd4");
int f08fc74e8(char *self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fc74e8");
int f08fc74e8(char *self, int a, int b, int c, int s0, int s1)
{
    int h = 0;
    CHBTrace t(&ti08fc74e8);
    char *vt;
    if (s1 == 0)
        { register int k __asm__("r0") = 144; h = look08fc74e8(self, *(int *)(self + k) + 17, m108fc74e8); }
    else
        h = ((int (*)(char *, int))*(void **)(*(char **)self + 708))(self, s1);
    if (h == 0) {
        t.error(m208fc74e8);
        goto fail;
    }
    int z = (c == 0) & (s1 != 0);
    if (z)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    if (!((int (*)(char *, int, int, int, int))*(void **)(*(char **)self + 696))(self, h, a, b, c)) {
        t.error(m308fc74e8);
        goto fail;
    }
    if (s1 != 0)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fc79f8 __asm__("d_09d785b8");
extern const char m108fc79f8[] __asm__("s_09967068");
extern const char m208fc79f8[] __asm__("s_09967088");
extern const char m308fc79f8[] __asm__("s_099670c4");
int look08fc79f8(void *, int, const char *) __asm__("FUN_08fbdcd4");
int f08fc79f8(char *self, int a, int b, int c, int s0, int s1) __asm__("FUN_08fc79f8");
int f08fc79f8(char *self, int a, int b, int c, int s0, int s1)
{
    int h = 0;
    CHBTrace t(&ti08fc79f8);
    char *vt;
    if (s1 == 0)
        { register int k __asm__("r0") = 144; h = look08fc79f8(self, *(int *)(self + k) + 17, m108fc79f8); }
    else
        h = ((int (*)(char *, int))*(void **)(*(char **)self + 708))(self, s1);
    if (h == 0) {
        t.error(m208fc79f8);
        goto fail;
    }
    int z = (c == 0) & (s1 != 0);
    if (z)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    if (!((int (*)(char *, int, int, int, int))*(void **)(*(char **)self + 692))(self, h, a, b, c)) {
        t.error(m308fc79f8);
        goto fail;
    }
    if (s1 != 0)
        return ((int (*)(char *, int, int *))*(void **)(*(char **)self + 724))(self, s0, &h);
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}
