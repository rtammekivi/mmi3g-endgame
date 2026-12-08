/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"
extern const CHBTraceInfo ti08571bf0 __asm__("d_09ce0918");
extern const char s08571bf0[] __asm__("s_095650c4");
void g08571bf0(char *, int) __asm__("FUN_08591c10");
void f08571bf0(char *self, int a) __asm__("FUN_08571bf0");
void f08571bf0(char *self, int a)
{
    CHBTrace trace(&ti08571bf0);
    if (trace.isEnabled(64))
        trace.debug(s08571bf0);
    g08571bf0(self + 3464, a);
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti08571cd0 __asm__("d_09ce0918");
extern const char s08571cd0[] __asm__("s_0956511c");
void g08571cd0(char *, int) __asm__("FUN_08591d50");
void f08571cd0(char *self, int a) __asm__("FUN_08571cd0");
void f08571cd0(char *self, int a)
{
    CHBTrace trace(&ti08571cd0);
    if (trace.isEnabled(64))
        trace.debug(s08571cd0);
    g08571cd0(self + 3464, a);
}

#include "CHBTrace.h"
extern const CHBTraceInfo ti08571f68 __asm__("d_09ce0990");
extern const char s08571f68[] __asm__("s_09565238");
void g08571f68(char *, int) __asm__("FUN_0859047c");
void f08571f68(char *self, int a) __asm__("FUN_08571f68");
void f08571f68(char *self, int a)
{
    CHBTrace trace(&ti08571f68);
    if (trace.isEnabled(64))
        trace.debug(s08571f68);
    g08571f68(self + 3516, a);
}
