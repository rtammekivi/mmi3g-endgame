/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"

struct SManeuverState {
    char m_0[1504];
    unsigned int m_action;
    char m_1508[1812];
    int m_distance;
};

struct SAnnouncementOptions {
    char m_0[261];
    char m_isPrepared;
};

extern int currentElement __asm__("d_09cafe60");
extern int currentDistance __asm__("d_09cafe54");

CRGRouteList *routeList() __asm__("FUN_0829908c");
int turnAnnouncement(const SManeuverState *state, int second, int third) __asm__("FUN_082a52c0");
int maneuverAnnouncement(const SAnnouncementOptions *options, const SManeuverState *state) __asm__("FUN_082a5430");

int maneuverAnnouncement(const SAnnouncementOptions *options, const SManeuverState *state)
{
    int result = 0;
    switch (state->m_action) {
    case 9:
        result = 2;
        break;
    case 10:
        result = 2;
        break;
    case 14:
        result = 3;
        if (routeList()->isGuidanceFlag100(currentElement) || currentDistance <= state->m_distance) {
            if (options->m_isPrepared)
                result = 15;
            else
                result = 10;
        }
        break;
    case 8:
        result = 3;
        break;
    case 15:
        result = 4;
        if (routeList()->isGuidanceFlag100(currentElement) || currentDistance <= state->m_distance) {
            if (options->m_isPrepared)
                result = 15;
            else
                result = 10;
        }
        break;
    case 21:
        result = 47;
        break;
    case 20:
        result = 45;
        break;
    case 1:
    case 2:
    case 5:
    case 6:
    case 17:
    case 18:
        result = turnAnnouncement(state, 0, 0);
        break;
    case 3:
    case 12:
    case 13:
    case 16:
    case 19:
        result = 1;
        break;
    case 0:
    case 22:
        result = 20;
        break;
    case 28:
        result = 1;
        break;
    case 29:
    case 30:
        result = 41;
        break;
    }
    return result;
}
