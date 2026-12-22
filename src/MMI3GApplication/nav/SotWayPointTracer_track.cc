/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17SotWayPointMarkerC1Ei=0x08f35b32 _ZN11SotWayPointC1Ev=0x08f35a2c strlen=0x0804cc08 __divdi3_i4=0x0804ab70 */
#include "SotTrace.h"
#include "SotWayPointTracer.h"

extern "C" unsigned int strlen(const char *text);

extern const char s_nullPointer[] __asm__("s_09924734");
extern const char s_failedCheck[] __asm__("s_09924808");
extern const char s_fullMark[] __asm__("s_0992492c");
extern const char s_number[] __asm__("s_09924930");

int formatText(char *text, const char *format, ...) __asm__("FUN_08e85900");

int SotWayPointTracer::isBendReached()
{
    SNavPoint start;
    SNavPoint point;
    int index;
    int length;
    int height;
    int isSwapped;
    if (trackSize() == m_count)
        return 1;
    if (m_count <= 2)
        return 0;
    SotWayPoint *wayPoint = trackPoint(0);
    if (!wayPoint) {
        sotTrace(&sotError, s_nullPointer, 637);
        return 0;
    }
    toPoint(wayPoint, &start);
    wayPoint = trackPoint(m_count - 1);
    if (!wayPoint) {
        sotTrace(&sotError, s_nullPointer, 641);
        return 0;
    }
    toPoint(wayPoint, &point);
    length = distanceX(&point, &start);
    height = distanceY(&point, &start);
    int isLevel = length == 0;
    int isPlumb = height == 0;
    if (isLevel || isPlumb)
        return 0;
    if (magnitude(length) >= magnitude(height)) {
        isSwapped = 0;
        wayPoint = trackPoint(m_count - 1);
        if (!wayPoint) {
            sotTrace(&sotError, s_nullPointer, 653);
            return 0;
        }
        toPoint(wayPoint, &point);
        length = distanceX(&point, &start);
        height = distanceY(&point, &start);
    } else {
        isSwapped = 1;
        wayPoint = trackPoint(m_count - 1);
        if (!wayPoint) {
            sotTrace(&sotError, s_nullPointer, 662);
            return 0;
        }
        toPoint(wayPoint, &point);
        height = distanceX(&point, &start);
        length = distanceY(&point, &start);
    }
    for (index = 1; index < m_count - 2; index++) {
        wayPoint = trackPoint(index);
        if (!wayPoint) {
            sotTrace(&sotError, s_nullPointer, 672);
            return 0;
        }
        toPoint(wayPoint, &point);
        int x;
        int y;
        if (isSwapped) {
            y = distanceX(&point, &start);
            x = distanceY(&point, &start);
        } else {
            x = distanceX(&point, &start);
            y = distanceY(&point, &start);
        }
        long long fromStart = (long long)(x * x) + y * y;
        long long toEnd = (long long)((length - x) * (length - x)) + (height - y) * (height - y);
        long long base = (long long)(length * length) + height * height;
        long long difference = (fromStart - toEnd) * (fromStart - toEnd);
        long long product = (2 * (fromStart + toEnd) - base) * base;
        long long limit = m_tolerance;
        limit *= 4;
        limit *= base;
        long long area = product - difference;
        if (area > limit) {
            if (isMarking()) {
                if (base == 0)
                    m_bendDistance = -1;
                else
                    m_bendDistance = squareRoot(area / (base * 4));
            }
            return 1;
        }
    }
    return 0;
}

void SotWayPointTracer::closeTrack()
{
    int distance = 0;
    SotWayPoint last;
    SotWayPointMarker marker(isMarking());
    char text[16];
    SotWayPoint *point;
    if (m_points.isEmpty()) {
        point = trackPoint(0);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 737);
            return;
        }
        m_points.append(point);
        marker.markPoint(point, 1);
        traceWayPoint(point);
    }
    for (int i = 1; i < m_count - 2; i++) {
        point = trackPoint(i);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 747);
            return;
        }
        distance += point->distance();
    }
    point = trackPoint(m_count - 2);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 752);
        return;
    }
    point->setDistance(point->distance() + distance);
    if (isMarking()) {
        SotWayPoint *previous = m_points.last();
        if (!previous) {
            sotTrace(&sotError, s_nullPointer, 758);
            return;
        }
        last = *previous;
    }
    m_points.append(point);
    traceWayPoint(point);
    m_removed.begin(point->time());
    if (isMarking()) {
        if (trackSize() == m_count) {
            marker.markText(point, s_fullMark, 1);
        } else {
            formatText(text, s_number, m_bendDistance);
            if (strlen(text) > 14) {
                sotTrace(&sotError, s_failedCheck, 774);
                return;
            }
            marker.markText(point, text, 1);
        }
        marker.markLine(&last, point, 1);
    }
    setTrackPoint(0, point);
    point = trackPoint(m_count - 1);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 783);
        return;
    }
    setTrackPoint(1, point);
    m_count = 2;
}
