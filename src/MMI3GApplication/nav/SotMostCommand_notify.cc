/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
#include "SotTrace.h"
#include "SotMostCommand.h"

extern const char s_nullPointer[] __asm__("s_09927e84");
extern const char s_failedCheck[] __asm__("s_09927f0c");
extern const char s_latest[] __asm__("s_09927f94");
extern const char s_update[] __asm__("s_09927fa4");

int SotMostCommand::notifyMemory(SotMemoryNotification *notification)
{
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 88);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    int count = points->count() * 100 / points->capacity();
    if (count <= 49) {
        notification->m_first = 0;
        notification->m_last = 0;
        return 1;
    }
    count = points->capacity() / 5;
    if (count <= 2) {
        sotTrace(&sotError, s_failedCheck, 101);
        return 0;
    }
    SotWayPoint *point = points->first();
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 104);
        return 0;
    }
    while (point->isMarked() || point->isPinned()) {
        point = points->next();
        if (!point) {
            point = points->last();
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 111);
                return 0;
            }
            notification->m_first = 0;
            notification->m_last = point->time();
            return 1;
        }
    }
    notification->m_first = point->time();
    while (count) {
        point = points->next();
        if (!point) {
            point = points->last();
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 127);
                return 0;
            }
            notification->m_last = point->time();
            return 1;
        }
        if (!point->isMarked() && !point->isPinned())
            count--;
    }
    if (!point) {
        point = points->last();
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 140);
            return 0;
        }
    }
    notification->m_last = point->time();
    return 1;
}

int SotMostCommand::notifyLatest(SotWayPointRecord *record)
{
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 154);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    if (points->isEmpty())
        return 0;
    SotWayPoint *point = points->last();
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 162);
        return 0;
    }
    toRecord(record, point);
    sotTrace(&sotDebug, s_latest, point->time());
    return 1;
}

int SotMostCommand::notifyMode(SotModeNotification *notification)
{
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 254);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    if (!m_tracer->isRecording()) {
        notification->m_mode = SotModeNotification::Inactive;
        notification->m_spacing = 0;
    } else if (m_tracer->mode().isEquidistant()) {
        notification->m_mode = SotModeNotification::Equidistant;
        notification->m_spacing = m_tracer->mode().spacing(0) / 100;
    } else {
        notification->m_mode = SotModeNotification::Automatic;
        notification->m_spacing = 0;
    }
    notification->m_capacity = points->capacity();
    return 1;
}

int SotMostCommand::notifyUpdate(SotUpdateNotification *notification)
{
    int count = 0;
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 180);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    if (m_tracer->removedSpan().isSet()) {
        int first = notification->m_first = m_tracer->removedSpan().first();
        int last = notification->m_last = m_tracer->removedSpan().last();
        notification->m_kind = SotUpdateNotification::Removed;
        notification->m_count = count;
        sotTrace(&sotDebug, s_update, first, last, count);
        return 1;
    }
    int first = notification->m_first = m_tracer->removedSpan().first();
    int last = notification->m_last = m_tracer->removedSpan().last();
    if (first == last) {
        count = 1;
    } else {
        int index = 0;
        SotWayPoint *point = points->first();
        while (point && point->time() < first) {
            point = points->at(++index);
            if (!point)
                break;
        }
        while (point && point->time() < last) {
            point = points->at(++index);
            if (!point)
                break;
            count++;
        }
    }
    notification->m_kind = SotUpdateNotification::Changed;
    notification->m_count = count;
    sotTrace(&sotDebug, s_update, first, last, count);
    return 1;
}
