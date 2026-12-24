#ifndef TMCDATA_H
#define TMCDATA_H

#include "tmcSourceDriver.h"
#include "tmcSourceList.h"

enum {
    TMC_DATA_MAGIC = 0x544d4331,
    TMC_MAX_CHANNELS = 64,
    TMC_MAX_LISTS = 13,
    TMC_DATA_MAX_MESSAGES = 0x4000,
    TMC_NAME_SIZE = 16
};

typedef struct TmcDataMessage {
    unsigned short m_next;
    unsigned char m_kind;
    unsigned char m_reserved3;
    unsigned short m_event;
    unsigned short m_location;
    int m_time;
} TmcDataMessage;

typedef struct TmcChannelKey {
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_service;
    unsigned char m_reserved3;
    unsigned short m_programme;
} TmcChannelKey;

typedef struct TmcChannel {
    short m_id;
    unsigned short m_lists[TMC_MAX_LISTS];
    char m_reserved28[6];
    char m_directional;
    char m_known;
    unsigned char m_changes[4];
    unsigned m_selection;
    TmcChannelKey m_decoder;
    TmcChannelKey m_source;
    char m_name[TMC_NAME_SIZE];
    int m_timeOffset;
    int m_lastTime;
    int m_messageTime;
    int m_updateTime;
    int m_kind;
    int m_counts[4];
    int m_totals[4];
} TmcChannel;

typedef struct TmcData {
    int m_magic;
    int m_reserved4;
    int m_maxChannels;
    unsigned m_maxMessages;
    short m_lastId;
    short m_reserved18;
    unsigned m_free;
    unsigned m_lastFree;
    unsigned m_used;
    int m_statusTime;
    int m_reserved36;
    TmcChannel m_channels[TMC_MAX_CHANNELS];
    TmcDataMessage m_messages[1];
} TmcData;

typedef struct TmcDataEvent {
    int m_duration;
    unsigned short m_speed;
    unsigned short m_event;
    unsigned short m_quantifier;
    unsigned short m_reserved10;
} TmcDataEvent;

typedef struct TmcDataFlags {
    unsigned m_predefined : 1;
    unsigned m_direction : 1;
    unsigned m_longLasting : 1;
    unsigned m_spoken : 1;
    unsigned m_country : 4;
    unsigned m_urgency : 2;
    unsigned m_table : 6;
    unsigned m_diversion : 1;
    unsigned m_counted : 1;
    unsigned m_cancel : 1;
    unsigned m_extent : 5;
    unsigned m_directional : 1;
    unsigned m_known : 1;
    unsigned m_eventIndex : 2;
    unsigned m_reserved28 : 4;
    unsigned m_classes : 31;
    unsigned m_reserved63 : 1;
} TmcDataFlags;

typedef struct TmcMessageData {
    int m_time;
    int m_endTime;
    int m_startTime;
    int m_stopTime;
    unsigned short m_location;
    unsigned short m_reserved18;
    TmcDataFlags m_flags;
    TmcDataEvent m_events[4];
} TmcMessageData;

typedef struct TmcEventInfo {
    unsigned m_nature : 3;
    unsigned m_spoken : 2;
    unsigned m_diversion : 1;
    unsigned m_urgency : 2;
    unsigned m_class : 5;
    unsigned m_group : 5;
    unsigned m_quantifier : 5;
    unsigned m_kind : 4;
    unsigned m_reserved27 : 5;
} TmcEventInfo;

typedef struct TmcDataListener {
    const char *m_name;
    int (*m_added)(int isSelected, unsigned handle, const TmcMessageData *message, int validity);
    int (*m_removed)(unsigned selection, unsigned handle, const TmcMessageData *message, int notify);
    int (*m_changed)(unsigned selection, unsigned handle, const TmcMessageData *message, int validity);
    int (*m_renamed)(unsigned selection, unsigned oldHandle, unsigned handle, const TmcMessageData *message,
                     int validity);
    int (*m_selectionChanged)(unsigned channel);
} TmcDataListener;

typedef struct TmcEventPart {
    unsigned m_count : 4;
    unsigned m_event : 12;
    unsigned m_reserved16 : 16;
} TmcEventPart;

typedef struct TmcDataOptions {
    unsigned m_stored : 1;
    unsigned m_unique : 1;
    unsigned m_counted : 1;
    unsigned m_reserved3 : 29;
} TmcDataOptions;

typedef struct TmcMessageReference {
    short m_channel;
    short m_reserved2;
    unsigned m_location : 16;
    unsigned m_table : 6;
    unsigned m_direction : 1;
    unsigned m_country : 4;
    unsigned m_extent : 5;
    unsigned m_classes : 31;
    unsigned m_reserved95 : 1;
    unsigned m_handle;
} TmcMessageReference;

extern TmcData *s_data __asm__("d_09c8e0e8");
extern volatile signed char s_dataState __asm__("d_09a32bbf");

TmcChannel *tmcChannelOf(TmcData *data, int handle) __asm__("FUN_0824fc00");
int tmcDataLocked(void) __asm__("FUN_0824fc38");
unsigned tmcMaxMessages(void) __asm__("FUN_0824fcd0");
void tmcInitialiseData(TmcData *data) __asm__("FUN_0824fd08");
int tmcCheckData(TmcData *data) __asm__("FUN_0824fd84");
int tmcInitialiseDataMemory(char *memory, unsigned used, unsigned size, int unused, int clear, unsigned *dataSize)
    __asm__("FUN_08250080");
int tmcDataSize(void) __asm__("FUN_0825005c");
void tmcStopData(void) __asm__("FUN_0825013c");
void tmcTraceChannel(int index, const TmcChannel *channel, const char *text) __asm__("FUN_08250170");
const char *tmcChannelKindName(const TmcChannel *channel) __asm__("FUN_08250240");
void tmcCountUrgency(TmcData *data, unsigned handle, const TmcMessageData *message) __asm__("FUN_082502d8");
int tmcIsMessageKind(unsigned kind) __asm__("FUN_0825037c");
unsigned tmcFindDataMessage(TmcData *data, unsigned channel, unsigned kind, unsigned event, unsigned location)
    __asm__("FUN_08250394");
void tmcDataSelectionChanged(unsigned oldSelection, unsigned newSelection) __asm__("FUN_082504b0");
unsigned tmcSkipContinuations(TmcData *data, unsigned index) __asm__("FUN_08250570");
int tmcChannelSelection(TmcData *data, const TmcChannel *channel) __asm__("FUN_082505c8");
int tmcSelectionOfChannel(int id) __asm__("FUN_082506cc");
int tmcFirstChannel(void) __asm__("FUN_08250710");
int tmcNextChannel(int id) __asm__("FUN_0825075c");
int tmcSetChannelName(int id, const char *name) __asm__("FUN_082507c0");
int tmcGetChannelName(int id, char *name, unsigned size) __asm__("FUN_0825084c");
int tmcCountMessages(void *context, int *third, int *second, int *first, int *fourth, int total) __asm__("FUN_082508b0");
void tmcAddEventClass(unsigned event, unsigned *classes) __asm__("FUN_08250970");
int tmcIsUnknownEvent(unsigned event) __asm__("FUN_082509a8");
void tmcSetEventClass(unsigned event, TmcDataFlags *flags) __asm__("FUN_082509f0");
int tmcTakeChannelChanges(int id, int mask, int kind) __asm__("FUN_08250a34");
int tmcNewChanges(int id) __asm__("FUN_08250a80");
int tmcRemovedChanges(int id) __asm__("FUN_08250ab0");
void tmcClearChanges(int id, int mask) __asm__("FUN_08250ae0");
void tmcClearRemovedChanges(int id, int mask) __asm__("FUN_08250b2c");
void tmcClearNewChanges(int mask) __asm__("FUN_08250b58");
int tmcMatchesFilter(int country, int table, const unsigned char *filters, unsigned count) __asm__("FUN_08250bac");
int tmcTraceMessage(const char *source, const TmcMessageData *message, const char *text) __asm__("FUN_08250bdc");
void tmcTraceTrack(const char *action, unsigned id, const TmcChannel *channel, const TmcMessageData *message)
    __asm__("FUN_08250cdc");

const TmcEventInfo *tmcEventInfo(unsigned event) __asm__("FUN_08255cac");
unsigned tmcEventClass(unsigned event) __asm__("FUN_08255d08");
unsigned tmcDataSelection(void) __asm__("FUN_0825f94c");

static __inline__ int isSingleList(unsigned list)
{
    return list >= 1 && list <= 4;
}

static __inline__ int isGroupList(unsigned list)
{
    return list >= 6 && list <= 11;
}

unsigned tmcMoveMessage(TmcData *data, unsigned channel, unsigned index, int from, int to) __asm__("FUN_08250d88");
int tmcChannelTime(TmcData *data, int channel) __asm__("FUN_08250e48");
void tmcClearMessage(TmcMessageData *message) __asm__("FUN_08250e88");
int tmcMessageDuration(int time, unsigned duration, int longLasting) __asm__("FUN_08250f00");
int tmcMessageTime(int time, unsigned code) __asm__("FUN_08251008");
void tmcCombineEvents(TmcMessageData *message) __asm__("FUN_082511e8");
int tmcInitialiseEvent(TmcDataEvent *entry, unsigned event, int number) __asm__("FUN_0825133c");
int tmcAddEvent(TmcMessageData *message, unsigned event, int first) __asm__("FUN_082513e8");
unsigned tmcUnpackGroups(TmcData *data, unsigned channel, unsigned index, int list, TmcMessageData *message)
    __asm__("FUN_0825167c");
unsigned tmcUnpackSingle(TmcData *data, unsigned channel, unsigned index, TmcMessageData *message)
    __asm__("FUN_08251e98");
int tmcUnpackMessage(TmcData *data, unsigned channel, unsigned index, unsigned list, TmcMessageData *message)
    __asm__("FUN_08251fe8");
int tmcMessageReference(TmcData *data, unsigned selection, int handle, TmcMessageReference *reference)
    __asm__("FUN_0825203c");
int tmcSelectDataMessages(TmcData *data, unsigned selection, TmcDataOptions options, TmcMessageReference *references,
                          int count) __asm__("FUN_08252178");
int tmcGetDataMessages(unsigned selection, TmcDataOptions options, TmcMessageReference *references, int count)
    __asm__("FUN_082523e4");
int tmcCountDataMessages(unsigned selection, TmcDataOptions options) __asm__("FUN_08252518");
int tmcExpandEvents(TmcMessageData *message) __asm__("FUN_0825255c");
int tmcMessageRemoved(TmcData *data, unsigned handle, TmcMessageData *message) __asm__("FUN_082527b4");
unsigned tmcRemoveEntry(TmcData *data, unsigned channel, unsigned list, unsigned index, int notify)
    __asm__("FUN_08252888");
unsigned tmcRemoveMessage(TmcData *data, unsigned channel, unsigned list, unsigned index, TmcMessageData *message,
                          unsigned *changes) __asm__("FUN_08252990");
unsigned tmcClearList(TmcData *data, unsigned channel, unsigned list) __asm__("FUN_08252a4c");
unsigned tmcClearLists(TmcData *data, unsigned channel) __asm__("FUN_08252b90");
int tmcFindChannel(TmcData *data, int create, int kind, const TmcChannelKey *decoder, const TmcChannelKey *source)
    __asm__("FUN_08252bd0");
short tmcAllocateChannel(int kind, int country, int service, int table, unsigned selection, const TmcChannelKey *source)
    __asm__("FUN_08252e44");
int tmcChannelIdOf(TmcData *data, int kind, int country, int service, int table, const TmcChannelKey *source)
    __asm__("FUN_08252f48");
int tmcChannelId(int kind, int country, int service, int table, const TmcChannelKey *source) __asm__("FUN_08252fac");
unsigned tmcExpireList(TmcData *data, unsigned channel, int age, unsigned list) __asm__("FUN_082532a0");
unsigned tmcExpireLists(TmcData *data, int exceptChannel, int age, unsigned list) __asm__("FUN_08253364");
unsigned tmcExpireStale(TmcData *data, int channel, int age) __asm__("FUN_082533d4");
unsigned tmcExpireChannel(TmcData *data, int channel) __asm__("FUN_082533ec");
unsigned tmcReviewMessages(TmcData *data, int exceptChannel, int age) __asm__("FUN_0825389c");
unsigned tmcRemoveOldest(TmcData *data, int channel) __asm__("FUN_08253d9c");
int tmcResetData(int keep) __asm__("FUN_08252ff8");
unsigned tmcCollectGarbage(TmcData *data, int needed, int channel) __asm__("FUN_08253dd8");
int tmcAppendMessage(TmcData *data, unsigned channel, unsigned list, int time, unsigned kind, unsigned event,
                     unsigned location) __asm__("FUN_08253f00");
int tmcStoreMessage(TmcData *data, int id, unsigned list, int time, unsigned kind, unsigned event, unsigned location)
    __asm__("FUN_08253fe4");
int tmcStoreTermination(int id) __asm__("FUN_08254120");
int tmcStoreReceived(TmcData *data, int id, int time, unsigned kind, unsigned event, unsigned location)
    __asm__("FUN_08254174");
int tmcNextDataMessage(int id, int handle, TmcMessageData *message, const unsigned char *filters, unsigned count)
    __asm__("FUN_0825421c");
int tmcNextInterroadMessage(int id, int handle, TmcMessageData *message) __asm__("FUN_08254488");
int tmcRepeatMessage(TmcData *data, int handle, int time, unsigned kind, unsigned event, unsigned location)
    __asm__("FUN_082545fc");
void tmcReceiveMessage(int id, int time, unsigned kind, unsigned event, unsigned location) __asm__("FUN_08254780");
int tmcMessageAdded(TmcData *data, unsigned handle, TmcMessageData *message) __asm__("FUN_0825487c");
int tmcDecodeChannel(TmcData *data, unsigned channel, int isUpdate) __asm__("FUN_08254940");
int tmcReceiveData(const unsigned char *bytes, int count, int time, int id) __asm__("FUN_0825530c");

unsigned tmcBaseEvent(unsigned event) __asm__("FUN_08255c58");
int tmcEventQuantifier(unsigned event, short *value, int kind, int number) __asm__("FUN_08255d24");
void tmcMessageClasses(const TmcMessageData *message, unsigned *classes) __asm__("FUN_08255c0c");
unsigned tmcEventKind(unsigned event) __asm__("FUN_08255dd0");
const TmcEventPart *tmcEventParts(unsigned event) __asm__("FUN_08255e24");
int tmcDataTime(void) __asm__("FUN_08261dd4");

#endif
