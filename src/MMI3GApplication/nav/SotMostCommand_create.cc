/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memmove=0x0804929c */
#include "SotTrace.h"
#include "SotMostCommand.h"

extern "C" void *memmove(void *target, const void *source, unsigned int size);

extern const char s_nullPointer[] __asm__("s_09924e94");
extern const char s_created[] __asm__("s_09924f1c");
extern const char s_notCreated[] __asm__("s_09924f58");
extern const char s_noPoints[] __asm__("s_09924f98");
extern const char s_badRange[] __asm__("s_09924fd4");
extern const char s_noAttributes[] __asm__("s_09925020");
extern const char s_attributesRemoved[] __asm__("s_09925068");
extern const char s_alreadyEmpty[] __asm__("s_099250b0");
extern const char s_pointsRemoved[] __asm__("s_099250f0");

int SotMostCommand::createWayPoint(const void *request, SotWayPointRecord *record)
{
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 34);
        return 0;
    }
    if (!record) {
        sotTrace(&sotError, s_nullPointer, 35);
        return 0;
    }
    SotWayPoint *point = m_tracer->createPoint(&m_isChanged, &m_removedCount);
    if (point) {
        sotTrace(&sotDebug, s_created, point->time());
        toRecord(record, point);
        return 1;
    }
    sotTrace(&sotDebug, s_notCreated);
    return 0;
}

int SotMostCommand::cleanAttributes(const SotCleanAttributesRequest *request, void *)
{
    int removed = 0;
    int isMarked = 0;
    int isPinned = 0;
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 178);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    if (points->isEmpty()) {
        m_isChanged = 0;
        m_removedCount = 0;
        sotTrace(&sotDebug, s_noPoints);
        return 1;
    }
    if (!request) {
        sotTrace(&sotError, s_nullPointer, 191);
        return 0;
    }
    int first = request->m_first;
    int last = request->m_last;
    if (last <= first) {
        sotTrace(&sotError, s_badRange);
        return 0;
    }
    if (request->m_attributes >> 12 & 1)
        isMarked = 1;
    if (request->m_attributes >> 11 & 1)
        isPinned = 1;
    if (!isMarked) {
        if (!isPinned) {
            sotTrace(&sotError, s_noAttributes);
            return 0;
        }
    }
    points->rewind();
    SotWayPoint *point;
    while ((point = points->next()) != 0) {
        if (point->time() < first)
            continue;
        if (point->time() > last)
            break;
        if (isMarked)
            point->clearMarked();
        if (isPinned)
            point->clearPinned();
    }
    sotTrace(&sotDebug, s_attributesRemoved, removed);
    return 1;
}

static inline int isOutside(int index, int count)
{
    return index >= count || index < 0;
}

int SotWayPointList::remove(int index)
{
    if (m_count == 0 || isOutside(index, m_count))
        return 0;
    if (index < m_count - 1)
        memmove(&m_points[index], &m_points[index + 1], (m_count - index - 1) * sizeof(SotWayPoint));
    m_count--;
    return 1;
}

int SotMostCommand::cleanData(const SotCleanDataRequest *request, int *isEmpty)
{
    int removed = 0;
    SotWayPoint *point;
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 62);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    if (!request) {
        sotTrace(&sotError, s_nullPointer, 65);
        return 0;
    }
    if (!isEmpty) {
        sotTrace(&sotError, s_nullPointer, 66);
        return 0;
    }
    if (points->isEmpty()) {
        *isEmpty = 0;
        m_isChanged = 0;
        m_removedCount = 0;
        sotTrace(&sotDebug, s_alreadyEmpty);
        return 1;
    }
    if (!request->m_selection.m_count) {
        point = points->first();
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 83);
            return 0;
        }
        int first = point->time();
        point = points->last();
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 87);
            return 0;
        }
        int last = point->time();
        removed = points->count();
        m_tracer->removedSpan().set(first, last);
        points->clear();
    } else {
        select(0, ~0u, &request->m_selection);
        if (m_lastIndex == -1 && m_firstIndex == -1) {
            point = points->first();
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 104);
                return 0;
            }
            int first = point->time();
            point = points->last();
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 108);
                return 0;
            }
            int last = point->time();
            removed = points->count();
            m_tracer->removedSpan().set(first, last);
            points->clear();
        } else {
            int index = 0;
            int count = points->count();
            m_tracer->removedSpan().clear();
            while (removed < count) {
                point = points->at(index);
                if (!point)
                    break;
                if (point->isSelected()) {
                    index++;
                } else {
                    removed++;
                    m_tracer->removedSpan().extend(point->time());
                    points->remove(index);
                }
            }
        }
        unselect();
    }
    *isEmpty = removed;
    if (!removed)
        m_isChanged = removed;
    else
        m_isChanged = 1;
    m_removedCount = 0;
    sotTrace(&sotDebug, s_pointsRemoved, removed);
    return 1;
}
