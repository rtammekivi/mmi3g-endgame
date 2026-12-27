/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DBrunnelMgr.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCheckSegment __asm__("d_09d88f98");

int CG3DBrunnelMgr::checkSegment(unsigned long long tile, const int element, float &height,
                                 SGBrunnelNamingHint *const hint, float x, float y) const
{
    CHBTrace trace(&traceCheckSegment);
    if (tile == 0)
        return 0;
    int result = 0;
    int i = 0;
    SGBrunnelPosition position(x, y);
    while (!result && i < m_brunnels.count()) {
        if (brunnel(i)->bounds().contains(position))
            result = brunnel(i)->checkSegment(tile, element, height, hint, x, y);
        i++;
    }
    return result;
}
