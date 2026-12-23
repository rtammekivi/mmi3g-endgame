/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-memcpy -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "SotTrace.h"
#include "SotTimeReducer.h"

extern "C" void *memcpy(void *target, const void *source, unsigned int size);

extern const char s_nullPointer[] __asm__("s_09929214");
extern const char s_failedCheck[] __asm__("s_0992929c");
extern const char s_tooShort[] __asm__("s_09929320");

void moveX(SNavPoint *point, int offset) __asm__("FUN_0827c470");
void moveY(SNavPoint *point, int offset) __asm__("FUN_0827c58c");
void moveArea(SNavPoint *area, const SNavPoint *point) __asm__("FUN_0827c3d8");
int projectOnSegment(const SNavPoint *start, const SNavPoint *end, const SNavPoint *point, int *length, int *distance) __asm__("FUN_0827c870");
long long absolute(long long value) __asm__("FUN_08f45c20");

void SotTimeReducer::fromStart(const SNavPoint *point, int *x, int *y, int isSwapped) const
{
    if (isSwapped) {
        *y = distanceX(point, &m_points[First]);
        *x = distanceY(point, &m_points[First]);
    } else {
        *x = distanceX(point, &m_points[First]);
        *y = distanceY(point, &m_points[First]);
    }
}

void SotTimeReducer::cornerFromStart(unsigned int index, int *x, int *y, int isSwapped) const
{
    if (index >= PointCount)
        return;
    if (isSwapped) {
        *y = distanceX(&m_points[index], &m_points[First]);
        *x = distanceY(&m_points[index], &m_points[First]);
    } else {
        *x = distanceX(&m_points[index], &m_points[First]);
        *y = distanceY(&m_points[index], &m_points[First]);
    }
}

void SotTimeReducer::combine(int x, int y, SNavPoint *result, int isSwapped) const
{
    memcpy(result, &m_points[First], sizeof(SNavPoint));
    if (isSwapped) {
        moveX(result, y);
        moveY(result, x);
    } else {
        moveX(result, x);
        moveY(result, y);
    }
}

int SotTimeReducer::setRange(int first, int last)
{
    int isNegative = first < 0;
    int isEmpty = first >= last;
    if (isNegative | isEmpty) {
        sotTrace(&sotError, s_failedCheck, 130);
        return 0;
    }
    if (first + 4 > last) {
        sotTrace(&sotWarning, s_tooShort);
        return 0;
    }
    m_first = first;
    m_last = last;
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 140);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    if (first >= points->capacity() || last >= points->capacity()) {
        sotTrace(&sotError, s_failedCheck, 143);
        return 0;
    }
    SotWayPoint *point = points->at(m_first);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 146);
        return 0;
    }
    m_tracer->toPoint(point, &m_points[First]);
    point = points->at(m_last);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 150);
        return 0;
    }
    m_tracer->toPoint(point, &m_points[Last]);
    m_tracer->toPoint(point, &m_points[End]);
    moveArea(&m_points[End], &m_points[First]);
    return 1;
}

long long absolute(long long value)
{
    long long sign = value >> 63;
    return (value ^ sign) - sign;
}

int SotTimeReducer::isWithin(int limit)
{
    int steps = 0;
    int index = m_first + 1;
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 428);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    for (; index < m_last; index++) {
        if (steps++ > 999) {
            sotTrace(&sotError, s_failedCheck, 433);
            return 0;
        }
        SotWayPoint *wayPoint = points->at(index);
        if (!wayPoint) {
            sotTrace(&sotError, s_nullPointer, 436);
            return 0;
        }
        SNavPoint point;
        int distance;
        m_tracer->toPoint(wayPoint, &point);
        projectOnSegment(&m_points[First], &m_points[Last], &point, 0, &distance);
        if (distance > limit)
            return 0;
    }
    return 1;
}
