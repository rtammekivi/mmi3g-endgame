/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotWayPointTracer.h"

extern const char s_nullPointer[] __asm__("s_099261ac");

static inline int isEither(int a, int b) { return a | b; }

int SotWayPointTracer::isStraight(int first, int last)
{
    if (last - first <= 1)
        return 0;
    SotWayPoint *point;
    for (int i = first; i <= last; i++) {
        point = m_points.at(i);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 215);
            return 0;
        }
        if (point->isMarked() || point->isPinned())
            return 0;
    }
    long long tolerance;
    long long fromFirst;
    long long fromLast;
    long long line;
    long long area;
    long long square;
    SNavPoint from;
    SNavPoint to;
    point = m_points.at(first);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 221);
        return 0;
    }
    toPoint(point, &from);
    point = m_points.at(last);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 227);
        return 0;
    }
    toPoint(point, &to);
    int lineX = distanceX(&to, &from);
    int lineY = distanceY(&to, &from);
    if (isEither(!lineX, !lineY))
        return 0;
    int i;
    int end;
    if (magnitude(lineX) > magnitude(lineY)) {
        for (end = first + 2; end <= last; end++) {
            point = m_points.at(end);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 243);
                return 0;
            }
            toPoint(point, &to);
            lineX = distanceX(&to, &from);
            lineY = distanceY(&to, &from);
            for (i = first + 1; i < end; i++) {
                point = m_points.at(i);
                if (!point) {
                    sotTrace(&sotError, s_nullPointer, 251);
                    return 0;
                }
                toPoint(point, &to);
                int x = distanceX(&to, &from);
                int y = distanceY(&to, &from);
                fromFirst = (long long)(x * x) + y * y;
                fromLast = (long long)((lineX - x) * (lineX - x)) + (lineY - y) * (lineY - y);
                line = (long long)(lineX * lineX) + lineY * lineY;
                square = fromFirst - fromLast;
                square *= square;
                area = 2 * (fromFirst + fromLast) - line;
                area *= line;
                tolerance = m_lengthLimit;
                if (area - square > (tolerance << 2) * line)
                    return 0;
            }
        }
    } else {
        for (end = first + 2; end <= last; end++) {
            point = m_points.at(end);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 286);
                return 0;
            }
            toPoint(point, &to);
            lineX = distanceX(&to, &from);
            lineY = distanceY(&to, &from);
            for (i = first + 1; i < end; i++) {
                point = m_points.at(i);
                if (!point) {
                    sotTrace(&sotError, s_nullPointer, 294);
                    return 0;
                }
                toPoint(point, &to);
                int x = distanceX(&to, &from);
                int y = distanceY(&to, &from);
                fromFirst = (long long)(x * x) + y * y;
                fromLast = (long long)((lineX - x) * (lineX - x)) + (lineY - y) * (lineY - y);
                line = (long long)(lineX * lineX) + lineY * lineY;
                square = fromFirst - fromLast;
                square *= square;
                area = 2 * (fromFirst + fromLast) - line;
                area *= line;
                tolerance = m_lengthLimit;
                if (area - square > (tolerance << 2) * line)
                    return 0;
            }
        }
    }
    return 1;
}
