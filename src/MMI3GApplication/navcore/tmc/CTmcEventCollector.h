#ifndef CTMCEVENTCOLLECTOR_H
#define CTMCEVENTCOLLECTOR_H

#include "tmcJobs.h"

#include "tmcMessageStorage.h"

enum TmcEventKind { TMC_EVENT_NEW = 1, TMC_EVENT_UPDATE = 2, TMC_EVENT_DELETE = 4 };

typedef struct TmcEvent {
    unsigned m_first;
    unsigned m_second;
    int m_kind;
} TmcEvent;

class CTmcEventCollector {
public:
    int find(unsigned storageId, unsigned *index) const __asm__("FUN_0825e7a0");
    bool send() __asm__("FUN_0825e7dc");
    int hasSpace() const __asm__("FUN_0825e9c4");
    bool addNew(unsigned storageId) __asm__("FUN_0825e9ec");
    bool addDeleted(unsigned storageId) __asm__("FUN_0825eabc");
    bool addUpdated(unsigned oldStorageId, unsigned newStorageId) __asm__("FUN_0825eb88");

private:
    enum { CAPACITY = 16 };

    TmcJobQueue *m_queue;
    TmcMessageStorage *m_storage;
    unsigned m_count;
    unsigned m_openNew;
    unsigned m_openDeleted;
    int m_sent;
    int m_added;
    int m_deleted;
    TmcJob m_job;
    unsigned m_jobCount;
    TmcEvent m_events[CAPACITY];
    int m_reserved[20];
    int m_replaced[CAPACITY];
};

#endif
