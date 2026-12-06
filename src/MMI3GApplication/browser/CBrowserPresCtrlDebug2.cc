/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int getValue(void *p) __asm__("FUN_0881f348");

extern const CHBTraceInfo traceInfo9cfc5e4 __asm__("d_09cfc5e4");
extern const char text9652df0[] __asm__("s_09652df0");
extern const CHBTraceInfo traceInfo9cfc5d8 __asm__("d_09cfc5d8");
extern const char text9652e08[] __asm__("s_09652e08");

class CBrowserPresCtrl {
public:
    void f08813508() __asm__("FUN_08813508");
    void f0881357c() __asm__("FUN_0881357c");

private:
    char m_0[456];
    char m_1c8[1];
    char m_1c9[0x438 - 457];
    char m_438[1];
};

void CBrowserPresCtrl::f08813508()
{
    CHBTrace trace(&traceInfo9cfc5e4);
    if (trace.isEnabled(64))
        trace.debug(text9652df0, getValue(m_438));
}

void CBrowserPresCtrl::f0881357c()
{
    CHBTrace trace(&traceInfo9cfc5d8);
    if (trace.isEnabled(64))
        trace.debug(text9652e08, getValue(m_438));
}
