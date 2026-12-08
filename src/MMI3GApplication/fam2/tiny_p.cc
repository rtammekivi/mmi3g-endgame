/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
extern const CHBTraceInfo ti08571c5c __asm__("d_09ce0918");
extern const char s08571c5c[] __asm__("s_095650f0");
void g08571c5c(char *, int, int) __asm__("FUN_08591ca8");
void f08571c5c(char *self, int a, int b) __asm__("FUN_08571c5c");
void f08571c5c(char *self, int a, int b)
{
    CHBTrace trace(&ti08571c5c);
    if (trace.isEnabled(64))
        trace.debug(s08571c5c);
    g08571c5c(self + 3464, a, b);
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti08571da0 __asm__("d_09ce0918");
extern const char s08571da0[] __asm__("s_09565178");
void g08571da0(char *, int, int) __asm__("FUN_08591e68");
void f08571da0(char *self, int a, int b) __asm__("FUN_08571da0");
void f08571da0(char *self, int a, int b)
{
    CHBTrace trace(&ti08571da0);
    if (trace.isEnabled(64))
        trace.debug(s08571da0);
    g08571da0(self + 3464, a, b);
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti08571ef4 __asm__("d_09ce0990");
extern const char s08571ef4[] __asm__("s_0956520c");
void g08571ef4(char *, int, int) __asm__("FUN_085903c8");
void f08571ef4(char *self, int a, int b) __asm__("FUN_08571ef4");
void f08571ef4(char *self, int a, int b)
{
    CHBTrace trace(&ti08571ef4);
    if (trace.isEnabled(64))
        trace.debug(s08571ef4);
    g08571ef4(self + 3516, a, b);
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti08571fd4 __asm__("d_09ce0990");
extern const char s08571fd4[] __asm__("s_09565268");
void g08571fd4(char *, int, int) __asm__("FUN_08590520");
void f08571fd4(char *self, int a, int b) __asm__("FUN_08571fd4");
void f08571fd4(char *self, int a, int b)
{
    CHBTrace trace(&ti08571fd4);
    if (trace.isEnabled(64))
        trace.debug(s08571fd4);
    g08571fd4(self + 3516, a, b);
}
