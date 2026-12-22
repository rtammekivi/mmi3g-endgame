/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "tmcDataManager.h"

extern const char s_created[] __asm__("s_0942d384");
extern const char s_removeNew[] __asm__("s_0942d3ec");
extern const char s_moveToDelete[] __asm__("s_0942d40c");
extern const char s_removeActive[] __asm__("s_0942d42c");
extern const char s_delete[] __asm__("s_0942d44c");
extern const char s_noRouteCopy[] __asm__("s_0942d460");
extern const char s_noStorageId[] __asm__("s_0942d494");
extern const char s_noClearCopy[] __asm__("s_0942d4b4");
extern const char s_needsDelay[] __asm__("s_0942d4e4");
extern const char s_ok[] __asm__("s_0942d50c");
extern const char s_failed[] __asm__("s_0942d510");
extern const char s_calculated[] __asm__("s_0942d518");

void setPriority(unsigned *priority, const TmcMessage *source, int direction) __asm__("FUN_0826426c");
void setKey(TmcHiddenKey *key, const TmcMessage *source) __asm__("FUN_08264164");

void tmcFillMessage(TmcMessageStorage *const storage, const unsigned storageId, const unsigned messageId,
                    const TmcMessage *const source, unsigned id)
{
    TmcAffectedLocationTable affected;
    int direction;
    int wholeRoad;
    TmcStoredMessage *found;
    TmcMessageHeader *header;
    TmcStoredMessage *const message = tmcMessageAt(storage, storageId);
    if (!message)
        return;
    if (!id)
        id = tmcNextMessageId(storage);
    tmcTrace(&tmcTraceDebug, s_created, storageId, messageId, id);
    message->m_id = id;
    setIsoCountryCode(storage, message, source->m_countryCode, source->m_tableNumber);
    wholeRoad = 0;
    if (getAffectedLocationData(storage, source, &affected, &wholeRoad, &direction)) {
        setAffectedLocationDetails(storage, source, &affected, message);
        if (!wholeRoad)
            tmcSetPosition(storage, source, &affected, message);
    } else {
        direction = 0;
    }
    tmcSetWholeRoad(storage, message, wholeRoad);
    tmcSetSortKeys(storage, source, message, message->m_isoCountryCode);
    setEventCodes(storage, source, message);
    tmcSetEventFlags(storage, source, message);
    setDirectionFlags(storage, source, message);
    header = tmcHeaderOf(storage, message);
    if (header) {
        TmcHiddenKey *key;
        header->m_bits.m_messageId = messageId;
        header->m_bits.m_hiding = 0;
        key = tmcKeyIn(storage, header);
        if (key) {
            int relation;
            setPriority(&key->m_priority, source, direction);
            setKey(key, source);
            found = 0;
            relation = tmcFindHiding(storage, TMC_LIST_ACTIVE, messageId, key, &found);
            if (found)
                tmcHideMessage(storage, relation, TMC_LIST_ACTIVE, storageId, message, found);
            relation = tmcFindHiding(storage, TMC_LIST_NEW, messageId, key, &found);
            if (found)
                tmcHideMessage(storage, relation, TMC_LIST_NEW, storageId, message, found);
        }
    }
}

unsigned tmcCreateMessage(TmcMessageStorage *const storage, const unsigned messageId, const TmcMessage *const source,
                          const unsigned id)
{
    const unsigned storageId = tmcAllocateMessage(storage, 1);
    if (storageId)
        tmcFillMessage(storage, storageId, messageId, source, id);
    return storageId;
}

void tmcRemoveNewMessages(TmcMessageStorage *const storage)
{
    unsigned storageId;
    tmcTrace(&tmcTraceInfo, s_removeNew);
    while ((storageId = tmcFirstStorageId(storage, TMC_LIST_NEW))) {
        tmcTrace(&tmcTraceInfo, s_moveToDelete, storageId);
        tmcMoveMessage(storage, TMC_LIST_DELETED, TMC_LIST_NEW, storageId, 0);
    }
}

void tmcRemoveActiveMessages(TmcMessageStorage *const storage)
{
    int pending;
    TmcStoredMessage *message;
    tmcTrace(&tmcTraceInfo, s_removeActive);
    pending = 0;
    message = tmcFirstMessage(storage, TMC_LIST_ACTIVE);
    while (message) {
        const unsigned storageId = tmcStorageIdOf(storage, message);
        TmcStoredMessage *const next = tmcMessageAt(storage, message->m_next);
        if (tmcAddEvent(&storage->m_events, tmcStorageIdOf(storage, message)))
            tmcTrace(&tmcTraceInfo, s_delete, storageId);
        else
            pending = 1;
        message = next;
    }
    if (pending) {
        message = tmcFirstMessage(storage, TMC_LIST_ACTIVE);
        while (message) {
            TmcStoredMessage *const next = tmcMessageAt(storage, message->m_next);
            tmcAddEvent(&storage->m_events, tmcStorageIdOf(storage, message));
            message = next;
        }
    }
}

static __inline__ void setOnRouteFlag(TmcMessageHeader *const header, const int onRoute)
{
    int flag;
    if (onRoute)
        flag = 1;
    else
        flag = 0;
    header->m_bits.m_onRoute = flag;
}

int tmcChangeOnRoute(TmcMessageStorage *const storage, const unsigned messageId, const int set)
{
    const int onRoute = set != 0;
    unsigned storageId;
    if (!set)
        tmcReleaseRoute(tmcRouteCache(), messageId);
    storageId = tmcFindMessage(storage, TMC_LIST_NEW, messageId);
    if (storageId) {
        TmcMessageHeader *const header = tmcHeaderAt(storage, storageId);
        if (header) {
            if (tmcHasFlag(header, TMC_HEADER_COPIED))
                return 1;
            setOnRouteFlag(header, onRoute);
        }
        return tmcSetOnRoute(storage, storageId, onRoute);
    }
    storageId = tmcFindMessage(storage, TMC_LIST_HIDDEN, messageId);
    if (storageId) {
        TmcMessageHeader *const header = tmcHeaderAt(storage, storageId);
        if (header) {
            if (tmcHasFlag(header, TMC_HEADER_COPIED))
                return 1;
            setOnRouteFlag(header, onRoute);
        }
        return tmcSetOnRoute(storage, storageId, onRoute);
    }
    storageId = tmcFindMessage(storage, TMC_LIST_ACTIVE, messageId);
    if (storageId) {
        int current;
        TmcMessageHeader *header = tmcHeaderAt(storage, storageId);
        if (header) {
            if (tmcHasFlag(header, TMC_HEADER_COPIED))
                return 1;
            if (tmcHasFlag(header, TMC_HEADER_ROUTE_COPY))
                return 1;
        }
        if (tmcGetOnRoute(storage, storageId, &current)) {
            if (current != onRoute) {
                const unsigned copy = tmcCopyMessage(storage, storageId, 1);
                if (copy) {
                    tmcMarkCopied(storage, copy, storageId);
                    tmcSetOnRoute(storage, copy, onRoute);
                    header = tmcHeaderAt(storage, copy);
                    if (header)
                        setOnRouteFlag(header, onRoute);
                } else {
                    tmcTrace(&tmcTraceWarning, s_noRouteCopy, storageId, messageId);
                    return 0;
                }
            }
        }
        return 1;
    }
    tmcTrace(&tmcTraceError, s_noStorageId, messageId);
    return 0;
}

void tmcClearRouteFlags(TmcMessageStorage *const storage)
{
    TmcStoredMessage *message = tmcFirstMessage(storage, TMC_LIST_NEW);
    while (message) {
        tmcClearOnRoute(storage, message, 0);
        message = tmcMessageAt(storage, message->m_next);
    }
    message = tmcFirstMessage(storage, TMC_LIST_ACTIVE);
    while (message) {
        const TmcMessageHeader *const header = tmcHeaderOf(storage, message);
        if (header) {
            if (!tmcHasFlag(header, TMC_HEADER_COPIED | TMC_HEADER_ROUTE_COPY)) {
                if (tmcIsOnRoute(storage, message)) {
                    const unsigned storageId = tmcStorageIdOf(storage, message);
                    const unsigned copy = tmcCopyMessage(storage, storageId, 1);
                    if (copy) {
                        tmcMarkCopied(storage, copy, storageId);
                        tmcSetOnRoute(storage, copy, 0);
                    } else {
                        tmcTrace(&tmcTraceWarning, s_noClearCopy, storageId);
                    }
                }
            }
        }
        message = tmcMessageAt(storage, message->m_next);
    }
    tmcReleaseRoutes(tmcRouteCache());
}

void tmcUpdateDelays(TmcMessageStorage *const storage)
{
    int pending;
    int time;
    int delay;
    TmcStoredMessage *message;
    if (!storage->m_delayTime)
        return;
    time = tmcTime();
    if (time - storage->m_delayTime < 0)
        return;
    pending = 0;
    message = tmcFirstMessage(storage, TMC_LIST_ACTIVE);
    while (message) {
        TmcMessageHeader *const header = tmcHeaderOf(storage, message);
        if (header) {
            if (tmcHasFlag(header, TMC_HEADER_DELAY_PENDING)) {
                delay = 0;
                if (tmcRouteInformation(tmcContext(), header->m_flags & TMC_HEADER_ID, 0, 0, 0, 0, &delay, 0) >= 0 && delay) {
                    const unsigned storageId = tmcStorageIdOf(storage, message);
                    const unsigned copy = tmcCopyMessage(storage, storageId, 1);
                    if (copy) {
                        TmcMessageHeader *copyHeader;
                        tmcMarkCopied(storage, copy, storageId);
                        header->m_flags &= ~TMC_HEADER_DELAY_PENDING;
                        copyHeader = tmcHeaderAt(storage, copy);
                        if (copyHeader) {
                            copyHeader->m_flags &= ~TMC_HEADER_DELAY_PENDING;
                            copyHeader->m_flags |= TMC_HEADER_ON_ROUTE;
                        }
                    } else {
                        tmcTrace(&tmcTraceInfo, s_needsDelay, header->m_bits.m_messageId);
                        pending = 1;
                    }
                } else {
                    tmcTrace(&tmcTraceInfo, s_needsDelay, header->m_bits.m_messageId);
                    pending = 1;
                }
            }
        }
        message = tmcMessageAt(storage, message->m_next);
    }
    if (pending) {
        storage->m_delayTime = time + 3000;
        if (!storage->m_delayTime)
            storage->m_delayTime = 1;
    } else {
        storage->m_delayTime = 0;
    }
}

static __inline__ int anyOf(const int first, const int second, const int third)
{
    if (first)
        return 1;
    if (second)
        return 1;
    if (third)
        return 1;
    return 0;
}

int tmcCalculateOnRoute(TmcMessageStorage *const storage, TmcStoredMessage *const message)
{
    int valid;
    int start;
    int exit;
    int end;
    int result;
    int stored;
    int done;
    const TmcMessageHeader *const header = tmcHeaderOf(storage, message);
    if (!header)
        return 0;
    valid = 1;
    result = tmcRouteInformation(tmcContext(), header->m_flags & TMC_HEADER_ID, 0, &start, &end, &exit, 0, 0);
    if (result < 0) {
        const int noRoute = result == -10;
        const int noMessage = result == -15;
        const int notOnRoute = result == -11;
        start = 0;
        end = 0;
        exit = 0;
        if (anyOf(noRoute, noMessage, notOnRoute))
            valid = 0;
    } else {
        if (start < 0)
            start = 0;
        if (end < 0)
            end = 0;
        if (exit < 0)
            exit = 0;
        tmcAddRoute(tmcRouteCache(), header->m_flags & TMC_HEADER_ID);
    }
    stored = tmcSetRoutePosition(storage, message, start, end, exit);
    tmcTrace(&tmcTraceInfo, s_calculated, tmcStorageIdOf(storage, message), stored ? s_ok : s_failed,
             header->m_flags & TMC_HEADER_ID, result, start, end, exit);
    done = 0;
    if (stored) {
        if (valid)
            done = 1;
    }
    return done;
}

int tmcMoveStored(TmcMessageStorage *const storage, const int to, const int from, const TmcStoredMessage *const message,
                  const TmcStoredMessage *const previous)
{
    const unsigned storageId = tmcStorageIdOf(storage, message);
    return tmcMoveMessage(storage, to, from, storageId, previous ? tmcStorageIdOf(storage, previous) : 0);
}
