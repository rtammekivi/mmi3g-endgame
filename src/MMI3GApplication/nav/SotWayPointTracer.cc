/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN17SotWayPointMarkerC1Ei=0x08f35b32 _ZN12SNavPositionC1Ev=0x08f3e364 memset=0x0804b7cc __sdivsi3_i4=0x08048e3c */
#include "SotTrace.h"
#include "SotWayPointTracer.h"

extern const char s_nullPointer[] __asm__("s_09924734");
extern const char s_failedCheck[] __asm__("s_09924808");
extern const char s_save[] __asm__("s_099247b4");
extern const char s_wayPoint[] __asm__("s_099247f4");
extern const char s_futurePoint[] __asm__("s_09924884");
extern const char s_sameTimeMark[] __asm__("s_099248d0");
extern const char s_implausible[] __asm__("s_099248d4");
extern const char s_tooFastMark[] __asm__("s_09924928");
extern const char s_load[] __asm__("s_09924934");
extern const char s_modeAutomatic[] __asm__("s_09924980");
extern const char s_modeEquidistant[] __asm__("s_099249a8");
extern const char s_modeInactive[] __asm__("s_099249d4");
extern const char s_recording[] __asm__("s_099249f8");
extern const char s_init[] __asm__("s_09924a20");

extern char recordWayPoints __asm__("d_0987497b");

extern "C" int abs(int value);

void initScale(SNavPoint *point) __asm__("FUN_0827c314");

void SotWayPointTracer::save(SotTracerState *state) const
{
    if (!state) {
        sotTrace(&sotError, s_nullPointer, 190);
        return;
    }
    state->m_count = m_count;
    state->m_last = m_last;
    state->m_start = m_start;
    state->m_current = m_current;
    state->m_minDistance = m_minDistance;
    state->m_tolerance = m_tolerance;
    state->m_lengthLimit = m_lengthLimit;
    state->m_timeLimit = m_timeLimit;
    state->m_isRecording = m_isRecording;
    if (m_mode.isAutomatic()) {
        state->m_mode = SotOperatingMode::Automatic;
    } else if (m_mode.isEquidistant()) {
        state->m_mode = SotOperatingMode::Equidistant;
        state->m_spacing = m_mode.spacing(0);
    } else {
        state->m_mode = SotOperatingMode::Inactive;
    }
    SotTrack::save(state);
    m_points.save(state->m_list);
    sotTrace(&sotDebug, s_save, m_points.count(), m_count, m_last.longitude(), m_last.latitude(), m_last.time());
}

void SotWayPointTracer::traceWayPoint(const SotWayPoint *point) const
{
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 233);
        return;
    }
    sotTrace(&sotDebug, s_wayPoint, point->longitude(), point->latitude(), point->time());
}

void SotWayPointTracer::clear()
{
    m_count = 0;
    resetTrack();
    m_points.clear();
    restart();
}

void SotWayPointTracer::getSizes(int *capacity, int *count, int *trackCount, int *mode, int *spacing) const
{
    *capacity = m_points.capacity();
    *count = m_points.count();
    *trackCount = m_count;
    *mode = m_mode.mode();
    *spacing = m_mode.spacing(0);
}

static inline int flagOf(int value)
{
    if (value)
        return 1;
    return 0;
}

void SotWayPointTracer::getSwitches(int *isRecording, int *isMarking) const
{
    *isRecording = flagOf(m_isRecording);
    *isMarking = flagOf(m_isMarking);
}

int SotWayPointTracer::getStatistics(SotStatistics *statistics, int size)
{
    int index = 0;
    int count = 0;
    int rounds = 0;
    if ((statistics == 0) & (size <= 3))
        return 0;
    if (m_points.isEmpty()) {
        statistics->m_firstTime = 0;
        statistics->m_lastTime = 0;
        statistics->m_count = 0;
        statistics->m_12 = 0;
        return 1;
    }
    SotWayPoint *point = m_points.at(0);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 329);
        return 0;
    }
    statistics->m_firstTime = point->time();
    if (point->isMarked()) {
        while (point->isMarked()) {
            index++;
            point = m_points.at(index);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 338);
                return 0;
            }
            count++;
        }
        statistics->m_count = count;
        count = 0;
    } else {
        statistics->m_count = 0;
    }
    for (;;) {
        if (!(rounds++ > 1000)) {
            sotTrace(&sotError, s_failedCheck, 352);
            return 0;
        }
        point = m_points.at(index++);
        if (!point)
            break;
        if (point->isMarked())
            count++;
    }
    statistics->m_count = count;
    point = m_points.last();
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 365);
        return 0;
    }
    statistics->m_lastTime = point->time();
    return 1;
}

int SotWayPointTracer::acceptPosition(const SNavPosition *position)
{
    SotWayPointMarker marker(isMarking());
    int time = position->m_time;
    int lastTime = m_current.time();
    if (time == 0) {
        m_acceptTime = time;
        return 0;
    }
    int isUnset = lastTime == 0;
    if (isUnset)
        return 1;
    if (time < lastTime) {
        if (++m_futureCount > 30) {
            clearHistory();
            m_acceptTime = time + 10;
            m_futureCount = isUnset;
            sotTrace(&sotWarning, s_futurePoint);
            return 1;
        }
        m_acceptTime = isUnset;
        return 0;
    }
    if (m_acceptTime > time)
        return 1;
    SNavPoint point;
    m_current.getPoint(&point);
    int distance = squaredDistance(&point, (const SNavPoint *)position);
    if (lastTime == time) {
        if (distance <= 250000)
            return 1;
        marker.mark(position, s_sameTimeMark, 8);
        sotTrace(&sotWarning, s_implausible, time, time, distance);
        m_acceptTime = time + 10;
        return 0;
    }
    if (distance / ((time - lastTime) * (time - lastTime)) <= 19321)
        return 1;
    marker.mark(position, s_tooFastMark, 8);
    sotTrace(&sotWarning, s_implausible, lastTime, time, distance);
    m_acceptTime = time + 10;
    return 0;
}

void SotWayPointTracer::setLimit(int limit, int kind)
{
    switch (kind) {
    case LengthLimit:
        m_lengthLimit = limit;
        break;
    case TimeLimit:
        m_timeLimit = limit;
        break;
    }
}

int SotWayPointTracer::limit(int kind) const
{
    switch (kind) {
    case 0:
        return 0;
    case LengthLimit:
        return m_lengthLimit;
    case TimeLimit:
        return m_timeLimit;
    }
    return 0;
}

void SotWayPointTracer::toPoint(const SotWayPoint *from, SNavPoint *to) const
{
    if (!from) {
        sotTrace(&sotError, s_nullPointer, 552);
        return;
    }
    memset(to, 0, sizeof(SNavPoint));
    to->m_x = from->longitude();
    to->m_y = from->latitude();
    initScale(to);
}

void SotWayPointTracer::addToTrack(SotWayPoint *point)
{
    SNavPoint to;
    SNavPoint from;
    toPoint(point, &to);
    toPoint(&m_last, &from);
    int x = distanceX(&to, &from);
    int y = distanceY(&to, &from);
    point->setDistance(squareRoot(x * x + y * y));
    m_last = *point;
    setTrackPoint(m_count, point);
    m_count++;
}

int SotWayPointTracer::isFarEnough(const SotWayPoint *point) const
{
    SNavPoint to;
    SNavPoint from;
    toPoint(point, &to);
    toPoint(&m_last, &from);
    if (squaredDistance(&to, &from) < m_minDistance)
        return 0;
    if (point->time() == m_last.time())
        return 0;
    return 1;
}

int magnitude(int value)
{
    return abs(value);
}

void SotWayPointTracer::setRecording(int isRecording)
{
    m_isRecording = isRecording;
    if (!isRecording) {
        flushPending();
        closeTrack();
        notify(0);
        notify(1);
        m_count = isRecording;
    } else if (m_points.isEmpty()) {
        restart();
    }
}

int SotWayPointTracer::load(const SotTracerState *state)
{
    if (!state) {
        sotTrace(&sotError, s_nullPointer, 133);
        return 0;
    }
    m_count = state->m_count;
    m_last = state->m_last;
    m_start = state->m_start;
    m_current = state->m_current;
    m_minDistance = state->m_minDistance;
    m_tolerance = state->m_tolerance;
    m_lengthLimit = state->m_lengthLimit;
    m_timeLimit = state->m_timeLimit;
    m_isRecording = state->m_isRecording;
    switch (state->m_mode) {
    case SotOperatingMode::Automatic:
        m_mode.setAutomatic();
        break;
    case SotOperatingMode::Equidistant:
        m_mode.setEquidistant(state->m_spacing);
        break;
    default:
        m_mode.setInactive();
        break;
    }
    SotTrack::load(state);
    m_points.load(state->m_list);
    sotTrace(&sotDebug, s_load, trackSize(), m_points.count(), m_points.capacity(), m_count, m_last.longitude(), m_last.latitude(), m_last.time());
    if (m_mode.isAutomatic())
        sotTrace(&sotDebug, s_modeAutomatic);
    else if (m_mode.isEquidistant())
        sotTrace(&sotDebug, s_modeEquidistant, m_mode.spacing(0));
    else
        sotTrace(&sotDebug, s_modeInactive);
    if (recordWayPoints) {
        setRecording(1);
        sotTrace(&sotDebug, s_recording);
    }
    notifyAll();
    return 1;
}

void SotWayPointTracer::init(SotTracerState *state)
{
    if (!state) {
        sotTrace(&sotError, s_nullPointer, 114);
        return;
    }
    SotTrack::init(state);
    m_points.init(state->m_list);
    sotTrace(&sotDebug, s_init, trackSize(), m_points.capacity(), m_count, m_last.longitude(), m_last.latitude(), m_last.time());
    if (recordWayPoints) {
        setRecording(1);
        sotTrace(&sotDebug, s_recording);
    }
}

int SotWayPointList::isNearlyFull() const
{
    if (m_capacity - m_count > 7)
        return 0;
    return 1;
}
