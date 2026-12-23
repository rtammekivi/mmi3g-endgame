/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CG3DBrunnelMgr.h"

void CG3DBrunnelMgr::setStyle(int level, unsigned long long tile, int element, const CGGRLineStyle *style)
{
    if (style) {
        for (int i = 0; i < m_segments.count(); i++) {
            int segmentLevel = m_segments[i].m_tile.level();
            unsigned long long segmentTile = m_segments[i].m_tile.id();
            if (segmentLevel == level & segmentTile == tile && m_segments[i].m_element == element && m_segments[i].m_route) {
                m_segments[i].m_route->setStyle(style);
                return;
            }
        }
    }
}
