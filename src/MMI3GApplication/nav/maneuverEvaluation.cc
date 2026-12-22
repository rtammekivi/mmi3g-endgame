/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"
#include "segmentPosition.h"

struct SRoad {
    short m_length;
    short m_2;
    int m_4[3];
    int m_attributes;
    int m_properties;
    int m_24[15];
};

struct STurnShape {
    char m_0[5];
    char m_isJunction;
    char m_6[16];
    char m_isTurning;
    char m_23[4];
    char m_isStraight;
    char m_28;
    char m_isHidden;
    char m_30[12];
    char m_isLeft;
    char m_43[14];
    char m_isDoubleTurn;
    char m_58[54];
    short m_distance;
    short m_offset;
    int m_116;
    int m_side;
    int m_124;
};

struct SExitSearch {
    int m_0[3];
    int m_nearest;
    int m_isActive;
};

struct CManeuverStreet {
    int m_id;
};

struct SManeuver {
    char m_0[636];
    int m_route;
    int m_640[5];
    short m_id;
    short m_662;
    int m_664[210];
    int m_kind;
    int m_1508[6];
    int m_announcement;
    CManeuverStreet m_street;
    int m_1540[67];
    int m_repeatedTurn;
    int m_isSpoken;
    int m_1816[358];
    int m_first;
    int m_3252[3];
    SSegmentPart m_from;
    int m_3320[2];
    int m_last;
    SSegmentPart m_to;
    int m_3388[2];
    int m_exitDistance;
};

struct SLaneAngle {
    short m_angle;
    char m_isKnown;
    char m_3;
    int m_kind;
    int m_8[2];
};

class CLaneAngles {
public:
    unsigned int count() const __asm__("FUN_0828f8c0");
    SLaneAngle *at(int index) const __asm__("FUN_0828c7e2");

    int m_0;
};

struct SManeuverLanes {
    int m_0[4];
    CLaneAngles m_angles;
};

struct SVehicleSettings {
    int m_0[2];
    int m_mode;
};

struct SExitSearch;
struct SRouteState;
struct SZone;

extern SVehicleSettings *vehicleSettings __asm__("d_09874968");
extern char isDoubleTurnGuided __asm__("d_09a5b283");

void resetManeuver(SManeuver *maneuver) __asm__("FUN_0828b8ec");
int isActive(const SManeuver *maneuver) __asm__("FUN_0821e930");
SManeuverLanes *crossingLanes(SManeuver *maneuver) __asm__("FUN_0821e948");
short nextManeuverId() __asm__("FUN_0828b364");
int angleDifference(int first, int second) __asm__("FUN_08e80d30");
int roundaboutPart(CRGRouteList *list, int index) __asm__("FUN_08298714");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int crossingKind(const SSegmentPart *part)
{
    return part->m_direction + (((unsigned int)part->m_attributes >> 3) & 3);
}

struct SRoadChange {
    CRGRouteList *m_list;
    char m_4[3021];
    signed char m_pendingTurns;

    int prepare(SExitSearch *search, SManeuver *maneuver) const __asm__("FUN_0828c878");
    int readCrossing(SRouteState *state, SExitSearch *search, STurnShape *crossing, SManeuver *maneuver) const
        __asm__("FUN_08291f00");
    int chooseManeuver(const SZone *zone, SExitSearch *search, STurnShape *crossing, SManeuver *maneuver) const
        __asm__("FUN_08293a6c");
    void setLaneChange(const STurnShape *crossing, SManeuver *maneuver) const __asm__("FUN_0828c7fa");
    void setLanes(SManeuver *maneuver) const __asm__("FUN_0828f9e0");
    void setSigns(const STurnShape *crossing, SManeuver *maneuver) const __asm__("FUN_082915cc");
    void setNames(const SZone *zone, SExitSearch *search, const STurnShape *crossing, SManeuver *maneuver) const
        __asm__("FUN_0828f54c");
    int evaluate(const SZone *zone, SRouteState *state, SExitSearch *search, SManeuver *maneuver) __asm__("FUN_08293f24");
};

int SRoadChange::evaluate(const SZone *zone, SRouteState *state, SExitSearch *search, SManeuver *maneuver)
{
    if (!maneuver)
        return 0;
    if (m_list->isEnd(maneuver->m_first))
        return -16;
    resetManeuver(maneuver);
    int error = prepare(search, maneuver);
    if (error)
        return error;
    STurnShape crossing;
    if (m_pendingTurns) {
        if (maneuver->m_route == 4)
            m_pendingTurns = 0;
        else if (!roundaboutPart(m_list, maneuver->m_first) && !roundaboutPart(m_list, maneuver->m_first + 1))
            m_pendingTurns = 0;
    }
    if (maneuver->m_route != 4) {
        error = readCrossing(state, search, &crossing, maneuver);
        if (error)
            return error;
        error = chooseManeuver(zone, search, &crossing, maneuver);
        if (error)
            return error;
        if (maneuver->m_route == 4 && !m_pendingTurns && crossing.m_isDoubleTurn && maneuver->m_kind == 10 && isDoubleTurnGuided
            && crossingKind(&maneuver->m_from) == 2 && crossingKind(&maneuver->m_to) == 2) {
            int isSharp = 0;
            for (unsigned int i = 0; i < crossingLanes(maneuver)->m_angles.count(); i++) {
                if (!crossing.m_isLeft && crossingLanes(maneuver)->m_angles.at(i)->m_isKnown
                    && !crossingLanes(maneuver)->m_angles.at(i)->m_kind && crossingLanes(maneuver)->m_angles.at(i)->m_angle > 50)
                    isSharp = 1;
                if (crossing.m_isLeft && !crossingLanes(maneuver)->m_angles.at(i)->m_isKnown
                    && !crossingLanes(maneuver)->m_angles.at(i)->m_kind && crossingLanes(maneuver)->m_angles.at(i)->m_angle < -50)
                    isSharp = 1;
            }
            if (isSharp) {
                int turnLength = 0;
                int direction = maneuver->m_from.m_heading;
                int linkLength = 0;
                int turn = -1;
                for (int i = maneuver->m_first + 1; i <= maneuver->m_last; i++) {
                    if (angleDifference(direction, m_list->direction(i)) > 59) {
                        if (turn != -1)
                            break;
                        direction = m_list->direction(i);
                        turn = i;
                    }
                    if (turn != -1)
                        turnLength += m_list->length(i);
                    if (i < maneuver->m_last && roundaboutPart(m_list, i) == 2)
                        linkLength += m_list->length(i);
                }
                if (!areBoth(turnLength <= 34, linkLength <= 39) && isSharp && vehicleSettings->m_mode != 2) {
                    m_pendingTurns = 2;
                    return -25;
                }
            }
        }
        if (maneuver->m_route == 4) {
            if (m_pendingTurns)
                m_pendingTurns--;
            setLaneChange(&crossing, maneuver);
            setLanes(maneuver);
            setSigns(&crossing, maneuver);
            setNames(zone, search, &crossing, maneuver);
        }
    }
    if (isActive(maneuver) && !maneuver->m_id)
        maneuver->m_id = nextManeuverId();
    return 0;
}
