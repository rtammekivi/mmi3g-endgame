/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "tmcData.h"

extern TmcDataListener *s_listeners[3] __asm__("d_09a32bc0");
extern const int s_messageLists[10] __asm__("d_09427ffc");
extern const char s_indexCondition[] __asm__("s_09428430");
extern const char s_dataSource[] __asm__("s_0942843c");
extern const char s_searchFailed[] __asm__("s_09428528");
extern const char s_duplicates[] __asm__("s_09428560");
extern const char s_trackRemove[] __asm__("s_09428584");
extern const char s_selectionMismatch[] __asm__("s_09428594");
extern const char s_allocated[] __asm__("s_094285d4");

int assertionFailed(const char *condition, const char *file, const char *function, int line) __asm__("FUN_08e787bc");
int tmcSelectStored(TmcData *data, unsigned selection, TmcDataOptions options, TmcMessageReference *references,
                    int count)
    __asm__("FUN_082631b0");
int tmcHasUsableTable(int country, int table) __asm__("FUN_08256284");
int tmcTableNature(int country, int table) __asm__("FUN_08256248");
int tmcHasTable(int kind, int country, int table) __asm__("FUN_082560f0");
int tmcIsNearRoute(int country, int table, int location) __asm__("FUN_0824da38");
int tmcHasVisibleEvent(const TmcMessageData *message) __asm__("FUN_08264a80");

static __inline__ int isReady(void)
{
    return s_dataState > 1;
}

static __inline__ int isEqual(unsigned first, unsigned second)
{
    return first == second;
}

static __inline__ int isFirstPart(const TmcDataMessage *message)
{
    return message->m_event & 0x8000;
}

static __inline__ int isUrgent(const TmcDataFlags *flags)
{
    return *(const unsigned *)flags & 0x300;
}

static __inline__ int isLinked(TmcData *data, unsigned current, unsigned index)
{
    while (current) {
        if (current == index)
            return 1;
        current = data->m_messages[current].m_next;
    }
    return 0;
}

static __inline__ int isCounted(const TmcDataFlags *flags)
{
    return *(const unsigned *)flags & 0x20000;
}

static __inline__ void setReference(TmcMessageReference *reference, const TmcChannel *channel,
                                    const TmcMessageData *message)
{
    reference->m_channel = channel->m_id;
    reference->m_location = message->m_location;
    reference->m_table = message->m_flags.m_table;
    reference->m_direction = message->m_flags.m_direction;
    reference->m_country = message->m_flags.m_country;
    reference->m_extent = message->m_flags.m_extent;
    reference->m_classes = message->m_flags.m_classes;
}

unsigned tmcMoveMessage(TmcData *data, unsigned channel, unsigned index, int from, int to)
{
    const unsigned handle = (((index << 6) | channel) << 4) | to;
    TmcChannel *const entry = &data->m_channels[channel];
    unsigned short *link = &entry->m_lists[from];
    TmcDataMessage *last;
    TmcDataMessage *message;
    unsigned next;
    for (;;) {
        next = *link;
        if (!next)
            assertionFailed(s_indexCondition, s_dataSource, 0, 5733);
        if (next == index)
            break;
        link = &data->m_messages[next].m_next;
    }
    message = &data->m_messages[next];
    do {
        last = message;
        next = message->m_next;
        message = &data->m_messages[next];
    } while (next && (short)message->m_event >= 0);
    *link = next;
    last->m_next = entry->m_lists[to];
    entry->m_lists[to] = index;
    return handle;
}

int tmcChannelTime(TmcData *data, int channel)
{
    int time = tmcDataTime();
    if (channel >= 0) {
        const TmcChannel *const entry = &data->m_channels[channel];
        if (entry->m_id > 0)
            time += entry->m_timeOffset;
    }
    return time;
}

int tmcMessageReference(TmcData *data, unsigned selection, int handle, TmcMessageReference *reference)
{
    const unsigned channel = (handle >> 4) & 63;
    const unsigned list = handle & 15;
    const unsigned index = (handle >> 10) & 0x3fff;
    TmcMessageData message;
    const TmcChannel *const entry = &data->m_channels[channel];
    if (!isLinked(data, entry->m_lists[list], index)) {
        tmcTrace(&tmcTraceError, s_searchFailed, handle);
        return -1;
    }
    if (entry->m_kind & selection) {
        if (tmcUnpackMessage(data, channel, index, list, &message) < 0)
            return -1;
        if (isUrgent(&message.m_flags)) {
            setReference(reference, entry, &message);
            reference->m_handle = handle;
            return 1;
        }
    }
    return 0;
}

static __inline__ int isShownKind(const TmcDataFlags *flags)
{
    return isUrgent(flags) != 0;
}

static __inline__ int hasBoth(int first, int second)
{
    return first & second;
}

static __inline__ int isFull(const TmcMessageReference *references, int count)
{
    return (references != 0) & (count <= 0);
}

static __inline__ int selectList(TmcData *data, unsigned channel, unsigned list, TmcDataOptions options,
                                 TmcMessageReference *references, int count, int total)
{
    const TmcChannel *const entry = &data->m_channels[channel];
    int remaining;
    unsigned *handles;
    TmcMessageReference *target;
    int found;
    unsigned index;
    handles = 0;
    target = references ? &references[total] : references;
    remaining = references ? count - total : 0;
    found = 0;
    index = entry->m_lists[list];
    while (index) {
        TmcMessageData message;
        int visible;
        const int next = tmcUnpackMessage(data, channel, index, list, &message);
        if (next < 0) {
            found = next;
            break;
        }
        visible = isShownKind(&message.m_flags);
        if (visible) {
            if (options.m_counted)
                visible = message.m_flags.m_counted;
            if (visible
                && tmcIsNearRoute(message.m_flags.m_country, message.m_flags.m_table, message.m_location)
                && tmcHasVisibleEvent(&message)) {
                if (isFull(target, remaining)) {
                    found = -1;
                    break;
                }
                if (handles)
                    *handles++ = (((index << 6) | channel) << 4) | list;
                if (target) {
                    setReference(target, entry, &message);
                    target++;
                    remaining--;
                }
                found++;
            }
        }
        index = next;
    }
    return found;
}

int tmcSelectDataMessages(TmcData *data, unsigned selection, TmcDataOptions options, TmcMessageReference *references,
                          int count)
{
    unsigned list;
    int total = 0;
    unsigned channel;
    for (channel = 0; hasBoth(total >= 0, channel < TMC_MAX_CHANNELS); channel++) {
        const TmcChannel *const entry = &data->m_channels[channel];
        if (entry->m_id > 0 && (entry->m_kind & selection)) {
            unsigned i;
            for (i = 0; i < 10; i++) {
                int found;
                list = s_messageLists[i];
                found = selectList(data, channel, list, options, references, count, total);
                if (found < 0) {
                    total = found - 20;
                    break;
                }
                total += found;
            }
        }
    }
    return total;
}

int tmcGetDataMessages(unsigned selection, TmcDataOptions options, TmcMessageReference *references, int count)
{
    TmcData *data;
    int result;
    int duplicates;
    if (!references || count <= 0)
        return -1;
    data = s_data;
    if (!data)
        return -2;
    if (!isReady())
        return -3;
    if (options.m_stored)
        result = tmcSelectStored(data, selection, options, references, count);
    else
        result = tmcSelectDataMessages(data, selection, options, references, count);
    duplicates = 0;
    if (result > 0 && options.m_unique) {
        TmcMessageReference *last = &references[result - 1];
        TmcMessageReference *entry;
        for (entry = last; entry >= references; entry--) {
            TmcMessageReference *other;
            for (other = entry - 1; other >= references; other--) {
                if (other->m_channel != entry->m_channel && other->m_table == entry->m_table
                    && other->m_direction == entry->m_direction && other->m_country == entry->m_country
                    && other->m_classes == entry->m_classes && other->m_location == entry->m_location
                    && other->m_extent == entry->m_extent) {
                    memcpy(entry, last, sizeof(*entry));
                    last--;
                    result--;
                    duplicates++;
                    break;
                }
            }
        }
        if (duplicates)
            tmcTrace(&tmcTraceInfo, s_duplicates, duplicates);
    }
    return result;
}

int tmcCountDataMessages(unsigned selection, TmcDataOptions options)
{
    TmcData *const data = s_data;
    int result;
    if (!data)
        result = -1;
    else if (!isReady())
        result = -2;
    else
        result = tmcSelectDataMessages(data, selection, options, 0, 0);
    return result;
}

int tmcExpandEvents(TmcMessageData *message)
{
    TmcDataEvent events[12];
    unsigned count;
    unsigned i;
    int expanded;
    if (!message)
        return -1;
    count = 0;
    expanded = 0;
    for (i = 0; i <= message->m_flags.m_eventIndex; i++) {
        const unsigned event = tmcBaseEvent(message->m_events[i].m_event);
        const TmcEventPart *const parts = tmcEventParts(event);
        if (parts) {
            unsigned eventClass = 0;
            unsigned part;
            if (message->m_events[i].m_duration || message->m_events[i].m_speed || message->m_events[i].m_quantifier)
                eventClass = tmcEventClass(event);
            expanded++;
            for (part = 1; part <= parts[0].m_count; part++) {
                if (count > 11)
                    return -1;
                events[count].m_event = parts[part].m_event;
                if (!tmcIsUnknownEvent(events[count].m_event)) {
                    const unsigned partClass = tmcEventClass(events[count].m_event);
                    if (eventClass && eventClass == partClass) {
                        events[count].m_duration = message->m_events[i].m_duration;
                        events[count].m_speed = message->m_events[i].m_speed;
                        events[count].m_quantifier = message->m_events[i].m_quantifier;
                        eventClass = 0;
                    } else {
                        events[count].m_duration = 0;
                        events[count].m_speed = 0;
                        events[count].m_quantifier = 0;
                    }
                    count++;
                }
            }
            if (eventClass)
                return -1;
        } else {
            if (count > 11)
                return -1;
            events[count++] = message->m_events[i];
        }
    }
    if (!count)
        return -1;
    if (count > 4)
        count = 4;
    if (!expanded)
        return 0;
    for (i = 0; i < count; i++) {
        message->m_events[i] = events[i];
        tmcSetEventClass(events[i].m_event, &message->m_flags);
    }
    message->m_flags.m_eventIndex = count - 1;
    return 1;
}

int tmcMessageRemoved(TmcData *data, unsigned handle, TmcMessageData *message)
{
    TmcChannel *channel;
    int selected;
    int result;
    unsigned i;
    tmcExpandEvents(message);
    channel = &data->m_channels[(handle >> 4) & 63];
    tmcTraceTrack(s_trackRemove, handle, channel, message);
    selected = (channel->m_selection & tmcDataSelection()) != 0;
    if (isCounted(&message->m_flags)) {
        if ((handle & 15) != 11 && selected > 0) {
            channel->m_counts[3]++;
            channel->m_totals[3]++;
        }
    }
    result = 0;
    for (i = 0; i < 3; i++) {
        if (s_listeners[i]->m_removed) {
            const int removed = s_listeners[i]->m_removed(channel->m_selection, handle, message, 1);
            if (!result && removed == 1)
                result = 1;
        }
    }
    return result;
}

unsigned tmcRemoveEntry(TmcData *data, unsigned channel, unsigned list, unsigned index, int notify)
{
    TmcMessageData message;
    unsigned result = 0;
    int found;
    TmcChannel *source;
    unsigned short *link;
    TmcDataMessage *entry;
    if (notify) {
        if (tmcUnpackMessage(data, channel, index, list, &message) >= 0) {
            if (tmcMessageRemoved(data, (((index << 6) | channel) << 4) | list, &message) == 1)
                result = 0x4000;
        }
    }
    found = 0;
    source = &data->m_channels[channel];
    link = &source->m_lists[list];
    if (*link == index) {
        entry = &data->m_messages[index];
        *link = entry->m_next;
        found = 1;
    } else {
        TmcDataMessage *previous;
        entry = &data->m_messages[index];
        for (previous = &data->m_messages[*link]; previous->m_next; previous = &data->m_messages[previous->m_next]) {
            if (previous->m_next == index) {
                previous->m_next = entry->m_next;
                found = 1;
                break;
            }
        }
    }
    if (found) {
        if (data->m_lastFree)
            data->m_messages[data->m_lastFree].m_next = index;
        else
            data->m_free = index;
        data->m_lastFree = index;
        entry->m_next = 0;
        if (data->m_used)
            data->m_used--;
        result |= 1 << list;
    }
    return result;
}

unsigned tmcRemoveMessage(TmcData *data, unsigned channel, unsigned list, unsigned index, TmcMessageData *message,
                          unsigned *changes)
{
    unsigned unused;
    const TmcDataMessage *entry;
    int notify;
    if (!changes) {
        unused = 0;
        changes = &unused;
    }
    notify = 1;
    if (message) {
        const int removed = tmcMessageRemoved(data, (((index << 6) | channel) << 4) | list, message);
        notify = 0;
        if (removed == 1)
            *changes |= 0x4000;
    }
    entry = &data->m_messages[index];
    do {
        const unsigned next = entry->m_next;
        *changes |= tmcRemoveEntry(data, channel, list, index, notify);
        index = next;
        if (!index)
            break;
        entry = &data->m_messages[index];
        notify = 0;
    } while (!isFirstPart(entry));
    return index;
}

unsigned tmcClearList(TmcData *data, unsigned channel, unsigned list)
{
    TmcMessageData message;
    TmcChannel *const entry = &data->m_channels[channel];
    unsigned result;
    unsigned index = entry->m_lists[list];
    if (index) {
        if (isGroupList(list)) {
            result = 1 << list;
            do {
                index = tmcRemoveMessage(data, channel, list, index, 0, 0);
            } while (index);
        } else {
            unsigned count = 0;
            unsigned last;
            TmcDataMessage *lastMessage;
            result = 1 << list;
            if (isSingleList(list)) {
                do {
                    count++;
                    tmcUnpackSingle(data, channel, index, &message);
                    tmcMessageRemoved(data, (((index << 6) | channel) << 4) | list, &message);
                    last = index;
                    lastMessage = &data->m_messages[index];
                    index = lastMessage->m_next;
                } while (index);
                lastMessage->m_next = 0;
            } else {
                do {
                    last = index;
                    lastMessage = &data->m_messages[index];
                    index = lastMessage->m_next;
                    count++;
                } while (index);
                lastMessage->m_next = 0;
            }
            if (data->m_lastFree)
                data->m_messages[data->m_lastFree].m_next = entry->m_lists[list];
            else
                data->m_free = entry->m_lists[list];
            data->m_lastFree = last;
            if (data->m_used > count)
                data->m_used -= count;
            else
                data->m_used = 0;
        }
        entry->m_lists[list] = 0;
        return result;
    }
    return 0;
}

unsigned tmcClearLists(TmcData *data, unsigned channel)
{
    unsigned result = 0;
    int list;
    for (list = 0; list < TMC_MAX_LISTS; list++)
        result |= tmcClearList(data, channel, list);
    return result;
}

static __inline__ void freeChannels(TmcData *data)
{
    int removed = 0;
    int pass;
    unsigned i;
    for (i = 0; i < TMC_MAX_CHANNELS; i++) {
        TmcChannel *const channel = &data->m_channels[i];
        if (channel->m_id > 0
            && (tmcHasTable(channel->m_kind, channel->m_decoder.m_country, channel->m_decoder.m_table) <= 0
                || !(channel->m_selection & tmcDataSelection()))) {
            removed++;
            tmcClearLists(data, i);
            memset(channel, 0, sizeof(*channel));
        }
    }
    if (removed)
        return;
    removed = 2;
    for (pass = 0; pass < removed; pass++) {
        int oldest = -1;
        int oldestTime = 0;
        for (i = 0; i < TMC_MAX_CHANNELS; i++) {
            const TmcChannel *const channel = &data->m_channels[i];
            if (channel->m_id <= 0)
                return;
            if (!pass) {
                int used = 0;
                unsigned list;
                for (list = 0; list < 10; list++)
                    used = used || channel->m_lists[s_messageLists[list]];
                if (used > 0)
                    continue;
            }
            if (oldest < 0 || channel->m_updateTime < oldestTime) {
                oldestTime = channel->m_updateTime;
                oldest = i;
            }
        }
        if (oldest >= 0) {
            tmcClearLists(data, oldest);
            memset(&data->m_channels[oldest], 0, sizeof(TmcChannel));
            return;
        }
    }
}

int tmcFindChannel(TmcData *data, int create, int kind, const TmcChannelKey *decoder, const TmcChannelKey *source)
{
    unsigned i;
    unsigned attempt;
    if (!source)
        source = decoder;
    for (i = 0; i < TMC_MAX_CHANNELS; i++) {
        const TmcChannel *const channel = &data->m_channels[i];
        if (channel->m_id > 0 && isEqual(channel->m_decoder.m_country, source->m_country)
            && isEqual(channel->m_decoder.m_service, source->m_service)
            && isEqual(channel->m_decoder.m_table, source->m_table)
            && (isEqual((unsigned short)channel->m_decoder.m_programme, (unsigned short)source->m_programme)
                || channel->m_source.m_table)
            && channel->m_kind == kind)
            goto found;
    }
    if (create) {
    for (attempt = 0; attempt <= 1; attempt++) {
        for (i = 0; i < TMC_MAX_CHANNELS; i++) {
            TmcChannel *const channel = &data->m_channels[i];
            if (channel->m_id <= 0) {
                int time;
                memset(channel, 0, sizeof(*channel));
                memcpy(&channel->m_decoder, source, sizeof(channel->m_decoder));
                memcpy(&channel->m_source, decoder, sizeof(channel->m_source));
                channel->m_kind = kind;
                time = tmcDataTime();
                channel->m_timeOffset = 0;
                channel->m_updateTime = time;
                channel->m_messageTime = time;
                channel->m_lastTime = 0;
                channel->m_known = tmcHasUsableTable(channel->m_decoder.m_country, channel->m_decoder.m_table);
                switch (tmcTableNature(channel->m_decoder.m_country, channel->m_decoder.m_table)) {
                case 2:
                case 3:
                    channel->m_directional = 1;
                    break;
                default:
                    channel->m_directional = 0;
                    break;
                }
                return i;
            }
        }
        if (!attempt)
            freeChannels(data);
    }
    }
    return -1;
found:
    return i;
}


static __inline__ void setKey(TmcChannelKey *key, int country, int service, int table)
{
    key->m_table = table;
    key->m_service = service;
    key->m_country = country;
    *(short *)&key->m_programme = -1;
}

static __inline__ int isStarted(void)
{
    return s_dataState > 0;
}

static __inline__ int allocateChannel(TmcData *data, int kind, int country, int service, int table,
                                      unsigned selection, const TmcChannelKey *source)
{
    TmcChannelKey decoder;
    int index;
    short result;
    if (!data)
        return -1;
    setKey(&decoder, country, service, table);
    if (!source)
        source = &decoder;
    if (tmcHasTable(kind, source->m_country, source->m_table) <= 0)
        return 0;
    if (!isStarted())
        return -2;
    index = tmcFindChannel(data, 1, kind, &decoder, source);
    result = -3;
    if (index >= 0) {
        TmcChannel *const channel = &data->m_channels[index];
        if (channel->m_id > 0) {
            if (selection && channel->m_selection != selection)
                tmcTrace(&tmcTraceError, s_selectionMismatch, channel->m_selection, selection);
            result = channel->m_id;
        } else if (selection) {
            result = data->m_lastId + 1;
            if (result <= 0)
                result = 1;
            data->m_lastId = result;
            channel->m_selection = selection;
            result = (result << 6) | index;
            channel->m_id = result;
            tmcTraceChannel(index, channel, s_allocated);
        }
    }
    return result;
}

short tmcAllocateChannel(int kind, int country, int service, int table, unsigned selection, const TmcChannelKey *source)
{
    return allocateChannel(s_data, kind, country, service, table, selection, source);
}

int tmcChannelIdOf(TmcData *data, int kind, int country, int service, int table, const TmcChannelKey *const source)
{
    TmcChannelKey decoder;
    int index;
    short result;
    if (!data)
        return -1;
    setKey(&decoder, country, service, table);
    result = 0;
    index = tmcFindChannel(data, 0, kind, &decoder, source);
    if (index >= 0)
        result = data->m_channels[index].m_id;
    return result;
}

int tmcChannelId(int kind, int country, int service, int table, const TmcChannelKey *source)
{
    int result;
    if (!isReady()) {
        result = -2;
    } else {
        TmcData *const data = s_data;
        result = tmcChannelIdOf(data, kind, country, service, table, source);
    }
    return result;
}

unsigned tmcExpireList(TmcData *data, unsigned channel, int age, unsigned list)
{
    TmcChannel *const entry = &data->m_channels[channel];
    unsigned result = 0;
    int time;
    unsigned index;
    int notify;
    if (entry->m_id <= 0)
        return 0;
    time = tmcChannelTime(data, channel);
    index = entry->m_lists[list];
    if (!index)
        return 0;
    notify = isSingleList(list) || isGroupList(list);
    while (index) {
        const TmcDataMessage *const message = &data->m_messages[index];
        const unsigned next = message->m_next;
        if (time - message->m_time > age)
            result |= tmcRemoveEntry(data, channel, list, index, notify);
        index = next;
    }
    return result;
}

unsigned tmcExpireLists(TmcData *data, int exceptChannel, int age, unsigned list)
{
    unsigned result = 0;
    unsigned i;
    for (i = 0; i < TMC_MAX_CHANNELS; i++) {
        if (exceptChannel >= 0 && i == exceptChannel)
            continue;
        if (data->m_channels[i].m_id > 0)
            result |= tmcExpireList(data, i, age, list);
    }
    return result;
}
