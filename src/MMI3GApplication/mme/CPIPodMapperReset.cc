/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceMapperReset __asm__("d_09cf88f0");

struct CPIPodMapperView {
    void reset() __asm__("FUN_0878775c");

    char m_pad0[24];
    long long m_24;
    char m_pad32[84];
    int m_116;
};

void CPIPodMapperView::reset()
{
    CHBTrace trace(&traceMapperReset);
    m_116 = 0;
    m_24 = 0;
}
