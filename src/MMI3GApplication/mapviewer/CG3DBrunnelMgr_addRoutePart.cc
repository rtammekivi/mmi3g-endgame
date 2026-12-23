/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 _ZN7CHBListI15SGBrunnelVertexEC1ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexED1Ev=0x092a0054 _ZN7CHBListI15SGBrunnelVertexEC1Ev=0x092a6180 _ZN13CGBrunnelTileC1Ev=0x0925a5d0 _ZN13CGBrunnelTileD1Ev=0x0925a654 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

extern const CHBTraceInfo traceAddRoutePart __asm__("d_09d88fd4");
extern int isBrunnelRouteEnabled __asm__("d_09a5f304");
extern const char textBuffer[] __asm__("s_09a01ca4");
extern const char textIsOutdated[] __asm__("s_09a01cf0");
extern const char textStartCoord[] __asm__("s_09a01d00");
extern const char textKnownPart[] __asm__("s_09a01d28");
extern const char textUpdateStyle[] __asm__("s_09a01d44");
extern const char textUpdateTile[] __asm__("s_09a01d5c");
extern const char textNewPart[] __asm__("s_09a01d94");
extern const char textClass[] __asm__("s_09a01dac");
extern const char textElement[] __asm__("s_09a01dc0");
extern const char textPoint[] __asm__("s_09a01b44");
extern const char textRouteSegment[] __asm__("s_09a01dcc");
extern const char textPartCount[] __asm__("s_09a01dd8");

template <> CHBList<SGBrunnelVertex>::CHBList();
template <> CHBList<SGBrunnelVertex>::CHBList(const CHBList<SGBrunnelVertex> &other);
template <> CHBList<SGBrunnelVertex>::~CHBList();
template <> SGBrunnelVertex &CHBList<SGBrunnelVertex>::operator[](int index) __asm__("FUN_092a007c");
template <> void CHBList<SGBrunnelVertex>::insert(int index, int count, const SGBrunnelVertex *values) __asm__("FUN_092a749c");
template <> void CHBList<SGBrunnelSegment>::insert(int index, int count, const SGBrunnelSegment *values) __asm__("FUN_092a883c");

static inline int both(int a, int b)
{
    return a & b;
}

int CG3DBrunnelMgr::addRoutePart(float scale, const CGBrunnelTile &tile, const int element, const int, const SGBrunnelRoutePoint *points, const int count,
                                 const CGGRLineStyle *style)
{
    CHBTrace trace(&traceAddRoutePart);
    if (!isBrunnelRouteEnabled)
        return 0;
    trace.info(textBuffer, points, style, m_is3D, scale, m_maximumScale);
    int result = 0;
    if (both(points != 0, style != 0) && m_is3D && scale < m_maximumScale) {
        SGBrunnelSegment part;
        part.m_tile = tile;
        part.m_element = element;
        part.m_route = 0;
        part.m_partCount = count;
        SGBrunnelOrigin origin;
        unsigned char shift;
        tile.content()->origin(&origin, &shift);
        trace.info(textIsOutdated, tile.isOutdated());
        trace.info(textStartCoord, points[0].m_x, points[0].m_y, origin.m_x, origin.m_y, shift);
        int level = tile.level();
        unsigned long long id = tile.id();
        for (int i = 0; i < m_segments.count(); i++) {
            int segmentLevel = m_segments[i].m_tile.level();
            unsigned long long segmentId = m_segments[i].m_tile.id();
            if (both(level == segmentLevel, id == segmentId) && part.m_element == m_segments[i].m_element) {
                trace.info(textKnownPart);
                if (m_segments[i].m_route) {
                    m_segments[i].m_route->setRouteStyle(style);
                    trace.info(textUpdateStyle);
                }
                if (m_segments[i].m_tile.isOlderThan(tile)) {
                    m_segments[i].m_tile = tile;
                    trace.info(textUpdateTile);
                }
                return 1;
            }
        }
        SGBrunnelAttributes attributes;
        tile.content()->attributes(element, &attributes);
        CHBList<SGBrunnelVertex> vertices;
        int i;
        trace.info(textNewPart, attributes.m_form);
        trace.info(textClass, attributes.m_class, attributes.m_2, attributes.m_4, attributes.m_6);
        if (attributes.m_form == 2 || attributes.m_form == 3) {
            trace.info(textElement, tile.level(), tile.id(), element);
            for (i = 0; i < count; i++) {
                SGBrunnelVertex vertex((points[i].m_x << shift) + origin.m_x, (points[i].m_y << shift) + origin.m_y, 0);
                vertices.insert(vertices.count(), 1, &vertex);
                trace.info(textPoint, vertices[vertices.count() - 1].m_x, vertices[vertices.count() - 1].m_y);
            }
            part.m_start = vertices[0];
            part.m_end = vertices[vertices.count() - 1];
            for (i = 0; !part.m_route && i < m_brunnels.count(); i++)
                part.m_route = m_brunnels[i]->addRoute(vertices, style);
            trace.info(textRouteSegment, part.m_route);
            result = 1;
            m_segments.insert(m_segments.count(), 1, &part);
            trace.info(textPartCount, m_segments.count());
        }
    }
    return result;
}
