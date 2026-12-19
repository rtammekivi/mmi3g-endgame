/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08fc8fc8 __asm__("d_09d78414");
extern const char m108fc8fc8[] __asm__("s_09967c1c");
extern const char m208fc8fc8[] __asm__("s_09967c38");
extern const char m308fc8fc8[] __asm__("s_09965cc8");
extern const char m408fc8fc8[] __asm__("s_09967c7c");
int look08fc8fc8(void *, int, const char *) __asm__("FUN_08fbdcd4");
int cmp08fc8fc8(int, const char *, int) __asm__("FUN_08049964");
int f08fc8fc8(char *self, int v) __asm__("FUN_08fc8fc8");
int f08fc8fc8(char *self, int v)
{
    int h;
    CHBTrace t(&ti08fc8fc8);
    {
        register int k __asm__("r0") = 144;
        h = look08fc8fc8(self, *(int *)(self + k) + 17, m108fc8fc8);
    }
    if (h == 0) {
        t.error(m208fc8fc8);
        goto fail;
    }
    if (cmp08fc8fc8(h, m308fc8fc8, v) != 0) {
        t.error(m408fc8fc8);
        goto fail;
    }
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fc97c8 __asm__("d_09d78840");
extern const char m108fc97c8[] __asm__("s_09968130");
extern const char m208fc97c8[] __asm__("s_09968144");
extern const char m308fc97c8[] __asm__("s_09964924");
extern const char m408fc97c8[] __asm__("s_0996817c");
int look08fc97c8(void *, int, const char *) __asm__("FUN_08fbdcd4");
int cmp08fc97c8(int, const char *, int) __asm__("FUN_08049964");
int f08fc97c8(char *self, int v) __asm__("FUN_08fc97c8");
int f08fc97c8(char *self, int v)
{
    int h;
    CHBTrace t(&ti08fc97c8);
    {
        register int k __asm__("r0") = 144;
        h = look08fc97c8(self, *(int *)(self + k) + 17, m108fc97c8);
    }
    if (h == 0) {
        t.error(m208fc97c8);
        goto fail;
    }
    if (cmp08fc97c8(h, m308fc97c8, v) != 0) {
        t.error(m408fc97c8);
        goto fail;
    }
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fc9ba4 __asm__("d_09d78aa4");
extern const char m108fc9ba4[] __asm__("s_09968360");
extern const char m208fc9ba4[] __asm__("s_09968378");
extern const char m308fc9ba4[] __asm__("s_09963ae8");
extern const char m408fc9ba4[] __asm__("s_099683b4");
int look08fc9ba4(void *, int, const char *) __asm__("FUN_08fbdcd4");
int cmp08fc9ba4(int, const char *, int) __asm__("FUN_08049964");
int f08fc9ba4(char *self, int v) __asm__("FUN_08fc9ba4");
int f08fc9ba4(char *self, int v)
{
    int h;
    CHBTrace t(&ti08fc9ba4);
    {
        register int k __asm__("r0") = 144;
        h = look08fc9ba4(self, *(int *)(self + k) + 17, m108fc9ba4);
    }
    if (h == 0) {
        t.error(m208fc9ba4);
        goto fail;
    }
    if (cmp08fc9ba4(h, m308fc9ba4, v) != 0) {
        t.error(m408fc9ba4);
        goto fail;
    }
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo ti08fca6ac __asm__("d_09d783e4");
extern const char m108fca6ac[] __asm__("s_09968a20");
extern const char m208fca6ac[] __asm__("s_09968a30");
extern const char m308fca6ac[] __asm__("s_099637ec");
extern const char m408fca6ac[] __asm__("s_09968a64");
int look08fca6ac(void *, int, const char *) __asm__("FUN_08fbdcd4");
int cmp08fca6ac(int, const char *, int) __asm__("FUN_08049964");
int f08fca6ac(char *self, int v) __asm__("FUN_08fca6ac");
int f08fca6ac(char *self, int v)
{
    int h;
    CHBTrace t(&ti08fca6ac);
    {
        register int k __asm__("r0") = 144;
        h = look08fca6ac(self, *(int *)(self + k) + 17, m108fca6ac);
    }
    if (h == 0) {
        t.error(m208fca6ac);
        goto fail;
    }
    if (cmp08fca6ac(h, m308fca6ac, v) != 0) {
        t.error(m408fca6ac);
        goto fail;
    }
    return ((int (*)(char *, int *))*(void **)(*(char **)self + 712))(self, &h);
fail:
    ((int (*)(char *, int *))*(void **)(*(char **)self + 716))(self, &h);
    return 0;
}
