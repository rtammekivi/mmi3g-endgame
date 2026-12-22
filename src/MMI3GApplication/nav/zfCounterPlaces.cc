/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN7SCenterC1ERK9SWayPoint=0x082c30bc */
#include "zfCounterWays.h"

struct SCenter {
    SCenter(const SWayPoint &point);
    SCenter(const SCenter &other);
    int m_0[3];
};
static inline int directionOf(const SCrossWay *way)
{
    return way->m_isForward + ((way->m_flags >> 3) & 3);
}

int isCenterMissing(const SWayPoint *center) __asm__("FUN_0827c2f0");
void replacePoint(short *count, const SWayPoint *from, SWayPoint *to) __asm__("FUN_082c8e68");
void takePoint(short *count, SCounterWay *ways, SWayPoint *point, int way) __asm__("FUN_082c8ea0");
void readAngle(SCenter center, const SWayPoint *point, short *angle) __asm__("FUN_082c31f8");
short positiveAngle(short angle) __asm__("FUN_082c2ff8");

void placeCounterWays(short *count, void *route, SCross *cross, SCounterWay *ways) __asm__("FUN_082ca9b4");

void placeCounterWays(short *count, void *route, SCross *cross, SCounterWay *ways)
{
    short i;
    for (i = 0; i < *count; i++) {
        if (!isSet(ways[i].m_flags, 512)) {
            short *place = &ways[i].m_place;
            if (*place <= 0 && isSet(ways[i].m_flags, 1)) {
                *place = cross->m_total;
                if (*place > cross->m_place)
                    ways[i].m_flags |= 512;
            }
        }
    }
    int error = isCenterMissing(&cross->m_center);
    if (!error) {
    SWayPoint points[20];
    SWayPoint start = cross->m_next.m_point;
    SWayPoint end = cross->m_point;
    int direction = directionOf(&cross->m_way);
    int next = findCounterWay(count, cross, &cross->m_way, direction == 2, error);
    if (next == cross->m_next.m_id) {
        cross->m_isShifted = error;
        cross->m_place = cross->m_total;
        replacePoint(count, &start, &end);
        end = start;
    } else {
        cross->m_isShifted = 1;
        takePoint(count, ways, &end, next);
    }
    for (i = 0; i < *count; i++) {
        points[i] = ways[i].m_point;
        int isDone = isSet(ways[i].m_flags, 512);
        if (!isDone) {
            next = findCounterWay(count, cross, &ways[i].m_way, (ways[i].m_flags >> 8) & 1, isDone);
            if (next & 32766) {
                if (next == cross->m_next.m_id) {
                    replacePoint(count, &start, &points[i]);
                    ways[i].m_flags |= 512;
                } else {
                    takePoint(count, ways, &points[i], next);
                }
            }
        }
    }
    short angle;
    short startAngle;
    readAngle(cross->m_center, &start, &startAngle);
    if (cross->m_place != cross->m_total) {
        short last = -1;
        readAngle(cross->m_center, &end, &angle);
        if (angle == startAngle) {
            for (i = 0; i < *count; i++) {
                if (ways[i].m_place > last)
                    last = ways[i].m_place;
            }
        }
        angle -= startAngle;
        if (isSet(cross->m_next.m_28, 256))
            angle = -angle;
        angle = positiveAngle(angle);
        if (angle <= 89 && cross->m_place > (short)(cross->m_total / 2))
            angle += 360;
        if (cross->m_place == last)
            cross->m_place = cross->m_total;
        else
            cross->m_place = (cross->m_total * angle + 179) / 360;
    }
    for (i = 0; i < *count; i++) {
        if (isSet(ways[i].m_flags, 512))
            continue;
        if (ways[i].m_place == cross->m_total)
            continue;
        readAngle(cross->m_center, &points[i], &angle);
        angle -= startAngle;
        if (isSet(cross->m_next.m_28, 256))
            angle = -angle;
        angle = positiveAngle(angle);
        ways[i].m_place = (angle * cross->m_total + 179) / 360;
    }
    } else {
        dropCounterWays(count, route, cross, ways);
    }
}
