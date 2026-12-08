/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
extern const CHBTraceInfo ti08571b8c __asm__("d_09ce0918");
extern const char s08571b8c[] __asm__("s_09565090");
void g08571b8c(char *) __asm__("FUN_08591bb4");
void f08571b8c(char *self) __asm__("FUN_08571b8c");
void f08571b8c(char *self)
{
    CHBTrace trace(&ti08571b8c);
    if (trace.isEnabled(64))
        trace.debug(s08571b8c);
    g08571b8c(self + 3464);
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti08571d3c __asm__("d_09ce0918");
extern const char s08571d3c[] __asm__("s_09565148");
void g08571d3c(char *) __asm__("FUN_08591de4");
void f08571d3c(char *self) __asm__("FUN_08571d3c");
void f08571d3c(char *self)
{
    CHBTrace trace(&ti08571d3c);
    if (trace.isEnabled(64))
        trace.debug(s08571d3c);
    g08571d3c(self + 3464);
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti08571e14 __asm__("d_09ce0918");
extern const char s08571e14[] __asm__("s_095651a8");
void g08571e14(char *) __asm__("FUN_08591f0c");
void f08571e14(char *self) __asm__("FUN_08571e14");
void f08571e14(char *self)
{
    CHBTrace trace(&ti08571e14);
    if (trace.isEnabled(64))
        trace.debug(s08571e14);
    g08571e14(self + 3464);
}
