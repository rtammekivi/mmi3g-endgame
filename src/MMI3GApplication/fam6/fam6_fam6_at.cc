/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
extern const CHBTraceInfo i0896f388 __asm__("d_09d05cb8");
extern const char s0896f388[] __asm__("s_096f00f8");
int g0896f388(int) __asm__("FUN_08968034");
void h10896f388(int) __asm__("FUN_08978b14");
void h20896f388(int) __asm__("FUN_08979fb4");
void f0896f388(char *self, int *x) __asm__("FUN_0896f388");
void f0896f388(char *self, int *x)
{
    CHBTrace trace(&i0896f388);
    int v = *x;
    if (v == 0) {
        h10896f388(g0896f388(*(int *)(self + 28)));
    } else {
        trace.warning(s0896f388, v);
        h20896f388(g0896f388(*(int *)(self + 28)));
    }
}

#include "CHBTrace.h"
extern const CHBTraceInfo i0896f3fc __asm__("d_09d05cac");
extern const char s0896f3fc[] __asm__("s_096f0108");
int g0896f3fc(int) __asm__("FUN_08968034");
void h10896f3fc(int) __asm__("FUN_089789ec");
void h20896f3fc(int) __asm__("FUN_08979fb4");
void f0896f3fc(char *self, int *x) __asm__("FUN_0896f3fc");
void f0896f3fc(char *self, int *x)
{
    CHBTrace trace(&i0896f3fc);
    int v = *x;
    if (v == 0) {
        h10896f3fc(g0896f3fc(*(int *)(self + 28)));
    } else {
        trace.warning(s0896f3fc, v);
        h20896f3fc(g0896f3fc(*(int *)(self + 28)));
    }
}

#include "CHBTrace.h"
extern const CHBTraceInfo i0896f470 __asm__("d_09d05ca0");
extern const char s0896f470[] __asm__("s_096f0118");
int g0896f470(int) __asm__("FUN_08968034");
void h10896f470(int) __asm__("FUN_089788c4");
void h20896f470(int) __asm__("FUN_08979fb4");
void f0896f470(char *self, int *x) __asm__("FUN_0896f470");
void f0896f470(char *self, int *x)
{
    CHBTrace trace(&i0896f470);
    int v = *x;
    if (v == 0) {
        h10896f470(g0896f470(*(int *)(self + 28)));
    } else {
        trace.warning(s0896f470, v);
        h20896f470(g0896f470(*(int *)(self + 28)));
    }
}

#include "CHBTrace.h"
extern const CHBTraceInfo i0896f5a4 __asm__("d_09d05c7c");
extern const char s0896f5a4[] __asm__("s_096f0164");
int g0896f5a4(int) __asm__("FUN_08968034");
void h10896f5a4(int) __asm__("FUN_089796d8");
void h20896f5a4(int) __asm__("FUN_08979fb4");
void f0896f5a4(char *self, int *x) __asm__("FUN_0896f5a4");
void f0896f5a4(char *self, int *x)
{
    CHBTrace trace(&i0896f5a4);
    int v = *x;
    if (v == 0) {
        h10896f5a4(g0896f5a4(*(int *)(self + 28)));
    } else {
        trace.warning(s0896f5a4, v);
        h20896f5a4(g0896f5a4(*(int *)(self + 28)));
    }
}
