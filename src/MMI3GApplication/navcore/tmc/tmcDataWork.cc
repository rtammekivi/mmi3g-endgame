/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 memcmp=0x0804b44c */
#include "tmcData.h"

enum {
    TMC_DATA_CHANGES = 0x30,
    TMC_DATA_DECODED = 0x20,
    TMC_OTHER_CHANGES = 0x2aaaa,
    TMC_STATUS_INTERVAL = 300,
    TMC_KIND_SDARS = 64,
    TMC_MAX_TABLES = 64
};

typedef struct TmcTableIterator {
    int m_data[2];
} TmcTableIterator;

extern signed char s_dataLock __asm__("d_09a32bcc");
extern TmcDataListener *s_listeners[3] __asm__("d_09a32bc0");
extern const int s_messageLists[10] __asm__("d_09427ffc");
extern int s_tablesVersion __asm__("d_09c8e0ec");
extern unsigned short s_tables[TMC_MAX_TABLES] __asm__("d_09c8e0f0");
extern const char s_noText[] __asm__("s_09428314");
extern const char s_freeAll[] __asm__("s_0942890c");
extern const char s_version[] __asm__("s_0942891c");
extern const char s_groupsInChannels[] __asm__("s_09428930");
extern const char s_groupsInList[] __asm__("s_0942895c");
extern const char s_messageSource[] __asm__("s_09428978");
extern const char s_isCounted[] __asm__("s_09428988");
extern const char s_messageText[] __asm__("s_0942898c");
extern const char s_notShown[] __asm__("s_094289ac");
extern const char s_checkTables[] __asm__("s_094289c0");
extern const char s_noClient[] __asm__("s_09428a00");
extern const char s_noChange[] __asm__("s_09428a18");
extern const char s_unchanged[] __asm__("s_09428a30");
extern const char s_baseChanged[] __asm__("s_09428a3c");
extern const char s_foreignChanged[] __asm__("s_09428a48");
extern const char s_notSelected[] __asm__("s_09428a54");
extern const char s_noChannel[] __asm__("s_09428a60");
extern const char s_signaling[] __asm__("s_09428a7c");

extern "C" {
int memcmp(const void *first, const void *second, unsigned size);
}
const char *tmcListName(int list) __asm__("FUN_0824fb50");
const char *tmcVersion() __asm__("FUN_082617cc");
const char *tmcDate() __asm__("FUN_082617e0");
int tmcTablesVersion() __asm__("FUN_08ea45cc");
int tmcFirstTable(TmcTableIterator *iterator, unsigned char *countryCode, unsigned char *tableNumber,
                  int data) __asm__("FUN_08ea485c");
int tmcNextTable(TmcTableIterator *iterator, unsigned char *countryCode, unsigned char *tableNumber,
                 int data) __asm__("FUN_08ea47b4");
int formatText(char *text, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
unsigned tmcDataWork(unsigned changes, int request) __asm__("FUN_08255454");

static inline int isStarted()
{
    return s_dataState > 0;
}

static inline unsigned flagsOf(const TmcMessageData *message)
{
    return *(const unsigned *)&message->m_flags;
}

static inline int isTraced(const TmcChannel *channel)
{
    return !(channel->m_kind & TMC_KIND_SDARS);
}

static inline int isOlder(int time, int last, int interval)
{
    return time - last >= interval;
}

static inline unsigned decodeChannels(TmcData *data)
{
    unsigned result = 0;
    unsigned channel;
    for (channel = 0; channel < TMC_MAX_CHANNELS; channel++) {
        if (data->m_channels[channel].m_id > 0 && tmcDecodeChannel(data, channel, 0)) {
            result = TMC_DATA_DECODED;
            break;
        }
    }
    return result;
}

static inline int traceList(TmcData *data, unsigned channel, const TmcChannel *entry, unsigned list)
{
    int failed = 0;
    if (tmcTraceEnabled(&tmcTraceInfo) && isTraced(&data->m_channels[channel])) {
        const char *const kind = tmcChannelKindName(&data->m_channels[channel]);
        unsigned index = entry->m_lists[list];
        while (index) {
            TmcMessageData message;
            char source[20];
            char text[100];
            const int next = tmcUnpackMessage(data, channel, index, list, &message);
            if (next < 0) {
                failed++;
                break;
            }
            tmcExpandEvents(&message);
            index = (((index << 6) | channel) << 4) | list;
            formatText(source, sizeof(source), s_messageSource, index);
            formatText(text, sizeof(text), s_messageText, kind, index, channel, message.m_time, message.m_endTime,
                       message.m_startTime, message.m_stopTime, message.m_flags.m_counted ? s_isCounted : s_noText);
            failed += !tmcTraceMessage(source, &message, text);
            index = next;
        }
    }
    return failed;
}

static inline void traceData(TmcData *data, int time)
{
    unsigned channel;
    int channels;
    tmcTrace(&tmcTraceInfo, s_version, tmcVersion(), tmcDate());
    channels = 0;
    for (channel = 0; channel < TMC_MAX_CHANNELS; channel++)
        channels += data->m_channels[channel].m_id > 0;
    tmcTrace(&tmcTraceInfo, s_groupsInChannels, data->m_used, channels, time);
    if (!channels)
        return;
    for (channel = 0; channel < TMC_MAX_CHANNELS; channel++) {
        const TmcChannel *const entry = &data->m_channels[channel];
        if (entry->m_id > 0) {
            int list;
            int failed;
            unsigned i;
            tmcTraceChannel(channel, entry, 0);
            for (list = 0; list < TMC_MAX_LISTS; list++) {
                unsigned index = entry->m_lists[list];
                if (index) {
                    int count = 0;
                    do {
                        index = data->m_messages[index].m_next;
                        count++;
                    } while (index);
                    tmcTrace(&tmcTraceInfo, s_groupsInList, count, tmcListName(list), list);
                }
            }
            failed = 0;
            for (i = 0; i < 10; i++)
                failed += traceList(data, channel, entry, s_messageLists[i]);
            if (failed)
                tmcTrace(&tmcTraceInfo, s_notShown, failed);
        }
    }
}

static inline int isForeign(const unsigned location)
{
    if (location < 0xfc00)
        return 0;
    if (location > 0xfffc)
        return 0;
    return 1;
}

static inline int isTableChanged(const unsigned short *tables, const unsigned short *known, unsigned country,
                                 unsigned table)
{
    return (1 << country) & (tables[table] ^ known[table]);
}

static inline int isForeignTableChanged(TmcData *data, const TmcChannel *channel, const unsigned short *tables)
{
    const unsigned short *known = s_tables;
    unsigned index;
    unsigned last = 0;
    for (index = channel->m_lists[10]; index; index = tmcSkipContinuations(data, index)) {
        const unsigned location = data->m_messages[index].m_location;
        if (location != last) {
            const unsigned country = (location >> 6) & 15;
            const unsigned table = location & 63;
            if ((country != channel->m_decoder.m_country || table != channel->m_decoder.m_table) &&
                isTableChanged(tables, known, country, table))
                return 1;
            last = location;
        }
    }
    last = 0;
    for (index = channel->m_lists[11]; index; index = tmcSkipContinuations(data, index)) {
        const unsigned location = data->m_messages[index].m_location;
        if (isForeign(location) && location != last) {
            const unsigned country = (location >> 6) & 15;
            const unsigned table = location & 63;
            if ((country != channel->m_decoder.m_country || table != channel->m_decoder.m_table) &&
                isTableChanged(tables, known, country, table))
                return 1;
            last = location;
        }
    }
    return 0;
}

static inline void checkTables()
{
    int version;
    if (tmcSourceListValid() <= 0)
        return;
    version = tmcTablesVersion();
    if (version >= 0 && version != s_tablesVersion) {
        TmcData *data;
        s_tablesVersion = version;
        tmcTrace(&tmcTraceInfo, s_checkTables);
        data = s_data;
        if (data) {
            unsigned listeners = 0;
            unsigned i;
            for (i = 0; i < 3; i++) {
                if (s_listeners[i]->m_selectionChanged)
                    listeners |= 1 << i;
            }
            if (!listeners) {
                tmcTrace(&tmcTraceDebug, s_noClient);
            } else {
                unsigned short tables[TMC_MAX_TABLES];
                unsigned char country;
                unsigned char table;
                TmcTableIterator iterator;
                int status;
                memset(tables, 0, sizeof(tables));
                status = tmcFirstTable(&iterator, &country, &table, 0);
                while (!status) {
                    tables[table] |= 1 << country;
                    status = tmcNextTable(&iterator, &country, &table, 0);
                }
                if (!memcmp(tables, s_tables, sizeof(tables))) {
                    tmcTrace(&tmcTraceDebug, s_noChange);
                } else {
                    int changed = 0;
                    unsigned index;
                    for (index = 0; index < TMC_MAX_CHANNELS; index++) {
                        TmcChannel *const channel = &data->m_channels[index];
                        if (channel->m_id > 0) {
                            const char *text = s_unchanged;
                            int isChanged = 0;
                            if (tmcChannelSelection(data, channel) > 0) {
                                if (isTableChanged(tables, s_tables, channel->m_decoder.m_country,
                                                   channel->m_decoder.m_table)) {
                                    isChanged = 1;
                                    changed = 1;
                                    channel->m_changes[0] |= listeners;
                                    text = s_baseChanged;
                                } else if (isForeignTableChanged(data, channel, tables)) {
                                    isChanged = 1;
                                    changed = 1;
                                    channel->m_changes[1] |= listeners;
                                    text = s_foreignChanged;
                                }
                            } else {
                                text = s_notSelected;
                            }
                            if (isChanged || tmcTraceEnabled(&tmcTraceDebug))
                                tmcTraceChannel(index, channel, text);
                        }
                    }
                    memcpy(s_tables, tables, sizeof(tables));
                    if (!changed) {
                        tmcTrace(&tmcTraceDebug, s_noChannel);
                    } else {
                        for (i = 0; i < 3; i++) {
                            TmcDataListener *const listener = s_listeners[i];
                            if (listener->m_selectionChanged) {
                                const char *name = listener->m_name;
                                if (!name)
                                    name = s_noText;
                                tmcTrace(&tmcTraceDebug, s_signaling, i, name, 1 << i);
                                listener->m_selectionChanged(1 << i);
                            }
                        }
                    }
                }
            }
        }
    }
}

unsigned tmcDataWork(unsigned changes, int request)
{
    unsigned result = changes & TMC_DATA_CHANGES;
    TmcData *const data = s_data;
    changes &= ~TMC_DATA_CHANGES;
    if (!data)
        return result;
    if (isStarted()) {
        result = 0;
        if (s_dataState > 1 && s_dataLock == 62) {
            unsigned channel;
            s_dataLock = 0;
            tmcTrace(&tmcTraceRoute, s_freeAll);
            for (channel = 0; channel < TMC_MAX_CHANNELS; channel++)
                tmcClearLists(data, channel);
        }
        result |= decodeChannels(data);
        if (request || !((changes | result) & TMC_OTHER_CHANGES)) {
            tmcReviewMessages(data, -1, 30);
            tmcExpireStale(data, -1, 16);
        }
        if (request && tmcCheckData(data) < 0) {
            tmcInitialiseData(data);
            result |= TMC_DATA_DECODED;
        } else {
            if (request)
                tmcCollectGarbage(data, 0, -1);
            if (s_dataState == 1)
                s_dataState = 2;
        }
        if (request || !((changes | result) & TMC_OTHER_CHANGES)) {
            int time;
            if (request > 1)
                data->m_statusTime = 0;
            time = tmcDataTime();
            if (!data->m_statusTime || isOlder(time, data->m_statusTime, TMC_STATUS_INTERVAL)) {
                traceData(data, time);
                data->m_statusTime = tmcDataTime();
            }
        }
    }
    checkTables();
    return result;
}
