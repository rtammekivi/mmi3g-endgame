/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17SotWayPointMarkerC1Ei=0x08f35b32 */
#include "SotTrace.h"
#include "SotWayPointTracer.h"

extern const char s_nullPointer[] __asm__("s_099261ac");
extern const char s_noFirst[] __asm__("s_09926234");
extern const char s_tooManySteps[] __asm__("s_099262d4");

SotWayPoint *SotWayPointList::previous()
{
    if (!m_count || m_position >= m_count || m_position < 0)
        return 0;
    return &m_points[--m_position];
}

int SotWayPointTracer::reduceByLength()
{
    int isReduced = 0;
    if (m_points.count() <= 7)
        return 0;
    SotWayPoint *point = m_points.first();
    if (!point) {
        sotTrace(&sotError, s_noFirst, 81);
        return 0;
    }
    int index = 0;
    if (point->isLengthReduced()) {
        point = m_points.last();
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 87);
            return 0;
        }
        if (point->isLengthReduced())
            return 0;
        m_points.rewindToEnd();
        int steps = 0;
        while ((point = m_points.previous()) != 0) {
            if (point->isLengthReduced()) {
                index = m_points.position();
                break;
            }
            if (steps++ > 1000) {
                sotTrace(&sotError, s_tooManySteps, 104);
                return 0;
            }
        }
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 109);
            return 0;
        }
        index++;
    }
    int end = index + 2;
    while (end < m_points.count() - 1) {
        if (isStraight(index, end)) {
            end++;
            if (end >= m_points.count() - 1)
                return isReduced;
        } else {
            point = m_points.at(index);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 129);
                return 0;
            }
            point->setLengthReduced();
            int next = index + 1;
            if (end - index > 2) {
                removeBetween(index, end - 1, 1);
                index = next;
                end = index + 2;
                isReduced = 1;
            } else {
                end++;
                index = next;
            }
        }
    }
    return isReduced;
}

void SotWayPointTracer::removeBetween(int first, int last, int kind)
{
    SotWayPointMarker marker(isMarking());
    int count = last - first;
    if (count <= 1)
        return;
    first++;
    for (int i = count; --i;) {
        SotWayPoint *point = m_points.at(first);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 350);
            return;
        }
        if (point->isMarked() || point->isPinned()) {
            first++;
            continue;
        }
        int distance = point->distance();
        m_removed.extend(point->time());
        SotWayPoint *next = m_points.at(first + 1);
        if (!next) {
            sotTrace(&sotError, s_nullPointer, 363);
            return;
        }
        next->setDistance(next->distance() + distance);
        if (isMarking()) {
            point = m_points.at(first);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 369);
                return;
            }
            if (kind == 1)
                marker.markPoint(point, 3);
            else if (kind == 2)
                marker.markPoint(point, 5);
            else
                marker.markPoint(point, 4);
        }
        m_points.remove(first);
    }
}
