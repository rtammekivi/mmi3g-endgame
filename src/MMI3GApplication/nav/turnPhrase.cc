/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "maneuverRecord.h"

extern char isMotorwayOnly __asm__("d_098749af");

const short *turnAngle(const SManeuverRecord *maneuver) __asm__("FUN_0821e948");
int absolute(int value) __asm__("FUN_0804cdac");
int turnPhrase(const SManeuverRecord *maneuver, int isLater, int isAnnounced) __asm__("FUN_082a52c0");

static inline int isEither(int first, int second)
{
    return first | second;
}

int turnPhrase(const SManeuverRecord *maneuver, int isLater, int isAnnounced)
{
    short angle = absolute(*turnAngle(maneuver));
    isLater = isMotorwayOnly ? 0 : isLater;
    if (isAnnounced) {
        switch (maneuver->m_kind) {
        case 3:
            return 41;
        case 9:
        case 10:
            return 2;
        case 8:
        case 14:
        case 15:
        case 21:
            return 3;
        case 20:
            return 45;
        case 23:
            return 31;
        }
    }
    if (maneuver->m_side == 1) {
        if (isLater)
            return 21;
        if (maneuver->m_street == 1)
            return 11;
        if (maneuver->m_street == 2)
            return 12;
        if (isEither(maneuver->m_kind == 17, maneuver->m_kind == 11))
            return 5;
        if (maneuver->m_kind == 18)
            return 7;
        if (maneuver->m_kind == 5 || maneuver->m_kind == 6) {
            if (angle > 69 && maneuver->m_street != 1)
                return 10;
            return 11;
        }
        if (isMotorwayOnly && maneuver->m_kind == 7)
            return 13;
        return 10;
    }
    if (maneuver->m_side == 2) {
        if (isLater)
            return 22;
        if (maneuver->m_street == 1)
            return 16;
        if (maneuver->m_street == 2)
            return 17;
        if (isEither(maneuver->m_kind == 17, maneuver->m_kind == 11))
            return 6;
        if (maneuver->m_kind == 18)
            return 9;
        if (maneuver->m_kind == 5 || maneuver->m_kind == 6) {
            if (angle > 69 && maneuver->m_street != 1)
                return 15;
            return 16;
        }
        if (isMotorwayOnly && maneuver->m_kind == 7)
            return 18;
        return 15;
    }
    if (isLater)
        return 26;
    if (maneuver->m_kind == 18)
        return 8;
    return 20;
}
