/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "SotTrace.h"
#include "SotWayPointExtractor.h"

extern const char s_nullPointer[] __asm__("s_099251b4");
extern const char s_failedCheck[] __asm__("s_09925240");

int SotWayPointExtractor::findCorner(int first, int *const corner, int angle)
{
    SNavPoint from;
    SNavPoint to;
    short heading;
    short previous = 0;
    short total = 0;
    int length;
    short limit = angle;
    int last = m_source->count() - 1;
    int steps = 0;
    *corner = first;
    if (first + 3 >= last)
        return 1;
    SotWayPoint *point = m_source->at(first);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 668);
        return 0;
    }
    while (!point->isSelected()) {
        first++;
        if (first >= last)
            return 1;
        point = m_source->at(first);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 675);
            return 0;
        }
    }
    m_tracer->toPoint(point, &from);
    point = m_source->at(first + 1);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 680);
        return 0;
    }
    while (!point->isSelected()) {
        first++;
        if (first >= last)
            return 1;
        point = m_source->at(first);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 687);
            return 0;
        }
    }
    m_tracer->toPoint(point, &to);
    int x = distanceX(&to, &from);
    int y = distanceY(&to, &from);
    getHeading(x, y, &length, &previous);
    from = to;
    int index = first + 2;
    while (index < last) {
        if (steps++ >= m_source->capacity()) {
            sotTrace(&sotError, s_failedCheck, 699);
            return 0;
        }
        point = m_source->at(index);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 702);
            return 0;
        }
        if (!point->isSelected()) {
            index++;
            continue;
        }
        m_tracer->toPoint(point, &to);
        int x = distanceX(&to, &from);
        int y = distanceY(&to, &from);
        getHeading(x, y, &length, &heading);
        previous = addHeadings(heading, -previous);
        total = addHeadings(total, previous);
        if (smallerAngle(total, 360 - total) < limit) {
            from = to;
            index++;
            previous = heading;
        } else {
            break;
        }
    }
    *corner = index;
    return 1;
}
