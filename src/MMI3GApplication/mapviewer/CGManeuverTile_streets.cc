/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

void CGManeuverTile::markRepeatedStreets()
{
    if (!m_streets || !m_isLoaded)
        return;
    for (unsigned short i = 0; i < m_streetCount; i++) {
        for (unsigned short j = 0; j < i; j++) {
            if (m_streets[i].m_segment == m_streets[j].m_segment
                && m_streets[i].m_segmentTile == m_streets[j].m_segmentTile) {
                m_streets[i].m_isRepeated = 1;
                break;
            }
        }
    }
}
