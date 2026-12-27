/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */
#include "tmcData.h"

extern const char s_isActive __asm__("d_0987498b");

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

struct SAcbsTime {
    signed char m_hundredths;
    signed char m_second;
    signed char m_minute;
    signed char m_hour;
    signed char m_day;
    signed char m_month;
    signed char m_year;
    signed char m_weekday;
    signed char m_zoneHours;
    signed char m_zoneMinutes;
    signed char m_summerMinutes;
    short m_extraMinutes;
};

extern const signed char s_monthDays[12] __asm__("d_09428ab4");
void setTimeFromSeconds(SAcbsTime *time, int seconds) __asm__("FUN_08e84340");
int getSeconds(const SAcbsTime *time) __asm__("FUN_08e8436c");

int tmcMessageTime(int time, unsigned code)
{
    SAcbsTime date;
    int midnight = time / 86400 * 86400;
    if (code <= 95)
        return midnight + code * 900;
    if (midnight < time)
        midnight += 86400;
    if (code <= 200)
        return midnight + code * 3600 - 345600;
    setTimeFromSeconds(&date, midnight);
    if (code <= 231) {
        code -= 200;
        if ((int)code <= date.m_day) {
            date.m_month++;
            if (date.m_month > 12) {
                date.m_month = 1;
                date.m_year++;
            }
        }
        date.m_day = code;
    } else {
        if (code > 255)
            code = 255;
        code -= 232;
        {
            int month = code / 2 + 1;
            if (!(code & 1))
                date.m_day = 15;
            else
                date.m_day = s_monthDays[code >> 1];
            if (!(month > date.m_month))
                date.m_year++;
            date.m_month = month;
            if (month == 2 && date.m_day == 28) {
                short year = date.m_year + 1980;
                if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
                    date.m_day = 29;
            }
        }
    }
    return getSeconds(&date);
}

void tmcCombineEvents(TmcMessageData *message)
{
    unsigned codes[4];
    unsigned removed = 0;
    unsigned last = message->m_flags.m_eventIndex;
    unsigned i;
    unsigned j;
    if (last) {
        for (i = 0; i <= last; i++) {
            codes[i] = tmcBaseEvent(message->m_events[i].m_event);
            for (j = 0; j < i; j++) {
                if (codes[j] == codes[i] && !message->m_events[i].m_speed && !message->m_events[j].m_speed) {
                    unsigned duration = message->m_events[j].m_duration + message->m_events[i].m_duration;
                    if (duration > 255999)
                        duration = 256000;
                    message->m_events[j].m_duration = duration;
                    message->m_events[i].m_event = 0;
                    codes[i] = 0;
                    removed++;
                    break;
                }
            }
        }
    }
    if (!message->m_flags.m_spoken) {
        for (i = 0; i <= last; i++) {
            if (tmcEventInfo(message->m_events[i].m_event)->m_nature == 3) {
                message->m_events[i].m_event = 0;
                removed++;
            }
        }
    }
    if (removed) {
        j = 0;
        for (i = 0; i <= last; i++) {
            if (message->m_events[i].m_event) {
                if (j < i)
                    message->m_events[j] = message->m_events[i];
                j++;
            }
        }
        message->m_flags.m_eventIndex = 0;
        if (j > 1)
            message->m_flags.m_eventIndex = j - 1;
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

static __inline__ void storePlainEvent(TmcMessageData *message, unsigned index, unsigned event)
{
    message->m_events[index].m_event = event;
    message->m_events[index].m_duration = 0;
    message->m_events[index].m_quantifier = 0;
    message->m_events[index].m_speed = 0;
    message->m_flags.m_eventIndex = index;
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
        const int number = message->m_flags.m_directional ? 2 : 1;
        if (!tmcInitialiseEvent(&message->m_events[index], message->m_events[index].m_event, number))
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
            message->m_events[index].m_speed = 0;
            message->m_events[index].m_quantifier = 0;
            message->m_flags.m_eventIndex = index;
            result = 1;
        }
        return result;
    }
    if (event - 2048 <= 3) {
        switch (event - 2048) {
        case 0:
        case 1:
            storePlainEvent(message, index, event);
            message->m_flags.m_counted = 1;
            break;
        case 2:
        case 3:
            storePlainEvent(message, index, event);
            break;
        }
        return 1;
    }
    return event > 2047 ? 0 : addCodedEvent(message, index, event);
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
