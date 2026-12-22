/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN20SotWayPointExtractorC1EP17SotWayPointTracerP15SotWayPointListS3_=0x08f3a348 _ZN20SotWayPointExtractorD1Ev=0x08f38228 memset=0x0804b7cc memcpy=0x08049910 */
#include "SotTrace.h"
#include "SotMostCommand.h"
#include "SotWayPointExtractor.h"

extern "C" void *memcpy(void *target, const void *source, unsigned int size);

extern const char s_nullPointer[] __asm__("s_09924c78");
extern const char s_failedCheck[] __asm__("s_09924d08");
extern const char s_saveFailed[] __asm__("s_09924d94");
extern const char s_getRequest[] __asm__("s_09924dc4");
extern const char s_getReply[] __asm__("s_09924de4");
extern const char s_getNothing[] __asm__("s_09924e00");

void SotMostCommand::getExtracted(const SotGetRequest *request, SotGetReply *reply)
{
    if (!request) {
        sotTrace(&sotError, s_nullPointer, 104);
        return;
    }
    if (!reply) {
        sotTrace(&sotError, s_nullPointer, 105);
        return;
    }
    int maxTime = request->m_maxTime;
    int minTime = request->m_minTime;
    int requested = request->m_count;
    int count = smaller(requested, SotGetReply::MaxRecords);
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 111);
        return;
    }
    SotWayPointList *points = m_tracer->extract();
    int index = points->count() - 1;
    if ((unsigned int)index > 999) {
        sotTrace(&sotError, s_failedCheck, 115);
        return;
    }
    SotWayPoint *point = points->at(index);
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 117);
        return;
    }
    while (point->time() > maxTime) {
        if (index < 0) {
            sotTrace(&sotError, s_failedCheck, 121);
            return;
        }
        index--;
        point = points->at(index);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 123);
            return;
        }
    }
    reply->m_count = 0;
    while (index >= 0 && reply->m_count < count) {
        point = points->at(index--);
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 130);
            return;
        }
        if (point->time() < minTime)
            break;
        addRecord(reply, point);
    }
    if (index > 0)
        reply->m_isComplete = 1;
    else
        reply->m_isComplete = 0;
}

static inline int succeeded(int result)
{
    return result;
}

int SotMostCommand::save(const SotSaveRequest *request, SotFileWriter *writer)
{
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 265);
        return 0;
    }
    SotWayPointList *points = m_tracer->points();
    SotWayPointList *extract = m_tracer->extract();
    extract->clear();
    if (!m_tracer->mode().isEquidistant()) {
        m_tracer->removedSpan().clear();
        m_isChanged = m_tracer->reorganize(1);
        m_removedCount = 0;
    }
    SotWayPointExtractor extractor(m_tracer, points, extract);
    if (!request) {
        sotTrace(&sotError, s_nullPointer, 282);
        return 0;
    }
    if (!writer) {
        sotTrace(&sotError, s_nullPointer, 283);
        return 0;
    }
    memcpy(writer, &request->m_address, sizeof(SotFileWriter));
    int isOpen = writer->open(request->m_name);
    if (isOpen) {
        extractor.setTolerance(100);
        extractor.setMinLength(100);
        extractor.setGeometric(1);
        extractor.setMerging(1);
        select(request->m_minTime, request->m_maxTime, &request->m_selection);
        if (m_tracer->mode().isEquidistant()) {
            extractor.extractAll();
        } else {
            if (m_selectedCount > 31)
                extractor.extractGeometric();
            else
                extractor.extractRange(0, -1);
            extractor.mergePinned();
        }
        int count = extract->count();
        if (count) {
            SotGetReply reply;
            reply.m_count = 0;
            int limit;
            if (request->m_count)
                limit = request->m_count;
            else
                limit = -1;
            SotWayPoint *point = extract->last();
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 332);
                return 0;
            }
            if (!point->isExtracted())
                point->setExtracted();
            for (int i = 0; i < count && succeeded(isOpen) && limit;) {
                point = extract->at(i++);
                if (!point) {
                    sotTrace(&sotError, s_nullPointer, 340);
                    return 0;
                }
                if (reply.m_count > 31) {
                    isOpen = writer->write(&reply);
                    reply.m_count = 0;
                }
                appendRecord(&reply, point);
                limit--;
            }
            if (reply.m_count > 0)
                isOpen = writer->write(&reply);
        }
        unselect();
        m_tracer->updateRange();
        if (isOpen) {
            writer->close();
            return 1;
        }
        writer->abort();
    }
    sotTrace(&sotError, s_saveFailed);
    memset(writer, 0, sizeof(SotFileWriter));
    return 0;
}

void SotMostCommand::getSelected(const SotGetRequest *request, SotGetReply *reply)
{
    if (!request) {
        sotTrace(&sotError, s_nullPointer, 148);
        return;
    }
    if (!reply) {
        sotTrace(&sotError, s_nullPointer, 149);
        return;
    }
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 150);
        return;
    }
    SotWayPointList *points = m_tracer->points();
    SotWayPointList *extract = m_tracer->extract();
    SotWayPointExtractor extractor(m_tracer, points, extract);
    extractor.setTolerance(100);
    extractor.setMinLength(100);
    switch (request->m_order) {
    case 0:
        extractor.setGeometric(0);
        extractor.setMerging(0);
        break;
    case 1:
        extractor.setGeometric(1);
        extractor.setMerging(0);
        break;
    case 2:
        extractor.setGeometric(1);
        extractor.setMerging(1);
        break;
    }
    select(request->m_minTime, request->m_maxTime, &request->m_selection);
    int requested = request->m_count;
    int limit = smaller(requested, SotGetReply::MaxRecords);
    if (m_tracer->mode().isEquidistant()) {
        extractor.extractAll();
    } else {
        if (m_selectedCount > 31)
            extractor.extractGeometric();
        else
            extractor.extractRange(0, -1);
        extractor.mergePinned();
    }
    SotWayPoint *point;
    int count = extract->count();
    if (count) {
        point = extract->last();
        if (!point) {
            sotTrace(&sotError, s_nullPointer, 213);
            return;
        }
        if (!point->isExtracted())
            point->setExtracted();
        if (count > request->m_count)
            reply->m_isComplete = 1;
        else
            reply->m_isComplete = 0;
        count--;
        reply->m_count = 0;
        while (count >= 0 && reply->m_count < limit) {
            point = extract->at(count--);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 229);
                return;
            }
            addRecord(reply, point);
        }
    } else {
        if (points->count() > request->m_count)
            reply->m_isComplete = 1;
        else
            reply->m_isComplete = 0;
        reply->m_count = 0;
        count = points->count() - 1;
        while (count >= 0 && reply->m_count < limit) {
            point = points->at(count--);
            if (!point) {
                sotTrace(&sotError, s_nullPointer, 247);
                return;
            }
            addRecord(reply, point);
        }
    }
    unselect();
}

int SotMostCommand::isExtracted(int time, SotWayPointList *points)
{
    if (points->isEmpty())
        return 0;
    if (time == -1)
        return 0;
    SotWayPoint *point = points->last();
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 389);
        return 0;
    }
    if (time > point->time())
        return 0;
    point = points->first();
    if (!point) {
        sotTrace(&sotError, s_nullPointer, 394);
        return 0;
    }
    return time >= point->time();
}

int SotMostCommand::get(const SotGetRequest *request, SotGetReply *reply)
{
    if (!request) {
        sotTrace(&sotError, s_nullPointer, 52);
        return 0;
    }
    if (!reply) {
        sotTrace(&sotError, s_nullPointer, 53);
        return 0;
    }
    if (!m_tracer) {
        sotTrace(&sotError, s_nullPointer, 54);
        return 0;
    }
    SotWayPointList *extract = m_tracer->extract();
    memset(reply, 0, sizeof(SotGetReply));
    sotTrace(&sotDebug, s_getRequest, request->m_count, request->m_minTime, request->m_maxTime);
    if (isExtracted(request->m_maxTime, extract)) {
        getExtracted(request, reply);
    } else {
        extract->clear();
        if (!m_tracer->mode().isEquidistant()) {
            m_tracer->removedSpan().clear();
            m_isChanged = m_tracer->reorganize(1);
            m_removedCount = 0;
        }
        getSelected(request, reply);
        m_tracer->updateRange();
    }
    if (reply->m_count)
        sotTrace(&sotDebug, s_getReply, reply->m_count, reply->m_records[0].m_time, reply->m_records[reply->m_count - 1].m_time);
    else
        sotTrace(&sotDebug, s_getNothing);
    return 1;
}
