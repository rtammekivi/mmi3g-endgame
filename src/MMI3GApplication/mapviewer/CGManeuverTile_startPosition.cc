/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

int CGManeuverTile::startPosition(int *x, int *y, int maneuver) const
{
    int isFound = 0;
    int street = m_startStreets[maneuver];
    if (street >= 0) {
        if (street < m_streetAmount && m_streets) {
            unsigned short index;
            if (m_streets[street].isLink())
                index = m_streets[street].m_lastNode;
            else
                index = m_streets[street].m_firstNode;
            *x = node(index).m_x;
            *y = node(index).m_y;
            isFound = 1;
        } else
            return isFound;
    }
    return isFound;
}
