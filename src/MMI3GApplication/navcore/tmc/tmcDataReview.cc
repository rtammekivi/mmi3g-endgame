/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
#include "tmcData.h"

enum { TMC_TIME_TOLERANCE = 900, TMC_SECONDS_PER_DAY = 86400, TMC_LIST_FOREIGN = 10, TMC_LIST_PENDING = 11 };

extern const int s_locationLists[4] __asm__("d_09427fd4");
extern const int s_groupLists[6] __asm__("d_09427fe4");
extern TmcDataListener *s_listeners[3] __asm__("d_09a32bc0");
extern const char s_trackRename[] __asm__("s_09428630");

int tmcMessageValidity(const TmcMessageData *message) __asm__("FUN_0824f11c");

static inline bool areSet(bool first, bool second)
{
    return first & second;
}

static inline int singleValidity(const TmcEventInfo *info, int time, unsigned duration)
{
    switch (info->m_spoken) {
    case 0:
    case 1:
        return tmcMessageDuration(time, duration, 1);
    case 2:
    case 3:
        return tmcMessageDuration(time, duration, 0);
    }
    return 0;
}

static inline unsigned reviewSingles(TmcData *data, unsigned channel, TmcChannel *entry)
{
    unsigned next;
    unsigned result;
    int now;
    unsigned i;
    now = tmcChannelTime(data, channel);
    result = 0;
    for (i = 0; i < 4; i++) {
        const int list = s_locationLists[i];
        unsigned index = entry->m_lists[list];
        while (index) {
            const TmcDataMessage *const stored = &data->m_messages[index];
            next = stored->m_next;
            const int time = stored->m_time;
            const unsigned event = stored->m_event & 0x7ff;
            const unsigned duration = stored->m_kind & 7;
            const int validity = singleValidity(tmcEventInfo(event), time, duration);
            if (now - (time + validity) > 0 || time - now - TMC_TIME_TOLERANCE > 0)
                result |= tmcRemoveEntry(data, channel, list, index, 1);
            index = next;
        }
    }
    return result;
}

static inline bool messageRenamed(TmcData *data, unsigned oldHandle, unsigned handle, TmcMessageData *message)
{
    unsigned i;
    tmcExpandEvents(message);
    const TmcChannel *const channel = &data->m_channels[(handle >> 4) & 63];
    tmcTraceTrack(s_trackRename, handle, channel, message);
    tmcCountUrgency(data, handle, message);
    bool result;
    const int validity = tmcMessageValidity(message);
    result = false;
    for (i = 0; i < 3; i++) {
        if (s_listeners[i]->m_renamed) {
            const int renamed = s_listeners[i]->m_renamed(channel->m_selection, oldHandle, handle, message, validity);
            if (areSet(!result, renamed == 1))
                result = true;
        }
    }
    return result;
}

static inline int later(int now, int tolerance)
{
    tolerance += now;
    return tolerance;
}

static inline int startOfDay(int day)
{
    return day * TMC_SECONDS_PER_DAY;
}

static inline unsigned reviewGroups(TmcData *data, unsigned channel)
{
    TmcMessageData message;
    unsigned result;
    const TmcChannel *entry;
    unsigned next;
    unsigned i;
    int now;
    now = tmcChannelTime(data, channel);
    result = 0;
    result |= tmcExpireList(data, channel, 16, 12);
    entry = &data->m_channels[channel];
    for (i = 0; i < 6; i++) {
        const int list = s_groupLists[i];
        unsigned index = entry->m_lists[list];
        while (index) {
            next = tmcUnpackGroups(data, channel, index, list, &message);
            const int time = message.m_time;
            if (later(now, TMC_TIME_TOLERANCE) < time) {
                result |= 1 << list;
                tmcRemoveMessage(data, channel, list, index, &message, &result);
            } else if (tmcChannelTime(data, channel) >= startOfDay(time / TMC_SECONDS_PER_DAY + 2)) {
                result |= 1 << list;
                tmcRemoveMessage(data, channel, list, index, &message, &result);
            } else if (list == TMC_LIST_PENDING) {
                if (message.m_stopTime != -1 && now - message.m_stopTime >= 0) {
                    result |= 1 << TMC_LIST_PENDING;
                    tmcRemoveMessage(data, channel, TMC_LIST_PENDING, index, &message, &result);
                } else if (message.m_startTime < 0 || message.m_startTime <= now) {
                    result |= 1 << TMC_LIST_PENDING;
                    const unsigned oldHandle = (((index << 6) | channel) << 4) | TMC_LIST_PENDING;
                    const int newList = message.m_flags.m_predefined ? TMC_LIST_FOREIGN
                                                                     : s_groupLists[message.m_location & 3];
                    const unsigned handle = tmcMoveMessage(data, channel, index, TMC_LIST_PENDING, newList);
                    messageRenamed(data, oldHandle, handle, &message);
                }
            } else if (list - 6u <= 4) {
                if ((message.m_stopTime != -1 && now - message.m_stopTime >= 0)
                    || (message.m_endTime >= 0 && now - (message.m_time + message.m_endTime) >= 0)
                    || (message.m_stopTime == -1 && message.m_endTime < 0
                        && now - message.m_time - TMC_TIME_TOLERANCE >= 0)) {
                    result |= 1 << list;
                    tmcRemoveMessage(data, channel, list, index, &message, &result);
                }
            }
            index = next;
        }
    }
    return result;
}

static inline int isExcepted(int exceptChannel, int channel)
{
    return areSet(exceptChannel >= 0, exceptChannel == channel);
}

unsigned tmcReviewMessages(TmcData *data, int exceptChannel, int age)
{
    int time;
    unsigned result = 0;
    unsigned i;
    time = tmcDataTime();
    for (i = 0; i < TMC_MAX_CHANNELS; i++) {
        if (isExcepted(exceptChannel, i))
            continue;
        TmcChannel *const channel = &data->m_channels[i];
        if (channel->m_id > 0 && (age <= 0 || time - data->m_channels[i].m_messageTime >= age)) {
            result |= reviewSingles(data, i, channel) | reviewGroups(data, i);
            data->m_channels[i].m_messageTime = time;
        }
    }
    return result;
}
