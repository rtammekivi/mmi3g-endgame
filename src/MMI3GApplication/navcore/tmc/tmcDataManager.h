#ifndef TMCDATAMANAGER_H
#define TMCDATAMANAGER_H

#include "tmcMessageStorage.h"
#include "tmcRouteCache.h"

enum {
    TMC_LIST_DELETED = 2,
    TMC_LIST_NEW = 3,
    TMC_LIST_ACTIVE = 4,
    TMC_LIST_HIDDEN = 5
};

typedef struct TmcConfiguration {
    int m_data[29];
    int m_memoryMode;
    int m_reserved120[22];
    unsigned m_memorySize;
    int m_reserved212[27];
    const char *m_memoryPath;
} TmcConfiguration;

extern TmcConfiguration tmcConfiguration __asm__("d_0987496c");

TmcStoredMessage *tmcFirstMessage(TmcMessageStorage *storage, int list) __asm__("FUN_08d65978");
unsigned tmcFirstStorageId(TmcMessageStorage *storage, int list) __asm__("FUN_08d65958");
TmcStoredMessage *tmcMessageAt(TmcMessageStorage *storage, unsigned storageId) __asm__("FUN_080dcebc");
TmcMessageHeader *tmcHeaderAt(TmcMessageStorage *storage, unsigned storageId) __asm__("FUN_08d659c8");
int tmcMoveMessage(TmcMessageStorage *storage, int to, int from, unsigned storageId, unsigned previous)
    __asm__("FUN_08d658e0");
unsigned tmcCopyMessage(TmcMessageStorage *storage, unsigned storageId, int list) __asm__("FUN_08d657bc");
int tmcAppendMessage(TmcMessageStorage *storage, int list, unsigned storageId) __asm__("FUN_08d65238");
unsigned tmcAllocateMessage(TmcMessageStorage *storage, int list) __asm__("FUN_08d65574");
int tmcSetOnRoute(TmcMessageStorage *storage, unsigned storageId, int onRoute) __asm__("FUN_08d65af4");
int tmcGetOnRoute(TmcMessageStorage *storage, unsigned storageId, int *onRoute) __asm__("FUN_080fb0ec");
int tmcIsOnRoute(TmcMessageStorage *storage, const TmcStoredMessage *message) __asm__("FUN_080fb06c");
void tmcClearOnRoute(TmcMessageStorage *storage, TmcStoredMessage *message, int onRoute) __asm__("FUN_08d65a22");
int tmcSetRoutePosition(TmcMessageStorage *storage, TmcStoredMessage *message, int start, int end, int exit)
    __asm__("FUN_08d65348");
void tmcSetWholeRoad(TmcMessageStorage *storage, TmcStoredMessage *message, int wholeRoad) __asm__("FUN_08d659f8");
unsigned tmcStorageIdOf(TmcMessageStorage *storage, const TmcStoredMessage *message) __asm__("FUN_080fb672");

void tmcReportMemoryState(TmcMessageStorage *storage, int state) __asm__("FUN_08259118");
TmcHiddenKey *tmcKeyAt(TmcMessageStorage *storage, unsigned storageId) __asm__("FUN_08259048");
TmcHiddenKey *tmcKeyOf(TmcMessageStorage *storage, TmcStoredMessage *message) __asm__("FUN_08259080");
void tmcMemoryCommand(TmcMessageStorage *storage, int command) __asm__("FUN_082591c0");
void tmcUseStaticMemory(TmcMessageStorage *storage, char *memory, unsigned used, unsigned size, unsigned *reserved)
    __asm__("FUN_08259250");
int tmcOpenMemory(TmcMessageStorage *storage, const char *path, unsigned size) __asm__("FUN_082592d0");
int tmcAllocateMemory(TmcMessageStorage *storage) __asm__("FUN_08259320");
int tmcAnnounceMemory(TmcMessageStorage *storage) __asm__("FUN_08259430");
int tmcPurgeCopied(TmcMessageStorage *storage) __asm__("FUN_08259580");
unsigned tmcFindMessage(TmcMessageStorage *storage, int list, unsigned messageId) __asm__("FUN_0825960c");
unsigned tmcFindNextMessage(TmcMessageStorage *storage, unsigned storageId, unsigned messageId) __asm__("FUN_08259674");
unsigned tmcNextMessageId(TmcMessageStorage *storage) __asm__("FUN_082596e4");
unsigned tmcCopyHidden(TmcMessageStorage *storage, unsigned storageId) __asm__("FUN_0825971c");
int tmcFindHiding(TmcMessageStorage *storage, int list, unsigned messageId, const TmcHiddenKey *key,
                  TmcStoredMessage **found) __asm__("FUN_082597e0");
void tmcMarkCopied(TmcMessageStorage *storage, unsigned copy, unsigned original) __asm__("FUN_082598f8");
int tmcDeleteMessage(TmcMessageStorage *storage, unsigned storageId) __asm__("FUN_08259954");
int tmcUnhideMessage(TmcMessageStorage *storage, unsigned storageId) __asm__("FUN_082599b4");
TmcStoredMessage *tmcFindKey(TmcMessageStorage *storage, const TmcHiddenKey *key) __asm__("FUN_08259b0c");
void tmcDeleteHidden(TmcMessageStorage *storage, unsigned messageId, unsigned storageId) __asm__("FUN_08259bac");
int tmcReleaseMessage(TmcMessageStorage *storage, unsigned messageId, int unhide) __asm__("FUN_08259ca8");
void tmcHideMessage(TmcMessageStorage *storage, int relation, int list, unsigned storageId, TmcStoredMessage *message,
                    TmcStoredMessage *other) __asm__("FUN_08259d94");
void tmcFillMessage(TmcMessageStorage *storage, unsigned storageId, unsigned messageId, const TmcMessage *source,
                    unsigned id) __asm__("FUN_08259ef8");
unsigned tmcCreateMessage(TmcMessageStorage *storage, unsigned messageId, const TmcMessage *source, unsigned id)
    __asm__("FUN_0825a114");
void tmcRemoveNewMessages(TmcMessageStorage *storage) __asm__("FUN_0825a1e0");
void tmcRemoveActiveMessages(TmcMessageStorage *storage) __asm__("FUN_0825a24c");
int tmcChangeOnRoute(TmcMessageStorage *storage, unsigned messageId, int onRoute) __asm__("FUN_0825a354");
void tmcClearRouteFlags(TmcMessageStorage *storage) __asm__("FUN_0825a514");
void tmcUpdateDelays(TmcMessageStorage *storage) __asm__("FUN_0825a610");
int tmcCalculateOnRoute(TmcMessageStorage *storage, TmcStoredMessage *message) __asm__("FUN_0825a788");
int tmcMoveStored(TmcMessageStorage *storage, int to, int from, const TmcStoredMessage *message,
                  const TmcStoredMessage *previous) __asm__("FUN_0825d268");

void tmcSetPosition(TmcMessageStorage *storage, const TmcMessage *source, const TmcAffectedLocationTable *affected,
                    TmcStoredMessage *message) __asm__("FUN_0825c730");
void tmcSetSortKeys(TmcMessageStorage *storage, const TmcMessage *source, TmcStoredMessage *message, unsigned countryCode)
    __asm__("FUN_0825cd1c");
void tmcSetEventFlags(TmcMessageStorage *storage, const TmcMessage *source, TmcStoredMessage *message)
    __asm__("FUN_0825d01c");
int tmcSetMemory(TmcMessageStorage *storage, char *memory, unsigned size) __asm__("FUN_0825d2d8");

int tmcClearLocationTables(TmcMessageStorage *storage) __asm__("FUN_0825a9f4");
int tmcSendLocationTables(TmcMessageStorage *storage) __asm__("FUN_0825aa7c");
void tmcUpdateLanguage(TmcMessageStorage *storage) __asm__("FUN_0825a8d0");
void tmcUpdateLocationTables(TmcMessageStorage *storage) __asm__("FUN_0825ad24");
void tmcUpdateRouteId(TmcMessageStorage *storage) __asm__("FUN_0825ad94");
int tmcHandleJobs(TmcMessageStorage *storage, int state) __asm__("FUN_0825b1a8");

TmcRouteCache *tmcRouteCache(void) __asm__("FUN_0825e4d8");
TmcTmcContext *tmcContext(void) __asm__("FUN_0824fc64");
int tmcRouteInformation(TmcTmcContext *context, int messageId, int *routeId, int *start, int *end, int *exit, int *delay,
                        int *velocity) __asm__("FUN_08262348");
int tmcAddEvent(void *collector, unsigned storageId) __asm__("FUN_0825eabc");

static __inline__ TmcMessageHeader *tmcHeaderOf(TmcMessageStorage *const storage, const TmcStoredMessage *const message)
{
    return storage->m_headerOffset ? (TmcMessageHeader *)((char *)message + storage->m_headerOffset) : 0;
}

static __inline__ int tmcHasFlag(const TmcMessageHeader *const header, const unsigned flag)
{
    return header->m_flags & flag;
}

static __inline__ TmcHiddenKey *tmcKeyIn(TmcMessageStorage *const storage, TmcMessageHeader *const header)
{
    return storage->m_update.m_hasHidden ? &header->m_key : 0;
}

#endif
