/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
extern const CHBTraceInfo i0886f10c __asm__("d_09cfee38");
extern const char s0886f10c[] __asm__("s_0967a4a0");
int w0886f10c(char *) __asm__("FUN_0886ead4");
int g0886f10c(int) __asm__("FUN_091e44ca");
int h0886f10c(int, int) __asm__("FUN_0886e8a4");
int k0886f10c(int, int, int) __asm__("FUN_08c5c738");
void f0886f10c(char *self, const unsigned char *x) __asm__("FUN_0886f10c");
void f0886f10c(char *self, const unsigned char *x)
{
    CHBTrace trace(&i0886f10c);
    trace.info(s0886f10c, *x);
    if (*(int *)(self + 20) == 1 && w0886f10c(self)) {
        h0886f10c(g0886f10c(*(int *)(self + 24)), 1);
        k0886f10c(g0886f10c(*(int *)(self + 24)), 0, 5);
    }
}

#include "CHBTrace.h"
extern const CHBTraceInfo i0886f24c __asm__("d_09cfee20");
extern const char s0886f24c[] __asm__("s_0967a5b8");
int w0886f24c(char *) __asm__("FUN_0886eae8");
int g0886f24c(int) __asm__("FUN_091e44f2");
int h0886f24c(int, int) __asm__("FUN_0886ea5c");
int k0886f24c(int, int, int) __asm__("FUN_08c5c738");
void f0886f24c(char *self, const unsigned char *x) __asm__("FUN_0886f24c");
void f0886f24c(char *self, const unsigned char *x)
{
    CHBTrace trace(&i0886f24c);
    trace.info(s0886f24c, *x);
    if (*(int *)(self + 20) == 1 && w0886f24c(self)) {
        h0886f24c(g0886f24c(*(int *)(self + 24)), 1);
        k0886f24c(g0886f24c(*(int *)(self + 24)), 0, 7);
    }
}

#include "CHBTrace.h"
extern const CHBTraceInfo i0886f4c4 __asm__("d_09cfee2c");
extern const char s0886f4c4[] __asm__("s_0967a65c");
int w0886f4c4(char *) __asm__("FUN_0886ead4");
int g0886f4c4(int) __asm__("FUN_091e44ca");
int h0886f4c4(int, int) __asm__("FUN_0886e8a4");
int k0886f4c4(int, int, int) __asm__("FUN_08c5c738");
void f0886f4c4(char *self, const unsigned char *x) __asm__("FUN_0886f4c4");
void f0886f4c4(char *self, const unsigned char *x)
{
    CHBTrace trace(&i0886f4c4);
    trace.info(s0886f4c4, *x);
    if (*(int *)(self + 20) == 1 && w0886f4c4(self)) {
        h0886f4c4(g0886f4c4(*(int *)(self + 24)), 0);
        k0886f4c4(g0886f4c4(*(int *)(self + 24)), 0, 5);
    }
}

#include "CHBTrace.h"
extern const CHBTraceInfo i0886f54c __asm__("d_09cfee14");
extern const char s0886f54c[] __asm__("s_0967a6ac");
int w0886f54c(char *) __asm__("FUN_0886eae8");
int g0886f54c(int) __asm__("FUN_091e44f2");
int h0886f54c(int, int) __asm__("FUN_0886ea5c");
int k0886f54c(int, int, int) __asm__("FUN_08c5c738");
void f0886f54c(char *self, const unsigned char *x) __asm__("FUN_0886f54c");
void f0886f54c(char *self, const unsigned char *x)
{
    CHBTrace trace(&i0886f54c);
    trace.info(s0886f54c, *x);
    if (*(int *)(self + 20) == 1 && w0886f54c(self)) {
        h0886f54c(g0886f54c(*(int *)(self + 24)), 0);
        k0886f54c(g0886f54c(*(int *)(self + 24)), 0, 7);
    }
}
