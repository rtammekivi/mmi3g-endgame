/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc */
#include "rgTrace.h"

extern "C" void *memcpy(void *target, const void *source, unsigned int size) __asm__("FUN_08049910");

struct SNavPoint {
    int m_x;
    int m_y;
    short m_region;
    unsigned short m_number;
};

class CNavPoint : public SNavPoint {
public:
    CNavPoint(const SNavPoint &other);
};

struct SWayPoint {
    int m_base;
    SNavPoint m_point;
    short m_16;
    unsigned short m_radius;
    unsigned short m_flags;
    short m_22;

    int type() const
    {
        return m_flags & 7;
    }
    int isAnnounced() const
    {
        return m_flags >> 12 & 1;
    }
};

enum { WAY_POINT_SKIPPED = 3, WAY_POINT_REACHED = 4 };

struct SRoutePart {
    int m_part;
    int m_updates;
    int m_first;
    int m_count;
    int m_index;
    int m_lastIndex;
    int m_heading;
    int m_turn;
    int m_distance;
    int m_targetHeading;
    int m_targetTurn;
    int m_targetDistance;
    int m_restDistance;
    int m_legDistance;
    int m_offset;
    int m_60;
    int m_64;
    int m_68;
    int m_number;
    SWayPoint m_current;
    SWayPoint m_last;
    SNavPoint m_origin;
    SWayPoint m_target;
    int m_isFinished;
    SWayPoint m_ahead[8];
};

class CRouteOptions {
public:
    void simulateMove(int distance, short heading) __asm__("FUN_0829a5d0");
    void simulateStart(const SNavPoint *position) __asm__("FUN_0829a7c4");

    int m_0[2];
    int m_isSimulated;
};

extern SRoutePart routePart __asm__("d_09cb7c9c");
extern SNavPoint currentPoint __asm__("d_09cafd28");
extern short currentHeading __asm__("d_09cafd24");
extern int nearestDistance __asm__("d_09cb7e0c");
extern int isNear __asm__("d_09cb7e10");
extern int nearIndex __asm__("d_09a32e68");
extern short warningPause __asm__("d_09a32e6c");

extern const char s_currentFailed[] __asm__("s_09462aa0");
extern const char s_wrongPart[] __asm__("s_09462c60");
extern const char s_noWayPoints[] __asm__("s_09462c84");
extern const char s_initOrigin[] __asm__("s_09462ca4");
extern const char s_currentPosition[] __asm__("s_09462cc0");
extern const char s_targetFailed[] __asm__("s_09462cd8");
extern const char s_newRead[] __asm__("s_09462d14");
extern const char s_counts[] __asm__("s_09462d2c");
extern const char s_range[] __asm__("s_09462d5c");
extern const char s_setOrigin[] __asm__("s_09462d7c");
extern const char s_setLast[] __asm__("s_09462d94");
extern const char s_announcement[] __asm__("s_09462db0");
extern const char s_lookFrom[] __asm__("s_09462dc8");
extern const char s_lookTo[] __asm__("s_09462dec");
extern const char s_lookPosition[] __asm__("s_09462e10");
extern const char s_lookDistances[] __asm__("s_09462e34");
extern const char s_skip[] __asm__("s_09462e74");
extern const char s_skipDistances[] __asm__("s_09462ea8");
extern const char s_skipPosition[] __asm__("s_09462ef4");
extern const char s_skipOld[] __asm__("s_09462f18");
extern const char s_skipLast[] __asm__("s_09462f3c");
extern const char s_skipNew[] __asm__("s_09462f60");
extern const char s_invalid[] __asm__("s_09462f84");
extern const char s_farOff[] __asm__("s_09462fa4");
extern const char s_farCurrent[] __asm__("s_09462fcc");
extern const char s_farLast[] __asm__("s_09462fe8");
extern const char s_farOrigin[] __asm__("s_09463004");
extern const char s_farPosition[] __asm__("s_09463020");
extern const char s_farFoot[] __asm__("s_0946303c");

void printError(const char *format, ...) __asm__("FUN_08e830f0");
int currentPart() __asm__("FUN_08ed5fd8");
int wayPointCount(int part) __asm__("FUN_08ed05d0");
int readWayPoint(int index, SWayPoint *point) __asm__("FUN_082b09b4");
int readWayPoints() __asm__("FUN_082b0c2c");
void setWayPointState(int index, int state) __asm__("FUN_082b0bc4");
int isInvalid(const SWayPoint *point) __asm__("FUN_082b0828");
int isRouteFinished() __asm__("FUN_082b0848");
void speakDirection() __asm__("FUN_082b08cc");
void measureWayPoints(int isNew) __asm__("FUN_082b09e4");
int rememberWay() __asm__("FUN_082b0d88");
void clearPoint(SNavPoint *point) __asm__("FUN_0827c2cc");
int hasNoPoint(const SNavPoint *point) __asm__("FUN_0827c2f0");
int pointDistance(const SNavPoint *first, const SNavPoint *second) __asm__("FUN_0827c6ac");
int measureLine(const SNavPoint *from, const SNavPoint *to, const SNavPoint *point) __asm__("FUN_0827cc10");
int projectOnLine(const SNavPoint *from, const SNavPoint *to, const SNavPoint *point, SNavPoint *foot,
                  int *distance) __asm__("FUN_0827c870");
void measure(const SNavPoint *target, const SNavPoint *point, int *distance, short *heading) __asm__("FUN_082c31c8");
int turnAngle(short from, short to) __asm__("FUN_08e80cf8");
short normalHeading(short heading) __asm__("FUN_082c2ff8");
void speakAll(int announcement, int second, int third, int fourth, int fifth) __asm__("FUN_082a60a8");
void flushSpeech() __asm__("FUN_082a7ad0");
void setNewPhase(int phase) __asm__("FUN_0829c21c");
CRouteOptions *routeOptions() __asm__("FUN_0829a3ec");
void updateWayPoints() __asm__("FUN_082b0e78");

static inline int passWayPoint()
{
    int isPassed = 0;
    if (routePart.m_updates <= 1 || nearIndex != routePart.m_index) {
        nearestDistance = -1;
        isNear = 0;
        nearIndex = routePart.m_index;
    }
    const int distance = pointDistance(&routePart.m_current.m_point, &currentPoint);
    if (distance <= 100) {
        isNear = 1;
        if (nearestDistance == -1 || distance < nearestDistance)
            nearestDistance = distance;
    }
    if (isNear && distance > nearestDistance + 10)
        isPassed = 1;
    if (routeOptions()->m_isSimulated ? distance > 4 : distance > routePart.m_current.m_radius) {
        if (!isPassed)
            return 0;
    }
    isNear = 0;
    nearestDistance = -1;
    setWayPointState(routePart.m_index, 4);
    if (routePart.m_index == routePart.m_count) {
        routePart.m_isFinished = 1;
        return 0;
    }
    return routePart.m_index + 1;
}

static inline void announceWayPoint(short number)
{
    int kind = 2;
    int side = 0;
    const int heading = normalHeading(routePart.m_turn);
    int angle = heading;
    if (heading > 180) {
        kind = 1;
        angle = (short)(360 - heading);
    }
    if (angle <= 30)
        kind = 3;
    else if (angle <= 69)
        side = 1;
    else if (angle > 110)
        side = 2;
    printError(s_announcement, 24, angle, kind, side);
    speakAll(24, 0, 0, number, heading);
}

static inline int larger(int a, int b)
{
    return a > b ? a : b;
}
static inline int smaller(int a, int b)
{
    return a < b ? a : b;
}
static inline const int &largerOf(const int &a, const int &b)
{
    if (a < b)
        return b;
    return a;
}
static inline const int &smallerOf(const int &a, const int &b)
{
    if (b < a)
        return b;
    return a;
}
static inline int clamp(int v)
{
    if (v < 0)
        return 0;
    if (v > 100)
        return 100;
    return v;
}
static inline int clamp2(int v)
{
    if (v < 0)
        v = 0;
    if (v > 100)
        v = 100;
    return v;
}
static inline int radiusLimit()
{
    int limit = routePart.m_current.m_radius;
    if (routePart.m_last.m_radius > limit)
        limit = routePart.m_last.m_radius;
    if (limit < 0)
        limit = 0;
    if (limit > 100)
        limit = 100;
    return limit;
}
static inline int radiusLimit2()
{
    int limit = routePart.m_current.m_radius;
    if (routePart.m_last.m_radius > limit)
        limit = routePart.m_last.m_radius;
    if (limit < 0)
        limit = 0;
    if (limit > 100)
        limit = 100;
    return limit + 20;
}
static inline int skipWayPoints()
{
    SRoutePart &part = routePart;
    int distance;
    int closer = -1;
    int nearest = 0;
    int found = -1;
    if ((routePart.m_current.m_flags >> 12) & 1)
        return 0;
    const int line = measureLine(&routePart.m_current.m_point, &routePart.m_last.m_point, &currentPoint);
    int limit = routePart.m_current.m_radius;
    if (routePart.m_last.m_radius > limit)
        limit = routePart.m_last.m_radius;
    if (limit < 0)
        limit = 0;
    if (limit > 100)
        limit = 100;
    limit += 20;
    if (line < limit)
        return 0;
    distance = pointDistance(&routePart.m_current.m_point, &currentPoint);
    int i;
    for (i = 0; i < 8; i++) {
        const int index = routePart.m_index + i + 1;
        if (index >= part.m_count)
            break;
        __asm__("");
        if (pointDistance(&routePart.m_ahead[i].m_point, &currentPoint) < distance && closer < 0)
            closer = index;
        int offset;
        if (i == 0) {
            offset = measureLine(&routePart.m_current.m_point, &routePart.m_ahead[0].m_point, &currentPoint);
            nearest = offset;
        } else {
            offset = measureLine(&routePart.m_ahead[i - 1].m_point, &routePart.m_ahead[i].m_point, &currentPoint);
        }
        if (offset + limit < line && (found < 0 || offset + limit < nearest)) {
            const SWayPoint *const point = &routePart.m_ahead[i];
            nearest = offset;
            found = index;
            if (i > 0)
                printError(s_lookFrom, routePart.m_ahead[i - 1].m_point.m_x, routePart.m_ahead[i - 1].m_point.m_y,
                           point[-1].m_point.m_number);
            printError(s_lookTo, point->m_point.m_x, point->m_point.m_y, point->m_point.m_number);
            printError(s_lookPosition, currentPoint.m_x, currentPoint.m_y, currentPoint.m_number);
            printError(s_lookDistances, offset, offset, line);
        }
        if (routePart.m_ahead[i].isAnnounced())
            break;
    }
    if (found > 0) {
        closer = found;
        printError(s_skip);
        printError(s_skipDistances, line, nearest, part.m_index, closer);
        printError(s_skipPosition, currentPoint.m_x, currentPoint.m_y, currentPoint.m_number);
        printError(s_skipOld, routePart.m_current.m_point.m_x, routePart.m_current.m_point.m_y,
                   routePart.m_current.m_point.m_number);
        printError(s_skipLast, routePart.m_last.m_point.m_x, routePart.m_last.m_point.m_y,
                   routePart.m_last.m_point.m_number);
        const int position = closer - part.m_index - 1;
        const SWayPoint *const next = &routePart.m_ahead[position];
        printError(s_skipNew, next->m_point.m_x, next->m_point.m_y, next->m_point.m_number);
    } else {
        closer = 0;
    }
    if (closer > 0) {
        for (i = routePart.m_index; i < closer; i++)
            setWayPointState(i, 3);
        return closer;
    }
    return 0;
}

static inline int checkPoints()
{
    int error;
    if (hasNoPoint(&currentPoint)) {
        error = -1;
    } else {
        error = -2;
        if (!isInvalid(&routePart.m_current)) {
            error = -3;
            if (!isInvalid(&routePart.m_target)) {
                error = hasNoPoint(&routePart.m_last.m_point) ? -4 : 0;
            }
        }
    }
    return error;
}

void updateWayPoints()
{
    int skippedTo;
    int changes = 0;
    int error;
    int next;
    routePart.m_updates++;
    if (routePart.m_part == -1) {
        int skipped = 0;
        int reached = 0;
        routePart.m_part = currentPart();
        if ((unsigned)(routePart.m_part - 65) > 49) {
            rgTrace(&traceSpeech, s_wrongPart, routePart.m_part);
            return;
        }
        routePart.m_60 = 0;
        routePart.m_64 = 0;
        routePart.m_68 = 0;
        routePart.m_first = 1;
        routePart.m_count = wayPointCount(routePart.m_part) - 1;
        routePart.m_number = 1;
        if (routePart.m_first > routePart.m_count) {
            rgTrace(&traceSpeech, s_noWayPoints, routePart.m_first, routePart.m_count);
            return;
        }
        clearPoint(&routePart.m_origin);
        int last = -1;
        for (int i = routePart.m_first; i <= routePart.m_count; i++) {
            error = readWayPoint(i, &routePart.m_current);
            if (error) {
                rgTrace(&traceSpeech, s_currentFailed, error, routePart.m_part, routePart.m_index);
                return;
            }
            if (!routePart.m_current.m_radius)
                routePart.m_current.m_radius = 1;
            if (routePart.m_current.type() == WAY_POINT_SKIPPED) {
                skipped++;
                if (routePart.m_current.isAnnounced())
                    routePart.m_number++;
                continue;
            }
            if (routePart.m_current.type() == WAY_POINT_REACHED) {
                reached++;
                last = i;
                if (routePart.m_current.isAnnounced())
                    routePart.m_number++;
                continue;
            }
            routePart.m_index = i;
            routePart.m_lastIndex = last;
            if (last >= 0) {
                error = readWayPoint(last, &routePart.m_last);
                if (error) {
                    rgTrace(&traceSpeech, s_currentFailed, error, routePart.m_part, routePart.m_index);
                    return;
                }
            } else {
                memcpy(&routePart.m_last.m_point, &currentPoint, sizeof(currentPoint));
            }
            if (!hasNoPoint(&routePart.m_last.m_point))
                printError(s_initOrigin, routePart.m_last.m_point.m_x, routePart.m_last.m_point.m_y);
            printError(s_currentPosition, currentPoint.m_x, currentPoint.m_y);
            break;
        }
        error = readWayPoint(routePart.m_count, &routePart.m_target);
        if (error) {
            rgTrace(&traceSpeech, s_targetFailed, error, routePart.m_part, routePart.m_index);
            return;
        }
        if (!routePart.m_target.m_radius)
            routePart.m_target.m_radius = 1;
        readWayPoints();
        routePart.m_isFinished = 0;
        rgTrace(&traceInfo, s_newRead);
        measureWayPoints(1);
        printError(s_counts, skipped, reached);
        printError(s_range, routePart.m_index, routePart.m_count);
    }
    if (hasNoPoint(&routePart.m_last.m_point)) {
        routePart.m_lastIndex = 0;
        error = readWayPoint(0, &routePart.m_last);
        if (error) {
            rgTrace(&traceSpeech, s_currentFailed, error, routePart.m_part, routePart.m_index);
            return;
        }
        if (hasNoPoint(&routePart.m_last.m_point))
            memcpy(&routePart.m_last.m_point, &currentPoint, sizeof(currentPoint));
        if (!hasNoPoint(&routePart.m_last.m_point))
            printError(s_setOrigin, routePart.m_last.m_point.m_x, routePart.m_last.m_point.m_y);
    }
    do {
        error = passWayPoint();
        if (error) {
            changes |= 1;
            routePart.m_lastIndex = routePart.m_index;
            memcpy(&routePart.m_last, &routePart.m_current, sizeof(routePart.m_last));
            clearPoint(&routePart.m_origin);
            printError(s_setLast, routePart.m_lastIndex, routePart.m_last.m_point.m_x, routePart.m_last.m_point.m_y);
            routePart.m_index = error;
            if (routePart.m_current.isAnnounced()) {
                changes |= 2;
                announceWayPoint(routePart.m_number);
                routePart.m_number++;
            }
            readWayPoints();
            printError(s_currentPosition, currentPoint.m_x, currentPoint.m_y);
        }
    } while (error);
    skippedTo = 0;
    for (;;) {
        error = skipWayPoints();
        if (!error)
            break;
        skippedTo = error;
        routePart.m_index = error;
        readWayPoints();
    }
    if (skippedTo)
        routePart.m_index = skippedTo;
    if (hasNoPoint(&routePart.m_origin) && !hasNoPoint(&routePart.m_last.m_point)) {
        memcpy(&routePart.m_origin, &routePart.m_last.m_point, sizeof(routePart.m_origin));
        const int x = routePart.m_last.m_point.m_x - routePart.m_current.m_point.m_x;
        const int y = routePart.m_last.m_point.m_y - routePart.m_current.m_point.m_y;
        routePart.m_origin.m_x += x * 5;
        routePart.m_origin.m_y += y * 5;
    }
    const int invalid = checkPoints();
    if (invalid) {
        rgTrace(&traceSpeech, s_invalid, invalid);
    } else {
        short heading;
        SNavPoint foot;
        int distance;
        clearPoint(&foot);
        {
            CNavPoint point(routePart.m_current.m_point);
            measure(&point, &currentPoint, &distance, &heading);
        }
        routePart.m_distance = distance;
        routePart.m_heading = heading;
        routePart.m_turn = turnAngle(heading, currentHeading);
        {
            CNavPoint point(routePart.m_target.m_point);
            measure(&point, &currentPoint, &distance, &heading);
        }
        routePart.m_targetDistance = distance;
        routePart.m_targetHeading = heading;
        routePart.m_targetTurn = turnAngle(heading, currentHeading);
        projectOnLine(&routePart.m_current.m_point, &routePart.m_origin, &currentPoint, &foot, &routePart.m_offset);
        if (routePart.m_offset > routePart.m_distance && warningPause-- <= 0) {
            warningPause = 60;
            printError(s_farOff, routePart.m_offset, routePart.m_distance);
            printError(s_farCurrent, routePart.m_current.m_point.m_x, routePart.m_current.m_point.m_y,
                       routePart.m_current.m_point.m_number);
            printError(s_farLast, routePart.m_last.m_point.m_x, routePart.m_last.m_point.m_y,
                       routePart.m_last.m_point.m_number);
            printError(s_farOrigin, routePart.m_origin.m_x, routePart.m_origin.m_y, routePart.m_origin.m_number);
            printError(s_farPosition, currentPoint.m_x, currentPoint.m_y, currentPoint.m_number);
            printError(s_farFoot, foot.m_x, foot.m_y, foot.m_number);
        }
        if (routePart.m_offset && !hasNoPoint(&foot)) {
            CNavPoint point(foot);
            measure(&point, &currentPoint, &distance, &heading);
            if (turnAngle(heading, routePart.m_targetHeading) < 0)
                routePart.m_offset = -routePart.m_offset;
        }
        measureWayPoints(0);
        rememberWay();
        if (changes) {
            int angle = normalHeading(routePart.m_turn);
            if (angle > 180)
                angle = (short)(360 - angle);
            const int isSpoken = angle > 29 || changes > 1;
            if (isSpoken)
                speakDirection();
        }
    }
    if (isRouteFinished()) {
        routePart.m_60 = 0;
        if (!routeOptions()->m_isSimulated || routePart.m_distance <= 1) {
            rememberWay();
            setNewPhase(5);
            flushSpeech();
        }
    }
    if (routeOptions()->m_isSimulated) {
        int step = 5;
        routeOptions()->simulateStart(&currentPoint);
        if (routePart.m_distance > 50)
            step = 10;
        if (routePart.m_distance > 200)
            step = 25;
        if (routePart.m_distance < step)
            step = (short)routePart.m_distance;
        if (step > 0)
            routeOptions()->simulateMove(step, routePart.m_heading);
    }
}
