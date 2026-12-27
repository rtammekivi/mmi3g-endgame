/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/mapviewer */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"

void CGMapJVRenderer::setManeuver(unsigned short id, int valid, int distance, int hasDistance)
{
    int isChanged = 0;
    int isDistanceChanged = 0;
    if (!valid)
        id = 0;
    if (m_maneuver != id || valid != m_isManeuverValid) {
        m_maneuver = id;
        m_isManeuverValid = valid;
        isChanged = 1;
    }
    if (m_hasDistance != hasDistance || (hasDistance && m_distance != distance)) {
        m_distance = distance;
        m_hasDistance = hasDistance;
        isDistanceChanged = 1;
    }
    if ((m_styles.distanceOverlay() && isDistanceChanged) || (m_styles.showsManeuver() && isChanged))
        redrawIfVisible();
}
