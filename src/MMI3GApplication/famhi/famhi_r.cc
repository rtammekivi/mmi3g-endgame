/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace092614d0 __asm__("d_09d83824");
extern const char fmt092614d0[] __asm__("s_099f89dc");
void g092614d0(char *, int, char *) __asm__("FUN_09261474");
void f092614d0(char *self, int a) __asm__("FUN_092614d0");
void f092614d0(char *self, int a)
{
    CHBTrace trace(&trace092614d0);
    trace.info(fmt092614d0, a);
    g092614d0(self, a, self + 540);
}

extern const CHBTraceInfo trace0926158c __asm__("d_09d83830");
extern const char fmt0926158c[] __asm__("s_099f89fc");
void g0926158c(char *, int, char *) __asm__("FUN_09261530");
void f0926158c(char *self, int a) __asm__("FUN_0926158c");
void f0926158c(char *self, int a)
{
    CHBTrace trace(&trace0926158c);
    trace.info(fmt0926158c, a);
    g0926158c(self, a, self + 524);
}

extern const CHBTraceInfo trace09261648 __asm__("d_09d8383c");
extern const char fmt09261648[] __asm__("s_099f8a1c");
void g09261648(char *, int, char *) __asm__("FUN_092615ec");
void f09261648(char *self, int a) __asm__("FUN_09261648");
void f09261648(char *self, int a)
{
    CHBTrace trace(&trace09261648);
    trace.info(fmt09261648, a);
    g09261648(self, a, self + 508);
}

extern const CHBTraceInfo trace09261704 __asm__("d_09d83848");
extern const char fmt09261704[] __asm__("s_099f8a38");
void g09261704(char *, int, char *) __asm__("FUN_092616a8");
void f09261704(char *self, int a) __asm__("FUN_09261704");
void f09261704(char *self, int a)
{
    CHBTrace trace(&trace09261704);
    trace.info(fmt09261704, a);
    g09261704(self, a, self + 492);
}

extern const CHBTraceInfo trace092617c0 __asm__("d_09d83854");
extern const char fmt092617c0[] __asm__("s_099f8a58");
void g092617c0(char *, int, char *) __asm__("FUN_09261764");
void f092617c0(char *self, int a) __asm__("FUN_092617c0");
void f092617c0(char *self, int a)
{
    CHBTrace trace(&trace092617c0);
    trace.info(fmt092617c0, a);
    g092617c0(self, a, self + 476);
}

extern const CHBTraceInfo trace0926187c __asm__("d_09d83860");
extern const char fmt0926187c[] __asm__("s_099f8a74");
void g0926187c(char *, int, char *) __asm__("FUN_09261820");
void f0926187c(char *self, int a) __asm__("FUN_0926187c");
void f0926187c(char *self, int a)
{
    CHBTrace trace(&trace0926187c);
    trace.info(fmt0926187c, a);
    g0926187c(self, a, self + 460);
}
