/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#pragma interface
#include "rgTrace.h"

struct SArrivalTime {
    int m_0[4];
};

class CRemainingWay {
public:
    void openCurrent() __asm__("FUN_08ecdb84");
    int check() __asm__("FUN_08ecce40");

private:
    int m_0[222];
};

struct SGuidanceState {
    int m_phase;
    int m_status;
    int m_8;
    int m_drivenDistance;
};

struct SManeuver {
    char m_0[636];
    int m_route;
    int m_640;
    int m_announced;
    int m_distance;
    char m_652[1492 - 652];
    int m_targetDistance;
    char m_isTargetReached;
};

struct SGuidanceData {
    int m_0;
    SManeuver *m_maneuver;
    SManeuver *m_next;
};

struct SSpeechState {
    int m_0[9];
    int m_flags;
};

struct CProfile;
struct CRGRouteList;
struct SGuidanceOptions;

extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern SGuidanceData guidanceData __asm__("d_09cc74e0");
extern SSpeechState speechState __asm__("d_09cb8d9c");
extern int positionMode __asm__("d_09cafd3c");
extern int remainingDistance __asm__("d_09cafe50");
extern int currentDistance __asm__("d_09cafe54");
extern int freeDistance __asm__("d_09cb887c");
extern int offroadDistance __asm__("d_09cb8884");
extern char isFerry __asm__("d_09cb88b3");
extern char isTunnel __asm__("d_09cb88b4");
extern char isArrowShown __asm__("d_09cb88bc");
extern char isWaiting __asm__("d_09cb86ea");
extern char isTunnelAnnounced __asm__("d_0987499d");
extern short lastAnnouncement __asm__("d_09cb05d8");

extern const char s_noAnnouncement[] __asm__("s_09461d40");
extern const char s_noArrival[] __asm__("s_09461d60");
extern const char s_invalidPosition[] __asm__("s_09461d7c");

CProfile *currentProfile() __asm__("FUN_0829b208");
int isArrivalWanted(CProfile *profile) __asm__("FUN_0829b478");
int databaseState() __asm__("FUN_082b6604");
int optimizerState() __asm__("FUN_0829d5f4");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int routeNumber(CRGRouteList *list) __asm__("FUN_08297408");
int displayDistance(int distance, int *unit, int *value) __asm__("FUN_082afb00");
void startSpeech() __asm__("FUN_082a4740");
void announceDestination(int kind) __asm__("FUN_082a86c0");
void speakDirection() __asm__("FUN_082b08cc");
int isOffmap() __asm__("FUN_082b453c");
void startTopic(int topic) __asm__("FUN_082a67ec");
int announceNetworkLeft(unsigned int flags) __asm__("FUN_082a6654");
SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
int isNetworkLeavingAllowed(SGuidanceOptions *options) __asm__("FUN_0829acf0");
SGuidanceOptions *navigationOptions() __asm__("FUN_0829ad48");
int drivingState(SGuidanceOptions *options) __asm__("FUN_082ad0cc");
int isPositionDriven(SGuidanceOptions *options) __asm__("FUN_082870e8");
int offroadLength() __asm__("FUN_082b3f5c");
int announceOffroad(unsigned int flags, int isOffroad) __asm__("FUN_082a682c");
void prepareSpeech(unsigned int flags) __asm__("FUN_082a7c74");
int isActive(SManeuver *maneuver) __asm__("FUN_0828b5bc");
int followRoute(short direction, short isAnyCase, int distance, SManeuver *maneuver) __asm__("FUN_082a7e10");
int announceEarly(short direction, short isAnyCase, SManeuver *maneuver, SManeuver *next) __asm__("FUN_082aab1c");
void announceTarget(unsigned int kind, int isReached, int isNamed) __asm__("FUN_082a84d4");
int announceBoth(int kind, int part, SManeuver *maneuver, SManeuver *next) __asm__("FUN_082a8af8");
int announceNow(short direction, SManeuver *maneuver, SManeuver *next) __asm__("FUN_082aa088");
short announce(unsigned int distance) __asm__("FUN_082a63c8");
int readArrival(SArrivalTime *arrival, CRemainingWay *way) __asm__("FUN_08ecf814");
short zfsage_uhrzeit_ankunft(const SArrivalTime *arrival) __asm__("FUN_082a6974");
void repeatAnnouncement(unsigned int flags) __asm__("FUN_082ad0f4");

static inline int isManeuverRequested(unsigned int flags)
{
    return (flags & 1) != 0;
}

static inline int isDirectionRequested(unsigned int flags)
{
    return (flags & 2) != 0;
}

static inline int isArrivalRequested(unsigned int flags)
{
    return (flags & 4) != 0;
}

static inline int isDistanceDropped(unsigned int flags)
{
    return (flags & 8) == 0;
}

static inline void clearFlags(int &isArrival, int &isDistance)
{
    isArrival = 0;
    isDistance = 0;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline void repeatManeuver(unsigned int flags, int *isDistanceSpoken)
{
    if (positionMode == 3 || databaseState() > 3 || guidanceState.m_phase == 3) {
        announceNetworkLeft(1);
        return;
    }
    if ((isNetworkLeavingAllowed(currentOptions()) && drivingState(navigationOptions()) == 6)
        || (!isNetworkLeavingAllowed(currentOptions()) && offroadLength() > 0)) {
        announceNetworkLeft(1);
        return;
    }
    if (isWaiting || optimizerState() <= 5 || guidanceData.m_maneuver->m_route != 4) {
        prepareSpeech(3);
        return;
    }
    if (isNetworkLeavingAllowed(currentOptions()) && isPositionDriven(navigationOptions())) {
        announceOffroad(1, 1);
        if (isDistanceDropped(flags))
            *isDistanceSpoken = 0;
        return;
    }
    lastAnnouncement = 0;
    switch (guidanceData.m_maneuver->m_announced) {
    case 0:
    case 1:
    case 2:
        guidanceData.m_maneuver->m_announced = 2;
        followRoute(3, 1, 1, guidanceData.m_maneuver);
        break;
    case 3:
        if (!isActive(guidanceData.m_maneuver)) {
            if (!guidanceData.m_maneuver->m_isTargetReached
                && remainingDistance > guidanceData.m_maneuver->m_targetDistance
                && guidanceData.m_maneuver->m_targetDistance > 0)
                followRoute(3, 1, 1, guidanceData.m_maneuver);
            else
                announceEarly(3, 1, guidanceData.m_maneuver, guidanceData.m_next);
        } else if (isNetworkLeavingAllowed(currentOptions()) && isPositionDriven(navigationOptions())) {
            announceOffroad(1, 1);
        } else if (!*isDistanceSpoken) {
            followRoute(3, 1, 1, guidanceData.m_maneuver);
        }
        break;
    case 4: {
        int unit;
        int value;
        if (isActive(guidanceData.m_maneuver) && displayDistance(guidanceData.m_maneuver->m_distance, &unit, &value)
            && (isEither(unit == 1, unit == 4) || unit == 3) && value <= 0)
            announceTarget(1, 0, 1);
        else
            announceBoth(3, 1, guidanceData.m_maneuver, guidanceData.m_next);
        break;
    }
    case 5:
        if (isActive(guidanceData.m_maneuver)) {
            announceTarget(1, 1, 1);
        } else {
            announceBoth(1, 1, guidanceData.m_maneuver, guidanceData.m_next);
            announceNow(2, guidanceData.m_maneuver, guidanceData.m_next);
        }
        break;
    case 6:
        followRoute(3, 1, 0, guidanceData.m_maneuver);
        break;
    }
}

static inline int announceDistance(int distance)
{
    int unit;
    int value;
    displayDistance(distance, &unit, &value);
    switch (unit) {
    case 1:
    case 3:
    case 4:
    case 5:
        if (value > 0)
            return announce(distance) != 0;
        break;
    }
    return 0;
}

void repeatAnnouncement(unsigned int flags)
{
    if (!flags)
        return;
    int isDistance = 1;
    int isArrival = 0;
    if (isArrivalWanted(currentProfile()) || isArrivalRequested(flags))
        isArrival = 1;
    if (positionMode == 3 || databaseState() > 3 || optimizerState() <= 5 || currentDistance <= 0) {
        clearFlags(isArrival, isDistance);
    }
    int value = 0;
    int unit = 0;
    int distance = 0;
    if (isArrival || isDistance) {
        distance = -routeNumber(routeList());
        if (distance > 0)
            distance = 0;
        distance += currentDistance;
        if (guidanceState.m_phase == 3)
            distance += offroadDistance;
        else
            distance += freeDistance;
        distance -= guidanceState.m_drivenDistance;
        if (distance < 0)
            distance = 0;
        displayDistance(distance, &unit, &value);
        switch (unit) {
        case 2:
        case 6:
            if (isDistanceDropped(flags))
                isDistance = 0;
            break;
        case 0:
            clearFlags(isArrival, isDistance);
            break;
        case 1:
        case 3:
        case 4:
        case 5:
            isArrival = 0;
            isDistance = 1;
            break;
        }
        if (value <= 0) {
            clearFlags(isArrival, isDistance);
        }
    }
    char wasArrowShown = isArrowShown;
    isArrowShown = 1;
    startSpeech();
    speechState.m_flags |= 16;
    if (guidanceState.m_phase > 4) {
        announceDestination(3);
        return;
    }
    if (guidanceState.m_phase == 4) {
        speakDirection();
        return;
    }
    if (isTunnelAnnounced && isTunnel && !isOffmap()) {
        startTopic(0);
        return;
    }
    if (isFerry) {
        announceNetworkLeft(1);
        isArrowShown = wasArrowShown;
        return;
    }
    if (isManeuverRequested(flags) || isDirectionRequested(flags))
        repeatManeuver(flags, &isDistance);
    if (!lastAnnouncement && isDistance && announceDistance(distance))
        return;
    if (isArrival) {
        CRemainingWay way;
        way.openCurrent();
        int error = way.check();
        if (!error) {
            SArrivalTime arrival;
            error = readArrival(&arrival, &way);
            if (!error) {
                if (!zfsage_uhrzeit_ankunft(&arrival))
                    rgTrace(&traceWarning, s_noAnnouncement);
            } else {
                rgTrace(&traceWarning, s_noArrival, error);
            }
        } else {
            rgTrace(&traceWarning, s_invalidPosition, error);
        }
    }
}
