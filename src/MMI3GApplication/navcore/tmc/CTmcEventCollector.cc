/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc */
#include "CTmcEventCollector.h"
#include "tmcMessageStorage.h"

extern const char s_send[] __asm__("s_0942e1e0");
extern const char s_newScheduled[] __asm__("s_0942e1fc");
extern const char s_deleteScheduled[] __asm__("s_0942e244");
extern const char s_updateOldScheduled[] __asm__("s_0942e288");
extern const char s_updateOldNew[] __asm__("s_0942e2d0");
extern const char s_updateOldDifferent[] __asm__("s_0942e314");
extern const char s_updateScheduled[] __asm__("s_0942e34c");

const char *eventKindName(int kind) __asm__("FUN_08268724");

int CTmcEventCollector::find(unsigned storageId, unsigned *index) const
{
    for (unsigned i = 0; i < m_count; i++) {
        if (m_events[i].m_first == storageId || m_events[i].m_second == storageId) {
            *index = i;
            return 1;
        }
    }
    return 0;
}

bool CTmcEventCollector::send()
{
    if (m_count) {
        unsigned i;
        m_jobCount = m_count;
        for (i = 0; i < m_jobCount; i++)
            setupInitialUseCounter(m_storage, &m_events[i]);
        if (sendJob(m_queue, &m_job, 196, 1)) {
            for (i = 0; i < m_jobCount; i++) {
                if (!m_replaced[i])
                    clearUseCounter(m_storage, &m_events[i]);
                else
                    setUsed(m_storage, m_events[i].m_first, m_replaced[i]);
            }
            m_count = m_jobCount;
            return false;
        }
        if (tmcTraceEnabled(&tmcTraceDebug)) {
            for (i = 0; i < m_jobCount; i++)
                tmcTrace(&tmcTraceDebug, s_send, eventKindName(m_events[i].m_kind), m_events[i].m_first, m_events[i].m_second);
        }
        for (i = 0; i < m_jobCount; i++) {
            moveMessageToCorrectList(m_storage, &m_events[i]);
            switch (m_events[i].m_kind) {
            case TMC_EVENT_NEW:
                if (m_events[i].m_first)
                    m_added++;
                if (m_events[i].m_second)
                    m_added++;
                break;
            case TMC_EVENT_UPDATE:
                if (m_events[i].m_first)
                    m_deleted++;
                if (m_events[i].m_second)
                    m_added++;
                break;
            case TMC_EVENT_DELETE:
                if (m_events[i].m_first)
                    m_deleted++;
                if (m_events[i].m_second)
                    m_deleted++;
                break;
            }
        }
        memset(m_replaced, 0, sizeof(m_replaced));
        m_count = 0;
        m_openNew = 0;
        m_openDeleted = 0;
        m_sent++;
    }
    return true;
}

bool CTmcEventCollector::addNew(unsigned storageId)
{
    unsigned index;
    if (find(storageId, &index)) {
        switch (m_events[index].m_kind) {
        case TMC_EVENT_NEW:
            return true;
        case TMC_EVENT_UPDATE:
        case TMC_EVENT_DELETE:
            tmcTrace(&tmcTraceWarning, s_newScheduled);
            return false;
        }
    }
    if (m_openNew) {
        m_events[m_openNew - 1].m_second = storageId;
        m_openNew = 0;
        return true;
    }
    if (!hasSpace())
        return false;
    m_replaced[m_count] = 0;
    m_events[m_count].m_kind = TMC_EVENT_NEW;
    m_events[m_count].m_first = storageId;
    m_events[m_count].m_second = 0;
    m_openNew = ++m_count;
    return true;
}

bool CTmcEventCollector::addDeleted(unsigned storageId)
{
    unsigned index;
    if (find(storageId, &index)) {
        switch (m_events[index].m_kind) {
        case TMC_EVENT_DELETE:
            return true;
        case TMC_EVENT_NEW:
        case TMC_EVENT_UPDATE:
            tmcTrace(&tmcTraceWarning, s_deleteScheduled);
            return false;
        }
    }
    if (m_openDeleted) {
        m_events[m_openDeleted - 1].m_second = storageId;
        m_openDeleted = 0;
        return true;
    }
    if (!hasSpace())
        return false;
    m_replaced[m_count] = 0;
    m_events[m_count].m_kind = TMC_EVENT_DELETE;
    m_events[m_count].m_first = storageId;
    m_events[m_count].m_second = 0;
    m_openDeleted = ++m_count;
    return true;
}

bool CTmcEventCollector::addUpdated(unsigned oldStorageId, unsigned newStorageId)
{
    if (newStorageId == oldStorageId)
        return true;
    unsigned index;
    if (find(oldStorageId, &index)) {
        switch (m_events[index].m_kind) {
        case TMC_EVENT_NEW:
        case TMC_EVENT_DELETE:
            tmcTrace(&tmcTraceWarning, s_updateOldScheduled);
            return false;
        case TMC_EVENT_UPDATE:
            if (m_events[index].m_first != oldStorageId) {
                tmcTrace(&tmcTraceWarning, s_updateOldNew);
                return false;
            }
            if (m_events[index].m_second != newStorageId) {
                tmcTrace(&tmcTraceWarning, s_updateOldDifferent);
                return false;
            }
            return true;
        }
    }
    if (find(newStorageId, &index)) {
        tmcTrace(&tmcTraceWarning, s_updateScheduled, newStorageId, oldStorageId);
        return false;
    }
    if (!hasSpace())
        return false;
    m_replaced[m_count] = oldStorageId;
    m_events[m_count].m_kind = TMC_EVENT_UPDATE;
    m_events[m_count].m_first = oldStorageId;
    m_events[m_count].m_second = newStorageId;
    m_count++;
    return true;
}
