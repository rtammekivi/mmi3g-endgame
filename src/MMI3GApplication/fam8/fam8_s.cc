/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2TmC1Ev=0x08073e7c _ZN2TmD1Ev=0x0804d504 */
#include "CHBTrace.h"
extern const CHBTraceInfo ti __asm__("d_09ce13f0");
struct Tm { int a[4]; Tm(); ~Tm(); };
int g(int, char *, Tm *) __asm__("FUN_08dcca18");
extern const char s0859c738[] __asm__("s_09576818");
void f0859c738(char *self, int *a) __asm__("FUN_0859c738");
void f0859c738(char *self, int *a)
{
    CHBTrace t(&ti);
    if (t.isEnabled(64))
        t.debug(s0859c738, *a);
    if (*a) {
        char *o = *(char **)(self + 8);
        int v = *(int *)(o + 40);
        char *p = o + 16;
        Tm tm;
        g(v, p, &tm);
    }
}
extern const char s0859c7c8[] __asm__("s_0957684c");
void f0859c7c8(char *self, int *a) __asm__("FUN_0859c7c8");
void f0859c7c8(char *self, int *a)
{
    CHBTrace t(&ti);
    if (t.isEnabled(64))
        t.debug(s0859c7c8, *a);
    if (*a) {
        char *o = *(char **)(self + 8);
        int v = *(int *)(o + 36);
        char *p = o + 16;
        Tm tm;
        g(v, p, &tm);
    }
}
