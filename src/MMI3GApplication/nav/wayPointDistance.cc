/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc */
#include "navPoint.h"
#include "rgTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08049910");

struct SWayPoint {
    int m_base;
    SNavPoint m_point;
    short m_16;
    unsigned short m_radius;
    int m_20;
};

struct SRoutePart {
    int m_part;
    int m_4[2];
    int m_count;
    int m_index;
    int m_20[7];
    int m_restDistance;
};

extern SRoutePart routePart __asm__("d_09cb7c9c");
extern int measuredIndex __asm__("d_09cb7e04");
extern int lastMeasuredIndex __asm__("d_09cb7e08");
extern int measuredDistance __asm__("d_09cb7e00");

extern const char s_currentFailed[] __asm__("s_09462aa0");
extern const char s_reached[] __asm__("s_09462adc");
extern const char s_leg[] __asm__("s_09462b28");

int readWayPoint(int index, SWayPoint *point) __asm__("FUN_082b09b4");
void measure(const SNavPoint *target, const SNavPoint *point, int *distance, short *heading) __asm__("FUN_082c31c8");
void printError(const char *format, ...) __asm__("FUN_08e830f0");
void measureWayPoints(int isNew) __asm__("FUN_082b09e4");

void measureWayPoints(int isNew)
{
    SWayPoint current;
    SWayPoint next;
    int error;
    if (isNew) {
        measuredIndex = -1;
        lastMeasuredIndex = -1;
        measuredDistance = -1;
        routePart.m_restDistance = -1;
    }
    error = readWayPoint(routePart.m_index, &current);
    if (error) {
        rgTrace(&traceSpeech, s_currentFailed, error, routePart.m_part, routePart.m_index);
        return;
    }
    if (measuredIndex == routePart.m_index)
        return;
    if (measuredIndex + 1 == routePart.m_index && measuredDistance >= 0 && routePart.m_index - measuredIndex <= 9 && routePart.m_index > 1) {
        error = readWayPoint(measuredIndex, &next);
        if (error) {
            rgTrace(&traceSpeech, s_currentFailed, error, routePart.m_part, routePart.m_index);
            return;
        }
        int distance;
        short heading;
        CNavPoint point(current.m_point);
        measure(&point, &next.m_point, &distance, &heading);
        measuredDistance -= distance;
        routePart.m_restDistance = measuredDistance;
        if (measuredDistance >= 0) {
            measuredIndex = routePart.m_index;
            printError(s_reached, routePart.m_index - 1, routePart.m_index, distance, measuredDistance);
            return;
        }
    }
    measuredDistance = 0;
    for (int i = routePart.m_index + 1; i <= routePart.m_count; i++) {
        error = readWayPoint(i, &next);
        if (error) {
            rgTrace(&traceSpeech, s_currentFailed, error, routePart.m_part, routePart.m_index);
            return;
        }
        int distance;
        short heading;
        CNavPoint point(current.m_point);
        measure(&point, &next.m_point, &distance, &heading);
        measuredDistance += distance;
        if (isNew)
            printError(s_leg, i - 1, current.m_point.m_x, current.m_point.m_y, i, next.m_point.m_x, next.m_point.m_y, distance, measuredDistance);
        memcpy(&current, &next, sizeof(current));
    }
    lastMeasuredIndex = routePart.m_index;
    measuredIndex = routePart.m_index;
    routePart.m_restDistance = measuredDistance;
}
