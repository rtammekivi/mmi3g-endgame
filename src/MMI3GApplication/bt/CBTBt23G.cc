/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08986e6c __asm__("d_09d069f0");
extern const char name08986e6c[] __asm__("s_096fb9f4");
extern char vt0a08986e6c[] __asm__("d_096fb924");
extern char vt1a08986e6c[] __asm__("d_096fb9c4");
void base08986e6c(char *self, const char *name) __asm__("FUN_08718948");
void reg08986e6c(char *self, unsigned id, int n) __asm__("FUN_08718b30");
void init08986e6c(char *self) __asm__("FUN_08986e24");
void sub08986e6c(char *self, int a, int b, int c) __asm__("FUN_08589018");
void sub2a08986e6c(char *self, int a, int b, int c) __asm__("FUN_08623808");

void ctor08986e6c(char *self, int arg) __asm__("FUN_08986e6c");
void ctor08986e6c(char *self, int arg)
{
    base08986e6c(self, name08986e6c);
    *(int *)(self + 28) = arg;
    *(int *)self = (int)vt0a08986e6c;
    *(int *)(self + 16) = (int)vt1a08986e6c;
    *(int *)(self + 32) = -1;
    CHBTrace trace(&trace08986e6c);
    reg08986e6c(self, 0x80000001, 1);
    reg08986e6c(self, 0x80000000, 1);
    reg08986e6c(self, 0x80000003, 1);
    reg08986e6c(self, 0x80000005, 1);
    init08986e6c(self);
    sub08986e6c(self, 4, 0x5000, 0);
    sub08986e6c(self, 4, 0x5001, 0);
    sub2a08986e6c(self, 4, 0x30000, 0);
    sub08986e6c(self, 4, 0x30002, 0);
}
