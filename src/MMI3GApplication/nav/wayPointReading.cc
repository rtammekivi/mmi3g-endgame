/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "navPoint.h"
#include "rgTrace.h"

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
    int m_lastIndex;
    int m_24[7];
    int m_distance;
    int m_56[5];
    SWayPoint m_current;
    SWayPoint m_last;
    SNavPoint m_origin;
    int m_136[7];
    SWayPoint m_ahead[8];
};

extern SRoutePart routePart __asm__("d_09cb7c9c");
extern const char s_lastFailed[] __asm__("s_09462b60");
extern const char s_currentFailed[] __asm__("s_09462aa0");
extern const char s_aheadFailed[] __asm__("s_09462b9c");
extern const char s_current[] __asm__("s_09462be0");
extern const char s_ok[] __asm__("s_09462c08");

int readWayPoint(int index, SWayPoint *point) __asm__("FUN_082b09b4");
void clearPoint(SNavPoint *point) __asm__("FUN_0827c2cc");
void setWayPointState(int index, int state) __asm__("FUN_082b0bc4");
void setBase(int part, int base) __asm__("FUN_082b0860");
int pointDistance(const SNavPoint *first, const SNavPoint *second) __asm__("FUN_0827c6ac");
void printError(const char *format, ...) __asm__("FUN_08e830f0");
int readWayPoints() __asm__("FUN_082b0c2c");

int readWayPoints()
{
    int error;
    if (routePart.m_index > 0) {
        routePart.m_lastIndex = routePart.m_index - 1;
        error = readWayPoint(routePart.m_lastIndex, &routePart.m_last);
        if (error) {
            rgTrace(&traceSpeech, s_lastFailed, error, routePart.m_part, routePart.m_lastIndex);
            return -1;
        }
        clearPoint(&routePart.m_origin);
    }
    error = readWayPoint(routePart.m_index, &routePart.m_current);
    if (error) {
        rgTrace(&traceSpeech, s_currentFailed, error, routePart.m_part, routePart.m_index);
        return -1;
    }
    printError(s_current, routePart.m_index, routePart.m_current.m_point.m_x, routePart.m_current.m_point.m_y, routePart.m_current.m_radius);
    if (!routePart.m_current.m_radius)
        routePart.m_current.m_radius = 1;
    setWayPointState(routePart.m_index, 2);
    setBase(0, routePart.m_current.m_base);
    for (int i = 0; i <= 7; i++) {
        int index = routePart.m_index + i + 1;
        if (index >= routePart.m_count)
            break;
        error = readWayPoint(index, &routePart.m_ahead[i]);
        if (error) {
            rgTrace(&traceSpeech, s_aheadFailed, error, routePart.m_part, index, i);
            return -1;
        }
    }
    routePart.m_distance = pointDistance(&routePart.m_last.m_point, &routePart.m_current.m_point);
    rgTrace(&traceInfo, s_ok);
    return 0;
}
