/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc */
#include "tmcData.h"

extern signed char s_dataLock __asm__("d_09a32bcc");
extern TmcDataListener *s_listeners[3] __asm__("d_09a32bc0");
extern const int s_locationLists[4] __asm__("d_09427fd4");
extern TmcReceiver *const activeReceiver __asm__("d_09874968");
extern const char s_noMemory[] __asm__("s_094282c0");
extern const char s_dataAt[] __asm__("s_094282dc");
extern const char s_noText[] __asm__("s_09428314");
extern const char s_channel[] __asm__("s_09428318");
extern const char s_sdars[] __asm__("s_094283ac");
extern const char s_rdsConditional[] __asm__("s_094283b4");
extern const char s_rdsForeign[] __asm__("s_094283bc");
extern const char s_rds[] __asm__("s_094283c4");
extern const char s_dabConditional[] __asm__("s_094283c8");
extern const char s_dabForeign[] __asm__("s_094283d0");
extern const char s_dab[] __asm__("s_094283d8");
extern const char s_unknownKind[] __asm__("s_094283dc");
extern const char s_selectionChange[] __asm__("s_094283e0");
extern const char s_commentEnd[] __asm__("s_094283ec");
extern const char s_quotedEnd[] __asm__("s_094283f0");
extern const char s_separator[] __asm__("s_094283f4");
extern const char s_assignment[] __asm__("s_094283f8");
extern const char s_fourTexts[] __asm__("s_094283fc");
extern const char s_locationEvent[] __asm__("s_09428408");
extern const char s_kindAndId[] __asm__("s_09428424");

void clearDecoder() __asm__("FUN_08264b8c");
char *copyName(char *copy, const char *name, unsigned size) __asm__("FUN_08edb6a0");
int hasQuantifier(const TmcMessageData *message) __asm__("FUN_08250954");
int formatMessage(char *text, int size, const char *separator, const char *assignment, int unused,
                  const TmcMessageData *message) __asm__("FUN_0824f2d4");

static __inline__ int isCounted(const TmcDataFlags *flags)
{
    return *(const unsigned *)flags & 0x20000;
}

static __inline__ int isReady(void)
{
    return s_dataState > 1;
}

TmcChannel *tmcChannelOf(TmcData *data, int handle)
{
    const int index = (handle >> 4) & 63;
    if (data && index >= 0 && index < TMC_MAX_CHANNELS)
        return &data->m_channels[index];
    return 0;
}

int tmcDataLocked(void)
{
    if (s_dataState > 0)
        s_dataLock = 62;
    return s_dataLock == 62;
}

static __inline__ int isSet(int flag)
{
    return flag;
}

unsigned tmcMaxMessages(void)
{
    unsigned services = activeReceiver->m_services;
    if (!services)
        services = 102;
    if (isSet((services >> 6) & 1) && activeReceiver->m_state == 2)
        return 0x4000;
    return 0x400;
}

void tmcInitialiseData(TmcData *data)
{
    int i;
    memset(data, 0, sizeof(TmcData));
    data->m_magic = TMC_DATA_MAGIC;
    data->m_reserved4 = 0;
    data->m_maxChannels = TMC_MAX_CHANNELS;
    data->m_maxMessages = tmcMaxMessages();
    data->m_lastFree = data->m_maxMessages - 1;
    data->m_messages[data->m_maxMessages - 1].m_next = 0;
    for (i = data->m_maxMessages - 2; i > 0; i--)
        data->m_messages[i].m_next = i + 1;
    data->m_free = i + 1;
}

int tmcInitialiseDataMemory(char *memory, unsigned used, unsigned size, int unused, int clear, unsigned *dataSize)
{
    int result = -1;
    unsigned needed = tmcDataSize();
    if (used + needed <= size) {
        TmcData *const data = (TmcData *)(memory + used);
        if (clear || tmcCheckData(data) < 0)
            tmcInitialiseData(data);
        s_data = data;
        result = 0;
    } else {
        needed = 0;
        s_data = 0;
    }
    if (!s_data)
        tmcTrace(&tmcTraceWarning, s_noMemory);
    else
        tmcTrace(&tmcTraceInfo, s_dataAt, s_data, needed, s_data->m_maxChannels, s_data->m_maxMessages);
    if (dataSize)
        *dataSize = needed;
    return result;
}

void tmcStopData(void)
{
    s_dataState;
    s_dataState = 0;
    clearDecoder();
}

void tmcTraceChannel(int index, const TmcChannel *channel, const char *text)
{
    if (!channel || !channel->m_id)
        return;
    if (!text)
        text = s_noText;
    tmcTrace(&tmcTraceInfo, s_channel, index, channel->m_name, text, channel->m_id,
                 channel->m_source.m_country, channel->m_source.m_service, channel->m_source.m_table,
                 channel->m_source.m_programme, channel->m_decoder.m_country, channel->m_decoder.m_service,
                 channel->m_decoder.m_table, channel->m_decoder.m_programme, channel->m_kind, channel->m_selection,
                 channel->m_updateTime, (unsigned char)channel->m_directional, (unsigned char)channel->m_known,
                 channel->m_changes[0], channel->m_changes[1], channel->m_messageTime, channel->m_timeOffset,
                 channel->m_lastTime);
}

const char *tmcChannelKindName(const TmcChannel *channel)
{
    if (channel) {
        switch (channel->m_kind) {
        case 2:
            if (!channel->m_source.m_table)
                return s_rdsConditional;
            if (channel->m_decoder.m_table != channel->m_source.m_table)
                return s_rdsForeign;
            return s_rds;
        case 32:
            if (!channel->m_source.m_table)
                return s_dabConditional;
            if (channel->m_decoder.m_table != channel->m_source.m_table)
                return s_dabForeign;
            return s_dab;
        case 64:
            return s_sdars;
        }
    }
    return s_unknownKind;
}

void tmcCountUrgency(TmcData *data, unsigned handle, const TmcMessageData *message)
{
    int index = 0;
    TmcChannel *channel;
    int selected;
    switch (message->m_flags.m_urgency) {
    case 0:
        return;
    case 1:
        break;
    case 3:
        index = 2;
        break;
    case 2:
        index = 1;
        break;
    }
    channel = &data->m_channels[(handle >> 4) & 63];
    selected = (channel->m_selection & tmcDataSelection()) != 0;
    if (isCounted(&message->m_flags)) {
        if ((handle & 15) != 11 && selected > 0) {
            channel->m_counts[index]++;
            channel->m_totals[index]++;
        }
    }
}

int tmcIsMessageKind(unsigned kind)
{
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return 1;
    default:
        return 0;
    }
}

unsigned tmcFindDataMessage(TmcData *data, unsigned channel, unsigned kind, unsigned event, unsigned location)
{
    TmcChannel *const entry = &data->m_channels[channel];
    unsigned index;
    unsigned mask;
    int list;
    index = entry->m_lists[5];
    while (index) {
        const TmcDataMessage *const message = &data->m_messages[index];
        if (message->m_location == location && message->m_event == event && message->m_kind == kind)
            return (((index << 6) | channel) << 4) | 5;
        index = message->m_next;
    }
    mask = 31;
    if (tmcEventClass(event & 0x7ff) <= 31)
        mask = 24;
    list = s_locationLists[location & 3];
    index = entry->m_lists[list];
    while (index) {
        const TmcDataMessage *const message = &data->m_messages[index];
        if (message->m_location == location
            && !((message->m_event ^ event) | ((message->m_kind ^ kind) & mask)))
            return (((index << 6) | channel) << 4) | list;
        index = message->m_next;
    }
    return 0;
}

void tmcDataSelectionChanged(unsigned oldSelection, unsigned newSelection)
{
    TmcData *const data = s_data;
    if (data) {
        unsigned listeners = 0;
        unsigned i;
        for (i = 0; i < 3; i++) {
            if (s_listeners[i]->m_selectionChanged)
                listeners |= 1 << i;
        }
        if (listeners) {
            int changed = 0;
            unsigned index;
            for (index = 0; index < TMC_MAX_CHANNELS; index++) {
                TmcChannel *const channel = &data->m_channels[index];
                if (channel->m_id > 0) {
                    const int wasSelected = (channel->m_selection & oldSelection) != 0;
                    const int isSelected = (channel->m_selection & newSelection) != 0;
                    if (wasSelected != isSelected) {
                        changed = 1;
                        channel->m_changes[0] |= listeners;
                        tmcTraceChannel(index, channel, s_selectionChange);
                    }
                }
            }
            if (changed) {
                for (i = 0; i < 3; i++) {
                    if (s_listeners[i]->m_selectionChanged)
                        s_listeners[i]->m_selectionChanged(1 << i);
                }
            }
        }
    }
}

unsigned tmcSkipContinuations(TmcData *data, unsigned index)
{
    if (index) {
        const TmcDataMessage *message = &data->m_messages[index];
        if ((short)message->m_event < 0)
            index = message->m_next;
        while (index) {
            message = &data->m_messages[index];
            if ((short)message->m_event < 0)
                break;
            index = message->m_next;
        }
    }
    return index;
}

int tmcSelectionOfChannel(int id)
{
    TmcData *const data = s_data;
    int result;
    if (!data || !isReady())
        result = -1;
    else
        result = tmcChannelSelection(data, &data->m_channels[id & 63]);
    return result;
}

int tmcFirstChannel(void)
{
    TmcData *const data = s_data;
    int result = -1;
    unsigned i;
    if (!data)
        return -1;
    if (!isReady())
        return -3;
    for (i = 0; i < TMC_MAX_CHANNELS; i++) {
        if (data->m_channels[i].m_id > 0) {
            result = data->m_channels[i].m_id;
            break;
        }
    }
    return result;
}

int tmcNextChannel(int id)
{
    TmcData *const data = s_data;
    int result = -1;
    unsigned i;
    if (!data)
        return -1;
    if (id <= 0)
        return -2;
    if (!isReady())
        return -3;
    for (i = (id & 63) + 1; i < TMC_MAX_CHANNELS; i++) {
        if (data->m_channels[i].m_id > 0) {
            result = data->m_channels[i].m_id;
            break;
        }
    }
    return result;
}

static __inline__ int isStarted(void)
{
    return s_dataState > 0;
}

int tmcSetChannelName(int id, const char *name)
{
    TmcData *const data = s_data;
    unsigned length;
    unsigned i;
    if (!data)
        return -1;
    if (!name)
        return -4;
    if (id <= 0)
        return -2;
    while (*name == ' ')
        name++;
    length = 1;
    for (i = 0; name[i]; i++) {
        if (name[i] != ' ')
            length = i + 2;
    }
    if (!isStarted())
        return -3;
    i = id & 63;
    if (length > 16)
        length = 16;
    copyName(data->m_channels[i].m_name, name, length);
    return 1;
}

int tmcGetChannelName(int id, char *name, unsigned size)
{
    TmcData *const data = s_data;
    if (!name || size <= 1)
        return -4;
    *name = 0;
    if (!data)
        return -1;
    if (id <= 0)
        return -2;
    if (!isReady())
        return -3;
    copyName(name, data->m_channels[id & 63].m_name, size);
    return 1;
}

int tmcCountMessages(void *context, int *third, int *second, int *first, int *fourth, int total)
{
    int unused;
    TmcData *data;
    unsigned i;
    if (!third)
        third = &unused;
    if (!second)
        second = &unused;
    if (!first)
        first = &unused;
    if (!fourth)
        fourth = &unused;
    *third = 0;
    *second = 0;
    *first = 0;
    *fourth = 0;
    data = s_data;
    if (!data)
        return -1;
    if (!isReady())
        return -1;
    for (i = 0; i < TMC_MAX_CHANNELS; i++) {
        const TmcChannel *const channel = &data->m_channels[i];
        const int *const counts = total ? channel->m_totals : channel->m_counts;
        *first += counts[0];
        *second += counts[1];
        *third += counts[2];
        *fourth += counts[3];
    }
    return 1;
}

static __inline__ unsigned classFlag(int eventClass)
{
    return 1 << (31 - eventClass);
}

void tmcAddEventClass(const unsigned event, unsigned *const classes)
{
    const TmcEventInfo *const info = tmcEventInfo(event);
    if (info) {
        const int eventClass = info->m_class;
        if (eventClass)
        {
            unsigned flag = 1;
            flag <<= 31 - eventClass;
            *classes |= flag;
        }
    }
}

int tmcIsUnknownEvent(unsigned event)
{
    switch (event) {
    case 1083:
        return 1;
    case 1958:
    case 1959:
    case 1960:
        if (activeReceiver->m_state != 2)
            return 1;
        break;
    }
    return !tmcEventInfo(event);
}

void tmcSetEventClass(unsigned event, TmcDataFlags *flags)
{
    unsigned classes = 0;
    tmcAddEventClass(event, &classes);
    flags->m_classes |= classes;
}

int tmcTakeChannelChanges(int id, int mask, int kind)
{
    int result = 0;
    if (id > 0) {
        TmcData *const data = s_data;
        if (data) {
            TmcChannel *const channel = &data->m_channels[id & 63];
            if (channel->m_id == id) {
                result = channel->m_changes[kind];
                channel->m_changes[kind] &= ~mask;
            }
        }
    }
    return result;
}

int tmcNewChanges(int id)
{
    if (!isReady())
        return 0;
    return tmcTakeChannelChanges(id, 0, 0);
}

int tmcRemovedChanges(int id)
{
    if (!isReady())
        return 0;
    return tmcTakeChannelChanges(id, 0, 1);
}

void tmcClearChanges(int id, int mask)
{
    if (s_dataState > 0) {
        tmcTakeChannelChanges(id, mask, 0);
        tmcTakeChannelChanges(id, mask, 1);
    }
}

void tmcClearRemovedChanges(int id, int mask)
{
    if (s_dataState > 0)
        tmcTakeChannelChanges(id, mask, 1);
}

void tmcClearNewChanges(int mask)
{
    TmcData *const data = s_data;
    if (data && s_dataState > 0) {
        unsigned i;
        for (i = 0; i < TMC_MAX_CHANNELS; i++)
            tmcTakeChannelChanges(data->m_channels[i].m_id, mask, 0);
    }
}

int tmcMatchesFilter(int country, int table, const unsigned char *filters, unsigned count)
{
    while (count) {
        if (country == filters[0] && table == filters[1])
            return 1;
        filters += 2;
        count--;
    }
    return 0;
}

int tmcTraceMessage(const char *source, const TmcMessageData *message, const char *text)
{
    char buffer[300];
    const char *end;
    if (!tmcTraceEnabled(&tmcTraceInfo))
        return 1;
    if (!text)
        text = s_noText;
    if (!source)
        source = s_noText;
    end = *text && *text != '"' ? s_commentEnd : s_quotedEnd;
    if (formatMessage(buffer, sizeof(buffer), s_separator, s_assignment, 0, message) > 0) {
        tmcTrace(&tmcTraceInfo, s_fourTexts, source, buffer, end + 1, text);
        return 1;
    }
    if (hasQuantifier(message))
        end++;
    tmcTrace(&tmcTraceInfo, s_locationEvent, source, message->m_flags.m_country, message->m_flags.m_table,
             message->m_location, message->m_events[0].m_event, end, text);
    return 0;
}

void tmcTraceTrack(const char *action, unsigned id, const TmcChannel *channel, const TmcMessageData *message)
{
    char text[40];
    if (tmcTraceEnabled(&tmcTraceInfo)) {
        tmcFormat(text, sizeof(text), s_kindAndId, tmcChannelKindName(channel), id);
        text[sizeof(text) - 1] = 0;
        tmcTraceMessage(action, message, text);
    }
}
