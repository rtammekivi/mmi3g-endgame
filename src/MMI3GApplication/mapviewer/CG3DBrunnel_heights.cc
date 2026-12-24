/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DBrunnelMgr.h"
#include "CHBTrace.h"

float squareRoot(float value) __asm__("FUN_08049788");

extern const CHBTraceInfo traceInterpolateHeights __asm__("d_09d89a54");
extern const char textValuesAtStart[] __asm__("s_09a08708");
extern const char textKnot[] __asm__("s_09a08718");
extern const char textValuesAtEnd[] __asm__("s_09a08734");

enum { DebugLevel = 8 };

static inline float distance(const SGBrunnelVertex &from, const SGBrunnelVertex &to)
{
    return squareRoot((from.m_x - to.m_x) * (from.m_x - to.m_x) + (from.m_y - to.m_y) * (from.m_y - to.m_y));
}

void CG3DBrunnel::interpolateHeights(CGBrunnelIndexList &knots)
{
    CHBTrace trace(&traceInterpolateHeights);
    if (trace.isEnabled(DebugLevel)) {
        trace.info(textValuesAtStart);
        for (int i = 0; i < knots.count(); i++)
            trace.info(textKnot, i, m_routes[knots[i]].m_position.m_x, m_routes[knots[i]].m_position.m_y, m_routes[knots[i]].m_position.m_z,
                m_routes[knots[i]].m_isUpToDate);
    }
    if (!route(knots, knots.count() - 1).m_isUpToDate) {
        m_routes[knots[knots.count() - 1]].m_position = m_routes[knots[0]].m_position;
        m_routes[knots[knots.count() - 1]].m_isUpToDate = 1;
    }
    if (!m_routes[knots[0]].m_isUpToDate) {
        m_routes[knots[0]].m_position = m_routes[knots[knots.count() - 1]].m_position;
        m_routes[knots[0]].m_isUpToDate = 1;
    }
    for (int i = 1; i < knots.count() - 1; i++) {
        SGBrunnelVertex position = m_routes[knots[i]].m_position;
        SGBrunnelVertex first = m_routes[knots[0]].m_position;
        SGBrunnelVertex last = m_routes[knots[knots.count() - 1]].m_position;
        float fromFirst = distance(position, first);
        float fromLast = distance(position, last);
        float ratio = fromFirst / (fromFirst + fromLast);
        m_routes[knots[i]].m_position.m_z = last.m_z * ratio + (1.0f - ratio) * first.m_z;
        m_routes[knots[i]].m_isUpToDate = 1;
    }
    if (trace.isEnabled(DebugLevel)) {
        trace.info(textValuesAtEnd);
        for (int i = 0; i < knots.count(); i++)
            trace.info(textKnot, i, m_routes[knots[i]].m_position.m_x, m_routes[knots[i]].m_position.m_y, m_routes[knots[i]].m_position.m_z,
                m_routes[knots[i]].m_isUpToDate);
    }
}
