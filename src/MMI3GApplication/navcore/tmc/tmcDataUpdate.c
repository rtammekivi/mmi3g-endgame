/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc */
#include "tmcData.h"

extern TmcDataListener *s_listeners[3] __asm__("d_09a32bc0");
extern int s_dataUsers __asm__("d_09c8e0ec");
extern const char s_reservedLocation[] __asm__("s_09428678");
extern short s_dataTraceLevel __asm__("d_09c909a0");
extern const char s_time[] __asm__("s_094285e0");
extern const char s_unusedChannel[] __asm__("s_094285ec");
extern const char s_listTitle[] __asm__("s_094285f8");
extern const char s_dumpTitle[] __asm__("s_09428608");
extern const char s_listCount[] __asm__("s_09428610");
extern const char s_nothingRemoved[] __asm__("s_09428640");
extern const char s_interroad[] __asm__("s_09428708");
extern const char s_invalidLoops[] __asm__("s_0942873c");
extern const char s_trackChanged[] __asm__("s_09428778");
extern const char s_repeatFailed[] __asm__("s_09428788");
extern const char s_trackNew[] __asm__("s_094287b0");

TmcData *tmcDataStore(void) __asm__("FUN_0824fc64");
const char *tmcListName(int list) __asm__("FUN_0824fb50");
int tmcResetClock(int keep) __asm__("FUN_08261dac");
void tmcDump(const char *title, int level, const unsigned char *bytes, int size) __asm__("FUN_082611e4");
int tmcMessageValidity(const TmcMessageData *message) __asm__("FUN_0824f11c");

int tmcResetData(int keep)
{
    unsigned char bytes[72];
    char title[16];
    TmcData *data;
    unsigned i;
    int list;
    s_dataState = 0;
    s_dataUsers = 0;
    data = tmcDataStore();
    if (!data)
        return -2;
    tmcResetClock(keep);
    for (i = 0; i < TMC_MAX_CHANNELS; i++) {
        TmcChannel *const channel = &data->m_channels[i];
        if (!keep) {
            memset(channel->m_counts, 0, sizeof(channel->m_counts));
            memset(channel->m_totals, 0, sizeof(channel->m_totals));
        }
    }
    for (list = 0; list < TMC_MAX_LISTS; list++) {
        switch (list) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            break;
        default:
            for (i = 0; i < TMC_MAX_CHANNELS; i++)
                tmcClearList(data, i, list);
            break;
        }
    }
    data->m_statusTime = 0;
    if (s_dataTraceLevel > 2) {
        unsigned number;
        tmcTrace(&tmcTraceInfo, s_time, tmcDataTime());
        for (number = 0; number < TMC_MAX_CHANNELS; number++) {
            const TmcChannel *const channel = &data->m_channels[number];
            if (tmcTraceEnabled(&tmcTraceInfo)) {
                if (channel->m_id <= 0) {
                    tmcTrace(&tmcTraceInfo, s_unusedChannel, number);
                } else {
                    int kind;
                    tmcTraceChannel(number, channel, 0);
                    for (kind = 0; kind < TMC_MAX_LISTS; kind++) {
                        if (channel->m_lists[kind]) {
                            int count;
                            unsigned index;
                            tmcTrace(&tmcTraceInfo, s_listTitle, number, kind, tmcListName(kind));
                            count = 0;
                            index = channel->m_lists[kind];
                            while (index) {
                                unsigned char *next = bytes;
                                int line;
                                memset(bytes, 0, sizeof(bytes));
                                for (line = 0; line < 8 && index; line++) {

                                    const TmcDataMessage *const message = &data->m_messages[index];
                                    const unsigned time = message->m_time;
                                    *next++ = time >> 24;
                                    *next++ = time >> 16;
                                    *next++ = time >> 8;
                                    *next++ = time;
                                    *next++ = message->m_kind;
                                    *next++ = message->m_event >> 8;
                                    *next++ = message->m_event;
                                    *next++ = message->m_location >> 8;
                                    *next++ = message->m_location;
                                    index = message->m_next;
                                    count++;
                                }
                                if (next != bytes) {
                                    tmcFormat(title, sizeof(title), s_dumpTitle, number);
                                    tmcDump(title, 1, bytes, next - bytes);
                                }
                                tmcTrace(&tmcTraceInfo, s_listCount, number, kind, count);
                            }
                        }
                    }
                }
            }
        }
    }
    s_dataState = 1;
    return 1;
}

static __inline__ unsigned clearUnused(TmcData *data)
{
    unsigned result = 0;
    unsigned i;
    for (i = 0; i < TMC_MAX_CHANNELS; i++) {
        if (data->m_channels[i].m_id <= 0) {
            int list;
            for (list = 0; list < TMC_MAX_LISTS; list++)
                result |= tmcClearList(data, i, list);
        }
    }
    return result;
}

unsigned tmcCollectGarbage(TmcData *data, int needed, int channel)
{
    const unsigned used = data->m_used;
    unsigned result = clearUnused(data);
    if (!needed || data->m_used == used) {
        result = tmcExpireStale(data, -1, 21) | result;
        if (!needed || data->m_used == used) {
            result |= tmcExpireChannel(data, channel);
            if (!needed || data->m_used == used) {
                result |= tmcExpireChannel(data, -1);
                if (!needed || data->m_used == used) {
                    result |= tmcReviewMessages(data, channel, -1);
                    if (!needed || data->m_used == used) {
                        result |= tmcReviewMessages(data, -1, -1);
                        if (needed && data->m_used == used) {
                            result |= tmcRemoveOldest(data, channel);
                            if (data->m_used == used) {
                                result |= tmcRemoveOldest(data, -1);
                                if (data->m_used == used)
                                    tmcTrace(&tmcTraceEvent, s_nothingRemoved);
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

static __inline__ void updateTime(TmcChannel *channel, int time)
{
    if (channel->m_updateTime < time)
        channel->m_updateTime = time;
}

int tmcAppendMessage(TmcData *data, unsigned channel, unsigned list, int time, unsigned kind, unsigned event,
                     unsigned location)
{
    unsigned index = data->m_free;
    TmcDataMessage *message;
    TmcChannel *entry;
    unsigned short *link;
    unsigned next;
    if (!index) {
        tmcCollectGarbage(data, 1, channel);
        index = data->m_free;
        if (!index)
            return -2;
    }
    message = &data->m_messages[index];
    entry = &data->m_channels[channel];
    data->m_free = message->m_next;
    if (!data->m_free)
        data->m_lastFree = 0;
    data->m_used++;
    updateTime(entry, time);
    message->m_kind = kind;
    message->m_event = event;
    message->m_location = location;
    message->m_time = entry->m_timeOffset + time;
    message->m_next = 0;
    link = &entry->m_lists[list];
    next = *link;
    if (!next) {
        message->m_next = next;
        *link = index;
    } else {
        TmcDataMessage *last = &data->m_messages[next];
        next = last->m_next;
        while (next) {
            last = &data->m_messages[next];
            next = last->m_next;
        }
        last->m_next = index;
        message->m_next = next;
    }
    return (((index << 6) | channel) << 4) | list;
}

int tmcStoreTermination(int id)
{
    TmcData *data;
    if (id <= 0)
        return -1;
    data = s_data;
    if (!data)
        return -1;
    if (!data->m_channels[id & 63].m_lists[12])
        return -1;
    return tmcStoreMessage(data, id, 12, 0, 31, 0, 0);
}

int tmcStoreMessage(TmcData *data, int id, unsigned list, int time, unsigned kind, unsigned event, unsigned location)
{
    if (!data)
        return -1;
    if (id <= 0)
        return -1;
    {
        const unsigned channel = id & 63;
        TmcChannel *const entry = &data->m_channels[channel];
        unsigned index = entry->m_lists[list];
        if (index) {
            TmcDataMessage *message;
            unsigned last;
            do {
                last = index;
                message = &data->m_messages[index];
                index = message->m_next;
            } while (index);
            if (kind == message->m_kind && event == message->m_event && location == message->m_location) {
                if (entry->m_updateTime < time)
                    entry->m_updateTime = time;
                {
                    const int stamp = entry->m_timeOffset + time;
                    if (((event >> 15) & 1) && message->m_time < stamp)
                        message->m_time = stamp;
                }
                return (((last << 6) | channel) << 4) | list;
            }
            last = data->m_free;
            if (last) {
                if (entry->m_updateTime < time)
                    entry->m_updateTime = time;
                message->m_next = last;
                message = &data->m_messages[last];
                data->m_free = message->m_next;
                if (!data->m_free)
                    data->m_lastFree = 0;
                data->m_used++;
                message->m_kind = kind;
                message->m_event = event;
                message->m_location = location;
                message->m_time = entry->m_timeOffset + time;
                message->m_next = 0;
                return (((last << 6) | channel) << 4) | list;
            }
        }
        return tmcAppendMessage(data, channel, list, time, kind, event, location);
    }
}

int tmcIsMessageKind(unsigned kind) __attribute__((pure));

static __inline__ int isHigh(const unsigned location)
{
    return location > 0xfbff;
}

int tmcStoreReceived(TmcData *data, int id, int time, unsigned kind, unsigned event, unsigned location)
{
    int result;
    if (tmcIsMessageKind(kind)) {
        result = tmcStoreMessage(data, id, 12, time, kind, event, location);
    } else if (isHigh(location) && location <= 0xfffc) {
        tmcTrace(&tmcTraceEvent, s_reservedLocation, location);
        result = -1;
    } else {
        result = tmcAppendMessage(data, id & 63, 5, time, kind, event, location);
    }
    return result;
}

int tmcNextInterroadMessage(int id, int handle, TmcMessageData *message)
{
    unsigned i;
    tmcTrace(&tmcTraceDebug, s_interroad, id, handle, message);
    if (tmcCheckData(tmcDataStore()))
        return -1;
    for (i = 0; i < s_data->m_maxMessages + 1; i++) {
        const int next = tmcNextDataMessage(id, handle, message, 0, 0);
        if (next < 0)
            return next;
        if (message->m_flags.m_predefined)
            return next;
        handle = next;
    }
    tmcTrace(&tmcTraceInfo, s_invalidLoops);
    return -1;
}

static __inline__ int messageChanged(TmcData *data, const TmcChannel *channel, unsigned handle, TmcMessageData *message)
{
    int validity;
    int result;
    unsigned i;
    tmcExpandEvents(message);
    tmcTraceTrack(s_trackChanged, handle, channel, message);
    tmcCountUrgency(data, handle, message);
    validity = tmcMessageValidity(message);
    result = 0;
    for (i = 0; i < 3; i++) {
        if (s_listeners[i]->m_changed) {
            const int changed = s_listeners[i]->m_changed(channel->m_selection, handle, message, validity);
            if (!result && changed == 1)
                result = 1;
        }
    }
    return result;
}

int tmcRepeatMessage(TmcData *data, int handle, int time, unsigned kind, unsigned event, unsigned location)
{
    TmcMessageData unpacked;
    int isRepeated = 0;
    int isSingle = 0;
    const int list = handle & 15;
    switch (list) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        isRepeated = tmcEventClass(event & 0x7ff) <= 31;
        isSingle = 1;
        break;
    case 12:
        isRepeated = 1;
        break;
    }
    if (handle > 0) {
        const unsigned index = (handle >> 10) & 0x3fff;
        const unsigned channel = (handle >> 4) & 63;
        TmcDataMessage *const message = &data->m_messages[index];
        TmcChannel *const entry = &data->m_channels[channel];
        updateTime(entry, time);
        message->m_time = entry->m_timeOffset + time;
        if (isRepeated)
            message->m_kind = (message->m_kind & ~7) | (kind & 7);
        if (isSingle) {
            const unsigned oldEvent = message->m_event;
            const unsigned kept = oldEvent & ~0xb800;
            event = (event & 0xb800) | kept;
            message->m_event = event;
            if (isSingleList(list) && oldEvent != event) {
                tmcUnpackSingle(data, channel, index, &unpacked);
                messageChanged(data, entry, handle, &unpacked);
            }
        }
        return handle;
    }
    return -3;
}

void tmcReceiveMessage(int id, int time, unsigned kind, unsigned event, unsigned location)
{
    TmcData *const data = s_data;
    if (data && id > 0 && s_dataState > 0) {
        const unsigned channel = id & 63;
        if (tmcIsMessageKind(kind)) {
            tmcStoreMessage(data, id, 12, time, kind, event, location);
        } else {
            const int handle = tmcFindDataMessage(data, channel, kind, event, location);
            if (handle <= 0)
                tmcStoreReceived(data, id, time, kind, event, location);
            else if (tmcRepeatMessage(data, handle, time, kind, event, location) < 0)
                tmcTrace(&tmcTraceError, s_repeatFailed);
        }
    }
}

int tmcMessageAdded(TmcData *data, unsigned handle, TmcMessageData *message)
{
    const TmcChannel *channel;
    int validity;
    int isSelected;
    int result;
    unsigned i;
    tmcExpandEvents(message);
    channel = &data->m_channels[(handle >> 4) & 63];
    tmcTraceTrack(s_trackNew, handle, channel, message);
    tmcCountUrgency(data, handle, message);
    validity = tmcMessageValidity(message);
    isSelected = (channel->m_selection & tmcDataSelection()) != 0;
    result = 0;
    for (i = 0; i < 3; i++) {
        if (s_listeners[i]->m_added) {
            const int added = s_listeners[i]->m_added(isSelected, handle, message, validity);
            if (!result && added == 1)
                result = 1;
        }
    }
    return result;
}

int tmcReceiveData(const unsigned char *bytes, int count, int time, int id)
{
    TmcData *const data = s_data;
    if (data && bytes && id > 0 && s_dataState > 0) {
        const unsigned char *next = bytes;
        const unsigned channel = id & 63;
        int isStored = 0;
        if (!time)
            time = tmcDataTime();
        while (--count >= 0) {
            const unsigned kind = *next++ & 31;
            unsigned event = *next++ << 8;
            unsigned location;
            event |= *next++;
            location = *next++ << 8;
            location |= *next++;
            if (tmcIsMessageKind(kind)) {
                tmcStoreMessage(data, id, 12, time, kind, event, location);
                isStored = 1;
            } else {
                const int handle = tmcFindDataMessage(data, channel, kind, event, location);
                if (handle <= 0) {
                    tmcStoreReceived(data, id, time, kind, event, location);
                    isStored = 1;
                } else if (tmcRepeatMessage(data, handle, time, kind, event, location) < 0) {
                    tmcTrace(&tmcTraceError, s_repeatFailed);
                }
            }
        }
        if (isStored)
            tmcDecodeChannel(data, channel, 1);
    }
    return 0;
}
