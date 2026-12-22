/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "tmcDataManager.h"

extern const char s_empty[] __asm__("s_0942d66c");
extern const char s_lists[] __asm__("s_0942d6d4");
extern const char s_noStorageId[] __asm__("s_0942d780");
extern const char s_send[] __asm__("s_0942d7a8");
extern const char s_sendNewMessages[] __asm__("s_0942d7e4");
extern const char s_noSharedMemory[] __asm__("s_0942d7f4");
extern const char s_notAnnounced[] __asm__("s_0942d82c");

typedef struct TmcListCounts {
    int m_total;
    int m_free;
    int m_deleted;
    int m_active;
    int m_new;
    int m_external;
    int m_hidden;
} TmcListCounts;

void tmcCountLists(TmcMessageStorage *storage, TmcListCounts *counts) __asm__("FUN_08d650b8");
unsigned tmcIdOf(TmcMessageStorage *storage, unsigned storageId) __asm__("FUN_080fafd8");
int tmcFirstSourceMessage(int source, TmcMessage *message) __asm__("FUN_082545d8");
int tmcNextSourceMessage(int source, int messageId, TmcMessage *message) __asm__("FUN_082545b8");
int tmcFirstActiveMessage(int source, TmcMessage *message) __asm__("FUN_0825454c");
int tmcNextActiveMessage(int source, int messageId, TmcMessage *message) __asm__("FUN_08254488");
int tmcIsValidMessage(const TmcMessage *message) __asm__("FUN_0824f11c");
int tmcStoreMessage(TmcMessageStorage *storage, unsigned messageId, const TmcMessage *message) __asm__("FUN_0825b4a4");
int tmcIsEnabled(void) __asm__("FUN_08256d2c");
int tmcFirstSource(void) __asm__("FUN_08250710");
int tmcNextSource(int source) __asm__("FUN_0825075c");
unsigned tmcSourceChanges(int source) __asm__("FUN_08250a80");
unsigned tmcSourceUpdates(int source) __asm__("FUN_08250ab0");
void tmcClearSourceChanges(int source, unsigned mask) __asm__("FUN_08250ae0");
void tmcClearSourceUpdates(int source, unsigned mask) __asm__("FUN_08250b2c");
void tmcClearAllChanges(unsigned mask) __asm__("FUN_08250b58");
int tmcSourceIndex(int source) __asm__("FUN_082506cc");
int tmcIsConnected(TmcMessageStorage *storage) __asm__("FUN_08259564");
int tmcRouteCount(void) __asm__("FUN_082622f0");
int tmcAddNewEvent(TmcEventQueue *events, unsigned storageId) __asm__("FUN_0825e9ec");
int tmcAddUpdateEvent(TmcEventQueue *events, unsigned oldStorageId, unsigned newStorageId) __asm__("FUN_0825eb88");
int tmcFlushEvents(TmcEventQueue *events) __asm__("FUN_0825e7dc");
int tmcSendUpdate(TmcMessageStorage *storage) __asm__("FUN_0825d2c0");
int tmcSelectedStates(TmcSourceSelection *selection) __asm__("FUN_0825dd2c");
int tmcUpdateTuner(void *tuner) __asm__("FUN_082686e8");

void tmcTraceLists(TmcMessageStorage *storage, const char *name) __asm__("FUN_0825b39c");
int tmcTrackChange(TmcMessageStorage *storage, unsigned messageId, const TmcMessage *source) __asm__("FUN_0825b530");
void tmcReadSourceMessages(TmcMessageStorage *storage, int source, int keep) __asm__("FUN_0825b6c4");
void tmcReadActiveMessages(TmcMessageStorage *storage, int source) __asm__("FUN_0825b744");
void tmcReadSources(TmcMessageStorage *storage) __asm__("FUN_0825b7b8");
void tmcSendNewMessages(TmcMessageStorage *storage, int force) __asm__("FUN_0825b8a4");
int tmcUpdateStore(TmcMessageStorage *storage, int reason) __asm__("FUN_0825bba4");

void tmcTraceLists(TmcMessageStorage *const storage, const char *const name)
{
    if (tmcTraceEnabled(&tmcTraceInfo)) {
        TmcListCounts counts;
        int missing;
        tmcCountLists(storage, &counts);
        missing = counts.m_total;
        missing -= counts.m_free;
        missing -= counts.m_deleted;
        missing -= counts.m_active;
        missing -= counts.m_new;
        missing -= counts.m_external;
        missing -= counts.m_hidden;
        tmcTrace(&tmcTraceInfo, s_lists, name ? name : s_empty, counts.m_total, counts.m_free, counts.m_deleted, counts.m_active,
                 counts.m_new, counts.m_external, counts.m_hidden, missing);
    }
}

int tmcTrackChange(TmcMessageStorage *const storage, const unsigned messageId, const TmcMessage *const source)
{
    unsigned storageId = tmcFindMessage(storage, TMC_LIST_NEW, messageId);
    unsigned original;
    unsigned id;
    if (storageId)
        tmcDeleteMessage(storage, storageId);
    original = tmcFindMessage(storage, TMC_LIST_ACTIVE, messageId);
    if (!original)
        original = tmcFindMessage(storage, TMC_LIST_HIDDEN, messageId);
    id = 0;
    if (original)
        id = tmcIdOf(storage, original);
    storageId = tmcCreateMessage(storage, messageId, source, id);
    if (!storageId) {
        tmcTrace(&tmcTraceWarning, s_noStorageId);
        tmcTraceLists(storage, 0);
        return -1;
    }
    tmcMarkCopied(storage, storageId, original);
    return 0;
}

void tmcReadSourceMessages(TmcMessageStorage *const storage, const int source, const int keep)
{
    TmcMessage message;
    int messageId = tmcFirstSourceMessage(source, &message);
    while (messageId > 0) {
        if (keep && tmcIsValidMessage(&message))
            tmcStoreMessage(storage, messageId, &message);
        else
            tmcReleaseMessage(storage, messageId, 1);
        messageId = tmcNextSourceMessage(source, messageId, &message);
    }
}

void tmcReadActiveMessages(TmcMessageStorage *const storage, const int source)
{
    TmcMessage message;
    int messageId = tmcFirstActiveMessage(source, &message);
    while (messageId > 0) {
        if (tmcIsValidMessage(&message))
            tmcStoreMessage(storage, messageId, &message);
        else
            tmcReleaseMessage(storage, messageId, 1);
        messageId = tmcNextActiveMessage(source, messageId, &message);
    }
}

void tmcReadSources(TmcMessageStorage *const storage)
{
    int source;
    if (!storage->m_changedSources)
        return;
    if (!tmcIsEnabled())
        return;
    source = tmcFirstSource();
    while (source > 0) {
        unsigned changes = tmcSourceChanges(source) & storage->m_changedSources;
        if (changes) {
            int keep = 0;
            if (tmcSourceIndex(source) >= 0)
                keep = 1;
            tmcReadSourceMessages(storage, source, keep);
            tmcClearSourceChanges(source, changes);
        } else {
            changes = tmcSourceUpdates(source) & storage->m_changedSources;
            if (changes) {
                if (tmcSourceIndex(source) >= 0) {
                    tmcReadActiveMessages(storage, source);
                    tmcClearSourceUpdates(source, changes);
                }
            }
        }
        source = tmcNextSource(source);
    }
    tmcClearAllChanges(storage->m_changedSources);
    storage->m_changedSources = 0;
}

static __inline__ int hasChanges(const TmcEventQueue *const events, const unsigned added)
{
    const int pending = events->m_pending != 0;
    return pending || added != events->m_added;
}

void tmcSendNewMessages(TmcMessageStorage *const storage, const int force)
{
    int changed = 0;
    const unsigned added = storage->m_events.m_added;
    if (!tmcIsConnected(storage)) {
        if (tmcPurgeCopied(storage))
            changed = 1;
    } else {
        tmcReadSources(storage);
        if (storage->m_update.m_changed) {
            TmcStoredMessage *message;
            storage->m_update.m_changed = 0;
            message = tmcFirstMessage(storage, TMC_LIST_ACTIVE);
            while (message) {
                TmcStoredMessage *const next = tmcMessageAt(storage, message->m_next);
                const TmcMessageHeader *const header = tmcHeaderOf(storage, message);
                if (header) {
                    if (tmcHasFlag(header, TMC_HEADER_COPIED)) {
                        unsigned messageId;
                        unsigned storageId;
                        if (!tmcAddEvent(&storage->m_events, tmcStorageIdOf(storage, message))) {
                            storage->m_update.m_changed = 1;
                            break;
                        }
                        messageId = header->m_flags & TMC_HEADER_ID;
                        storageId = tmcFindMessage(storage, TMC_LIST_NEW, messageId);
                        while (storageId) {
                            TmcMessageHeader *const copy = tmcHeaderAt(storage, storageId);
                            if (copy)
                                copy->m_flags |= TMC_HEADER_COPIED;
                            storageId = tmcFindNextMessage(storage, storageId, messageId);
                        }
                    }
                }
                message = next;
            }
        }
        if (storage->m_update.m_changed) {
            if (tmcPurgeCopied(storage))
                changed = 1;
        } else {
            TmcStoredMessage *previous = 0;
            TmcStoredMessage *message = tmcFirstMessage(storage, TMC_LIST_NEW);
            while (message) {
                TmcStoredMessage *const next = tmcMessageAt(storage, message->m_next);
                TmcMessageHeader *const header = tmcHeaderOf(storage, message);
                int used;
                if (header) {
                    if (tmcHasFlag(header, TMC_HEADER_COPIED)) {
                        message->m_used = 0;
                        if (tmcMoveStored(storage, TMC_LIST_DELETED, TMC_LIST_NEW, message, previous)) {
                            message = next;
                            changed = 1;
                            continue;
                        }
                        previous = message;
                        message = next;
                        continue;
                    }
                    if (tmcHasFlag(header, TMC_HEADER_ON_ROUTE)) {
                        if (tmcRouteCount() <= 1) {
                            previous = message;
                            message = next;
                            continue;
                        }
                        if (!tmcCalculateOnRoute(storage, message))
                            tmcClearOnRoute(storage, message, 0);
                        header->m_flags &= ~TMC_HEADER_ON_ROUTE;
                    }
                }
                used = message->m_used;
                if (!used) {
                    if (!tmcAddNewEvent(&storage->m_events, tmcStorageIdOf(storage, message)))
                        break;
                } else {
                    if (!tmcAddUpdateEvent(&storage->m_events, used, tmcStorageIdOf(storage, message)))
                        break;
                }
                previous = message;
                message = next;
            }
        }
        if (hasChanges(&storage->m_events, added))
            changed = 1;
        tmcFlushEvents(&storage->m_events);
    }
    {
        TmcUpdateState *const update = &storage->m_update;
        TmcEventQueue *const events = &storage->m_events;
        const int count = events->m_count;
        (void)&force;
        if (update->m_sentCount != count || force) {
            const unsigned time = tmcTime() | 1;
            if (!update->m_sendTime)
                update->m_sendTime = time;
            if (time - update->m_sendTime > 1500 || force) {
                update->m_sendTime = 0;
                update->m_sentCount = events->m_count;
                if (tmcSendUpdate(storage)) {
                    tmcTrace(&tmcTraceInfo, s_send, events->m_added, events->m_deleted, events->m_count);
                    changed = 1;
                }
            }
        }
    }
    if (changed)
        tmcTraceLists(storage, s_sendNewMessages);
}

int tmcUpdateStore(TmcMessageStorage *const storage, int reason)
{
    int force = 0;
    tmcUpdateLanguage(storage);
    tmcUpdateTuner(storage->m_reserved596);
    tmcUpdateRouteId(storage);
    tmcInitialiseServices(&storage->m_sources);
    if (reason == -1)
        force = 1;
    if (!storage->m_mode) {
        if (!tmcAllocateMemory(storage))
            tmcTrace(&tmcTraceWarning, s_noSharedMemory);
    }
    if (storage->m_mode == 1) {
        if (!tmcAnnounceMemory(storage))
            tmcTrace(&tmcTraceInfo, s_notAnnounced);
        else
            tmcReportMemoryState(storage, 2);
    }
    tmcUpdateLocationTables(storage);
    tmcUpdateDelays(storage);
    tmcSendNewMessages(storage, force);
    reason = tmcSelectedStates(&storage->m_sources);
    reason |= tmcHandleJobs(storage, reason);
    return reason;
}
