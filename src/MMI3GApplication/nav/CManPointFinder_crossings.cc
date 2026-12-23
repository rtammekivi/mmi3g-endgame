/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 _ZN14CCrossingEntryC1Ev=0x0828af44 _ZN14CCrossingEntryC1ERK12SSegmentPart=0x0828aef4 _ZN14CCrossingPartsC1Ev=0x082951a4 _ZN14CCrossingPartsD1Ev=0x0829475c _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc _ZN9CManPointC1ERK9SNavPointii=0x08295be4 _ZN9CManPointD1Ev=0x08295c28 _ZN10CLanePointC1Ev=0x082944c0 */
#include "navPoint.h"
#include "rgTrace.h"
#include "segmentPosition.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

class CManPoint {
public:
    CManPoint(const SNavPoint &point, int index, int distance);
    ~CManPoint();

    SNavPoint m_point;
    int m_index;
    int m_distance;
};

class CCrossingEntry {
public:
    CCrossingEntry();
    CCrossingEntry(const SSegmentPart &part);

    int twid() const __asm__("FUN_0828af6c");
    int isWrongWay() const __asm__("FUN_0828af88");
    int angleTo(const CCrossingEntry &other) const __asm__("FUN_0828b110");
    short turnTo(const CCrossingEntry &other) const __asm__("FUN_0828b090");
    int angleTo(const SSegmentPart &other) const __asm__("FUN_0828b0f4");
    int angleTo(short heading) const __asm__("FUN_0828b0c4");
    const SSegmentPart *part() const __asm__("FUN_082943dc");
    int id() const __asm__("FUN_082943ec");
    const SSegmentPart *heading() const __asm__("FUN_082943cc");

    SSegmentPart m_part;
};

class CCrossingParts {
public:
    CCrossingParts();
    ~CCrossingParts();

    unsigned int count() const __asm__("FUN_082947be");
    const CCrossingEntry *at(int index) const __asm__("FUN_082947d2");
    void append(const CCrossingEntry *part) __asm__("FUN_082947ec");
    int isEmpty() const __asm__("FUN_08294828");

    char m_0[680];
};

class CLanePoint {
public:
    CLanePoint();

    CManPoint m_point;
    short m_headingOut;
    short m_headingIn;
    short m_angle;
    int m_hasClose;
    int m_neighbours;
    int m_36;
    int m_twid;
};

class CLanePoints {
public:
    unsigned int count() const __asm__("FUN_082946aa");
    unsigned int capacity() const __asm__("FUN_08294844");
    void append(const CLanePoint *point) __asm__("FUN_08294854");

    int m_0[112];
};

struct SManeuverRange {
    int m_0[812];
    int m_first;
    int m_3252[3];
    SSegmentPart m_from;
    int m_distance;
    int m_3324;
    int m_last;
    SSegmentPart m_to;
};

struct SRouteSpan {
    unsigned int count() const __asm__("FUN_082908cc");
    const int *at(int index) const __asm__("FUN_082947a8");
};

typedef int (*CrossingFilter)(const void *part);

class CManPointFinder {
public:
    void collect() __asm__("FUN_082951c8");
    int isUsable(const CLanePoint *point) __asm__("FUN_08294ae8");

    const SRouteSpan *m_span;
    const SManeuverRange *m_range;
    short m_heading;
    int m_side;
    CLanePoints m_points;
    CLanePoint m_best;
    CLanePoint m_second;
    int m_status;
};

enum { FINDER_FAILED = 2 };

enum {
    MIN_TURN = 30,
    MIN_SHARP_TURN = 60,
    CLOSE_ANGLE = 20,
    BACKWARD_ANGLE = 160
};

extern const char s_positionError[] __asm__("s_0945c360");

int isCrossingPart(const void *part) __asm__("FUN_0829ba88");
int readCrossing(int twid, CCrossingEntry *entry, CCrossingParts *parts, CrossingFilter filter) __asm__("FUN_08294414");
short turnAngle(short from, short to) __asm__("FUN_08e80cf8");

void CManPointFinder::collect()
{
    unsigned int j;
    int distance = 0;
    for (unsigned int i = 0; i < m_span->count() - 1; i++) {
        CCrossingEntry entry;
        CCrossingParts parts;
        if (readCrossing(*m_span->at(i), &entry, &parts, isCrossingPart)) {
            rgTrace(&traceWarning, s_positionError, 1);
            m_status = FINDER_FAILED;
            return;
        }
        CCrossingEntry from(m_range->m_from);
        CCrossingEntry to(m_range->m_to);
        CCrossingEntry next;
        CCrossingParts open;
        CCrossingParts closed;
        for (j = 0; j < parts.count(); j++) {
            const CCrossingEntry *part = parts.at(j);
            if (part->twid() == *m_span->at(i + 1))
                next = *part;
            else if (!part->isWrongWay())
                open.append(part);
            else
                closed.append(part);
        }
        int index = m_range->m_first + i;
        int angle = next.angleTo(entry);
        int neighbours = 0;
        short ownHeading = -1;
        short heading = -1;
        int hasClose = 0;
        if (i)
            distance += entry.part()->m_length;
        for (j = 0; j < parts.count(); j++) {
            const CCrossingEntry *part = parts.at(j);
            if (part->isWrongWay()) {
                if ((parts.count() == 2 || parts.count() == 3) && angle > MIN_SHARP_TURN &&
                    part->angleTo(to) > BACKWARD_ANGLE) {
                    m_best.m_point = CManPoint(CNavPoint(entry.part()->m_end), index, distance);
                    m_best.m_headingIn = from.turnTo(*part);
                    m_best.m_angle = angle;
                    m_best.m_hasClose = hasClose;
                    m_best.m_neighbours = 1;
                    m_best.m_twid = *m_span->at(i);
                }
            } else if (part->id() == next.id()) {
                ownHeading = part->heading()->m_heading;
                m_best.m_headingOut = from.turnTo(*part);
                if (angle > MIN_TURN && !open.isEmpty() && part->angleTo(m_range->m_from) > MIN_TURN &&
                    part->angleTo(m_range->m_to) < MIN_TURN) {
                    m_second.m_point = CManPoint(CNavPoint(entry.part()->m_end), index, distance);
                    m_second.m_neighbours = neighbours;
                    m_second.m_headingOut = from.turnTo(*part);
                    m_second.m_headingIn = turnAngle(heading, m_range->m_from.m_heading);
                    m_second.m_angle = angle;
                    m_second.m_hasClose = hasClose;
                    m_second.m_twid = *m_span->at(i);
                }
            } else {
                int difference = part->angleTo(m_range->m_from.m_heading);
                if (difference <= BACKWARD_ANGLE) {
                    if (difference < CLOSE_ANGLE) {
                        hasClose = 1;
                        if (!neighbours)
                            heading = part->heading()->m_heading;
                    } else {
                        heading = part->heading()->m_heading;
                    }
                    neighbours++;
                }
            }
        }
        if (m_points.count() < m_points.capacity()) {
            CLanePoint lane;
            if (neighbours) {
                lane.m_point = CManPoint(CNavPoint(entry.part()->m_end), index, distance);
                lane.m_neighbours = neighbours;
                lane.m_headingOut = turnAngle(ownHeading, from.part()->m_heading);
                lane.m_headingIn = turnAngle(heading, from.part()->m_heading);
                lane.m_angle = angle;
                lane.m_hasClose = hasClose;
                lane.m_twid = *m_span->at(i);
            }
            if (isUsable(&lane))
                m_points.append(&lane);
        }
    }
}
