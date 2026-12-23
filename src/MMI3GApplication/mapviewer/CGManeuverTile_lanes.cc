/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGManeuverTile.h"

enum { MAX_STREETS = 20 };

static inline int isSet(int street, const CGManeuverStreet *streets)
{
    return streets && street >= 0;
}

static inline int isOther(int street, int start)
{
    return street != start && street >= 0;
}

void CGManeuverTile::getLanes(unsigned short maneuver, CGManeuverLanes *lanes) const
{
    const unsigned char index = findManeuver(maneuver);
    const int start = streetOf(index);
    if (isSet(start, m_streets) && start < m_streetAmount) {
        lanes->m_before = laneAmount(start, street(start).isLink());
        int direction = 1 - street(start).isLink();
        int next = nextStreet(start, &direction);
        int i = MAX_STREETS;
        while (isOther(next, start) && next < m_streetAmount && --i >= 0) {
            if (!m_streets[next].isLink() && !m_streets[next].isRamp())
                break;
            next = nextStreet(next, &direction);
        }
        if (next >= m_streetAmount)
            return;
        if (next != start) {
            lanes->m_after = laneAmount(next, direction);
            lanes->m_removed = lanes->m_before - lanes->m_after;
        }
    }
}
