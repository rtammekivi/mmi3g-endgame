/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memset=0x0804b7cc memcpy=0x08049910 */
#pragma interface

#include "tmcSourceList.h"
#include "tmcSourceDriver.h"

extern "C" void *memset(void *target, int value, unsigned size);

typedef struct TmcPosition {
    int m_x;
    int m_y;
    int m_area;
} TmcPosition;

typedef struct TmcPair {
    unsigned char m_country;
    unsigned char m_table;
} TmcPair;

typedef struct TmcPairList {
    int m_count;
    TmcPair m_pairs[32];
} TmcPairList;

typedef struct TmcDriverRequest {
    int m_index;
    TmcService m_source;
    TmcService m_target;
    short m_service;
    int m_kind;
} TmcDriverRequest;

typedef struct TmcReceiverSettings {
    int m_data[47];
    TmcReceiver m_receiver;
} TmcReceiverSettings;

class TmcDriver {
public:
    virtual void reserved0();
    virtual unsigned services();
    virtual void reserved8();
    virtual void reserved12();
    virtual int select(int command, void *parameter);
};

enum { DRIVER_PREPARE, DRIVER_IS_PREPARED, DRIVER_INITIALISE, DRIVER_SELECT, DRIVER_FINISH };
enum { TMC_SELECTION_TIMEOUT = 1500, TMC_VICINITY = 80000, TMC_UNIQUE = 128, KIND_COUNT = 6 };

extern unsigned s_sources __asm__("d_09c906cc");
extern int s_interval __asm__("d_09c906d0");
extern int s_prepareTime __asm__("d_09c906d4");
extern int s_selectionTime __asm__("d_09c906d8");
extern int s_selectedChange __asm__("d_09c906dc");
extern int s_change __asm__("d_09c906e0");
extern TmcPosition s_positionAhead __asm__("d_09c906e4");
extern short radioService __asm__("d_09c906f0");
extern short activeService __asm__("d_09c906f2");
extern TmcReceiver *activeReceiver __asm__("d_09874968");
extern const TmcReceiverSettings receiverSettings __asm__("d_0987496c");
extern const TmcPosition tmcNoPosition __asm__("d_0943586c");
extern const char s_now[] __asm__("s_0942ef10");
extern const char s_prepare[] __asm__("s_0942ef34");
extern const char s_selected[] __asm__("s_0942ef44");
extern const char s_timeout[] __asm__("s_0942ef6c");
extern const char s_syncRequired[] __asm__("s_0942efa4");
extern const char s_initPhase[] __asm__("s_0942efb8");
extern const char s_kindUnknown[] __asm__("s_0942efc8");
extern const char s_kind0[] __asm__("s_0942efd8");
extern const char s_kind1[] __asm__("s_0942eff0");
extern const char s_kind2[] __asm__("s_0942f008");
extern const char s_kind3[] __asm__("s_0942f028");
extern const char s_kind4[] __asm__("s_0942f048");
extern const char s_kind5[] __asm__("s_0942f05c");
extern const char s_kind6[] __asm__("s_0942f070");
extern const char s_use[] __asm__("s_0942f080");
extern const char s_finalPhase[] __asm__("s_0942f0cc");
extern const char s_next[] __asm__("s_0942f0e0");
extern const char s_done[] __asm__("s_0942f100");

unsigned driverCount(void) __asm__("FUN_082609bc");
TmcDriver *driverAt(unsigned index) __asm__("FUN_082609d4");
int isDriverUsable(unsigned index) __asm__("FUN_08260b64");
unsigned driverServices(unsigned index) __asm__("FUN_08260b1c");
int selectDriver(unsigned index, int command, void *parameter) __asm__("FUN_08260bb0");
void clearDriverLoads(void) __asm__("FUN_08260c2c");
void setExclusive(int exclusive) __asm__("FUN_08260cd4");
unsigned usedSources(void) __asm__("FUN_0825f964");
unsigned dataSelection(void) __asm__("FUN_0825f94c");
int currentService(void) __asm__("FUN_0826812c");
int positionAhead(int distance, short *service, TmcPosition *position) __asm__("FUN_08263bd0");
int tableVersion(void) __asm__("FUN_08261868");
TmcPosition currentPosition(void) __asm__("FUN_08268088");
int vicinity(void) __asm__("FUN_08267cb0");
void clearPairs(TmcPairList *list) __asm__("FUN_0826783c");
int findPairs(TmcPairList *list, const TmcPosition *position, int station, int distance) __asm__("FUN_08267b78");
int findServicePairs(TmcPairList *list, int service) __asm__("FUN_08267bc0");
int firstPair(TmcPairList *list, int *index, TmcPair *pair) __asm__("FUN_08267c98");
int nextPair(TmcPairList *list, int *index, TmcPair *pair) __asm__("FUN_08267c4c");
int firstSource(TmcSourceCursor *cursor) __asm__("FUN_08256c58");
int nextSource(TmcSourceCursor *cursor) __asm__("FUN_08256c20");
int radioStation(int service) __asm__("FUN_0827e02c");
int tableOfStation(int station, int *country, int *table) __asm__("FUN_08256018");

void tmcSelectSources(void) __asm__("FUN_0825f9a0");

static __inline__ int isChanged(void)
{
    return s_change != s_selectedChange;
}

static __inline__ int isNoPosition(const TmcPosition *position)
{
    return position->m_x == 0 && position->m_y == 0;
}

static __inline__ int isSet(const int value)
{
    return value;
}

static __inline__ int isEqual(const int first, const int second)
{
    return first == second;
}

static __inline__ int isUndefined(const TmcPosition *position, int station)
{
    if (position->m_x == 0) {
        if (isEqual(position->m_y, 0) & isEqual(station, 0))
            return 1;
    }
    return 0;
}

static __inline__ TmcPosition positionOfKind(unsigned kind)
{
    switch (kind) {
    case 0:
    case 1:
    case 4:
        return currentPosition();
    case 2:
    case 3: {
        if (receiverSettings.m_receiver.m_state)
            return s_positionAhead;
        break;
    }
    }
    return tmcNoPosition;
}

static __inline__ const char *nameOfKind(unsigned kind)
{
    switch (kind) {
    case 0:
        return s_kind0;
    case 1:
        return s_kind1;
    case 2:
        return s_kind2;
    case 3:
        return s_kind3;
    case 4:
        return s_kind4;
    case 5:
        return s_kind5;
    case 6:
        return s_kind6;
    }
    return s_kindUnknown;
}

static __inline__ int isEntryOfKind(const TmcSourceEntry *entry, unsigned kind)
{
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3: {
        TmcService source = *(const TmcService *)&entry->m_sourceCountry;
        TmcService target = *(const TmcService *)&entry->m_country;
        if (source.m_country == 255 && (isEqual(source.m_table, TMC_ANY) || isEqual(source.m_table, 0))
            && target.m_country == 255 && target.m_table == 255)
            return 1;
        int country = -1;
        int table = -1;
        int service = serviceOfKind(kind);
        if (tableOfStation(radioStation(service), &country, &table)) {
            if (source.m_country != country)
                return 0;
            if (target.m_table == 0)
                return 0;
            if (source.m_table == 255)
                return 1;
            if (source.m_table == 0 && target.m_table == 255)
                return 1;
            if (source.m_table == 0 && target.m_table == table)
                return 1;
            if (target.m_table == 255 && source.m_table == table)
                return 1;
            if (target.m_table != table)
                return 0;
            return 1;
        } else if (service == -1) {
            return 1;
        }
        break;
    }
    case 4:
    case 5:
        return 1;
    }
    return 0;
}

static __inline__ int isPositive(const int value)
{
    return value > 0;
}

static __inline__ int selectEntry(TmcDriver *driver, const TmcSourceEntry *entry, int index, const TmcPair *pair, unsigned kind)
{
    TmcDriverRequest request;
    memset(&request, 0, sizeof(request));
    if (!(isEqual(entry->m_country, TMC_ANY) || isEqual(entry->m_country, pair->m_country))
        || !(isEqual(entry->m_sourceCountry, TMC_ANY) || isEqual(entry->m_sourceCountry, pair->m_country)))
        return -2;
    if (entry->m_table != pair->m_table) {
        if (entry->m_table != 255)
            return -3;
        if (!(isEqual(entry->m_sourceTable, TMC_ANY) || isEqual(entry->m_sourceTable, 0)
              || isEqual(entry->m_sourceTable, pair->m_table)))
            return -4;
    }
    request.m_index = index;
    request.m_source = *(const TmcService *)&entry->m_sourceCountry;
    request.m_target = *(const TmcService *)&entry->m_country;
    request.m_kind = kind;
    request.m_service = serviceOfKind(kind);
    if (activeReceiver->m_state == 1 && entry->m_sourceCountry == 255)
        request.m_source.m_country = pair->m_country;
    if (entry->m_sourceTable == 255)
        request.m_source.m_table = pair->m_table;
    return driver->select(DRIVER_SELECT, &request);
}

static __inline__ int selectKind(unsigned kind, int hasTable)
{
    TmcPosition position = positionOfKind(kind);
    int station = stationOfKind(kind);
    int distance = 0;
    TmcPairList list;
    if (kind == 4) {
        distance = vicinity();
        if (distance < TMC_VICINITY)
            distance = TMC_VICINITY;
    }
    int exclusive = priorityOfKind(kind) > 1;
    tmcTrace(&tmcTraceInfo, s_use, nameOfKind(kind), position.m_x, position.m_y, distance, station);
    if (isUndefined(&position, station))
        return 0;
    setExclusive(exclusive);
    clearPairs(&list);
    int found = findPairs(&list, &position, station, distance);
    if (!found) {
        if (hasTable && !isNoPosition(&position)) {
            int other = station;
            int service = serviceOfKind(kind);
            int isLocal = service != -1 && distance > 0;
            if (isLocal) {
                found = findServicePairs(&list, service);
            } else {
                if (!station)
                    other = stationOfKind(0);
                found = findPairs(&list, &tmcNoPosition, other, 0);
            }
        }
        if (!found)
            return 0;
    }
    int selected = 0;
    int done = 0;
    int stop = 0;
    TmcSourceCursor cursor;
    if (firstSource(&cursor) > 0) {
        do {
            if (!(cursor.m_entry.m_selection & dataSelection()))
                continue;
            if (!isEntryOfKind(&cursor.m_entry, kind))
                continue;
            if (!cursor.m_entry.m_sourceCountry)
                continue;
            for (unsigned i = 0; !done && i < driverCount(); i++) {
                TmcDriver *driver = driverAt(i);
                if (driver && isDriverUsable(i) && driver->services() & cursor.m_entry.m_source) {
                    int index;
                    TmcPair pair;
                    for (int valid = firstPair(&list, &index, &pair); valid; valid = nextPair(&list, &index, &pair)) {
                        int status = selectEntry(driver, &cursor.m_entry, cursor.m_index, &pair, kind);
                        if (isPositive(status)) {
                            selected = 1;
                            if (cursor.m_entry.m_unique == TMC_UNIQUE) {
                                done = 1;
                                break;
                            }
                            if (exclusive) {
                                done = 1;
                                stop = 1;
                                break;
                            }
                        }
                    }
                }
            }
        } while (nextSource(&cursor) > 0 && !isSet(done) && !isSet(stop));
    }
    return selected;
}

void tmcSelectSources(void)
{
    unsigned i;
    unsigned sources;
    if (!tmcSourceListValid())
        return;
    int now = tmcTime();
    if (!now)
        now = 1;
    if (now < s_selectionTime + TMC_SELECTION_TIMEOUT)
        return;
    tmcTrace(&tmcTraceDebug, s_now, now, s_selectionTime);
    int prepared = 0;
    if (!s_prepareTime) {
        if (!(s_selectionTime && now - s_selectionTime >= s_interval) && !isChanged())
            return;
        tmcTrace(&tmcTraceInfo, s_prepare);
        sources = 0;
        s_sources = usedSources();
        for (i = 0; i < driverCount(); i++) {
            if (isDriverUsable(i)) {
                unsigned services = driverServices(i);
                if (services & s_sources) {
                    selectDriver(i, DRIVER_PREPARE, 0);
                    sources |= services;
                    s_prepareTime = now;
                    prepared = 1;
                }
            }
        }
        if (sources != s_sources)
            tmcTrace(&tmcTraceInfo, s_selected, s_sources, sources);
    }
    if (s_prepareTime) {
        int waiting = 0;
        sources = 0;
        for (i = 0; i < driverCount(); i++) {
            if (isDriverUsable(i)) {
                unsigned services = driverServices(i);
                if (services & s_sources) {
                    if (!selectDriver(i, DRIVER_IS_PREPARED, 0)) {
                        sources |= services;
                        waiting = 1;
                    }
                }
            }
        }
        if (waiting) {
            if (s_prepareTime && now - s_prepareTime > TMC_SELECTION_TIMEOUT) {
                s_sources &= ~sources;
                tmcTrace(&tmcTraceRoute, s_timeout, sources, s_sources);
                s_prepareTime = 0;
            } else {
                if (prepared)
                    tmcTrace(&tmcTraceInfo, s_syncRequired);
                return;
            }
        }
        s_prepareTime = 0;
    }
    clearDriverLoads();
    tmcTrace(&tmcTraceInfo, s_initPhase);
    for (i = 0; i < driverCount(); i++) {
        if (isDriverUsable(i)) {
            if (driverServices(i) & s_sources)
                selectDriver(i, DRIVER_INITIALISE, 0);
        }
    }
    activeService = currentService();
    if (!receiverSettings.m_receiver.m_state
        || positionAhead(receiverSettings.m_receiver.m_state, &radioService, &s_positionAhead) < 0) {
        radioService = -1;
        s_positionAhead = tmcNoPosition;
    }
    int hasTable = tableVersion() > 0;
    unsigned kind = 0;
    do {
        int selected = selectKind(kind, hasTable);
        kind = receiverMode(kind);
        if (selected && priorityOfKind(kind) == 1)
            kind = receiverMode(kind);
    } while (kind != KIND_COUNT);
    s_selectedChange = s_change;
    tmcTrace(&tmcTraceInfo, s_finalPhase);
    s_interval = 0x7fffffff;
    for (i = 0; i < driverCount(); i++) {
        if (isDriverUsable(i)) {
            int interval = selectDriver(i, DRIVER_FINISH, 0);
            if (interval > 0 && interval < s_interval) {
                s_interval = interval;
                tmcTrace(&tmcTraceDebug, s_next, i, interval);
            }
        }
    }
    s_selectionTime = now;
    tmcTrace(&tmcTraceInfo, s_done);
}
