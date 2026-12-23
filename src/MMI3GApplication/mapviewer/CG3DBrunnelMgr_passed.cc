/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

extern const CHBTraceInfo traceHasBeenPassed __asm__("d_09d88fb0");
extern const char textPosition[] __asm__("s_09a018b0");
extern const char textSegment[] __asm__("s_09a018e4");
extern const char textRouteParts[] __asm__("s_09a018fc");
extern const char textPassed[] __asm__("s_09a01920");
extern const char textNotPassed[] __asm__("s_09a01938");

void CG3DBrunnelMgr::setHasBeenPassed(int level, unsigned long long tile, int element, int index,
                                      const SGBrunnelPoint &position)
{
    CHBTrace trace(&traceHasBeenPassed);
    trace.info(textPosition, level, tile, element, index, position.x(), position.y());
    for (int i = 0; i < m_segments.count(); i++) {
        int segmentLevel = m_segments[i].m_tile.level();
        unsigned long long segmentTile = m_segments[i].m_tile.id();
        trace.info(textSegment, i, segmentLevel, segmentTile, segment(i).m_element);
        if (segmentLevel == level & segmentTile == tile && m_segments[i].m_route) {
            trace.info(textRouteParts, m_segments[i].partCount(), index);
            if (m_segments[i].m_element == element && index == m_segments[i].m_partCount - 1) {
                trace.info(textPassed);
                m_segments[i].m_route->setHasBeenPassed(1);
            }
            if (m_segments[i].m_element == element && index == 0) {
                trace.info(textNotPassed);
                m_segments[i].m_route->setHasBeenPassed(0);
            }
        }
    }
}
