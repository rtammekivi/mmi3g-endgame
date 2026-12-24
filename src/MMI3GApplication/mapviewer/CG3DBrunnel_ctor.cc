/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN19SGBrunnelNamingHintC1Ev=0x093c5544 _ZN18CGBrunnelIndexListC1Ev=0x08099b5c _ZN18CGBrunnelIndexListD1Ev=0x080728e0 _ZN19CGBrunnelHeightListC1Ev=0x081231d0 _ZN19CGBrunnelHeightListD1Ev=0x08111b1c _ZN15SGBrunnelBoundsC1Ev=0x080cd118 _ZN7CHBListI14SGBrunnelRouteEC1Ev=0x092dc598 _ZN7CHBListI13SGBrunnelEdgeEC1Ev=0x092dc574 _ZN7CHBListI15SGBrunnelVertexEC1ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexEC2ERKS1_=0x092a647c _ZN7CHBListI15SGBrunnelVertexED1Ev=0x092a0054 _ZN7CHBListI15SGBrunnelVertexED2Ev=0x092a0054 _ZN19CGBrunnelVertexListD1Ev=0x092a0054 _ZN11CG3DBrunnelC1Eiiyii15SGBrunnelOffseth14SGBrunnelStripPK13CGGRLineStyle=0x092df048 _ZN21CGBrunnelRouteSegmentC1Eiyii15SGBrunnelOffseth14SGBrunnelStripPK13CGGRLineStyle=0x092dc1d8 */
#include "CG3DBrunnelMgr.h"

template <> CHBList<SGBrunnelRoute>::CHBList();
template <> CHBList<SGBrunnelEdge>::CHBList();
template <> CHBList<SGBrunnelVertex>::~CHBList();
template <> CHBList<SGBrunnelVertex>::CHBList(const CHBList<SGBrunnelVertex> &other);
template <> void CHBList<SGBrunnelRoute>::insert(int index, int count, const SGBrunnelRoute *values) __asm__("FUN_092de7fc");

CG3DBrunnel::CG3DBrunnel(int layer, int level, unsigned long long tile, int element, int options, SGBrunnelOffset offset, unsigned char width,
    SGBrunnelStrip strip, const CGGRLineStyle *style)
    : m_heightSource((const CGBrunnelHeightSource *)layer), m_isHeightMissing(0)
{
    SGBrunnelEdge edge;
    edge.m_segment = new CGBrunnelRouteSegment(level, tile, element, options, offset, width, strip, style);
    edge.m_first = 0;
    edge.m_last = 1;
    m_segments.insert(m_segments.count(), 1, &edge);
    SGBrunnelRoute route;
    route.m_edges.append(0);
    route.m_position = strip.m_left[0];
    m_routes.insert(m_routes.count(), 1, &route);
    route.m_position = strip.m_left[strip.m_left.count() - 1];
    m_routes.insert(m_routes.count(), 1, &route);
    m_bounds.include(m_segments[0].m_segment->area());
}
