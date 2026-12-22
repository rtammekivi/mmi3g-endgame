#ifndef TMCMESSAGESTORAGE_H
#define TMCMESSAGESTORAGE_H

#include "tmcMessage.h"
#include "tmcSourceSelection.h"

typedef struct TmcEvent TmcEvent;

typedef struct TmcStorageList {
    int m_data[2];
} TmcStorageList;

typedef struct TmcStorageLists {
    int m_data[3];
    TmcStorageList m_active;
    TmcStorageList m_new;
    TmcStorageList m_deleted;
} TmcStorageLists;

typedef struct TmcStoredMessage {
    int m_used;
    int m_next;
    int m_reserved8;
    unsigned m_id;
    int m_reserved16[5];
    unsigned m_tableNumber : 6;
    unsigned m_reserved36 : 26;
    int m_reserved40[2];
    unsigned short m_isoCountryCode;
    short m_reserved50[7];
    unsigned m_reserved64 : 24;
    unsigned m_otherEvent : 1;
    unsigned m_trafficJam : 1;
    unsigned m_countryCode : 4;
    unsigned m_diversion : 1;
    unsigned m_reserved95 : 1;
} TmcStoredMessage;

typedef struct TmcHiddenKey {
    unsigned long long m_location;
    unsigned m_priority;
} TmcHiddenKey;

enum {
    TMC_HEADER_ID = 0xffffff,
    TMC_HEADER_COPIED = 0x1000000,
    TMC_HEADER_ON_ROUTE = 0x2000000,
    TMC_HEADER_ROUTE_COPY = 0x4000000,
    TMC_HEADER_HIDING = 0x8000000,
    TMC_HEADER_DELAY_PENDING = 0x10000000
};

typedef struct TmcMessageHeader {
    union {
        unsigned m_flags;
        struct {
            unsigned m_messageId : 24;
            unsigned m_copied : 1;
            unsigned m_onRoute : 1;
            unsigned m_routeCopy : 1;
            unsigned m_hiding : 1;
            unsigned m_delayPending : 1;
            unsigned m_reserved29 : 3;
        } m_bits;
    };
    TmcHiddenKey m_key;
} TmcMessageHeader;

typedef struct TmcEventQueue {
    int m_reserved0[2];
    int m_pending;
    int m_reserved12[2];
    unsigned m_added;
    unsigned m_deleted;
    int m_count;
    int m_reserved32[87];
} TmcEventQueue;

typedef struct TmcUpdateState {
    unsigned m_nextId;
    int m_idsWrapped;
    int m_changed;
    int m_hasHidden;
    unsigned m_sendTime;
    int m_sentCount;
} TmcUpdateState;

typedef struct TmcMessageStorage {
    int m_data;
    TmcStorageLists *m_lists;
    unsigned m_length;
    char *m_messages;
    int m_reserved16[4];
    int m_headerOffset;
    unsigned char m_listUsed[12];
    int m_singleLists;
    int m_shortEntries;
    int m_reserved56;
    int m_mode;
    char *m_memory;
    unsigned m_size;
    const char *m_path;
    unsigned m_offset;
    const char *m_memoryName;
    TmcJobQueue *m_queue;
    TmcSourceSelection m_sources;
    int m_tablesSent;
    int m_tablesVersion;
    unsigned short m_language;
    int m_routeId;
    TmcEventQueue m_events;
    TmcUpdateState m_update;
    int m_reserved596[3];
    unsigned m_changedSources;
    int m_delayTime;
} TmcMessageStorage;

void setupInitialUseCounter(TmcMessageStorage *storage, TmcEvent *event) __asm__("FUN_0825c494");
void clearUseCounter(TmcMessageStorage *storage, TmcEvent *event) __asm__("FUN_0825c528");
void moveMessageToCorrectList(TmcMessageStorage *storage, TmcEvent *event) __asm__("FUN_0825c5bc");
void setIsoCountryCode(TmcMessageStorage *storage, TmcStoredMessage *message, unsigned countryCode, unsigned tableNumber)
    __asm__("FUN_0825c69c");
void setEventCodes(TmcMessageStorage *storage, const TmcMessage *source, TmcStoredMessage *message) __asm__("FUN_0825cf70");
void setDirectionFlags(TmcMessageStorage *storage, const TmcMessage *source, TmcStoredMessage *message)
    __asm__("FUN_0825d0b8");
void setAffectedLocationDetails(TmcMessageStorage *storage, const TmcMessage *source,
                                const TmcAffectedLocationTable *affected, TmcStoredMessage *message) __asm__("FUN_0825d158");
int getAffectedLocationData(TmcMessageStorage *storage, const TmcMessage *source, TmcAffectedLocationTable *affected,
                             int *wholeRoad, int *direction) __asm__("FUN_0825d1c4");

int setUsed(TmcMessageStorage *storage, unsigned storageId, int used) __asm__("FUN_08d659a0");
int moveMessage(TmcMessageStorage *storage, TmcStorageList *from, TmcStorageList *to, unsigned storageId, int position)
    __asm__("FUN_08d6513c");
unsigned storageIdOf(TmcMessageStorage *storage, const TmcStoredMessage *message) __asm__("FUN_080fb672");

#endif
