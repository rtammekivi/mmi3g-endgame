/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17SotWayPointMarkerC1Ei=0x08f35b32 __sdivsi3_i4=0x08048e3c */
#include "SotTrace.h"
#include "SotWayPointTracer.h"

extern const char s_nullPointer[] __asm__("s_09926890");
extern const char s_trackPoint[] __asm__("s_09926918");
extern const char s_firstPoint[] __asm__("s_09926b40");
extern const char s_enteredFast[] __asm__("s_09926b4c");
extern const char s_entered[] __asm__("s_09926b84");

int tickCount() __asm__("FUN_08e882c4");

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
