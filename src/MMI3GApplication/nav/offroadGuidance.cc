/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc */
#pragma interface
#include "CRGRouteList.h"
#include "rgTrace.h"
#include "segmentPosition.h"

class CRemainingWay {
public:
    void openCurrent() __asm__("FUN_08ecdb84");
    int check() __asm__("FUN_08ecce40");
    void open(void *way) __asm__("FUN_08eccb5c");
    void setRemaining(int distance) __asm__("FUN_08ecced0");
    void show() __asm__("FUN_082b0624");

private:
    int m_0[222];
};

struct SGuidanceState {
    int m_phase;
    int m_status;
};

struct SManeuver {
    char m_0[636];
    int m_636[2];
    int m_isAnnounced;
};

struct STargetVectors {
    int m_0[4];
    int m_count;
};

struct SDatabaseManager {
    char m_0[244];
    short m_state;
};

struct SGuidanceOptions;

enum {
    MODE_OFF_MAP = 3,
    MODE_ON_MAP = 4,
    PHASE_OFFROAD = 3
};

extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern STargetVectors targetVectors __asm__("d_09cb88c0");
extern SManeuver *maneuvers[] __asm__("d_09cc74e0");
extern SNavPoint currentPoint __asm__("d_09cafd28");
extern short currentHeading __asm__("d_09cafd24");
extern int positionTime __asm__("d_09cafd34");
extern int previousMode __asm__("d_09cafd38");
extern int positionMode __asm__("d_09cafd3c");
extern char isOnRoad __asm__("d_09cafe3a");
extern int targetDistance __asm__("d_09cafe48");
extern char startDirection __asm__("d_09cafe64");
extern int startTwid __asm__("d_09cafe68");
extern int bestDistance __asm__("d_09cb8880");
extern int offroadDistance __asm__("d_09cb8884");
extern char mustBeQuiet __asm__("d_09cb88b1");
extern char isFerry __asm__("d_09cb88b3");
extern char isTunnel __asm__("d_09cb88b4");
extern char isArrowShown __asm__("d_09cb88bc");
extern char isOffroadSpeechOff __asm__("d_09cb81c5");
extern int isStartPending __asm__("d_09cb81cc");
extern int savedPhase __asm__("d_09cb81d0");
extern int leavingTime __asm__("d_09cb81d4");
extern int offroadStart __asm__("d_09cb81d8");
extern char isDatabaseRequested __asm__("d_09cb81dc");
extern unsigned int touchPoint __asm__("d_09a32e78");
extern int roadStart __asm__("d_09a32e7c");
extern int unmappedStart __asm__("d_09a32e80");
extern int requestTime __asm__("d_09a32e84");

extern const char s_goodApproach[] __asm__("s_09463e7c");
extern const char s_demo[] __asm__("s_0946402c");
extern const char s_offMap[] __asm__("s_0946403c");
extern const char s_validElement[] __asm__("s_09464048");
extern const char s_arrows1[] __asm__("s_09464054");
extern const char s_arrows2[] __asm__("s_09464074");
extern const char s_noTarget[] __asm__("s_09464094");
extern const char s_noPosition[] __asm__("s_094640b8");
extern const char s_best[] __asm__("s_094640e0");
extern const char s_state[] __asm__("s_094640fc");
extern const char s_reachedRadius[] __asm__("s_09464130");
extern const char s_reachedMinimum[] __asm__("s_0946415c");
extern const char s_reachedAngle[] __asm__("s_09464190");
extern const char s_reachedStanding[] __asm__("s_094641b8");
extern const char s_reachedCleared[] __asm__("s_094641e0");
extern const char s_leaving[] __asm__("s_09464218");
extern const char s_leavingOffMap[] __asm__("s_09464250");
extern const char s_near[] __asm__("s_094642a8");
extern const char s_roadInit[] __asm__("s_094642c8");
extern const char s_roadReinit[] __asm__("s_094642e8");
extern const char s_onRoad[] __asm__("s_09464308");
extern const char s_noPhase[] __asm__("s_0946433c");
extern const char s_driven[] __asm__("s_09464368");
extern const char s_previous1[] __asm__("s_09464398");
extern const char s_previous2[] __asm__("s_094643bc");
extern const char s_previous3[] __asm__("s_094643ec");
extern const char s_previous4[] __asm__("s_09464410");
extern const char s_toPrevious[] __asm__("s_09464448");
extern const char s_activatePrevious[] __asm__("s_0946445c");
extern const char s_notOffroad[] __asm__("s_09464480");
extern const char s_phaseKept[] __asm__("s_0946448c");
extern const char s_tryRestart[] __asm__("s_094644b8");
extern const char s_errorNormal[] __asm__("s_094644f4");
extern const char s_restart[] __asm__("s_09464538");
extern const char s_noTwids[] __asm__("s_09464550");
extern const char s_startOnMap[] __asm__("s_09464578");
extern const char s_finished[] __asm__("s_09464590");
extern const char s_airDistance[] __asm__("s_094645ac");
extern const char s_switching[] __asm__("s_094645d4");
extern const char s_repeat[] __asm__("s_094645ec");

int databaseState() __asm__("FUN_082b6604");
int copyManeuver(SManeuver *to, const SManeuver *from) __asm__("FUN_0829dbb0");
void clearManeuver(SManeuver *maneuver) __asm__("FUN_0828c14c");
void setReference(int kind, const SNavPoint *point) __asm__("FUN_082a215c");
int readNavCdState() __asm__("FUN_082ad094");
void requestDatabase(int kind) __asm__("FUN_082b6c0c");
int chooseTouchPoint(void *position, int *twid, char *direction) __asm__("FUN_082b4400");
SDatabaseManager *databaseManager() __asm__("FUN_082b6af0");
void setOffroadState(const char *cause, int state) __asm__("FUN_082b43e0");
void setOffroadSymbol(const char *cause, int state) __asm__("FUN_082b43c0");
int optimizerState() __asm__("FUN_0829d5f4");
void zfdoit_mache_ggf_startansage(int isQuiet) __asm__("FUN_082adb80");
int zfsage_strassennetzverlassen(unsigned int flags) __asm__("FUN_082a6654");
int zfoffroad(int isStart) __asm__("FUN_082b422c");
void updateDatabase() __asm__("FUN_0829e4ac");
void *routeWay(int kind) __asm__("FUN_08ecfe04");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int elementId(CRGRouteList *list, int index) __asm__("FUN_08298b58");
int roadDistance(CRGRouteList *list) __asm__("FUN_082974b8");
int hasNoPoint(const SNavPoint *point) __asm__("FUN_0827c2f0");
void measure(const SNavPoint *target, const SNavPoint *point, int *distance, short *heading) __asm__("FUN_082c31c8");
short turnAngle(short from, short to) __asm__("FUN_08e80cf8");
short normalHeading(int heading) __asm__("FUN_082c2ff8");
void readTargetDirection(const SNavPoint *point, short *heading, int *distance) __asm__("FUN_082a21fc");
int zf_offroad_onxy(int distance) __asm__("FUN_082b4288");
int startOffroad(int distance) __asm__("FUN_082b45a4");
SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
int isNetworkLeavingAllowed(SGuidanceOptions *options) __asm__("FUN_0829acf0");
int currentSpeed() __asm__("FUN_0829d4d4");
void announceTarget(short kind, int isReached, int isNamed) __asm__("FUN_082a84d4");
void set_new_zf_phase(int phase) __asm__("FUN_0829c21c");
void deleteRoute() __asm__("FUN_0829c328");
void finishSpeech() __asm__("FUN_082a7c24");
void zf_stop_wegen_amziel(int reached) __asm__("FUN_082b8fa0");
void resetAnnouncements(int kind, short angle, int distance, int isFlushed) __asm__("FUN_082a8330");
int isRouteStarted() __asm__("FUN_082b434c");
void notePhase(const char *cause) __asm__("FUN_0829c624");
void restartDatabase() __asm__("FUN_082b6c28");
SGuidanceOptions *navigationOptions() __asm__("FUN_0829ad48");
int isPositionDriven(SGuidanceOptions *options) __asm__("FUN_082870e8");
int announceNetworkLeft(unsigned int flags, int isOffroad) __asm__("FUN_082a682c");
void noteNetworkLeft() __asm__("FUN_082adb50");
void setExitAnnounced(int isAnnounced) __asm__("FUN_082b4150");
int isRepeatWanted() __asm__("FUN_082adb68");
void repeatAnnouncement(int isForced) __asm__("FUN_082ad0f4");
int zfdoit_onxy(int isReached, int isDemo) __asm__("FUN_082b4658");

static inline void leaveOffroad()
{
    restartDatabase();
    setOffroadState(s_notOffroad, 0);
    setOffroadSymbol(s_notOffroad, 0);
    resetAnnouncements(2, 0, 0, 1);
    touchPoint = 0;
}

static inline void turnTo(short *angle, short heading)
{
    *angle = turnAngle(heading, currentHeading);
    *angle = normalHeading(*angle);
}

int zfdoit_onxy(int isReached, int isDemo)
{
    short direction;
    short angle = -1;
    SSegmentPosition position;
    short heading;
    int remaining = 0;
    int distance;
    if (guidanceState.m_phase > 4)
        return 0;
    if (guidanceState.m_phase == 4)
        return 0;
    if (isTunnel || isFerry || positionMode == MODE_OFF_MAP || databaseState() > 3 || guidanceState.m_phase == PHASE_OFFROAD) {
        int isMissing = 0;
        unsigned int reasons = 0;
        if (!offroadStart && databaseState() != 2) {
            copyManeuver(maneuvers[0], maneuvers[1]);
            clearManeuver(maneuvers[0]);
            maneuvers[1]->m_isAnnounced = isMissing;
        }
        switch (offroadStart & 63) {
        case 0:
            setReference(-2, &currentPoint);
            break;
        case 1:
            if (guidanceState.m_phase != PHASE_OFFROAD && positionMode == MODE_OFF_MAP) {
                if (offroadStart <= 1)
                    isDatabaseRequested = 0;
                if (readNavCdState()) {
                    if (!isDatabaseRequested) {
                        requestDatabase(2);
                        isDatabaseRequested = 1;
                    } else {
                        if (!requestTime)
                            requestTime = positionTime;
                        if (positionTime - requestTime > 500) {
                            requestDatabase(1);
                            requestTime = positionTime;
                        }
                    }
                }
            }
            if (guidanceState.m_phase == PHASE_OFFROAD && positionMode == MODE_OFF_MAP && readNavCdState())
                requestDatabase(1);
            break;
        case 2:
            if (positionMode == MODE_OFF_MAP)
                chooseTouchPoint(&currentPoint, &startTwid, &startDirection);
            break;
        }
        if (isDemo || positionMode != MODE_OFF_MAP) {
            setOffroadState(s_demo, 0);
        } else {
            const SDatabaseManager *const manager = databaseManager();
            if (manager->m_state == -2)
                setOffroadState(s_offMap, 1);
            else if (manager->m_state >= 0)
                setOffroadState(s_validElement, 0);
        }
        offroadStart++;
        if (!isArrowShown && optimizerState() == 7) {
            rgTrace(&traceInfo, s_arrows1);
            zfdoit_mache_ggf_startansage(mustBeQuiet);
            if (zfsage_strassennetzverlassen(1)) {
                isArrowShown = 1;
                isOffroadSpeechOff = 1;
            }
        }
        if (!isReached && !isOffroadSpeechOff && (positionTime - leavingTime > 1500 || !isArrowShown)) {
            if (!isArrowShown && positionMode == MODE_OFF_MAP && guidanceState.m_phase == PHASE_OFFROAD) {
                rgTrace(&traceInfo, s_arrows2);
                zfoffroad(1);
            } else {
                const char wasShown = isArrowShown;
                zfoffroad(0);
                isArrowShown = wasShown;
            }
        }
        updateDatabase();
        angle = -1;
        if (optimizerState() == 7) {
            CRemainingWay way;
            way.openCurrent();
            if (way.check() < 0)
                way.open(routeWay(3));
            const int element = elementId(routeList(), 0);
            if (element && !hasNoPoint(&currentPoint) && guidanceState.m_phase != PHASE_OFFROAD) {
                readPosition(element, &position);
                CNavPoint point(position.m_part.m_end);
                measure(&point, &currentPoint, &remaining, &heading);
                turnTo(&angle, heading);
                way.setRemaining(remaining);
            }
            way.show();
        }
        readTargetDirection(&currentPoint, &direction, &distance);
        if (distance < 0) {
            isMissing = 1;
            if (distance == -1)
                rgTrace(&traceDebug, s_noTarget);
            if (distance == -2)
                rgTrace(&traceDebug, s_noPosition);
            distance = 0;
            direction = 0;
        }
        offroadDistance = distance;
        if (bestDistance < 0 || distance < bestDistance) {
            bestDistance = distance;
            rgTrace(&traceDebug, s_best, distance);
        }
        if (guidanceState.m_phase == 2 && optimizerState() != 1) {
            const int limit = zf_offroad_onxy(distance);
            if (limit) {
                rgTrace(&traceInfo, s_goodApproach, distance, limit);
                startOffroad(-1);
                angle = -1;
            }
        }
        if (angle < 0) {
            turnTo(&angle, direction);
            remaining = distance;
        }
        isNetworkLeavingAllowed(currentOptions());
        rgTrace(&traceInfo, s_state, offroadStart, direction, distance, angle);
        if ((!isFerry || guidanceState.m_phase == PHASE_OFFROAD) && distance <= 60) {
            if (distance <= 20) {
                rgTrace(&traceInfo, s_reachedRadius);
                reasons |= 1;
            }
            if (bestDistance * 5 < distance * 4) {
                rgTrace(&traceInfo, s_reachedMinimum, bestDistance, distance);
                reasons |= 2;
            }
            if (angle > 70 && angle < 290 && currentSpeed() < 10) {
                rgTrace(&traceInfo, s_reachedAngle, angle);
                reasons |= 4;
            }
            if (!currentSpeed()) {
                rgTrace(&traceInfo, s_reachedStanding);
                reasons |= 8;
            }
            if (isMissing) {
                rgTrace(&traceInfo, s_reachedCleared);
                reasons = 0;
            }
        }
        if (isNetworkLeavingAllowed(currentOptions()) && distance > 200 && bestDistance > 0 && bestDistance < 100) {
            if (isOnRoad) {
                rgTrace(&traceInfo, s_leaving, bestDistance);
                reasons |= 0x1010;
            } else {
                rgTrace(&traceInfo, s_leavingOffMap, distance, bestDistance);
                bestDistance = 0;
            }
        }
        if (reasons) {
            rgTrace(&traceState, s_near, reasons);
            if (positionMode == MODE_OFF_MAP)
                announceTarget(!isReached ? 3 : 2, 1, 1);
            else {
                int isNamed = 0;
                if (reasons >> 12 & 1)
                    isNamed = 1;
                announceTarget(!isReached ? 3 : 2, 1, isNamed);
            }
            set_new_zf_phase(6);
            deleteRoute();
            finishSpeech();
            zf_stop_wegen_amziel(0);
            return -10;
        }
        resetAnnouncements(2, angle, remaining, 1);
        if (positionMode == MODE_ON_MAP && guidanceState.m_phase == PHASE_OFFROAD) {
            int causes = 0;
            const int limit = zf_offroad_onxy(offroadDistance);
            if (roadStart < 0) {
                roadStart = positionTime;
                rgTrace(&traceInfo, s_roadInit, positionTime);
            }
            if (bestDistance == distance) {
                if (isRouteStarted()) {
                    if (isOnRoad) {
                        roadStart = positionTime;
                        rgTrace(&traceInfo, s_roadReinit, positionTime);
                    }
                } else {
                    roadStart = positionTime;
                }
            }
            if (offroadStart <= 1)
                unmappedStart = -1;
            if (isOnRoad)
                unmappedStart = positionTime;
            if (!isOnRoad && !isRouteStarted() && roadDistance(routeList()) < 20 && guidanceState.m_status != 6) {
                rgTrace(&traceInfo, s_onRoad);
                if (!savedPhase) {
                    savedPhase = 1;
                    rgTrace(&traceInfo, s_noPhase);
                }
                causes |= 16;
            }
            int driven = positionTime - roadStart;
            if (driven > 0)
                rgTrace(&traceInfo, s_driven, driven, limit);
            if (limit)
                driven = 0;
            if (driven > 1999) {
                causes |= 1;
                rgTrace(&traceInfo, s_previous1, driven);
            }
            if (driven > 500 && driven > bestDistance * 2) {
                causes |= 2;
                rgTrace(&traceInfo, s_previous2, driven, bestDistance);
            }
            if (isRouteStarted() && driven > 100) {
                causes |= 4;
                rgTrace(&traceInfo, s_previous3, driven);
            }
            if (!isOnRoad && unmappedStart > 0 && positionTime - unmappedStart > 100) {
                causes |= 8;
                rgTrace(&traceInfo, s_previous4, positionTime, unmappedStart);
            }
            if (causes) {
                if (targetVectors.m_count > 0) {
                    if (isOnRoad)
                        notePhase(s_toPrevious);
                    rgTrace(&traceInfo, s_activatePrevious);
                    if (savedPhase) {
                        set_new_zf_phase(savedPhase);
                        savedPhase = 0;
                        offroadStart = 0;
                        isOffroadSpeechOff = 0;
                        leaveOffroad();
                        roadStart = -1;
                        unmappedStart = -1;
                    } else {
                        unmappedStart = -1;
                        roadStart = -1;
                        rgTrace(&traceInfo, s_phaseKept);
                        rgTrace(&traceInfo, s_tryRestart);
                        set_new_zf_phase(0);
                        rgTrace(&traceInfo, s_errorNormal);
                        rgTrace(&traceWarning, s_restart);
                        return -24;
                    }
                } else {
                    roadStart = -1;
                    unmappedStart = -1;
                    rgTrace(&traceInfo, s_noTwids);
                }
            }
        } else {
            roadStart = -1;
        }
        if (isNetworkLeavingAllowed(currentOptions()) && isStartPending) {
            if (isPositionDriven(navigationOptions())) {
                isStartPending = 0;
                if (!mustBeQuiet) {
                    rgTrace(&traceInfo, s_startOnMap);
                    announceNetworkLeft(1, 1);
                    isArrowShown = 1;
                    noteNetworkLeft();
                }
            }
        }
        return 0;
    }
    if (offroadStart) {
        rgTrace(&traceInfo, s_finished);
        setExitAnnounced(0);
        offroadStart = 0;
        leaveOffroad();
    }
    if (targetDistance > 0 && roadDistance(routeList()) > 50 && targetDistance + 20 < roadDistance(routeList())
        && guidanceState.m_status == 6) {
        rgTrace(&traceInfo, s_airDistance, targetDistance, roadDistance(routeList()));
        if (guidanceState.m_phase == 1) {
            rgTrace(&traceInfo, s_switching);
            startOffroad(-1);
        }
    }
    if (positionMode == MODE_ON_MAP && previousMode == MODE_OFF_MAP && offroadStart > 60 && isRepeatWanted()) {
        rgTrace(&traceInfo, s_repeat);
        repeatAnnouncement(1);
    }
    leavingTime = positionTime;
    isOffroadSpeechOff = 0;
    return 0;
}
