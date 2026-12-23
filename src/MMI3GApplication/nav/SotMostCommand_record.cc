/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotMostCommand.h"

extern const char s_nullPointer[] __asm__("s_09925130");

int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");

void SotMostCommand::toRecord(SotWayPointRecord *record, const SotWayPoint *point)
{
    if (!record) {
        sotTrace(&sotError, s_nullPointer, 188);
        return;
    }
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 189);
        return;
    }
    convertCoordinates(3, point->longitude(), point->latitude(), 5, &record->m_longitude, &record->m_latitude);
    record->m_distance = point->distance();
    record->m_time = point->time();
    record->m_direction = point->direction();
    record->m_20 = -1;
    record->m_attributes = 0;
    if (point->isOnRoad())
        record->m_attributes |= SotWayPointRecord::OnRoad;
    if (!point->isOnRoad() && !point->isOffRoad())
        record->m_attributes |= SotWayPointRecord::NoRoad;
    if (point->isOffRoad())
        record->m_attributes |= SotWayPointRecord::OffRoad;
    if (point->isMarked())
        record->m_attributes |= SotWayPointRecord::Marked;
    if (point->isExtracted())
        record->m_attributes |= SotWayPointRecord::Extracted;
}

int SotMostCommand::matches(int index, SotWayPoint *point, const SotSelection *selection, SotWayPointList *points)
{
    int next = 0;
    if (!selection)
        return 0;
    if (selection->m_flags >> 15 & 1) {
        int direction = selection->m_values[next++];
        if (point->direction() < direction)
            return 0;
    }
    if (selection->m_flags >> 14 & 1) {
        int time = selection->m_values[next++];
        if (point->time() < time)
            return 0;
    }
    if (selection->m_flags >> 13 & 1) {
        int offset = selection->m_values[next++];
        if (offset > points->capacity() - index)
            return 0;
    }
    if (selection->m_flags >> 12 & 1) {
        unsigned int attributes = selection->m_values[next++];
        if (attributes >> 15 & 1) {
            if (!point->isOnRoad())
                return 0;
        }
        if (attributes >> 13 & 1) {
            if (!point->isOffRoad())
                return 0;
        }
        if (attributes >> 14 & 1) {
            if (point->isOnRoad() || point->isOffRoad())
                return 0;
        }
        if (attributes >> 12 & 1) {
            if (!point->isMarked())
                return 0;
        }
    }
    if (selection->m_flags >> 11 & 1) {
        SNavPoint to;
        SNavPoint from;
        SotWayPoint *last = points->last();
        if (!last) {
            sotTrace(&sotError, s_nullPointer, 282);
            return 0;
        }
        m_tracer->toPoint(last, &to);
        m_tracer->toPoint(point, &from);
        int x = distanceX(&from, &to);
        int y = distanceY(&from, &to);
        if (squareRoot(x * x + y * y) > selection->m_values[next++])
            return 0;
    }
    if (selection->m_flags >> 10 & 1) {
        unsigned int length = 0;
        int i = index + 1;
        SotWayPoint *following;
        while ((following = points->at(i++)) != 0)
            length += following->distance();
        if (length >= (unsigned int)selection->m_values[next])
            return 0;
    }
    return 1;
}
