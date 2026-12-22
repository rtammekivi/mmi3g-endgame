/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */
#include "tmcData.h"

typedef struct TmcCalendar {
    char m_reserved0[4];
    char m_day;
    char m_month;
    char m_year;
    char m_reserved7[9];
} TmcCalendar;

extern const char s_lastDays[] __asm__("s_09428ab4");
extern const char s_isActive __asm__("d_0987498b");

void currentCalendar(TmcCalendar *calendar) __asm__("FUN_08e84340");
int timeOfCalendar(const TmcCalendar *calendar) __asm__("FUN_08e8436c");
int isAdviceEvent(unsigned advice) __asm__("FUN_082645c4");
int isActiveGroup(unsigned group) __asm__("FUN_0824b568");

int tmcMessageDuration(int time, unsigned duration, int longLasting)
{
    if (longLasting) {
        switch (duration & 7) {
        case 0:
        case 1:
            return 900;
        case 2:
            return 1800;
        case 3:
            return 3600;
        case 4:
            return 7200;
        case 5:
            return 10800;
        case 6:
            return 14400;
        case 7:
            return 86400 - time % 86400;
        }
    } else {
        switch (duration & 7) {
        case 0:
            return 3600;
        case 1:
            return 7200;
        case 2:
            return 86400 - time % 86400;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            return 172800 - time % 86400;
        }
    }
    return 0;
}

int tmcMessageTime(int time, unsigned code)
{
    TmcCalendar calendar;
    int midnight = time / 86400 * 86400;
    if (code <= 95)
        return midnight + code * 900;
    if (midnight < time)
        midnight += 86400;
    if (code <= 200)
        return midnight + code * 3600 - 345600;
    currentCalendar(&calendar);
    if (code <= 231) {
        code -= 200;
        if ((int)code <= calendar.m_day) {
            if (++calendar.m_month > 12) {
                calendar.m_month = 1;
                calendar.m_year++;
            }
        }
        calendar.m_day = code;
    } else {
        int month;
        if (code > 255)
            code = 255;
        code -= 232;
        month = code / 2 + 1;
        if (!(code & 1))
            calendar.m_day = 15;
        else
            calendar.m_day = s_lastDays[code / 2];
        if (month <= calendar.m_month)
            calendar.m_year++;
        calendar.m_month = month;
        if (month == 2 && calendar.m_day == 28) {
            const short year = calendar.m_year + 1980;
            if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
                calendar.m_day = 29;
        }
    }
    return timeOfCalendar(&calendar);
}

void tmcCombineEvents(TmcMessageData *message)
{
    unsigned events[4];
    int changes = 0;
    const unsigned last = message->m_flags.m_eventIndex;
    unsigned i;
    if (last) {
        for (i = 0; i <= last; i++) {
            unsigned j;
            events[i] = tmcBaseEvent(message->m_events[i].m_event);
            for (j = 0; j < i; j++) {
                if (events[j] == events[i] && !message->m_events[i].m_speed && !message->m_events[j].m_speed) {
                    unsigned duration = message->m_events[j].m_duration + message->m_events[i].m_duration;
                    if (duration > 255999)
                        duration = 256000;
                    message->m_events[j].m_duration = duration;
                    message->m_events[i].m_event = 0;
                    events[i] = 0;
                    changes++;
                    break;
                }
            }
        }
    }
    if (!message->m_flags.m_spoken) {
        for (i = 0; i <= last; i++) {
            if (tmcEventInfo(message->m_events[i].m_event)->m_nature == 3) {
                message->m_events[i].m_event = 0;
                changes++;
            }
        }
    }
    if (changes) {
        unsigned count = 0;
        for (i = 0; i <= last; i++) {
            if (message->m_events[i].m_event) {
                if (count < i)
                    message->m_events[count] = message->m_events[i];
                count++;
            }
        }
        message->m_flags.m_eventIndex = 0;
        if (count > 1)
            message->m_flags.m_eventIndex = count - 1;
    }
}

int tmcInitialiseEvent(TmcDataEvent *entry, unsigned event, int number)
{
    short value;
    memset(entry, 0, sizeof(*entry));
    if (!tmcEventInfo(event)->m_nature)
        return 0;
    entry->m_event = event;
    entry->m_duration = 0;
    entry->m_speed = 0;
    entry->m_quantifier = 0;
    switch (tmcEventQuantifier(event, &value, 1, number)) {
    case 1:
        entry->m_duration = value;
        break;
    case 2:
    case 3:
        if (value > 639)
            entry->m_speed = value;
        break;
    case 4:
    case 5:
        break;
    case 6:
        entry->m_quantifier = value;
        break;
    }
    return 1;
}

static __inline__ int addCodedEvent(TmcMessageData *message, unsigned index, unsigned event)
{
    int result;
    unsigned baseEvent;
    const TmcEventInfo *info;
    tmcSetEventClass(event, &message->m_flags);
    if (tmcIsUnknownEvent(event))
        return 0;
    baseEvent = tmcBaseEvent(event);
    if (baseEvent != event && tmcIsUnknownEvent(baseEvent))
        return 0;
    info = tmcEventInfo(event);
    if (!info)
        return 0;
    result = 0;
    if (info->m_nature) {
        if (!tmcInitialiseEvent(&message->m_events[index], message->m_events[index].m_event,
                                message->m_flags.m_directional ? 2 : 1))
            return 0;
        message->m_flags.m_eventIndex = index;
        result = 1;
        if (isActiveGroup(info->m_group))
            message->m_flags.m_counted = 1;
        if (info->m_nature != 3)
            message->m_flags.m_spoken = 0;
    }
    if (info->m_urgency) {
        switch (info->m_urgency) {
        case 1:
            if (!message->m_flags.m_urgency)
                message->m_flags.m_urgency = 1;
            break;
        case 2:
            if (message->m_flags.m_urgency != 3)
                message->m_flags.m_urgency = 2;
            break;
        case 3:
            message->m_flags.m_urgency = 3;
            break;
        }
        if (info->m_spoken <= 1)
            message->m_flags.m_longLasting = 1;
        if (!info->m_diversion)
            message->m_flags.m_diversion = 0;
    }
    return result;
}

int tmcAddEvent(TmcMessageData *message, unsigned event, int first)
{
    unsigned index = 0;
    if (!first) {
        index = message->m_flags.m_eventIndex + 1;
        if (index > 3)
            return 0;
    }
    message->m_events[index].m_event = event;
    if (event - 2304 <= 255) {
        int result = 0;
        if (isAdviceEvent(event - 2304)) {
            message->m_events[index].m_duration = 0;
            message->m_events[index].m_event = event;
            message->m_events[index].m_quantifier = 0;
            message->m_events[index].m_speed = 0;
            message->m_flags.m_eventIndex = index;
            result = 1;
        }
        return result;
    }
    switch (event - 2048) {
    case 0:
    case 1:
        message->m_events[index].m_event = event;
        message->m_events[index].m_duration = 0;
        message->m_events[index].m_quantifier = 0;
        message->m_events[index].m_speed = 0;
        message->m_flags.m_eventIndex = index;
        message->m_flags.m_counted = 1;
        return 1;
    case 2:
    case 3:
        message->m_events[index].m_event = event;
        message->m_events[index].m_duration = 0;
        message->m_events[index].m_quantifier = 0;
        message->m_events[index].m_speed = 0;
        message->m_flags.m_eventIndex = index;
        return 1;
    }
    if (event > 2047)
        return 0;
    return addCodedEvent(message, index, event);
}

unsigned tmcUnpackSingle(TmcData *data, unsigned channel, unsigned index, TmcMessageData *message)
{
    const TmcDataMessage *const entry = &data->m_messages[index];
    const TmcChannel *const source = &data->m_channels[channel];
    tmcClearMessage(message);
    message->m_time = entry->m_time;
    message->m_flags.m_extent = (entry->m_event >> 11) & 7;
    message->m_flags.m_direction = (entry->m_event >> 14) & 1;
    message->m_flags.m_predefined = 0;
    message->m_flags.m_country = source->m_decoder.m_country;
    message->m_flags.m_table = source->m_decoder.m_table;
    message->m_location = entry->m_location;
    message->m_flags.m_directional = source->m_directional;
    message->m_flags.m_known = source->m_known;
    if ((short)entry->m_event < 0) {
        message->m_flags.m_cancel = 1;
        if (s_isActive)
            message->m_flags.m_counted = 1;
    }
    if (tmcAddEvent(message, entry->m_event & 0x7ff, 1)) {
        tmcCombineEvents(message);
        message->m_endTime = tmcMessageDuration(message->m_time, entry->m_kind & 7, message->m_flags.m_longLasting);
    } else {
        message->m_flags.m_urgency = 0;
    }
    return entry->m_next;
}

int tmcUnpackMessage(TmcData *data, unsigned channel, unsigned index, unsigned list, TmcMessageData *message)
{
    if (isSingleList(list))
        return tmcUnpackSingle(data, channel, index, message);
    if (isGroupList(list))
        return tmcUnpackGroups(data, channel, index, list, message);
    memset(message, 0, sizeof(*message));
    return -1;
}

int tmcExpandEvents(TmcMessageData *message)
{
    TmcDataEvent events[12];
    unsigned count = 0;
    unsigned i;
    int expanded = 0;
    if (!message)
        return -1;
    for (i = 0; i <= message->m_flags.m_eventIndex; i++) {
        const unsigned event = tmcBaseEvent(message->m_events[i].m_event);
        const unsigned *const parts = tmcEventParts(event);
        if (parts) {
            unsigned eventClass = 0;
            unsigned part;
            if (message->m_events[i].m_duration || message->m_events[i].m_speed || message->m_events[i].m_quantifier)
                eventClass = tmcEventClass(event);
            expanded++;
            for (part = 1; part <= (parts[0] & 15); part++) {
                TmcDataEvent *entry;
                if (count > 11)
                    return -1;
                entry = &events[count];
                entry->m_event = (parts[part] >> 4) & 0xfff;
                if (!tmcIsUnknownEvent(entry->m_event)) {
                    count++;
                    if (eventClass && eventClass == tmcEventClass(entry->m_event)) {
                        entry->m_duration = message->m_events[i].m_duration;
                        entry->m_speed = message->m_events[i].m_speed;
                        entry->m_quantifier = message->m_events[i].m_quantifier;
                        eventClass = 0;
                    } else {
                        entry->m_duration = 0;
                        entry->m_quantifier = 0;
                        entry->m_speed = 0;
                    }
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
