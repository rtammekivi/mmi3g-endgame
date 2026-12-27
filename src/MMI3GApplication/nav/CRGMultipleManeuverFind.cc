/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
#include "navManeuvers.h"

struct SVectorInfo {
    int m_0;
    int m_kind;
};

struct SRoadLimit {
    int m_position[4];
    int m_flags;
    int m_kind;
};

struct CRGMultipleManeuverCalc {
    void *m_route;
};

int pairDistance(CRGMultipleManeuverCalc *const self, SManeuver *first, SManeuver *second) __asm__("FUN_082c4d38");
int hasSigns(void *route, int index) __asm__("FUN_082982cc");
const SVectorInfo *vectorInfo(const int *vectors) __asm__("FUN_0821e91c");
int findManeuver(CRGMultipleManeuverCalc *self, int index, int next, SManeuver **maneuver) __asm__("FUN_082c4de0");

static inline int flagOf(int flags, int mask)
{
    return flags & mask;
}

static inline bool isWaiting(int state)
{
    return state == 1 || state == 2;
}

int findManeuver(CRGMultipleManeuverCalc *self, int index, int next, SManeuver **maneuver)
{
    *maneuver = 0;
    if (next <= 1)
        return 0;
    if (next > 7)
        return 0;
    SManeuver *second = s_maneuvers[next];
    SManeuver *first = s_maneuvers[index];
    if (!isManeuverActive(second)) {
        if (isWaiting(second->m_state) && second->m_length > 2500)
            return 3;
        return 1;
    }
    const SRoadLimit *end = (const SRoadLimit *)second->m_d04;
    if (flagOf(end->m_flags, 768))
        return 0;
    if (isLastManeuver(second))
        return 4;
    if (second->m_combination > 1)
        return 0;
    switch (second->m_action) {
    case 7:
    case 11:
    case 17:
        break;
    default:
        return 2;
    }
    int distance = pairDistance(self, first, second);
    if (first->m_endLength - second->m_startLength > distance)
        return 0;
    if (flagOf(end->m_flags, 7168) != 5120 && !flagOf(end->m_kind, 2048))
        return 0;
    for (int i = s_maneuvers[next - 1]->m_endIndex; i <= second->m_start; i++) {
        if (!hasSigns(self->m_route, i))
            return 0;
    }
    if (index != next && second->m_followCount > 2)
        return 3;
    const SVectorInfo *info = vectorInfo(first->m_vectors);
    if (info->m_kind < vectorInfo(second->m_nextVectors)->m_kind)
        return 0;
    *maneuver = second;
    const SRoadLimit *start = (const SRoadLimit *)second->m_cc0;
    if (flagOf(start->m_flags, 7168) != 5120 && !flagOf(start->m_kind, 4096))
        return 5;
    return 6;
}
