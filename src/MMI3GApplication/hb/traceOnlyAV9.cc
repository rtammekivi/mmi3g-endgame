/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo info089b79d0 __asm__("d_09d088a4");
extern const char str089b79d0_0[] __asm__("s_09719274");

void trace089b79d0() __asm__("FUN_089b79d0");

void trace089b79d0()
{
    CHBTrace trace(&info089b79d0);
    trace.info(str089b79d0_0);
}

extern const CHBTraceInfo info089b7a1c __asm__("d_09d08898");
extern const char str089b7a1c_0[] __asm__("s_09719274");

void trace089b7a1c() __asm__("FUN_089b7a1c");

void trace089b7a1c()
{
    CHBTrace trace(&info089b7a1c);
    trace.info(str089b7a1c_0);
}

extern const CHBTraceInfo info089ba6d4 __asm__("d_09d08a94");
extern const char str089ba6d4_0[] __asm__("s_0971a3a0");

void trace089ba6d4() __asm__("FUN_089ba6d4");

void trace089ba6d4()
{
    CHBTrace trace(&info089ba6d4);
    trace.error(str089ba6d4_0);
}

extern const CHBTraceInfo info0842ef8c __asm__("d_09cdbf14");
extern const char str0842ef8c_0[] __asm__("s_09513738");

void trace0842ef8c() __asm__("FUN_0842ef8c");

void trace0842ef8c()
{
    CHBTrace trace(&info0842ef8c);
    trace.info(str0842ef8c_0);
}
