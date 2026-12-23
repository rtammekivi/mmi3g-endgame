/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __floatdidf=0x08048fa8 sqrt=0x08048dcc _ZN14CGTmcEventAreaC1Ev=0x080bbd60 _ZN14CGTmcEventAreaC1ERK15CGTmcEventPointRK14CGTmcEventSize=0x080bc2a0 */
#include "CGTmcEvent.h"
#include "CHBTrace.h"

double squareRoot(double value) __asm__("FUN_08048dcc");
double roundUp(double value) __asm__("FUN_080494b0");

extern const CHBTraceInfo traceCalculateBoundingRect __asm__("d_09d8ad58");
extern const char s_extent[] __asm__("s_09a137e0");
extern const char s_bounding[] __asm__("s_09a13800");

void CGTmcEvent::calculateBoundingRect()
{
    CHBTrace trace(&traceCalculateBoundingRect);
    if (!m_points.isEmpty()) {
        const CGTmcEventPointList &points = m_points;
        CGTmcEventPoint min(m_points.at(0).x(), m_points.at(0).y());
        CGTmcEventPoint max(min);
        for (int i = 1; i < points.count(); i++) {
            const CGTmcEventPoint &point = m_points.at(i);
            if (min.m_x > point.m_x)
                min.m_x = point.m_x;
            else if (max.m_x < point.m_x)
                max.m_x = point.m_x;
            if (min.m_y > point.m_y)
                min.m_y = point.m_y;
            else if (max.m_y < point.m_y)
                max.m_y = point.m_y;
        }
        trace.info(s_extent, min.m_x, min.m_y, max.m_x, max.m_y);
        int width = max.x() - min.x();
        int height = max.y() - min.y();
        int margin = (int)roundUp(squareRoot((long long)width * width + (long long)height * height));
        if (margin == 0)
            margin = 1;
        max.add(margin, margin);
        min.subtract(margin, margin);
        CGTmcEventSize size(max.m_x - min.m_x, max.m_y - min.m_y);
        m_area = CGTmcEventArea(min, CGTmcEventSize(size));
        trace.info(s_bounding, m_area.left(), m_area.top(), m_area.right(), m_area.bottom());
    } else {
        CGTmcEventArea empty;
        m_area = empty;
    }
}
