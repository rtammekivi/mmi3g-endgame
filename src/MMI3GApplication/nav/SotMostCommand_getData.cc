/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotMostCommand.h"

extern const char s_nullPointer[] __asm__("s_09928154");
extern const char s_getRequest[] __asm__("s_099281dc");
extern const char s_getNothing[] __asm__("s_09928200");
extern const char s_getReply[] __asm__("s_09928210");

int SotMostCommand::getData(SotDataRequest *request, SotGetReply *reply)
{
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 37);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    if (!request) {
        sotTrace(&sotError, s_nullPointer, 40);
        return 0;
    }
    if (!reply) {
        sotTrace(&sotError, s_nullPointer, 41);
        return 0;
    }
    sotTrace(&sotDebug, s_getRequest, request->m_count, request->m_minTime, request->m_maxTime);
    if (points->isEmpty()) {
        reply->m_count = 0;
        reply->m_isComplete = 0;
        sotTrace(&sotDebug, s_getNothing);
        return 1;
    }
    if ((unsigned int)request->m_count > SotGetReply::MaxRecords)
        request->m_count = SotGetReply::MaxRecords;
    reply->m_count = 0;
    select(request->m_minTime, request->m_maxTime, &request->m_selection);
    if (m_selectedCount > request->m_count)
        reply->m_isComplete = 1;
    else
        reply->m_isComplete = 0;
    reply->m_count = 0;
    if (m_selectedCount > 0) {
        int requested = request->m_count;
        m_selectedCount = smaller(m_selectedCount, requested);
        int index = m_lastIndex;
        while (m_selectedCount > 0 && index >= m_firstIndex) {
            SotWayPoint *point = points->at(index--);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 77);
                return 0;
            }
            if (point->isSelected()) {
                appendRecord(reply, point);
                m_selectedCount--;
            }
        }
    }
    unselect();
    m_isChanged = 0;
    m_removedCount = 0;
    if (reply->m_count)
        sotTrace(&sotDebug, s_getReply, reply->m_count, reply->m_records[0].m_time,
                 reply->m_records[reply->m_count - 1].m_time);
    else
        sotTrace(&sotDebug, s_getNothing);
    return 1;
}
