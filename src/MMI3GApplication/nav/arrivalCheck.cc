/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin */
/* asmtree-syms: _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc */
#pragma interface
#include "rgTrace.h"

struct SNavPoint {
    int m_x;
    int m_y;
    int m_scale;
};

class CNavPoint : public SNavPoint {
public:
    CNavPoint() {}
    CNavPoint(const SNavPoint &point);
};

struct SManeuver {
    int m_0[159];
    int m_phase;
    int m_640[216];
    int m_turn;
};

struct SManeuverWindow {
    int m_0;
    const SManeuver *m_current;
    const SManeuver *m_next;
};

struct SDestination {
    int m_phase;
    int m_kind;
    int m_8;
    int m_radius;
};

struct SMatchMessage {
    int m_0[4];
    int m_time;
};

struct SMatchPosition {
    int m_0[5];
    int m_twid;
};

struct SRouteTarget;
struct SRouteOrder;

class CRouteList {
public:
    int isSkipped(int index) __asm__("FUN_08298d18");
    int isParking(int index) __asm__("FUN_082984c0");
    int streetId(int index) __asm__("FUN_08298b18");
    int count() __asm__("FUN_08297724");
    int endDistance() __asm__("FUN_08297408");
    int lengthFrom(int index) __asm__("FUN_08298a14");
    int readEnd(SNavPoint *point) __asm__("FUN_08297434");
};

class CNavigationOptions {
public:
    int isScenic() __asm__("FUN_0829ad00");
};

class CRouteOptions {
public:
    void setPoint(const SNavPoint *point) __asm__("FUN_0829a7c4");
    void finish() __asm__("FUN_0829a688");

    int m_0[2];
    int m_isSimulated;
};

extern SDestination destination __asm__("d_09cb8888");
extern SManeuverWindow maneuvers __asm__("d_09cc74e0");
extern SNavPoint targetPoint __asm__("d_09cb88dc");
extern SRouteTarget target __asm__("d_09cb88c0");
extern SRouteOrder routeOrder __asm__("d_09cb8d9c");
extern SMatchMessage match __asm__("d_09cafec8");
extern char matchRoad __asm__("d_09cafeca");
extern SMatchPosition matchPosition __asm__("d_09caff08");
extern SNavPoint currentPoint __asm__("d_09cafd28");
extern int guidanceState __asm__("d_09cafd3c");
extern int currentElement __asm__("d_09cafe60");
extern int routeDistance __asm__("d_09cafe54");
extern int remainingDistance __asm__("d_09cafe50");
extern int announcementDistance __asm__("d_09cafe58");
extern int currentTwid __asm__("d_09cafe68");
extern char currentDirection __asm__("d_09cafe64");
extern int bestDistance __asm__("d_09cb8880");
extern char isScenicActive __asm__("d_09cb88b4");
extern char isRestarted __asm__("d_09cb88be");
extern char isOffroadLate __asm__("d_098749ac");

extern const char s_noPhase[] __asm__("s_09461f84");
extern const char s_passed[] __asm__("s_09461fac");
extern const char s_areaReached[] __asm__("s_09461fd0");
extern const char s_parking[] __asm__("s_09462004");
extern const char s_isTarget[] __asm__("s_0946203c");
extern const char s_beforeEnd[] __asm__("s_0946205c");
extern const char s_scenic[] __asm__("s_09462070");
extern const char s_isTargetVector[] __asm__("s_094620ac");
extern const char s_noData[] __asm__("s_094620c8");
extern const char s_rest[] __asm__("s_09462110");
extern const char s_best[] __asm__("s_09462144");
extern const char s_offroad[] __asm__("s_09462160");
extern const char s_setReached[] __asm__("s_0946219c");
extern const char s_reached[] __asm__("s_094621dc");
extern const char s_announced[] __asm__("s_09462220");
extern const char s_unknown[] __asm__("s_09462264");

int optimizerState() __asm__("FUN_0829d5f4");
int isTargetManeuver(const SManeuver *maneuver) __asm__("FUN_0828b630");
int hasNoPoint(const SNavPoint *point) __asm__("FUN_0827c2f0");
int isNoPoint(const SNavPoint *point) __asm__("FUN_082990e0");
CRouteList *routeList() __asm__("FUN_0829908c");
int isTargetVector(const SRouteTarget *target, int twid, int direction) __asm__("FUN_0829e664");
CNavigationOptions *navigationOptions() __asm__("FUN_0829ab84");
CRouteOptions *routeOptions() __asm__("FUN_0829a3ec");
void measureTarget(const SNavPoint *point, short *heading, int *distance) __asm__("FUN_082a21fc");
int startOffroad(int distance) __asm__("FUN_082b45a4");
void updateWaypoint() __asm__("FUN_082b0e78");
void setNewPhase(int phase) __asm__("FUN_0829c21c");
void stopSpeech() __asm__("FUN_082a7c24");
void finishGuidance(int isRestarted) __asm__("FUN_082b8fa0");
void announceTarget(short flags, int isFirst, int isLast) __asm__("FUN_082a84d4");
void announceDestination(short flags) __asm__("FUN_082a86c0");
void resetTarget() __asm__("FUN_0829c328");
int isOrderPending() __asm__("FUN_082a4e3c");
int finishOrder(SRouteOrder *order, int result) __asm__("FUN_082b649c");
int checkArrival(int isSilent) __asm__("FUN_082adcbc");

int checkArrival(int isSilent)
{
    switch (destination.m_phase) {
    case 0:
        rgTrace(&traceSpeech, s_noPhase);
    case 1:
        if (optimizerState() > 11) {
            if (isTargetManeuver(maneuvers.m_current) ||
                (maneuvers.m_next->m_turn == 23 && maneuvers.m_next->m_phase == 4 && !hasNoPoint(&targetPoint) &&
                 routeList()->isSkipped(currentElement))) {
                CNavPoint point(targetPoint);
                int extra = 0;
                if (!isNoPoint(&point))
                    extra = 10;
                int distance = routeDistance - routeList()->endDistance();
                if (distance <= destination.m_radius + extra) {
                    if (currentElement == 0 && !routeList()->isSkipped(currentElement) && distance < -20) {
                        rgTrace(&traceInfo, s_passed, distance, destination.m_radius);
                    } else {
                        rgTrace(&traceInfo, s_areaReached, distance, destination.m_radius, extra);
                        goto arrived;
                    }
                }
            }
            if (routeList()->isParking(currentElement)) {
                int isParking = 1;
                int limit = 250;
                if (destination.m_kind == 10)
                    limit = 500;
                if (remainingDistance < limit && routeList()->count() > 0) {
                    for (int i = currentElement; i < routeList()->count(); i++)
                        isParking = routeList()->isParking(i) ? isParking : 0;
                    if (isParking) {
                        rgTrace(&traceInfo, s_parking, remainingDistance, routeList()->count() - currentElement);
                        goto arrived;
                    }
                }
            }
            if (routeList()->isSkipped(currentElement)) {
                rgTrace(&traceInfo, s_isTarget, currentElement);
                int length = routeList()->endDistance();
                if (length > 0 && remainingDistance > length) {
                    rgTrace(&traceInfo, s_beforeEnd, remainingDistance, length);
                    return 0;
                }
                length = routeList()->lengthFrom(currentElement);
                if (length > 49) {
                    if (matchRoad == 12 && matchPosition.m_twid == routeList()->streetId(currentElement)) {
                        if (announcementDistance + 20 < length)
                            goto arrived;
                    } else if (length > 80) {
                        if (announcementDistance + 40 < length)
                            goto arrived;
                    } else {
                        if (announcementDistance + 20 < length)
                            goto arrived;
                    }
                } else {
                    goto arrived;
                }
            }
        } else {
            if (guidanceState == 4 && isTargetVector(&target, currentTwid, currentDirection)) {
                if (navigationOptions()->isScenic() && isScenicActive) {
                    rgTrace(&traceInfo, s_scenic, currentTwid, currentDirection);
                } else {
                    short heading;
                    int distance;
                    measureTarget(&currentPoint, &heading, &distance);
                    if (distance >= 0) {
                        rgTrace(&traceInfo, s_isTargetVector, currentTwid, currentDirection);
                        goto arrived;
                    }
                    rgTrace(&traceInfo, s_noData);
                }
            }
        }
        return 0;
    case 2:
        if (optimizerState() > 11 && destination.m_kind == 6 && routeDistance < routeList()->endDistance() + 200 &&
            (!isOffroadLate || maneuvers.m_current->m_turn == 3)) {
            short heading;
            int distance;
            measureTarget(&currentPoint, &heading, &distance);
            rgTrace(&traceDebug, s_rest, heading, distance);
            if (bestDistance < 0 || distance < bestDistance) {
                bestDistance = distance;
                rgTrace(&traceDebug, s_best, distance);
            }
            CNavPoint point;
            routeList()->readEnd(&point);
            if (!routeOptions()->m_isSimulated ||
                (routeOptions()->m_isSimulated && currentPoint.m_x == point.m_x && currentPoint.m_y == point.m_y &&
                 currentPoint.m_scale == point.m_scale)) {
                rgTrace(&traceDebug, s_offroad, currentPoint.m_x, currentPoint.m_y, point.m_x, point.m_y);
                startOffroad(distance);
            }
        }
        break;
    case 3:
        if (!routeOptions()->m_isSimulated)
            break;
        routeOptions()->setPoint(&currentPoint);
        routeOptions()->finish();
        return 0;
    case 4:
        updateWaypoint();
        return 0;
    arrived:
        rgTrace(&traceInfo, s_setReached);
        setNewPhase(5);
    case 5:
        rgTrace(&traceInfo, s_reached);
        if (isRestarted && match.m_time <= 19) {
            stopSpeech();
            finishGuidance(1);
            return -10;
        }
        if (guidanceState == 4 && optimizerState() == 11 && isTargetVector(&target, currentTwid, currentDirection) &&
            !hasNoPoint(&targetPoint))
            announceTarget((isSilent == 0) + 2, 1, 1);
        else
            announceDestination((isSilent == 0) + 2);
        setNewPhase(6);
        resetTarget();
        return 0;
    case 6:
        rgTrace(&traceInfo, s_announced);
        if (isOrderPending())
            finishOrder(&routeOrder, 0);
        stopSpeech();
        finishGuidance(0);
        return -10;
    default:
        rgTrace(&traceSpeech, s_unknown, destination.m_phase);
        return 0;
    }
    return 0;
}
