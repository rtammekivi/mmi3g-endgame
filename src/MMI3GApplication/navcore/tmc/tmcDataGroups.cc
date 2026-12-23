/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
#include "tmcData.h"
#include "tmcJobs.h"

enum {
    TMC_LOCATION_FOREIGN_FIRST = 0xfc00,
    TMC_LOCATION_FOREIGN_LAST = 0xfffc,
    TMC_LIST_PENDING = 11,
    TMC_LABEL_BITS = 4,
    TMC_CONTINUATION_BITS = 28
};

enum {
    TMC_LABEL_DURATION,
    TMC_LABEL_CONTROL,
    TMC_LABEL_LENGTH,
    TMC_LABEL_SPEED,
    TMC_LABEL_QUANTIFIER,
    TMC_LABEL_SUPPLEMENT = 6,
    TMC_LABEL_START,
    TMC_LABEL_STOP,
    TMC_LABEL_EVENT,
    TMC_LABEL_SEPARATOR = 14
};

extern const char s_isActive __asm__("d_0987498b");
extern const char s_noGroups[] __asm__("s_094284b4");
extern const char s_notFirstGroup[] __asm__("s_094284d4");
extern const char s_foreignEnd[] __asm__("s_09428500");
extern const char s_foreignNoSecondGroup[] __asm__("s_09428510");

int tmcLabelSize(unsigned label) __asm__("FUN_08250ec8");

static inline int isForeign(const unsigned location)
{
    if (location < TMC_LOCATION_FOREIGN_FIRST)
        return 0;
    if (location > TMC_LOCATION_FOREIGN_LAST)
        return 0;
    return 1;
}

static inline unsigned payload(const TmcDataMessage *stored)
{
    return stored->m_event << 16 | stored->m_location;
}

static inline unsigned codedLength(unsigned code)
{
    if (!code)
        return 101;
    if (code <= 10)
        return code;
    if (code <= 15)
        return code * 2 - 10;
    return code * 5 - 55;
}

unsigned tmcUnpackGroups(TmcData *data, unsigned channel, unsigned index, int list, TmcMessageData *message)
{
    int lastEvent = -1;
    int duration = -1;
    int diversions = 0;
    int longLastings = 0;
    int spokens = 0;
    int urgency = 0;
    int isFirst = 1;
    int lowBits;
    int highBits;
    tmcClearMessage(message);
    const TmcDataMessage *stored = &data->m_messages[index];
    const TmcChannel *const source = &data->m_channels[channel];
    if (!tmcIsMessageKind(stored->m_kind)) {
        tmcTrace(&tmcTraceWarning, s_noGroups);
        return 0;
    }
    if ((short)stored->m_event >= 0) {
        tmcTrace(&tmcTraceWarning, s_notFirstGroup);
        return 0;
    }
    message->m_time = stored->m_time;
    message->m_flags.m_extent = stored->m_event >> 11 & 7;
    message->m_flags.m_direction = stored->m_event >> 14 & 1;
    message->m_flags.m_directional = source->m_directional;
    message->m_flags.m_known = source->m_known;
    if (tmcAddEvent(message, stored->m_event & 0x7ff, 1)) {
        isFirst = 0;
        lastEvent = message->m_flags.m_eventIndex;
    }
    if (isForeign(stored->m_location)) {
        message->m_flags.m_predefined = 1;
        message->m_flags.m_country = stored->m_location >> 6 & 15;
        message->m_flags.m_table = stored->m_location & 63;
        index = stored->m_next;
        if (!index) {
            tmcTrace(&tmcTraceEvent, s_foreignEnd);
            return 0;
        }
        stored = &data->m_messages[index];
        if ((stored->m_event & 0xc000) != 0x4000) {
            tmcTrace(&tmcTraceEvent, s_foreignNoSecondGroup);
            return 0;
        }
        highBits = 0;
        message->m_location = (stored->m_event & 0xfff) << 4 | (stored->m_location >> 12 & 15);
        lowBits = 12;
    } else {
        message->m_flags.m_predefined = 0;
        message->m_flags.m_country = source->m_decoder.m_country;
        message->m_flags.m_table = source->m_decoder.m_table;
        message->m_location = stored->m_location;
        index = stored->m_next;
        highBits = 12;
        lowBits = 16;
    }
    if (index) {
        unsigned length = 0;
        int last;
        unsigned value;
        int bits;
        stored = &data->m_messages[index];
        if (highBits) {
            bits = highBits + 16;
            value = payload(stored);
            value <<= 16 - highBits;
        } else {
            bits = lowBits;
            value = stored->m_location;
            value <<= 32 - lowBits;
        }
        index = stored->m_next;
        for (;;) {
            int needed = TMC_LABEL_BITS;
            unsigned label = 0;
            unsigned content;
            for (;;) {
                if (bits >= needed) {
                    label = label << needed | value >> (32 - needed);
                    bits -= needed;
                    value <<= needed;
                    break;
                }
                if (bits) {
                    label = label << bits | value >> (32 - bits);
                    needed -= bits;
                }
                if (!index)
                    goto finished;
                const TmcDataMessage *const next = &data->m_messages[index];
                value = next->m_event;
                if (value >> 15 & 1)
                    goto finished;
                index = next->m_next;
                value = (value << 16 | next->m_location) << 4;
                bits = TMC_CONTINUATION_BITS;
            }
            const int size = tmcLabelSize(label);
            if (size < 0)
                goto finished;
            if (size == 0) {
                content = 0;
            } else {
                needed = size;
                content = 0;
                for (;;) {
                    if (bits >= needed) {
                        bits -= needed;
                        content = content << needed | value >> (32 - needed);
                        value <<= needed;
                        break;
                    }
                    if (bits) {
                        content = content << bits | value >> (32 - bits);
                        needed -= bits;
                    }
                    if (!index)
                        goto finished;
                    const TmcDataMessage *const next = &data->m_messages[index];
                    value = next->m_event;
                    if (value >> 15 & 1)
                        goto finished;
                    index = next->m_next;
                    value = (value << 16 | next->m_location) << 4;
                    bits = TMC_CONTINUATION_BITS;
                }
            }
            switch (label) {
            case TMC_LABEL_DURATION:
                if (!content)
                    goto finished;
                duration = content;
                break;
            case TMC_LABEL_CONTROL:
                switch (content) {
                case 0:
                    urgency++;
                    break;
                case 1:
                    urgency--;
                    break;
                case 2:
                    diversions++;
                    break;
                case 3:
                    longLastings++;
                    break;
                case 4:
                    spokens++;
                    break;
                case 5:
                    message->m_flags.m_cancel = 1;
                    if (s_isActive)
                        message->m_flags.m_counted = 1;
                    break;
                case 6:
                    message->m_flags.m_extent += 8;
                    break;
                case 7:
                    message->m_flags.m_extent += 16;
                    break;
                }
                break;
            case TMC_LABEL_LENGTH: {
                const unsigned kilometres = codedLength(content);
                last = message->m_flags.m_eventIndex;
                TmcDataEvent *const entry = &message->m_events[last];
                const TmcEventInfo *const info = tmcEventInfo(entry->m_event);
                if (!entry->m_duration && info->m_class == 1)
                    entry->m_duration = kilometres * 1000;
                else
                    length = kilometres;
                break;
            }
            case TMC_LABEL_SPEED:
                if (content >= 1 && content <= 26) {
                    if (tmcAddEvent(message, 0x800, isFirst)) {
                        isFirst = 0;
                        last = message->m_flags.m_eventIndex;
                        message->m_events[last].m_speed = content * 640;
                    }
                }
                break;
            case TMC_LABEL_QUANTIFIER:
                if (lastEvent >= 0) {
                    const unsigned kind = tmcEventKind(message->m_events[lastEvent].m_event);
                    if (!content)
                        content = 32;
                    switch (kind) {
                    case 5:
                        if (tmcAddEvent(message, 0x801, isFirst)) {
                            isFirst = 0;
                            last = message->m_flags.m_eventIndex;
                            message->m_events[last].m_speed = content * 640;
                        }
                        break;
                    case 6: {
                        last = message->m_flags.m_eventIndex;
                        if (!content)
                            message->m_events[last].m_quantifier = 4320;
                        else if (content <= 10)
                            message->m_events[last].m_quantifier = content * 5;
                        else if (content <= 21)
                            message->m_events[last].m_quantifier = content * 60 - 600;
                        else
                            message->m_events[last].m_quantifier = content * 360 - 7200;
                        break;
                    }
                    }
                    lastEvent = -1;
                }
                break;
            case TMC_LABEL_SUPPLEMENT:
                if (tmcAddEvent(message, content + 0x900, isFirst))
                    isFirst = 0;
                break;
            case TMC_LABEL_START:
                message->m_startTime = tmcMessageTime(message->m_time, content);
                break;
            case TMC_LABEL_STOP:
                message->m_stopTime = tmcMessageTime(message->m_time, content);
                break;
            case TMC_LABEL_EVENT: {
                const int isAdded = tmcAddEvent(message, content, isFirst);
                lastEvent = -1;
                if (isAdded) {
                    isFirst = 0;
                    last = message->m_flags.m_eventIndex;
                    TmcDataEvent *const entry = &message->m_events[last];
                    if (tmcEventInfo(entry->m_event)->m_class == 1 && (int)length > 0 && !entry->m_duration)
                        entry->m_duration = length * 1000;
                    lastEvent = last;
                }
                length = 0;
                break;
            }
            case TMC_LABEL_SEPARATOR:
                length = 0;
                break;
            }
        }
    }
finished:
    if (isFirst) {
        message->m_flags.m_urgency = 0;
        return 0;
    }
    if (diversions & 1)
        message->m_flags.m_diversion = !message->m_flags.m_diversion;
    if (longLastings & 1)
        message->m_flags.m_longLasting = !message->m_flags.m_longLasting;
    if (spokens & 1)
        message->m_flags.m_spoken = !message->m_flags.m_spoken;
    while (urgency > 0) {
        switch (message->m_flags.m_urgency) {
        case 1:
            message->m_flags.m_urgency = 2;
            break;
        case 2:
            message->m_flags.m_urgency = 3;
            break;
        case 3:
            message->m_flags.m_urgency = 1;
            break;
        default:
            message->m_flags.m_urgency = 1;
            break;
        }
        urgency--;
    }
    while (urgency < 0) {
        switch (message->m_flags.m_urgency) {
        case 3:
            message->m_flags.m_urgency = 2;
            break;
        case 2:
            message->m_flags.m_urgency = 1;
            break;
        case 1:
            message->m_flags.m_urgency = 3;
            break;
        default:
            message->m_flags.m_urgency = 1;
            break;
        }
        urgency++;
    }
    if (duration >= 0)
        message->m_endTime = tmcMessageDuration(message->m_time, duration, message->m_flags.m_longLasting);
    else if (!message->m_endTime)
        message->m_endTime = tmcMessageDuration(message->m_time, 0, message->m_flags.m_longLasting);
    tmcCombineEvents(message);
    if (list == TMC_LIST_PENDING)
        message->m_flags.m_counted = 0;
    return index;
}
