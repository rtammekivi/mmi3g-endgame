/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-strength-reduce -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DBrunnelMgr.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceAddStrip __asm__("d_09d899e8");
extern const char textPoint[] __asm__("s_09a07f48");
extern const char textLine[] __asm__("s_09a07f68");
extern const char textSamePoint[] __asm__("s_09a07f84");
extern const char textRoutePart[] __asm__("s_09a07f98");

enum { DebugLevel = 8 };

int CGBrunnelRouteSegment::addStrip(CHBList<SGBrunnelVertex> points, const CGGRLineStyle *style)
{
    CHBTrace trace(&traceAddStrip);
    m_routeStyle = style;
    if (trace.isEnabled(DebugLevel)) {
        for (int i = 0; i < points.count(); i++)
            trace.info(textPoint, i, points[i].x(), points[i].y(), points[i].z());
        for (int i = 0; i < m_strip.m_left.count(); i++)
            trace.info(textLine, i, m_strip.m_left[i].x(), m_strip.m_left[i].y(), m_strip.m_left[i].z());
    }
    for (int i = 0; i < points.count() - 1; i++) {
        for (int j = 0; j < m_strip.m_left.count(); j++) {
            if ((int)points[i].x() == (int)m_strip.m_left[j].x() && (int)points[i].y() == (int)m_strip.m_left[j].y()) {
                trace.info(textSamePoint, points[i].x(), points[i].y());
                if ((j + 1 < m_strip.m_left.count() && (int)m_strip.m_left[j + 1].x() == (int)points[i + 1].x()
                        && (int)m_strip.m_left[j + 1].y() == (int)points[i + 1].y())
                    || (j - 1 >= 0 && (int)m_strip.m_left[j - 1].x() == (int)points[i + 1].x()
                        && (int)m_strip.m_left[j - 1].y() == (int)points[i + 1].y())) {
                    trace.info(textRoutePart);
                    if (trace.isEnabled(DebugLevel)) {
                        for (int k = 0; k < m_strip.m_left.count(); k++)
                            trace.info(textLine, k, m_strip.m_left[k].x(), m_strip.m_left[k].y(), m_strip.m_left[k].z());
                    }
                    m_isRoute = 1;
                    m_isChanged = 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}
