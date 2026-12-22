/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CTmcPathC1Ev=0x08ecdb84 __udivsi3_i4=0x0804a33c memcpy=0x08049910 */
#pragma interface
#include "tmcLogic.h"
#include "tmcStoredMessage.h"
#include "tmcRoute.h"

struct STmcRoutePath {
    int m_0[222];
};

class CTmcPath : public STmcRoutePath {
public:
    CTmcPath();
    CTmcPath(const STmcRoutePath &path) : STmcRoutePath(path) {}

    int open() __asm__("FUN_08ecce40");
    int segment() __asm__("FUN_08eccd98");
    int select(int segment) __asm__("FUN_08ecccf4");
    unsigned link() __asm__("FUN_08ecd214");
    unsigned previousLink() __asm__("FUN_08ecd33c");
    int distance() __asm__("FUN_08ecf904");

    void assign(const STmcRoutePath &path) { *static_cast<STmcRoutePath *>(this) = path; }
};

struct STmcBranch {
    unsigned m_link;
    int m_4[3];
    unsigned m_class : 3;
    unsigned m_oneWay : 2;
    unsigned m_5 : 5;
    unsigned m_form : 3;
    unsigned m_13 : 18;
    unsigned m_isOpen : 1;
    unsigned m_restrictions;
    int m_24[7];
    short m_52;
    signed char m_isReverse;
    char m_55;
};

struct STmcCrossing {
    int m_0[17];
    short m_count;
    STmcBranch m_branches[12];
};

extern STmcRoutePath tmcRoutePosition __asm__("d_09c90bc8");

int tmcRouteIsOpen() __asm__("FUN_082622bc");
int tmcRouteShownLevel() __asm__("FUN_082622f0");
int tmcReadMessage(const void *tables, int message, STmcMessageData *data) __asm__("FUN_08255bb8");
int tmcMessageRoads(const STmcMessageData *data, int kind, unsigned short *locations, unsigned short *directions, int size,
                    int flags) __asm__("FUN_0824caf4");
int tmcStretchDelay(int speed, int length, STmcRoadKey road) __asm__("FUN_0824cdd8");
int xacThirdAttribute(unsigned segment, unsigned direction, STmcCrossing *crossing) __asm__("FUN_082700f0");

static inline unsigned roundedQuotient(unsigned value, unsigned divisor)
{
    return (value + divisor / 2) / divisor;
}

static inline int isBranch(const STmcBranch *branch, unsigned link, unsigned previous)
{
    if (branch->m_link == link || branch->m_link == previous)
        return 0;
    if (!branch->m_isOpen)
        return 0;
    if (branch->m_oneWay == 3)
        return 0;
    if (branch->m_oneWay - branch->m_isReverse == 1)
        return 0;
    if (branch->m_class - 5 <= 2)
        return 0;
    if (branch->m_form == 6)
        return 0;
    if (branch->m_restrictions & 0xe207a)
        return 0;
    return 1;
}

static inline int findBranch(unsigned link, unsigned previous)
{
    STmcCrossing crossing;
    int result = -1;
    if (xacThirdAttribute(link & 0xffff7ffe, link & 1, &crossing))
        return result;
    const STmcBranch *branch = crossing.m_branches;
    for (short i = 0; i < crossing.m_count; i++, branch++) {
        if (branch->m_link == (link & 0xffff7ffe) || branch->m_link == (previous & 0xffff7ffe))
            continue;
        if (!branch->m_isOpen)
            continue;
        if (branch->m_oneWay == 3)
            continue;
        if (branch->m_oneWay - branch->m_isReverse == 1)
            continue;
        if (branch->m_class - 5 <= 2)
            continue;
        if (branch->m_form == 6)
            continue;
        if (branch->m_restrictions & 0xe207a)
            continue;
        result = 1;
        break;
    }
    return result;
}

static inline int stretchDistance(int first)
{
    CTmcPath path;
    int index;
    int isFound;
    int current;
    if (path.open())
        return -11;
    current = path.segment();
    path.assign(tmcRoutePosition);
    if (path.open())
        return -10;
    index = first;
    isFound = 0;
    int distance = -2;
    const CTmcSegment *segment = &tmcRouteList->table()->m_segments[index];
    int position = segment->m_start;
    if (path.select(position))
        return -13;
    unsigned link = path.link();
    if (!link)
        return -14;
    for (;;) {
        if (segment && position == segment->m_start && segment->m_32 >= 0) {
            isFound = 1;
            distance = segment->m_32;
            break;
        }
        unsigned previous = link;
        link = path.previousLink();
        if (!link)
            break;
        if (position <= current)
            break;
        while (segment && position < segment->m_start) {
            index = tmcRouteList->previous(index);
            segment = index < 0 ? 0 : &tmcRouteList->table()->m_segments[index];
        }
        if (findBranch(link, previous) >= 0) {
            isFound = 1;
            break;
        }
        position--;
    }
    if (segment && position > segment->m_start)
        index = tmcRouteList->next(index);
    if (isEither(segment == 0, index < 0))
        index = tmcRouteList->first();
    if (!isFound) {
        distance = 0;
    } else if (distance == -2) {
        distance = path.distance();
        if (distance < 0)
            return -15;
    }
    tmcRouteList->table()->mark(index, first, distance);
    return distance;
}

int tmcMessageStretch(const void *tables, int message, int *isOpen, int *endTime, int *startTime, int *distance, int *delay,
                      unsigned *speed) __asm__("FUN_08262348");
int tmcMessageStretch(const void *tables, int message, int *isOpen, int *endTime, int *startTime, int *distance, int *delay,
                      unsigned *speed)
{
    int open = tmcRouteIsOpen();
    if (isOpen)
        *isOpen = open;
    if (endTime)
        *endTime = -1;
    if (startTime)
        *startTime = -1;
    if (distance)
        *distance = -1;
    if (delay)
        *delay = 0;
    if (speed)
        *speed = 0;
    if (!tmcRouteList)
        return -16;
    if (!open)
        return -10;
    if (tmcRouteShownLevel() <= 0)
        return -15;
    if (tmcRouteList->find(message, 1) < 0)
        return -11;
    unsigned short locations[64];
    unsigned short directions[64];
    STmcMessageData data;
    if (tmcReadMessage(tables, message, &data) < 0)
        return -12;
    int count = tmcMessageRoads(&data, 5, locations, directions, 64, 0);
    if (count <= 0)
        return -13;
    CTmcPath path(tmcRoutePosition);
    if (path.open())
        return -14;
    int first;
    int latest;
    int earliest;
    int total;
    int lost;
    const CTmcSegment *found = 0;
    first = -1;
    latest = -1;
    earliest = -1;
    total = 0;
    lost = 0;
    for (int i = tmcRouteList->first(); i >= 0; i = tmcRouteList->next(i)) {
        const CTmcSegment *segment = &tmcRouteList->table()->m_segments[i];
        const STmcRoadKey *road = &segment->m_road;
        int isOnRoad = 0;
        if (road->country() == data.country() && road->table() == data.table()) {
            int direction = 1 << road->direction();
            for (int j = 0; j < count; j++) {
                if (road->location() == locations[j] && (directions[j] & direction)) {
                    isOnRoad = 1;
                    break;
                }
            }
        }
        if (isOnRoad) {
            int start = segment->m_startTime;
            if (isBoth(start >= 0, start > latest)) {
                latest = start;
                first = i;
                found = segment;
            }
            int end = segment->m_endTime;
            if (end >= 0 && isEither(earliest < 0, end < earliest))
                earliest = end;
            int rate = segment->m_speed;
            if (rate > 0) {
                int length = start - end;
                if (length > 0) {
                    int added = tmcStretchDelay(rate, length, segment->m_road);
                    if (isBoth(added >= 0, lost >= 0))
                        lost += added;
                    else
                        lost = -1;
                    total += rate * length;
                }
            } else {
                total = -1;
            }
        }
    }
    if (endTime)
        *endTime = latest;
    if (startTime)
        *startTime = earliest;
    if (isBoth(total > 0, lost >= 0)) {
        int length = latest - earliest;
        if (speed)
            *speed = roundedQuotient(length * 2548, total + lost);
        if (isBoth(delay != 0, lost > 0))
            *delay = (lost * 2963LL) >> 21;
    }
    if (distance) {
        int known = -1;
        if (found)
            known = found->m_32;
        if (isBoth(known < 0, first >= 0))
            known = stretchDistance(first);
        *distance = known;
    }
    return 0;
}
