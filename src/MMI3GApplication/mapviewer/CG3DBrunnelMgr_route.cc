/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CG3DBrunnelMgr.h"

template <> SGBrunnelSegment &CHBList<SGBrunnelSegment>::operator[](int index) __asm__("FUN_092a6960");

void CG3DBrunnelMgr::setRoute(int level, unsigned long long tile, int element, int route)
{
    if (route) {
        for (int i = 0; i < m_segments.count(); i++) {
            int segmentLevel = m_segments[i].m_tile.level();
            unsigned long long segmentTile = m_segments[i].m_tile.id();
            if (segmentLevel == level & segmentTile == tile && m_segments[i].m_element == element && m_segments[i].m_route) {
                m_segments[i].m_route->setRoute(route);
                return;
            }
        }
    }
}
