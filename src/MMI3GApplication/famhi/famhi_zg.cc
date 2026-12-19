/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace08fbf664 __asm__("d_09d787d4");
extern const char s108fbf664[] __asm__("s_09962cf8");
extern const char s208fbf664[] __asm__("s_099627d4");
extern const char s308fbf664[] __asm__("s_09962d6c");
extern int tab08fbf664[] __asm__("d_09a5cb10");
int c108fbf664(void *, const char *, int) __asm__("FUN_08049964");
int c208fbf664(void *, const char *, int) __asm__("FUN_0804ac34");
typedef void *(*vg08fbf664)(void *, int);
typedef int (*vr08fbf664)(void *, void **);
int f08fbf664(void *self, int a, int idx, int key) __asm__("FUN_08fbf664");
int f08fbf664(void *self, int a, int idx, int key)
{
    void *h = 0;
    CHBTrace trace(&trace08fbf664);
    h = (*(vg08fbf664 *)(*(char **)self + 708))(self, key);
    if (h) {
        if (c108fbf664(h, s108fbf664, a) || c208fbf664(h, s208fbf664, tab08fbf664[idx]))
            trace.error(s308fbf664);
        else
            return (*(vr08fbf664 *)(*(char **)self + 712))(self, &h);
    }
    (*(vr08fbf664 *)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo trace08fc0938 __asm__("d_09d78d38");
extern const char s108fc0938[] __asm__("s_09962618");
extern const char s208fc0938[] __asm__("s_099627d4");
extern const char s308fc0938[] __asm__("s_09963bec");
extern int tab08fc0938[] __asm__("d_09a5cb10");
int c108fc0938(void *, const char *, int) __asm__("FUN_08049964");
int c208fc0938(void *, const char *, int) __asm__("FUN_0804ac34");
typedef void *(*vg08fc0938)(void *, int);
typedef int (*vr08fc0938)(void *, void **);
int f08fc0938(void *self, int a, int idx, int key) __asm__("FUN_08fc0938");
int f08fc0938(void *self, int a, int idx, int key)
{
    void *h = 0;
    CHBTrace trace(&trace08fc0938);
    h = (*(vg08fc0938 *)(*(char **)self + 708))(self, key);
    if (h) {
        if (c108fc0938(h, s108fc0938, a) || c208fc0938(h, s208fc0938, tab08fc0938[idx]))
            trace.error(s308fc0938);
        else
            return (*(vr08fc0938 *)(*(char **)self + 712))(self, &h);
    }
    (*(vr08fc0938 *)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo trace08fc0af8 __asm__("d_09d78d20");
extern const char s108fc0af8[] __asm__("s_09962618");
extern const char s208fc0af8[] __asm__("s_099627d4");
extern const char s308fc0af8[] __asm__("s_09963c98");
extern int tab08fc0af8[] __asm__("d_09a5cb10");
int c108fc0af8(void *, const char *, int) __asm__("FUN_08049964");
int c208fc0af8(void *, const char *, int) __asm__("FUN_0804ac34");
typedef void *(*vg08fc0af8)(void *, int);
typedef int (*vr08fc0af8)(void *, void **);
int f08fc0af8(void *self, int a, int idx, int key) __asm__("FUN_08fc0af8");
int f08fc0af8(void *self, int a, int idx, int key)
{
    void *h = 0;
    CHBTrace trace(&trace08fc0af8);
    h = (*(vg08fc0af8 *)(*(char **)self + 708))(self, key);
    if (h) {
        if (c108fc0af8(h, s108fc0af8, a) || c208fc0af8(h, s208fc0af8, tab08fc0af8[idx]))
            trace.error(s308fc0af8);
        else
            return (*(vr08fc0af8 *)(*(char **)self + 712))(self, &h);
    }
    (*(vr08fc0af8 *)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo trace08fc1dfc __asm__("d_09d7884c");
extern const char s108fc1dfc[] __asm__("s_09964924");
extern const char s208fc1dfc[] __asm__("s_099627d4");
extern const char s308fc1dfc[] __asm__("s_09964930");
extern int tab08fc1dfc[] __asm__("d_09a5cb10");
int c108fc1dfc(void *, const char *, int) __asm__("FUN_08049964");
int c208fc1dfc(void *, const char *, int) __asm__("FUN_0804ac34");
typedef void *(*vg08fc1dfc)(void *, int);
typedef int (*vr08fc1dfc)(void *, void **);
int f08fc1dfc(void *self, int a, int idx, int key) __asm__("FUN_08fc1dfc");
int f08fc1dfc(void *self, int a, int idx, int key)
{
    void *h = 0;
    CHBTrace trace(&trace08fc1dfc);
    h = (*(vg08fc1dfc *)(*(char **)self + 708))(self, key);
    if (h) {
        if (c108fc1dfc(h, s108fc1dfc, a) || c208fc1dfc(h, s208fc1dfc, tab08fc1dfc[idx]))
            trace.error(s308fc1dfc);
        else
            return (*(vr08fc1dfc *)(*(char **)self + 712))(self, &h);
    }
    (*(vr08fc1dfc *)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo trace08fc28a4 __asm__("d_09d78b10");
extern const char s108fc28a4[] __asm__("s_09962618");
extern const char s208fc28a4[] __asm__("s_099627d4");
extern const char s308fc28a4[] __asm__("s_09964c18");
extern int tab08fc28a4[] __asm__("d_09a5cb10");
int c108fc28a4(void *, const char *, int) __asm__("FUN_08049964");
int c208fc28a4(void *, const char *, int) __asm__("FUN_0804ac34");
typedef void *(*vg08fc28a4)(void *, int);
typedef int (*vr08fc28a4)(void *, void **);
int f08fc28a4(void *self, int a, int idx, int key) __asm__("FUN_08fc28a4");
int f08fc28a4(void *self, int a, int idx, int key)
{
    void *h = 0;
    CHBTrace trace(&trace08fc28a4);
    h = (*(vg08fc28a4 *)(*(char **)self + 708))(self, key);
    if (h) {
        if (c108fc28a4(h, s108fc28a4, a) || c208fc28a4(h, s208fc28a4, tab08fc28a4[idx]))
            trace.error(s308fc28a4);
        else
            return (*(vr08fc28a4 *)(*(char **)self + 712))(self, &h);
    }
    (*(vr08fc28a4 *)(*(char **)self + 716))(self, &h);
    return 0;
}

extern const CHBTraceInfo trace08fca7ec __asm__("d_09d783c0");
extern const char s108fca7ec[] __asm__("s_09968adc");
extern const char s208fca7ec[] __asm__("s_099627d4");
extern const char s308fca7ec[] __asm__("s_09968ae4");
extern int tab08fca7ec[] __asm__("d_09a5cb10");
int c108fca7ec(void *, const char *, int) __asm__("FUN_08049964");
int c208fca7ec(void *, const char *, int) __asm__("FUN_0804ac34");
typedef void *(*vg08fca7ec)(void *, int);
typedef int (*vr08fca7ec)(void *, void **);
int f08fca7ec(void *self, int a, int idx, int key) __asm__("FUN_08fca7ec");
int f08fca7ec(void *self, int a, int idx, int key)
{
    void *h = 0;
    CHBTrace trace(&trace08fca7ec);
    h = (*(vg08fca7ec *)(*(char **)self + 708))(self, key);
    if (h) {
        if (c108fca7ec(h, s108fca7ec, a) || c208fca7ec(h, s208fca7ec, tab08fca7ec[idx]))
            trace.error(s308fca7ec);
        else
            return (*(vr08fca7ec *)(*(char **)self + 712))(self, &h);
    }
    (*(vr08fca7ec *)(*(char **)self + 716))(self, &h);
    return 0;
}
