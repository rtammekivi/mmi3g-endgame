/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17SotWayPointMarkerC1Ei=0x08f35b32 __sdivsi3_i4=0x08048e3c */
#include "SotTrace.h"
#include "SotWayPointTracer.h"

extern const char s_noGenerated[] __asm__("s_0992691c");
extern const char s_noPosition[] __asm__("s_09926974");
extern const char s_notRemoved[] __asm__("s_099269c8");
extern const char s_notAppended[] __asm__("s_09926a80");
extern const char s_nullPointer[] __asm__("s_09926890");
extern const char s_trackPoint[] __asm__("s_09926918");
extern const char s_firstPoint[] __asm__("s_09926b40");
extern const char s_enteredFast[] __asm__("s_09926b4c");
extern const char s_entered[] __asm__("s_09926b84");
extern const char s_flushed[] __asm__("s_09926ac8");
extern const char s_flushedSlow[] __asm__("s_09926b04");

int tickCount() __asm__("FUN_08e882c4");

void SotWayPointTracer::flushPending()
{
    SotWayPointMarker marker(isMarking());
    int time;
    int isChanged = 0;
    int isReduced = 0;
    if (!m_points.isNearlyFull())
        return;
    time = tickCount();
    SotTimeSpan *removed = &m_removed;
    removed->clear();
    if (reorganize(1)) {
        isChanged = 1;
        isReduced = 1;
    } else if (reorganize(2)) {
        isChanged = 1;
        isReduced = 1;
    } else {
        SotWayPoint *point;
        m_points.rewind();
        for (;;) {
            point = m_points.next();
            if (!point) {
                m_points.setPosition(1);
                sotTrace(&sotDebug, s_noGenerated);
                break;
            }
            if (point->isMarked())
                continue;
            if (point->isPinned())
                continue;
            break;
        }
        int last = m_points.position() - 1;
        if (last > 0)
            m_120 = 1;
        point = m_points.at(last);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 101);
            return;
        }
        marker.markPoint(point, 7);
        removed->set(point->time(), point->time());
        m_points.remove(last);
        isReduced = 1;
    }
    if (isReduced)
        notify(1);
    if (isChanged)
        traceInfo();
    notify(2);
    time = tickCount() - time;
    if (!time)
        sotTrace(&sotDebug, s_flushed);
    else
        sotTrace(&sotDebug, s_flushedSlow, time);
}

void SotWayPointTracer::flushTrack()
{
    SotWayPointMarker marker(isMarking());
    if (!m_count)
        return;
    int free = m_points.freeCount();
    int first;
    if (free >= m_count - 1)
        first = 1;
    else
        first = m_count - free;
    for (int i = first; i < m_count;) {
        SotWayPoint *point = trackPoint(i);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 281);
            return;
        }
        if (isMarking()) {
            SotWayPoint *last = m_points.last();
            if (last) {
                marker.markText(point, s_trackPoint, 1);
                marker.markLine(last, point, 1);
            }
        }
        m_points.append(point);
        i++;
        m_count = 0;
        setTrackPoint(0, point);
        m_last = *point;
    }
}

int SotWayPointTracer::process(const SNavPosition *position)
{
    SotWayPointMarker marker(isMarking());
    if (!acceptPosition(position))
        return 0;
    m_current = *position;
    if (!m_isRecording)
        return 0;
    if (!m_current.longitude() && !m_current.latitude())
        return 0;
    if (!m_count && m_points.isEmpty()) {
        m_points.append(&m_current);
        m_count = 0;
        setTrackPoint(0, &m_current);
        m_last = m_current;
        marker.markText(&m_current, s_firstPoint, 1);
        notify(2);
        if (m_mode.isEquidistant())
            m_start = m_current;
        traceWayPoint(&m_current);
        return 1;
    }
    if (m_mode.isEquidistant())
        return enterEquidistant(&m_current);
    int isFar = isFarEnough(&m_current);
    if (!isFar) {
        int isChanged = 0;
        if (m_current.time() - m_reduceTime > 60) {
            m_reduceTime = m_current.time();
            int usage = m_points.usedCount() * 100 / m_points.capacity();
            if (usage < 50) {
                int ticks = tickCount();
                m_removed.clear();
                if (m_isTimeReduced) {
                    if (reorganize(2)) {
                        notify(1);
                        isChanged = 1;
                    }
                    m_isTimeReduced = 0;
                } else if (reorganize(1)) {
                    notify(1);
                    isChanged = 1;
                } else {
                    m_isTimeReduced = 1;
                }
                ticks = tickCount() - ticks;
                if (!ticks)
                    sotTrace(&sotDebug, s_enteredFast);
                else
                    sotTrace(&sotDebug, s_entered, ticks);
            }
        }
        return isChanged;
    }
    marker.markPoint(&m_current, 0);
    marker.markLine(&m_last, &m_current, 0);
    addToTrack(&m_current);
    if (!isBendReached())
        return 0;
    flushPending();
    closeTrack();
    notify(0);
    notify(1);
    return 1;
}

int SotWayPointTracer::enterEquidistant(const SotWayPoint *point)
{
    SotWayPointMarker marker(isMarking());
    int index = -1;
    int time = 0;
    if (isSamePlace(point, &m_start))
        return 0;
    if (isNear(point, &m_start))
        return 0;
    int step = distanceBetween(point, &m_start);
    int distance = m_start.distance();
    m_start = *point;
    m_start.setDistance(distance + step);
    marker.markPoint(&m_start, 0);
    if (m_start.distance() < m_mode.spacing(0))
        return 0;
    if (m_points.isFull()) {
        m_points.rewind();
        SotWayPoint *removed;
        for (;;) {
            removed = m_points.next();
            if (!removed) {
                index = 1;
                sotTrace(&sotDebug, s_noGenerated);
                break;
            }
            if (!removed->isMarked() && !removed->isPinned())
                break;
        }
        if (index < 0)
            index = m_points.position() - 1;
        removed = m_points.at(index);
        if (!removed) {
            index = 1;
            sotTrace(&sotWarning, s_noPosition);
            removed = m_points.at(1);
            if (!removed) {
                sotTrace(&sotError, s_nullPointer, 356);
                return 0;
            }
        }
        time = removed->time();
        if (!m_points.remove(index)) {
            sotTrace(&sotError, s_notRemoved, 364);
            return 0;
        }
    }
    if (isMarking()) {
        SotWayPoint *last = m_points.last();
        if (last)
            marker.markLine(last, &m_start, 1);
        marker.markPoint(&m_start, 1);
    }
    if (!m_points.append(&m_start)) {
        sotTrace(&sotError, s_notAppended);
        return 0;
    }
    m_last = m_start;
    m_start.setDistance(0);
    m_removed.clear();
    m_removed.begin(m_start.time());
    notify(0);
    notify(1);
    if (index >= 0) {
        m_removed.clear();
        m_removed.begin(time);
        notify(1);
    }
    return 1;
}


