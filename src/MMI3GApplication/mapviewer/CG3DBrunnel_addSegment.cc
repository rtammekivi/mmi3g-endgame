/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 _ZN19SGBrunnelNamingHintC1Ev=0x093c5544 _ZN18CGBrunnelIndexListC1Ev=0x08099b5c _ZN18CGBrunnelIndexListD1Ev=0x080728e0 _ZN19CGBrunnelHeightListC1Ev=0x081231d0 _ZN19CGBrunnelHeightListD1Ev=0x08111b1c _ZN7CHBListI15SGBrunnelVertexEC2ERKS1_=0x092a647c _ZN19CGBrunnelVertexListD1Ev=0x092a0054 */
#include "CG3DBrunnelMgr.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceAddSegment __asm__("d_09d89a3c");
extern const char textCounts[] __asm__("s_09a08d68");
extern const char textPosition[] __asm__("s_09a08d88");
extern const char textCompare[] __asm__("s_09a08dac");
extern const char textFits[] __asm__("s_09a08dd0");
extern const char textEdgeStored[] __asm__("s_09a08dd8");
extern const char textEdgeAdded[] __asm__("s_09a08de8");
extern const char textConnection[] __asm__("s_09a08e24");

template <> CHBList<SGBrunnelVertex>::CHBList(const CHBList<SGBrunnelVertex> &other);
template <> void CHBList<SGBrunnelRoute>::insert(int index, int count, const SGBrunnelRoute *values) __asm__("FUN_092de7fc");

void CG3DBrunnel::addSegment(CGBrunnelRouteSegment *segment)
{
    enum { Unknown = -1, DetailLevel = 8 };

    CHBTrace trace(&traceAddSegment);
    if (segment) {
        m_bounds.include(segment->area());
        int i;
        SGBrunnelEdge edge;
        edge.m_segment = segment;
        edge.m_first = Unknown;
        edge.m_last = Unknown;
        SGBrunnelRoute route;
        route.m_edges.append(m_segments.count());
        SGBrunnelVertex position = segment->start();
        route.m_position = position;
        trace.info(textCounts, m_routes.count(), m_segments.count());
        trace.info(textPosition, position.x(), position.y());
        for (i = 0; i < m_routes.count() && edge.m_first == Unknown; i++) {
            trace.info(textCompare, i, m_routes[i].m_position.x(), m_routes[i].m_position.y());
            if (m_routes[i].m_position.x() == position.x() && m_routes[i].m_position.y() == position.y()) {
                edge.m_first = i;
                m_routes[i].m_edges.append(m_segments.count());
                if (trace.isEnabled(DetailLevel)) {
                    trace.info(textFits);
                    for (int j = 0; j < m_routes[i].m_edges.count(); j++)
                        trace.info(textEdgeStored, m_routes[i].m_edges[j]);
                }
            }
        }
        if (edge.m_first == Unknown) {
            edge.m_first = m_routes.count();
            m_routes.insert(m_routes.count(), 1, &route);
        }
        position = segment->end();
        route.m_position = position;
        trace.info(textPosition, position.x(), position.y());
        for (i = 0; i < m_routes.count() && edge.m_last == Unknown; i++) {
            trace.info(textCompare, i, m_routes[i].m_position.x(), m_routes[i].m_position.y());
            if (m_routes[i].m_position.x() == position.x() && m_routes[i].m_position.y() == position.y()) {
                edge.m_last = i;
                m_routes[i].m_edges.append(m_segments.count());
                if (trace.isEnabled(DetailLevel)) {
                    trace.info(textFits);
                    for (int j = 0; j < m_routes[i].m_edges.count(); j++)
                        trace.info(textEdgeStored, m_routes[i].m_edges[j]);
                }
            }
        }
        if (edge.m_last == Unknown) {
            edge.m_last = m_routes.count();
            m_routes.insert(m_routes.count(), 1, &route);
        }
        m_segments.insert(m_segments.count(), 1, &edge);
        trace.info(textEdgeAdded, edge.m_segment->wholeStrip().m_left[0].x(), edge.m_segment->wholeStrip().m_left[0].y(),
            edge.m_segment->wholeStrip().m_left.last().x(), edge.m_segment->wholeStrip().m_left.last().y());
        trace.info(textConnection, edge.m_first, m_routes[edge.m_first].m_position.x(), m_routes[edge.m_first].m_position.y(), edge.m_last,
            m_routes[edge.m_last].m_position.x(), m_routes[edge.m_last].m_position.y());
    }
}
