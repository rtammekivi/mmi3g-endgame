/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI15SGBrunnelVertexEC1ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexED1Ev=0x092a0054 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

extern const CHBTraceInfo traceAddStrip __asm__("d_09d89a30");
extern const char textInside[] __asm__("s_09a08744");

static inline bool isSet(const int &flag)
{
    return flag != 0;
}

CGBrunnelRouteSegment *CG3DBrunnel::addRoute(CHBList<SGBrunnelVertex> points, const CGGRLineStyle *style) const
{
    CHBTrace trace(&traceAddStrip);
    CGBrunnelRouteSegment *result = 0;
    int isInside = 0;
    SGBrunnelPosition first(points[0].m_x, points[0].m_y);
    if (m_bounds.contains(first)) {
        SGBrunnelPosition last(points[points.count() - 1].m_x, points[points.count() - 1].m_y);
        if (m_bounds.contains(last))
            isInside = 1;
    }
    if (isSet(isInside)) {
        trace.info(textInside);
        for (int i = 0; !result && i < m_segments.count(); i++) {
            if (segment(i)->addStrip(points, style))
                result = segment(i);
        }
    }
    return result;
}
