/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotMostCommand.h"

extern const char s_nullPointer[] __asm__("s_09924e0c");

void SotMostCommand::select(unsigned int first, unsigned int last, const SotSelection *selection)
{
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 33);
        return;
    }
    SotWayPointList *points = m_tracer->points();
    SotWayPoint *point;
    int lastIndex = points->count() - 1;
    m_firstIndex = -1;
    m_lastIndex = -1;
    m_selectedCount = 0;
    if (selection->m_count) {
        for (int i = 0; i <= lastIndex; i++) {
            point = points->at(i);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 47);
                return;
            }
            if (matches(i, point, selection, points)) {
                point->setSelected();
                m_selectedCount++;
                if (m_firstIndex == -1)
                    m_firstIndex = i;
                m_lastIndex = i;
            }
        }
    } else {
        for (int i = 0; i <= lastIndex; i++) {
            point = points->at(i);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 64);
                return;
            }
            unsigned int time = point->time();
            int isEarly = time < first;
            int isLate = time > last;
            if (isEarly || isLate)
                continue;
            point->setSelected();
            m_selectedCount++;
            if (time >= first && m_firstIndex == -1)
                m_firstIndex = i;
            if (time <= last)
                m_lastIndex = i;
        }
    }
}

SotWayPoint *SotWayPointList::next()
{
    if (!m_count || m_position >= m_count)
        return 0;
    return &m_points[m_position++];
}

void SotMostCommand::unselect()
{
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 93);
        return;
    }
    SotWayPointList *points = m_tracer->points();
    points->rewind();
    SotWayPoint *point;
    while ((point = points->next()) != 0)
        point->clearSelected();
    m_firstIndex = -1;
    m_lastIndex = -1;
    m_selectedCount = 0;
}
