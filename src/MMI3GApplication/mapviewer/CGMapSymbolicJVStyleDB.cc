/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"

unsigned short CGMapSymbolicJVStyleDB::animationDuration(unsigned from, unsigned maneuver, unsigned state,
                                                         unsigned short distance) const
{
    unsigned short duration = 0;
    if (m_ranges) {
        for (unsigned i = 0; i < m_rangeAmount; i++) {
            const CGMapJVAnimationRange &range = m_ranges[i];
            if (from >= range.m_minimumFrom && from <= range.m_maximumFrom && maneuver >= range.m_minimumManeuver &&
                maneuver <= range.m_maximumManeuver && state >= range.m_minimumState &&
                state <= range.m_maximumState && distance >= range.m_minimumDistance &&
                distance <= range.m_maximumDistance) {
                duration = range.m_duration;
                break;
            }
        }
    }
    return duration;
}
