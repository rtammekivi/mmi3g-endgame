/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 _ZN7CHBListI15SGBrunnelVertexEC1ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexED1Ev=0x092a0054 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

extern const CHBTraceInfo traceRemoveSegments __asm__("d_09d88fa4");
extern const char textTile[] __asm__("s_09a01974");
extern const char textCompare[] __asm__("s_09a0197c");
extern const char textOutdated[] __asm__("s_09a01994");
extern const char textDelete[] __asm__("s_09a019d4");
extern const char textStart[] __asm__("s_09a019e4");
extern const char textEnd[] __asm__("s_09a01a00");
extern const char textSameCount[] __asm__("s_09a01a18");
extern const char textNonRoute[] __asm__("s_09a01a58");

enum { TraceDebug = 8 };

template <> CHBList<SGBrunnelVertex>::CHBList(const CHBList<SGBrunnelVertex> &other);
template <> CHBList<SGBrunnelVertex>::~CHBList();
template <> SGBrunnelVertex &CHBList<SGBrunnelVertex>::operator[](int index) __asm__("FUN_092a007c");
template <> void CHBList<SGBrunnelSegment>::remove(int first, int last) __asm__("FUN_092a70f8");

void CG3DBrunnelMgr::removeSegments(const CGBrunnelTile &tile, int level, unsigned long long id)
{
    CHBTrace trace(&traceRemoveSegments);
    trace.info(textTile, level, id);
    for (int i = 0; i < m_segments.count(); i++) {
        int segmentLevel = m_segments[i].m_tile.level();
        unsigned long long segmentId = m_segments[i].m_tile.id();
        trace.info(textCompare, segmentLevel, segmentId);
        trace.info(textOutdated, m_segments[i].m_tile.isOutdated(), i,
                   tile.isOlderThan(m_segments[i].m_tile) ^ 1);
        if (m_segments[i].m_tile.isOutdated()
            || (segmentLevel == level & segmentId == id
                && !tile.isOlderThan(m_segments[i].m_tile))) {
            if (m_segments[i].m_route) {
                if (trace.isEnabled(TraceDebug)) {
                    CHBList<SGBrunnelVertex> points(m_segments[i].m_route->points());
                    trace.info(textDelete);
                    trace.info(textStart, points[0].m_x, points[0].m_y);
                    trace.info(textEnd, points[points.count() - 1].m_x, points[points.count() - 1].m_y);
                }
                SGBrunnelVertex start = m_segments[i].m_start;
                SGBrunnelVertex end = m_segments[i].m_end;
                int sameCount = 0;
                for (int j = 0; j < m_segments.count(); j++) {
                    if (m_segments[j].m_start.equals(start) && m_segments[j].m_end.equals(end))
                        sameCount++;
                }
                trace.info(textSameCount, sameCount);
                if (sameCount == 1) {
                    trace.info(textNonRoute);
                    m_segments[i].m_route->setIsRoute(0);
                    m_segments[i].m_route->setHasBeenPassed(0);
                }
            }
            m_segments.remove(i, i);
            i--;
        }
    }
}
