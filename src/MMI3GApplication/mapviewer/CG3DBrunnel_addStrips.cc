/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZdlPv=0x0807e414 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI15SGBrunnelVertexEC1ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexEC2ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexED1Ev=0x092a0054 _ZN7CHBListI15SGBrunnelVertexED2Ev=0x092a0054 _ZN19CGBrunnelVertexListC1Ev=0x092a6180 _ZN19CGBrunnelVertexListD1Ev=0x092a0054 _ZN7CHBListI14SGBrunnelStripE6insertEiiPKS0_=0x092a7adc _ZN21CGBrunnelRouteSegmentC1Eiyii15SGBrunnelOffseth14SGBrunnelStripPK13CGGRLineStyle=0x092dc1d8 _ZN21CGBrunnelRouteSegmentD1Ev=0x092da104 */
#include "CG3DBrunnelMgr.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceAddStrips __asm__("d_09d89a24");
extern const char textMatch[] __asm__("s_09a08ef8");
extern const char textIntersection[] __asm__("s_09a08f50");
extern const char textCounts[] __asm__("s_09a08f9c");
extern const char textLeaving[] __asm__("s_09a08fb4");

template <> CHBList<SGBrunnelVertex>::CHBList(const CHBList<SGBrunnelVertex> &other);
template <> CHBList<SGBrunnelVertex>::~CHBList();
template <> void CHBList<SGBrunnelVertex>::resize(int count, const SGBrunnelVertex &fill) __asm__("FUN_092a707c");
template <> void CHBList<SGBrunnelVertex>::remove(int first, int last) __asm__("FUN_092dcf7c");
template <> void CHBList<SGBrunnelStrip>::insert(int index, int count, const SGBrunnelStrip *values);
template <> SGBrunnelStrip &CHBList<SGBrunnelStrip>::operator[](int index) __asm__("FUN_092a672c");
template <> void CHBList<SGBrunnelEdge>::remove(int first, int last) __asm__("FUN_092dcfec");

void CG3DBrunnel::addStrips(CHBList<SGBrunnelStrip> &strips)
{
    enum { NotFound = -1 };

    CHBTrace trace(&traceAddStrips);
    for (int i = 0; i < m_segments.count(); i++) {
        if (m_segments[i].m_segment) {
            CGBrunnelVertexList points = m_segments[i].m_segment->line();
            int j;
            int k;
            for (j = 0; j < strips.count(); j++) {
                for (k = 1; k < strips[j].m_left.count() - 1; k++) {
                    if (strips[j].m_left[k].equals(points[0]) || strips[j].m_left[k].equals(points[points.m_count - 1])) {
                        trace.info(textMatch, j, i, k, strips[j].m_left[k].x(), strips[j].m_left[k].y());
                        SGBrunnelStrip rest;
                        rest.m_info = strips[j].m_info;
                        rest.m_left.resize(strips[j].m_left.count() - k, SGBrunnelVertex());
                        for (int l = 0; l < rest.m_left.count(); l++)
                            rest.m_left[l] = strips[j].m_left[l + k];
                        CGBrunnelVertexList &left = strips[j].m_left;
                        left.remove(k + 1, strips[j].m_left.count() - 1);
                        strips.insert(strips.count(), 1, &rest);
                        break;
                    }
                }
            }
            for (j = 0; j < strips.count(); j++) {
                for (k = 1; k < points.count() - 1; k++) {
                    if (strips[j].m_left[0].equals(points[k]) || strips[j].m_left.last().equals(points[k])) {
                        trace.info(textIntersection, j, i, k, points[k].x(), points[k].y());
                        trace.info(textCounts, m_routes.count(), m_segments.count());
                        int edge = m_routes[m_segments[i].m_first].m_edges.indexOf(i);
                        if (edge != NotFound)
                            m_routes[m_segments[i].m_first].m_edges.remove(edge, edge);
                        edge = m_routes[m_segments[i].m_last].m_edges.indexOf(i);
                        if (edge != NotFound)
                            m_routes[m_segments[i].m_last].m_edges.remove(edge, edge);
                        SGBrunnelStrip strip = m_segments[i].m_segment->wholeStrip();
                        const CGGRLineStyle *style = (const CGGRLineStyle *)m_segments[i].m_segment->m_buffer.m_textures;
                        SGBrunnelStrip rest;
                        rest.m_info = strip.m_info;
                        rest.m_left.resize(strip.m_left.count() - k, SGBrunnelVertex());
                        for (int l = 0; l < rest.m_left.count(); l++)
                            rest.m_left[l] = strip.m_left[l + k];
                        strip.m_left.remove(k + 1, strip.m_left.count() - 1);
                        SGBrunnelKey key = m_segments[i].m_segment->key();
                        int options = m_segments[i].m_segment->options();
                        SGBrunnelOffset offset = m_segments[i].m_segment->offset();
                        unsigned char width = m_segments[i].m_segment->width();
                        delete m_segments[i].m_segment;
                        m_segments.remove(i, i);
                        addSegment(new CGBrunnelRouteSegment(key.m_level, key.m_tile, key.m_element, options, offset, width, strip, style));
                        addSegment(new CGBrunnelRouteSegment(key.m_level, key.m_tile, key.m_element, options, offset, width, rest, style));
                        trace.info(textCounts, m_routes.count(), m_segments.count());
                        points = m_segments[i].m_segment->line();
                        break;
                    }
                }
            }
        }
    }
    trace.info(textLeaving, strips.count());
}
