/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-follow-jumps -fno-if-conversion -fno-if-conversion2 -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CRouteManager.h"

int tripSegmentCount(int trip) __asm__("FUN_08ed1098");

int CRouteManager::getNextDestination(int offset, int *const distance)
{
    int state = -1;
    *distance = -1;
    if (m_engine.m_reporter->isIdle(0)) {
        CRoute *route = m_routes.route(ROUTE_ACTIVE);
        const CRouteSegment *segment = route->segment();
        if (route) {
            state = 3;
            int target = segment->target();
            int index = (unsigned char)segment->index();
            int count = (unsigned char)tripSegmentCount(target);
            index += offset;
            if (index < count) {
                route = m_routes.subRoute(target, index);
                if (route) {
                    if (route->isValid()) {
                        state = 2;
                        int length = route->distanceToEnd();
                        *distance = length;
                        if (length != -1) {
                            state = 0;
                            if (index + 1 == count)
                                state = 1;
                        }
                    } else {
                        state = 3;
                    }
                } else {
                    state = 3;
                }
            }
        }
    }
    return state;
}
