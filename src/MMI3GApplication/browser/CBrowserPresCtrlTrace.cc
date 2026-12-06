/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo9cfc344 __asm__("d_09cfc344");
extern const CHBTraceInfo traceInfo9cfc320 __asm__("d_09cfc320");
extern const CHBTraceInfo traceInfo9cfc314 __asm__("d_09cfc314");
extern const CHBTraceInfo traceInfo9cfc2f0 __asm__("d_09cfc2f0");
extern const CHBTraceInfo traceInfo9cfc2e4 __asm__("d_09cfc2e4");
extern const CHBTraceInfo traceInfo9cfc518 __asm__("d_09cfc518");
extern const char text9652f80[] __asm__("s_09652f80");
extern const CHBTraceInfo traceInfo9cfc44c __asm__("d_09cfc44c");
extern const char text965398c[] __asm__("s_0965398c");

class CBrowserPresCtrl {
public:
    void f08816600() __asm__("FUN_08816600");
    void f088167a0() __asm__("FUN_088167a0");
    void f088167dc() __asm__("FUN_088167dc");
    void f088169d8() __asm__("FUN_088169d8");
    void f08816c94() __asm__("FUN_08816c94");
    void f0881716c() __asm__("FUN_0881716c");
    void f088172a8() __asm__("FUN_088172a8");
    void f08817400() __asm__("FUN_08817400");
    void f0881743c() __asm__("FUN_0881743c");
    void f08813fb4() __asm__("FUN_08813fb4");
    void f08815970() __asm__("FUN_08815970");
};

void CBrowserPresCtrl::f08816600()
{
    CHBTrace trace(&traceInfo9cfc344);
}

void CBrowserPresCtrl::f088167a0()
{
    CHBTrace trace(&traceInfo9cfc320);
}

void CBrowserPresCtrl::f088167dc()
{
    CHBTrace trace(&traceInfo9cfc314);
}

void CBrowserPresCtrl::f088169d8()
{
    CHBTrace trace(&traceInfo9cfc2f0);
}

void CBrowserPresCtrl::f08816c94()
{
    CHBTrace trace(&traceInfo9cfc2e4);
}

void CBrowserPresCtrl::f0881716c()
{
    CHBTrace trace(&traceInfo9cfc2e4);
}

void CBrowserPresCtrl::f088172a8()
{
    CHBTrace trace(&traceInfo9cfc2e4);
}

void CBrowserPresCtrl::f08817400()
{
    CHBTrace trace(&traceInfo9cfc2e4);
}

void CBrowserPresCtrl::f0881743c()
{
    CHBTrace trace(&traceInfo9cfc2e4);
}

void CBrowserPresCtrl::f08813fb4()
{
    CHBTrace trace(&traceInfo9cfc518);
    trace.info(text9652f80);
}

void CBrowserPresCtrl::f08815970()
{
    CHBTrace trace(&traceInfo9cfc44c);
    trace.error(text965398c);
}
