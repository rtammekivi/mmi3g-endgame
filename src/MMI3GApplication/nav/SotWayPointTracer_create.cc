/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17SotWayPointMarkerC1Ei=0x08f35b32 */
#include "SotTrace.h"
#include "SotWayPointTracer.h"

extern const char s_marked[] __asm__("s_099267f0");
extern const char s_nullPointer[] __asm__("s_099267f4");

int SotWayPointTracer::countMarked()
{
    int count = 0;
    if (m_points.isEmpty())
        return 0;
    m_points.rewind();
    SotWayPoint *point = m_points.first();
    if (!point)
        return 0;
    while (point->isMarked()) {
        count++;
        point = m_points.next();
        if (!point)
            return count;
    }
    return count;
}

SotWayPoint *SotWayPointTracer::createPoint(int *const isChanged, int *const removedCount)
{
    SotWayPointMarker marker(isMarking());
    if (!m_current.longitude() && !m_current.latitude()) {
        *isChanged = 0;
        *removedCount = 0;
        return 0;
    }
    SotWayPoint *point;
    if (m_mode.isEquidistant()) {
        if (m_points.isEmpty() || (!isNear(&m_start, m_points.last()) && !isSamePlace(&m_start, m_points.last()))) {
            if (m_points.isFull()) {
                m_points.rewind();
                do {
                    point = m_points.next();
                } while (point->isMarked());
                m_points.remove(m_points.position() - 1);
            }
            m_points.append(&m_start);
            m_start.setDistance(0);
            point = m_points.last();
            point->setMarked();
            m_removed.begin(point->time());
            *isChanged = 1;
            *removedCount = 1;
        } else {
            point = m_points.last();
            if (point->isMarked()) {
                *isChanged = 0;
                *removedCount = 0;
            } else {
                point->setMarked();
                m_removed.begin(point->time());
                *isChanged = 1;
                *removedCount = 0;
            }
        }
        marker.markText(point, s_marked, 1);
        return point;
    }
    if (m_points.isEmpty()) {
        m_points.append(&m_current);
        m_count = 0;
        setTrackPoint(0, &m_current);
        m_points.last()->setMarked();
        m_removed.begin(m_points.last()->time());
        *isChanged = 1;
        *removedCount = 1;
    } else {
        point = m_points.last();
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 134);
            return 0;
        }
        if (!isNear(point, &m_current) && !isSamePlace(point, &m_current)) {
            if (m_points.isFull())
                m_points.remove(countMarked());
            m_points.append(&m_current);
            m_points.last()->setDistance(distanceBetween(&m_current, point));
            m_count = 0;
            setTrackPoint(0, &m_current);
            m_last = m_current;
            m_points.last()->setMarked();
            m_removed.begin(m_current.time());
            *isChanged = 1;
            *removedCount = 1;
        } else if (point->isMarked()) {
            *isChanged = 0;
            *removedCount = 0;
        } else {
            point->setMarked();
            m_removed.begin(point->time());
            *isChanged = 1;
            *removedCount = 0;
        }
    }
    point = m_points.last();
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 181);
        return 0;
    }
    marker.markText(point, s_marked, 1);
    return point;
}
