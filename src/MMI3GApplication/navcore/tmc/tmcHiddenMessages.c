/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "tmcDataManager.h"

extern const char s_noHidden[] __asm__("s_0942d23c");
extern const char s_unhide[] __asm__("s_0942d258");
extern const char s_copyHidden[] __asm__("s_0942d1dc");
extern const char s_noHiding[] __asm__("s_0942d26c");
extern const char s_deleteHidden[] __asm__("s_0942d2a0");
extern const char s_didNotHide[] __asm__("s_0942d2c4");
extern const char s_hides[] __asm__("s_0942d2f0");
extern const char s_hiddenBy[] __asm__("s_0942d320");
extern const char s_hidingFailed[] __asm__("s_0942d34c");

int compareKeys(const unsigned *priority, const TmcHiddenKey *key, const unsigned *otherPriority,
                const TmcHiddenKey *otherKey) __asm__("FUN_0826431c");
int tmcIsKeyLess(unsigned long long left, unsigned long long right) __asm__("FUN_082642f8");

typedef struct TmcKeyFields {
    unsigned m_place;
    unsigned m_events : 31;
    unsigned m_isRemote : 1;
} TmcKeyFields;

TmcHiddenKey *tmcKeyOf(TmcMessageStorage *const storage, TmcStoredMessage *const message)
{
    TmcMessageHeader *header; if (!storage->m_update.m_hasHidden) return 0; header = tmcHeaderOf(storage, message);
    if (header) { if (storage->m_update.m_hasHidden) return &header->m_key; } return 0;
}

int tmcPurgeCopied(TmcMessageStorage *const storage)
{
    int result = 0;
    TmcStoredMessage *previous = 0;
    TmcStoredMessage *message = tmcFirstMessage(storage, TMC_LIST_NEW);
    while (message) {
        TmcStoredMessage *const next = tmcMessageAt(storage, message->m_next);
        const TmcMessageHeader *const header = tmcHeaderOf(storage, message);
        if (header) {
            if (tmcHasFlag(header, TMC_HEADER_COPIED)) {
                message->m_used = 0;
                if (tmcMoveStored(storage, TMC_LIST_DELETED, TMC_LIST_NEW, message, previous)) {
                    message = next;
                    result = 1;
                    continue;
                }
            }
        }
        previous = message;
        message = next;
    }
    return result;
}

unsigned tmcFindMessage(TmcMessageStorage *const storage, const int list, const unsigned messageId)
{
    TmcStoredMessage *message = tmcFirstMessage(storage, list);
    while (message) {
        const TmcMessageHeader *const header = tmcHeaderOf(storage, message);
        if (header && (header->m_flags & TMC_HEADER_ID) == messageId)
            return tmcStorageIdOf(storage, message);
        message = tmcMessageAt(storage, message->m_next);
    }
    return 0;
}

unsigned tmcFindNextMessage(TmcMessageStorage *const storage, const unsigned storageId, const unsigned messageId)
{
    TmcStoredMessage *message = tmcMessageAt(storage, storageId);
    if (message) {
        message = tmcMessageAt(storage, message->m_next);
        while (message) {
            const TmcMessageHeader *const header = tmcHeaderOf(storage, message);
            if (header && (header->m_flags & TMC_HEADER_ID) == messageId)
                return tmcStorageIdOf(storage, message);
            message = tmcMessageAt(storage, message->m_next);
        }
    }
    return 0;
}

unsigned tmcNextMessageId(TmcMessageStorage *const storage)
{
    storage->m_update.m_nextId++;
    if (storage->m_update.m_nextId + 0x10000 < storage->m_update.m_nextId)
        storage->m_update.m_idsWrapped = 1;
    if (!storage->m_update.m_nextId)
        storage->m_update.m_nextId = 1;
    return storage->m_update.m_nextId;
}

unsigned tmcCopyHidden(TmcMessageStorage *const storage, const unsigned storageId)
{
    const unsigned copy = tmcCopyMessage(storage, storageId, 0);
    if (copy) {
        TmcMessageHeader *const target = tmcHeaderAt(storage, copy);
        TmcMessageHeader *const source = tmcHeaderAt(storage, storageId);
        if (source && target) {
            TmcHiddenKey *targetKey;
            TmcHiddenKey *sourceKey;
            *(unsigned *)target = *(unsigned *)source;
            targetKey = tmcKeyIn(storage, target);
            sourceKey = tmcKeyIn(storage, source);
            if (sourceKey && targetKey)
                *targetKey = *sourceKey;
        }
        if (!tmcAppendMessage(storage, TMC_LIST_HIDDEN, copy))
            return 0;
        tmcTrace(&tmcTraceInfo, s_copyHidden, storageId, copy);
    }
    return copy;
}

int tmcFindHiding(TmcMessageStorage *const storage, const int list, const unsigned messageId, const TmcHiddenKey *const key,
                  TmcStoredMessage **const found)
{
    TmcStoredMessage *message = tmcFirstMessage(storage, list);
    while (message) {
        TmcMessageHeader *const header = tmcHeaderOf(storage, message);
        if (header) {
            if ((header->m_flags & TMC_HEADER_ID) != messageId) {
                if (!tmcHasFlag(header, TMC_HEADER_COPIED)) {
                    const TmcHiddenKey *const other = tmcKeyIn(storage, header);
                    if (other) {
                        switch (compareKeys(&key->m_priority, key, &other->m_priority, other)) {
                        case 0:
                        case -2:
                            if (found)
                                *found = message;
                            return -1;
                        case 2:
                            if (found)
                                *found = message;
                            return 1;
                        }
                    }
                }
            }
        }
        message = tmcMessageAt(storage, message->m_next);
    }
    return 0;
}

int tmcUnhideMessage(TmcMessageStorage *const storage, const unsigned storageId)
{
    int onRoute = 0;
    TmcMessageHeader *header;
    const TmcHiddenKey *key;
    unsigned best;
    TmcStoredMessage *found;
    int count;
    TmcStoredMessage *message;
    tmcGetOnRoute(storage, storageId, &onRoute);
    header = tmcHeaderAt(storage, storageId);
    if (header && storage->m_update.m_hasHidden)
        key = &header->m_key;
    else
        key = 0;
    best = 0;
    found = 0;
    count = 0;
    if (header && key) {
        if (tmcHasFlag(header, TMC_HEADER_HIDING)) {
            message = tmcFirstMessage(storage, TMC_LIST_HIDDEN);
            if (!message)
                goto none;
            do {
                const TmcHiddenKey *const other = tmcKeyOf(storage, message);
                if (other && other->m_location == key->m_location) {
                    count++;
                    if (other->m_priority > best) {
                        best = other->m_priority;
                        found = message;
                    }
                }
                message = tmcMessageAt(storage, message->m_next);
            } while (message);
            if (!found) {
            none:
                tmcTrace(&tmcTraceInfo, s_noHidden);
                return -1;
            }
            {
                const unsigned id = tmcStorageIdOf(storage, found);
                TmcMessageHeader *hiding;
                tmcTrace(&tmcTraceInfo, s_unhide, id);
                if (onRoute)
                    header->m_flags |= TMC_HEADER_ON_ROUTE;
                tmcMoveMessage(storage, TMC_LIST_NEW, TMC_LIST_HIDDEN, id, 0);
                hiding = tmcHeaderAt(storage, id);
                if (hiding) {
                    if (count > 1)
                        hiding->m_flags |= TMC_HEADER_HIDING;
                }
            }
            return 1;
        }
    }
    return 0;
}

TmcStoredMessage *tmcFindKey(TmcMessageStorage *const storage, const TmcHiddenKey *const key)
{
    TmcStoredMessage *message = tmcFirstMessage(storage, TMC_LIST_ACTIVE);
    while (message) {
        const TmcHiddenKey *const other = tmcKeyOf(storage, message);
        if (other && other->m_location == key->m_location)
            return message;
        message = tmcMessageAt(storage, message->m_next);
    }
    message = tmcFirstMessage(storage, TMC_LIST_NEW);
    while (message) {
        const TmcHiddenKey *const other = tmcKeyOf(storage, message);
        if (other && other->m_location == key->m_location)
            return message;
        message = tmcMessageAt(storage, message->m_next);
    }
    return 0;
}

void tmcDeleteHidden(TmcMessageStorage *const storage, const unsigned messageId, const unsigned storageId)
{
    const TmcHiddenKey *key;
    tmcMoveMessage(storage, TMC_LIST_DELETED, TMC_LIST_HIDDEN, storageId, 0);
    key = tmcKeyAt(storage, storageId);
    if (key) {
        TmcStoredMessage *const hiding = tmcFindKey(storage, key);
        if (!hiding) {
            tmcTrace(&tmcTraceInfo, s_noHiding, messageId, storageId);
        } else {
            int count = 0;
            TmcStoredMessage *message = tmcFirstMessage(storage, TMC_LIST_HIDDEN);
            while (message) {
                const TmcHiddenKey *const other = tmcKeyOf(storage, message);
                if (other)
                    count += other->m_location == key->m_location;
                message = tmcMessageAt(storage, message->m_next);
            }
            if (!count) {
                TmcMessageHeader *const header = tmcHeaderOf(storage, hiding);
                if (header)
                    header->m_flags &= ~TMC_HEADER_HIDING;
            }
        }
    }
    tmcTrace(&tmcTraceInfo, s_deleteHidden, messageId, storageId);
}

int tmcReleaseMessage(TmcMessageStorage *const storage, const unsigned messageId, const int unhide)
{
    unsigned storageId;
    if (unhide) {
        storageId = tmcFindMessage(storage, TMC_LIST_HIDDEN, messageId);
        while (storageId) {
            tmcDeleteHidden(storage, messageId, storageId);
            storageId = tmcFindNextMessage(storage, storageId, messageId);
        }
    }
    storageId = tmcFindMessage(storage, TMC_LIST_ACTIVE, messageId);
    if (storageId) {
        if (tmcDeleteMessage(storage, storageId)) {
            storage->m_update.m_changed = 1;
            if (unhide && !tmcUnhideMessage(storage, storageId))
                tmcTrace(&tmcTraceDebug, s_didNotHide, storageId);
        }
    }
    storageId = tmcFindMessage(storage, TMC_LIST_NEW, messageId);
    while (storageId) {
        tmcDeleteMessage(storage, storageId);
        if (unhide)
            tmcUnhideMessage(storage, storageId);
        storageId = tmcFindNextMessage(storage, storageId, messageId);
    }
    return 0;
}

void tmcHideMessage(TmcMessageStorage *const storage, const int relation, const int list, const unsigned storageId,
                    TmcStoredMessage *const message, TmcStoredMessage *const other)
{
    if (!relation)
        return;
    if (relation > 0) {
        const unsigned copy = tmcCopyHidden(storage, tmcStorageIdOf(storage, other));
        if (copy) {
            TmcMessageHeader *const hidden = tmcHeaderOf(storage, other);
            TmcMessageHeader *const header = tmcHeaderOf(storage, message);
            if (hidden && header) {
                tmcReleaseMessage(storage, (hidden->m_flags & TMC_HEADER_ID), 0);
                hidden->m_flags &= ~TMC_HEADER_HIDING;
                header->m_flags |= TMC_HEADER_HIDING;
                tmcTrace(&tmcTraceInfo, s_hides, (header->m_flags & TMC_HEADER_ID), storageId, (hidden->m_flags & TMC_HEADER_ID), copy);
            }
        }
    } else {
        if (tmcCopyHidden(storage, storageId)) {
            TmcMessageHeader *const hidden = tmcHeaderOf(storage, message);
            TmcMessageHeader *const header = tmcHeaderOf(storage, other);
            if (hidden && header) {
                tmcReleaseMessage(storage, (hidden->m_flags & TMC_HEADER_ID), 0);
                header->m_flags |= TMC_HEADER_HIDING;
                tmcTrace(&tmcTraceInfo, s_hiddenBy, (hidden->m_flags & TMC_HEADER_ID), (header->m_flags & TMC_HEADER_ID));
            }
        } else {
            tmcTrace(&tmcTraceInfo, s_hidingFailed);
        }
    }
}

int compareKeys(const unsigned *priority, const TmcHiddenKey *key, const unsigned *otherPriority,
                const TmcHiddenKey *otherKey)
{
    int result;
    const unsigned long long location = key->m_location;
    const unsigned long long otherLocation = otherKey->m_location;
    if (tmcIsKeyLess(location, otherLocation))
        return -1;
    if (tmcIsKeyLess(otherLocation, location))
        return 1;
    result = 1;
    {
        const unsigned events = ((const TmcKeyFields *)key)->m_events;
        const unsigned otherEvents = ((const TmcKeyFields *)otherKey)->m_events;
        if (events != otherEvents) {
            const unsigned common = events & otherEvents;
            const int covers = otherEvents == common;
            int covered;
            if (covers && *priority > *otherPriority)
                result = 2;
            covered = events == common;
            if (covered && *priority < *otherPriority)
                result = -2;
            if (events < otherEvents) {
                if (!covers) {
                    if (!covered)
                        result = -1;
                }
            }
        } else {
            if (*priority < *otherPriority)
                return -2;
            return *priority > *otherPriority ? 2 : 0;
        }
    }
    return result;
}
