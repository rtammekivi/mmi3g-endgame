/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc */
#include "CTmcEventCollector.h"
#include "tmcMessageStorage.h"

extern const char s_unknownSetup[] __asm__("s_0942dad0");
extern const char s_unknownClear[] __asm__("s_0942db0c");
extern const char s_unknownMove[] __asm__("s_0942db40");
extern const char s_noIsoCountryCode[] __asm__("s_0942db80");
extern const char s_eventCode[] __asm__("s_0942dcc0");
extern const char s_affectedDetailsError[] __asm__("s_0942dce0");
extern const char s_affectedDataFailed[] __asm__("s_0942dd20");

int isoCountryCode(unsigned countryCode, unsigned tableNumber, int extended) __asm__("FUN_08256000");
void storeEventCodes(TmcMessageStorage *storage, TmcStoredMessage *message, const unsigned short *codes)
    __asm__("FUN_08d652a4");
void setBothDirections(TmcMessageStorage *storage, TmcStoredMessage *message, int set) __asm__("FUN_08d65a4c");
void setOppositeDirection(TmcMessageStorage *storage, TmcStoredMessage *message, int set) __asm__("FUN_08d65a76");
void setUrgent(TmcMessageStorage *storage, TmcStoredMessage *message, int set) __asm__("FUN_08d65aa0");
void setImportant(TmcMessageStorage *storage, TmcStoredMessage *message, int set) __asm__("FUN_08d65aca");
int storeAffectedLocations(TmcMessageStorage *storage, TmcStoredMessage *message, unsigned count, const short *locations,
                           const unsigned char *flags) __asm__("FUN_08d655f8");
int affectedLocations(const TmcMessage *message, int mode, short *locations, short *flags, int capacity, int *direction)
    __asm__("FUN_0824caf4");

void setupInitialUseCounter(TmcMessageStorage *storage, TmcEvent *event)
{
    switch (event->m_kind) {
    case TMC_EVENT_NEW:
        setUsed(storage, event->m_first, 1);
        setUsed(storage, event->m_second, 1);
        break;
    case TMC_EVENT_UPDATE:
        setUsed(storage, event->m_second, 1);
        break;
    case TMC_EVENT_DELETE:
        break;
    default:
        tmcTrace(&tmcTraceWarning, s_unknownSetup, event->m_kind);
        break;
    }
}

void clearUseCounter(TmcMessageStorage *storage, TmcEvent *event)
{
    switch (event->m_kind) {
    case TMC_EVENT_NEW:
        setUsed(storage, event->m_first, 0);
        setUsed(storage, event->m_second, 0);
        break;
    case TMC_EVENT_UPDATE:
        setUsed(storage, event->m_second, 0);
        break;
    case TMC_EVENT_DELETE:
        break;
    default:
        tmcTrace(&tmcTraceWarning, s_unknownClear, event->m_kind);
        break;
    }
}

void moveMessageToCorrectList(TmcMessageStorage *storage, TmcEvent *event)
{
    switch (event->m_kind) {
    case TMC_EVENT_NEW:
        moveMessage(storage, &storage->m_lists->m_new, &storage->m_lists->m_active, event->m_first, 0);
        moveMessage(storage, &storage->m_lists->m_new, &storage->m_lists->m_active, event->m_second, 0);
        break;
    case TMC_EVENT_UPDATE:
        moveMessage(storage, &storage->m_lists->m_active, &storage->m_lists->m_deleted, event->m_first, 0);
        moveMessage(storage, &storage->m_lists->m_new, &storage->m_lists->m_active, event->m_second, 0);
        break;
    case TMC_EVENT_DELETE:
        moveMessage(storage, &storage->m_lists->m_active, &storage->m_lists->m_deleted, event->m_first, 0);
        moveMessage(storage, &storage->m_lists->m_active, &storage->m_lists->m_deleted, event->m_second, 0);
        break;
    default:
        tmcTrace(&tmcTraceWarning, s_unknownMove, event->m_kind);
        break;
    }
}

void setIsoCountryCode(TmcMessageStorage *storage, TmcStoredMessage *message, unsigned countryCode, unsigned tableNumber)
{
    message->m_countryCode = countryCode;
    message->m_tableNumber = tableNumber;
    int iso = (unsigned short)isoCountryCode(countryCode, tableNumber, 0);
    message->m_isoCountryCode = iso;
    if (!iso)
        tmcTrace(&tmcTraceInfo, s_noIsoCountryCode, storageIdOf(storage, message), countryCode, tableNumber);
}

void setEventCodes(TmcMessageStorage *storage, const TmcMessage *source, TmcStoredMessage *message)
{
    unsigned short codes[8];
    memset(codes, 0, sizeof(codes));
    for (unsigned short i = 0; i < 8 && i < source->m_lastEvent + 1u; i++) {
        codes[i] = source->m_events[i].m_code;
        tmcTrace(&tmcTraceDebug, s_eventCode, storageIdOf(storage, message), codes[i]);
    }
    storeEventCodes(storage, message, codes);
}

void setDirectionFlags(TmcMessageStorage *storage, const TmcMessage *source, TmcStoredMessage *message)
{
    int opposite = source->m_direction == 2;
    int both = source->m_direction == 3;
    int urgent = source->m_xUrgent;
    int important = source->m_urgent;
    int diversion = source->m_diversion;
    setBothDirections(storage, message, both);
    setOppositeDirection(storage, message, opposite);
    setUrgent(storage, message, urgent);
    setImportant(storage, message, important);
    message->m_diversion = diversion;
}

void setAffectedLocationDetails(TmcMessageStorage *storage, const TmcMessage *, const TmcAffectedLocationTable *affected,
                                TmcStoredMessage *message)
{
    if (!affected->m_count) {
        tmcTrace(&tmcTraceInfo, s_affectedDetailsError, storageIdOf(storage, message));
        return;
    }
    unsigned char flags[64];
    for (unsigned i = 0; i < affected->m_count; i++)
        flags[i] = affected->m_flags[i];
    storeAffectedLocations(storage, message, affected->m_count, affected->m_locations, flags);
}

int getAffectedLocationData(TmcMessageStorage *, const TmcMessage *source, TmcAffectedLocationTable *affected,
                             int *wholeRoad, int *direction)
{
    affected->m_count = 0;
    int count = affectedLocations(source, 5, affected->m_locations, affected->m_flags, 64, direction);
    if (count < 0) {
        tmcTrace(&tmcTraceInfo, s_affectedDataFailed, source->m_countryCode, source->m_tableNumber, locationOf(source), count);
        return false;
    }
    if (count == 1 && affected->m_flags[0] == 0x100)
        *wholeRoad = count;
    affected->m_count = count;
    return count > 0;
}
