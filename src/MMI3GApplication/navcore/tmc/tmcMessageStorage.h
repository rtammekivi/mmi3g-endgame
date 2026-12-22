#ifndef TMCMESSAGESTORAGE_H
#define TMCMESSAGESTORAGE_H

#include "tmcMessage.h"

struct TmcEvent;

struct TmcStorageList {
    int m_data[2];
};

struct TmcStorageLists {
    int m_data[3];
    TmcStorageList m_active;
    TmcStorageList m_new;
    TmcStorageList m_deleted;
};

struct TmcStoredMessage {
    int m_data[9];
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
};

struct TmcMessageStorage {
    int m_data;
    TmcStorageLists *m_lists;
};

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
bool getAffectedLocationData(TmcMessageStorage *storage, const TmcMessage *source, TmcAffectedLocationTable *affected,
                             int *wholeRoad, int reverse) __asm__("FUN_0825d1c4");

int setUsed(TmcMessageStorage *storage, unsigned storageId, int used) __asm__("FUN_08d659a0");
int moveMessage(TmcMessageStorage *storage, TmcStorageList *from, TmcStorageList *to, unsigned storageId, int position)
    __asm__("FUN_08d6513c");
unsigned storageIdOf(TmcMessageStorage *storage, const TmcStoredMessage *message) __asm__("FUN_080fb672");

#endif
