/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memmove=0x0804929c memcpy=0x08049910 _ZN9CNavPointC1Ev=0x082c30d4 */
#pragma interface
#include "rgTrace.h"

extern "C" void *memmove(void *d, const void *s, unsigned int n);

struct SRouteList;
struct SRouteTarget;
struct SRouteOrder;

struct SNavPoint {
    int m_x;
    int m_y;
    char m_z;
    unsigned short m_scale;
};

class CNavPoint : public SNavPoint {
public:
    CNavPoint();
};

struct SPositionMessage {
    int m_state;
    SNavPoint m_point;
    int m_twid;
    int m_20;
    int m_distance;
    short m_28;
    short m_heading;
    int m_32[15];
};

struct SMatch {
    int m_twid;
    char m_direction;
    char m_isCurrent;
    short m_6;
    int m_length;
    int m_12;
    int m_16[5];
};

struct SMatchMessage {
    int m_0[3];
    short m_count;
    int m_time;
    short m_laneCount;
    char m_22[56];
    char m_road;
    char m_79[5];
    SMatch m_matches[10];
};

struct SSegmentFlags {
    int m_0[7];
    int m_flags;
    int m_32[9];
};

struct SCrossing {
    int m_0[17];
    short m_count;
    int m_72[168];
};

class CRouteOptions {
public:
    void finish() __asm__("FUN_0829a578");

    int m_0[2];
    int m_isSimulated;
};

class CPositionSource {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void v8() = 0;
    virtual void v12() = 0;
    virtual void read(SRouteOrder *order) = 0;
};

class CNavigationOptions {
public:
    void enterOffroad() __asm__("FUN_0829c480");
    void enterArea() __asm__("FUN_0829c494");
    void leaveArea() __asm__("FUN_0829c4a8");
};

extern int isSimulating __asm__("d_09a32eb8");
extern int guidanceState __asm__("d_09cafd3c");
extern int previousState __asm__("d_09cafd38");
extern short crossingCount __asm__("d_09cafe4c");
extern int currentSegment __asm__("d_09cafd44");
extern SRouteOrder routeOrder __asm__("d_09cb8d9c");
extern SMatchMessage match __asm__("d_09cafec8");
extern SPositionMessage position __asm__("d_09cafe6c");
extern int positionTime __asm__("d_09cafd34");
extern SNavPoint currentPoint __asm__("d_09cafd28");
extern short currentHeading __asm__("d_09cafd24");
extern unsigned char isAreaActive __asm__("d_09a32d7c");
extern int areaTwid __asm__("d_09a32d80");
extern char areaDirection __asm__("d_09a32d84");
extern char isAreaEntered __asm__("d_09cafe3c");
extern char isAreaLeft __asm__("d_09cafe3b");
extern char isInArea __asm__("d_09cafe3a");
extern char isRestArea __asm__("d_09cafe39");
extern char isParking __asm__("d_09cafe38");
extern int targetDistance __asm__("d_09cafe48");
extern int endDistance __asm__("d_09cafe44");
extern short targetHeading __asm__("d_09cafe40");
extern short endHeading __asm__("d_09cafe3e");
extern SNavPoint targetPoint __asm__("d_09cb88dc");

extern const char s_readFailed[] __asm__("s_0945dde4");
extern const char s_areaEntered[] __asm__("s_0945de00");
extern const char s_areaLeft[] __asm__("s_0945de18");
extern const char s_restCount[] __asm__("s_0945de30");
extern const char s_restMove[] __asm__("s_0945de4c");
extern const char s_rest[] __asm__("s_0945de60");
extern const char s_parking[] __asm__("s_0945de70");
extern const char s_invalidTwid[] __asm__("s_0945de80");
extern const char s_semiOffroad[] __asm__("s_0945deac");
extern const char s_offroad[] __asm__("s_0945debc");
extern const char s_calibrating[] __asm__("s_0945dec4");
extern const char s_starting[] __asm__("s_0945ded0");
extern const char s_notWorking[] __asm__("s_0945ded8");

void clearRecord(int *segment) __asm__("FUN_08edb8fc");
CRouteOptions *routeOptions() __asm__("FUN_0829a3ec");
CPositionSource *positionSource() __asm__("FUN_0829b6c8");
int simulatePosition(SMatchMessage *match, SPositionMessage *position) __asm__("FUN_0829a528");
int readPosition(SMatchMessage *match, SPositionMessage *position) __asm__("FUN_082ace18");
int querySegment(int id, int direction, SSegmentFlags *answer) __asm__("FUN_0829bd80");
CNavigationOptions *navigationOptions() __asm__("FUN_0829ad48");
int hasNoPoint(const SNavPoint *point) __asm__("FUN_0827c2f0");
SRouteTarget *currentTarget() __asm__("FUN_082cbf8c");
int readTarget(SRouteTarget *target, SNavPoint *point) __asm__("FUN_082cc0e8");
void measure(const SNavPoint *target, const SNavPoint *point, int *distance, short *heading) __asm__("FUN_082c31c8");
int normalHeading(short heading) __asm__("FUN_082c2ff8");
SRouteList *routeList() __asm__("FUN_0829908c");
int readEnd(SRouteList *list, SNavPoint *point) __asm__("FUN_08297434");
int isNoPoint(const SNavPoint *point) __asm__("FUN_082990e0");
int findNext(int twid, int *next, int *length) __asm__("FUN_082d3398");
int readCrossing(int twid, int direction, SCrossing *crossing) __asm__("FUN_0829bc30");
void clearPoint(SNavPoint *point) __asm__("FUN_0827c2cc");
void waitTicks(int ticks) __asm__("FUN_082ad030");
int updatePosition(int isQuiet) __asm__("FUN_0829ce54");

static inline int hasFlag(int flags, int flag)
{
    return flags & flag;
}

static inline int moveRestArea(int isQuiet)
{
    int next;
    int length;
    if (!isQuiet && match.m_road == 'R') {
        SMatch *first = &match.m_matches[0];
        short count = match.m_count;
        if (count <= 0) {
            rgTrace(&traceSpeech, s_restCount, count);
        } else if (!findNext(first->m_twid | (first->m_direction == 1), &next, &length)) {
            if (count > 9)
                count = 9;
            rgTrace(&traceDebug, s_restMove, count);
            memmove(&match.m_matches[1], first, count * sizeof(SMatch));
            for (short i = 1; i <= count; i++)
                match.m_matches[i].m_isCurrent = 0;
            match.m_count = count + 1;
            first->m_twid = next & 0xffff7ffe;
            first->m_direction = next & 1;
            first->m_isCurrent = 1;
            first->m_6 = 0;
            first->m_length = length;
            first->m_12 = 0;
            position.m_state = 4;
            position.m_twid = next;
            position.m_distance = length;
            return 1;
        }
    }
    return 0;
}

static inline int isBehindEnd(int twid, int distance)
{
    SCrossing crossing;
    if (twid) {
        if (distance <= -10 && !readCrossing(twid & 0xffff7ffe, twid & 1, &crossing))
            return crossing.m_count <= 1;
    } else {
        rgTrace(&traceSpeech, s_invalidTwid);
    }
    return 0;
}

int updatePosition(int isQuiet)
{
    int result = -1;
    if (!isSimulating)
        previousState = guidanceState;
    crossingCount = 0;
    clearRecord(&currentSegment);
    if (!isQuiet && routeOptions()->m_isSimulated) {
        positionSource()->read(&routeOrder);
        routeOptions()->finish();
        simulatePosition(&match, &position);
    } else if (readPosition(&match, &position)) {
        rgTrace(&traceSpeech, s_readFailed);
        guidanceState = 2;
        return -1;
    }
    positionTime = match.m_time;
    currentPoint = position.m_point;
    currentHeading = position.m_heading;
    guidanceState = position.m_state;
    int isInside;
    if (position.m_state != 4 || !match.m_matches[0].m_twid) {
        isInside = isAreaActive;
    } else if (match.m_matches[0].m_twid == areaTwid && match.m_matches[0].m_direction == areaDirection) {
        isInside = isAreaActive;
    } else {
        SSegmentFlags segment;
        int isFailed = querySegment(match.m_matches[0].m_twid, match.m_matches[0].m_direction, &segment);
        int flags = segment.m_flags;
        if (!isFailed && hasFlag(flags, 0x40000)) {
            if (!isAreaActive) {
                rgTrace(&traceInfo, s_areaEntered);
                isAreaEntered = 1;
                isAreaActive = 1;
                navigationOptions()->enterArea();
            } else {
                isAreaEntered = 0;
            }
            isInside = 1;
        } else {
            if (isAreaActive) {
                rgTrace(&traceInfo, s_areaLeft);
                isAreaLeft = 1;
                isAreaActive = 0;
                navigationOptions()->leaveArea();
            } else {
                isAreaLeft = 0;
            }
            isInside = 0;
        }
    }
    isInArea = isInside;
    if (guidanceState != 3 && guidanceState != 4) {
        targetDistance = -1;
        endDistance = -1;
        targetHeading = -1;
        endHeading = -1;
    } else if (hasNoPoint(&currentPoint)) {
        targetDistance = -1;
        endDistance = -1;
        targetHeading = -1;
        endHeading = -1;
    } else {
        if (hasNoPoint(&targetPoint)) {
            if (targetDistance < 0) {
                targetDistance = -1;
                targetHeading = -1;
            }
        } else {
            CNavPoint point;
            readTarget(currentTarget(), &point);
            measure(&point, &currentPoint, &targetDistance, &targetHeading);
            targetHeading = normalHeading(targetHeading);
        }
        CNavPoint end;
        readEnd(routeList(), &end);
        if (isNoPoint(&end)) {
            if (endDistance < 0) {
                endDistance = -1;
                endHeading = -1;
            }
        } else {
            measure(&end, &currentPoint, &endDistance, &endHeading);
            endHeading = normalHeading(endHeading);
        }
    }
    isRestArea = moveRestArea(isQuiet);
    isParking = match.m_road == 'P';
    switch (position.m_state) {
    case 4:
        if (isRestArea) {
            rgTrace(&traceState, s_rest);
        } else if (isParking) {
            rgTrace(&traceState, s_parking);
        } else if (match.m_laneCount <= 1 && isBehindEnd(position.m_twid, position.m_distance)) {
            position.m_state = 3;
            match.m_count = 0;
            guidanceState = 3;
            if (!isQuiet)
                rgTrace(&traceState, s_semiOffroad);
            break;
        }
        result = 0;
        break;
    case 3:
        if (!isQuiet)
            rgTrace(&traceState, s_offroad);
        break;
    case 1:
        if (!isQuiet)
            rgTrace(&traceState, s_calibrating);
        clearPoint(&currentPoint);
        break;
    case 0:
        if (!isQuiet)
            rgTrace(&traceState, s_starting);
        clearPoint(&currentPoint);
        waitTicks(70);
        return 3;
    default:
        if (!isQuiet)
            rgTrace(&traceError, s_notWorking);
        clearPoint(&currentPoint);
        break;
    }
    if (previousState != guidanceState) {
        if (guidanceState == 3)
            navigationOptions()->enterOffroad();
        if (previousState == 3) {
            if (isInArea)
                navigationOptions()->enterArea();
            else
                navigationOptions()->leaveArea();
        }
    }
    return result;
}
