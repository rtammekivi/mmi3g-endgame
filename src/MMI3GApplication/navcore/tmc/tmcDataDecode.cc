/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
#include "tmcData.h"
#include "tmcJobs.h"

int distance(int value) __asm__("FUN_08049574");

enum {
    TMC_LOCATION_FOREIGN_FIRST = 0xfc00,
    TMC_LOCATION_FOREIGN_LAST = 0xfffc,
    TMC_LIST_CURRENT = 0,
    TMC_LIST_SINGLES = 5,
    TMC_LIST_GROUP_FIRST = 6,
    TMC_LIST_GROUP_LAST = 9,
    TMC_LIST_FOREIGN = 10,
    TMC_LIST_PENDING = 11,
    TMC_LIST_GROUPS = 12,
    TMC_MAX_PARTS = 5,
    TMC_MAX_PART_DELAY = 16,
    TMC_CHANGE_PROCESSED = 0x1000,
    TMC_CHANGE_CANCELLED = 0x2000,
    TMC_CHANGE_ADDED = 0x4000
};

enum {
    TMC_GROUPS_DIFFERENT,
    TMC_GROUPS_LONGER,
    TMC_GROUPS_SHORTER,
    TMC_GROUPS_EQUAL,
    TMC_GROUPS_CHANGED
};

extern const int s_locationLists[4] __asm__("d_09427fd4");
extern const int s_groupLists[6] __asm__("d_09427fe4");
extern const char s_short[] __asm__("s_094287bc");
extern const char s_complete[] __asm__("s_09428314");
extern const char s_groupCount[] __asm__("s_094287c8");
extern const char s_notEqual[] __asm__("s_094287e4");
extern const char s_deletingOld[] __asm__("s_094287fc");
extern const char s_updatingOld[] __asm__("s_09428814");
extern const char s_illegalComparison[] __asm__("s_09428830");
extern const char s_outOfTime[] __asm__("s_09428858");
extern const char s_ignored[] __asm__("s_0942887c");
extern const char s_foreignTable[] __asm__("s_09428890");
extern const char s_storingNew[] __asm__("s_094288b4");
extern const char s_storingPending[] __asm__("s_094288c8");
extern const char s_unexpectedGroups[] __asm__("s_094288e0");

int tmcIsEmptyMessage(const TmcMessageData *message) __asm__("FUN_08250d54");
unsigned tmcCancelMessages(TmcData *data, unsigned channel, const TmcMessageData *message, unsigned keptIndex)
    __asm__("FUN_0825342c");
int tmcDecryptLocation(unsigned short programme, unsigned short location) __asm__("FUN_0825f39c");

static inline int areSet(bool first, bool second)
{
    return first & second;
}

static inline int isForeign(const unsigned location)
{
    if (location < TMC_LOCATION_FOREIGN_FIRST)
        return 0;
    if (location > TMC_LOCATION_FOREIGN_LAST)
        return 0;
    return 1;
}

static inline unsigned findMessage(const TmcData *data, unsigned index, unsigned kind, unsigned event,
                                   unsigned location)
{
    while (index) {
        const TmcDataMessage *const stored = &data->m_messages[index];
        if (stored->m_event == event && stored->m_location == location && stored->m_kind == kind)
            break;
        index = stored->m_next;
    }
    return index;
}

static inline int compareGroups(const TmcData *data, unsigned index, const TmcDataMessage *second)
{
    int equal = 0;
    const TmcDataMessage *first = &data->m_messages[index];
    for (;;) {
        if (first->m_kind != second->m_kind || *(const int *)&first->m_event != *(const int *)&second->m_event)
            return equal > 0 ? TMC_GROUPS_CHANGED : TMC_GROUPS_DIFFERENT;
        const unsigned firstNext = first->m_next;
        if (firstNext)
            first = &data->m_messages[firstNext];
        const unsigned secondNext = second->m_next;
        if (secondNext)
            second = &data->m_messages[secondNext];
        if ((!firstNext || (short)first->m_event < 0) && (!secondNext || (short)second->m_event < 0))
            return TMC_GROUPS_EQUAL;
        if (!firstNext)
            return TMC_GROUPS_LONGER;
        if (!secondNext)
            return TMC_GROUPS_SHORTER;
        equal++;
    }
}

static inline void setTime(TmcData *data, unsigned index, int time)
{
    data->m_messages[index].m_time = time;
}

static inline unsigned decodeGroups(TmcData *data, unsigned channel)
{
    TmcDataMessage *parts[TMC_MAX_PARTS];
    TmcMessageData message;
    unsigned changes;
    TmcChannel *const entry = &data->m_channels[channel];
    int ownList;
    unsigned index;
    unsigned i;
    int expected;
    unsigned next = entry->m_lists[TMC_LIST_GROUPS];
    if (!next)
        return 0;
    TmcDataMessage *stored = &data->m_messages[next];
    if (!tmcIsMessageKind(stored->m_kind) || (short)stored->m_event >= 0) {
        tmcRemoveEntry(data, channel, TMC_LIST_GROUPS, next, 0);
        return TMC_CHANGE_PROCESSED;
    }
    parts[0] = stored;
    index = next;
    const int kind = stored->m_kind & 7;
    next = stored->m_next;
    if (!next)
        return 0;
    stored = &data->m_messages[next];
    unsigned partKind = stored->m_kind;
    if (!tmcIsMessageKind(partKind) || (partKind & 7) != kind || (stored->m_event & 0xc000) != 0x4000
        || distance(stored->m_time - parts[0]->m_time) > TMC_MAX_PART_DELAY) {
        tmcRemoveEntry(data, channel, TMC_LIST_GROUPS, index, 0);
        return TMC_CHANGE_PROCESSED;
    }
    parts[1] = stored;
    int count = 2;
    int remaining = stored->m_event >> 12 & 3;
    expected = remaining + 2;
    while (remaining > 0) {
        next = stored->m_next;
        remaining--;
        if (!next) {
            if (distance(tmcDataTime() - parts[0]->m_time) <= TMC_MAX_PART_DELAY)
                return 0;
            break;
        }
        stored = &data->m_messages[next];
        partKind = stored->m_kind;
        if (!tmcIsMessageKind(partKind) || (partKind & 7) != kind || (stored->m_event & 0xc000)
            || (stored->m_event >> 12 & 3) != remaining
            || distance(stored->m_time - parts[0]->m_time) > TMC_MAX_PART_DELAY)
            break;
        parts[count++] = stored;
    }
    tmcTrace(&tmcTraceDebug, s_groupCount, expected, count, count != expected ? s_short : s_complete);
    count--;
    changes = TMC_CHANGE_PROCESSED;
    for (int part = 0; part <= count; part++) {
        parts[part]->m_kind = (parts[part]->m_kind & 0x18) | 1;
        parts[part]->m_time = parts[0]->m_time;
    }
    const unsigned partCount = count + 1;
    if (entry && !entry->m_source.m_table && entry->m_decoder.m_programme) {
        if (partCount > 1 && isForeign(parts[0]->m_location)) {
            unsigned mask = 0xfff;
            const int location = tmcDecryptLocation(entry->m_decoder.m_programme,
                                                    (parts[1]->m_event << 4) + (parts[1]->m_location >> 12));
            const unsigned short decrypted = location;
            if (decrypted == location) {
                parts[1]->m_event &= 0xf000;
                parts[1]->m_event |= decrypted >> 4;
                parts[1]->m_location &= mask;
                parts[1]->m_location |= (unsigned short)(decrypted << 12);
            }
        }
    }
    entry->m_lists[TMC_LIST_GROUPS] = parts[count]->m_next;
    parts[count]->m_next = 0;
    if (entry->m_lists[TMC_LIST_CURRENT])
        tmcClearList(data, channel, TMC_LIST_CURRENT);
    entry->m_lists[TMC_LIST_CURRENT] = index;
    stored = &data->m_messages[index];
    const int isForeignMessage = isForeign(parts[0]->m_location);
    ownList = isForeignMessage ? 0 : s_groupLists[parts[0]->m_location & 3];
    for (i = 0; i < 6; i++) {
        int isRemoved = 0;
        const int list = s_groupLists[i];
        if (areSet(list >= TMC_LIST_GROUP_FIRST && list <= TMC_LIST_GROUP_LAST, ownList != list))
            continue;
        next = entry->m_lists[list];
        if (!next)
            continue;
        do {
            next = findMessage(data, next, parts[0]->m_kind, parts[0]->m_event, parts[0]->m_location);
            if (!next)
                break;
            switch (compareGroups(data, next, stored)) {
            case TMC_GROUPS_DIFFERENT:
                tmcTrace(&tmcTraceInfo, s_notEqual, next);
                next = tmcSkipContinuations(data, next);
                break;
            case TMC_GROUPS_CHANGED:
                if (isForeignMessage) {
                    next = tmcSkipContinuations(data, next);
                } else {
                    changes |= 1 << list;
                    tmcRemoveMessage(data, channel, list, next, 0, &changes);
                    isRemoved = 1;
                }
                break;
            case TMC_GROUPS_LONGER:
                tmcTrace(&tmcTraceInfo, s_deletingOld, next);
                changes |= 1 << list;
                tmcRemoveMessage(data, channel, list, next, 0, &changes);
                isRemoved = 1;
                break;
            case TMC_GROUPS_SHORTER:
            case TMC_GROUPS_EQUAL:
                tmcTrace(&tmcTraceInfo, s_updatingOld, next);
                setTime(data, next, parts[0]->m_time);
                tmcClearList(data, channel, TMC_LIST_CURRENT);
                return changes;
            default:
                tmcTrace(&tmcTraceWarning, s_illegalComparison);
                next = tmcSkipContinuations(data, next);
                break;
            }
        } while (areSet(!isRemoved, next != 0));
        if (isRemoved)
            break;
    }
    tmcUnpackGroups(data, channel, index, TMC_LIST_CURRENT, &message);
    if (message.m_stopTime != -1 && message.m_time - message.m_stopTime > 0) {
        tmcTrace(&tmcTraceInfo, s_outOfTime);
        changes |= TMC_CHANGE_CANCELLED;
    } else if (tmcIsEmptyMessage(&message)) {
        changes |= TMC_CHANGE_CANCELLED;
        tmcTrace(&tmcTraceDebug, s_ignored);
    } else {
        changes |= tmcCancelMessages(data, channel, &message, 0);
    }
    if (changes >> 13 & 1) {
        tmcClearList(data, channel, TMC_LIST_CURRENT);
    } else {
        unsigned handle;
        if (message.m_flags.m_predefined)
            tmcTrace(&tmcTraceInfo, s_foreignTable, message.m_flags.m_country, entry->m_decoder.m_country,
                     message.m_flags.m_table, entry->m_decoder.m_table);
        if (message.m_startTime < 0 || message.m_startTime <= parts[0]->m_time) {
            const int list = message.m_flags.m_predefined ? TMC_LIST_FOREIGN : s_groupLists[message.m_location & 3];
            handle = tmcMoveMessage(data, channel, index, TMC_LIST_CURRENT, list);
            tmcTrace(&tmcTraceInfo, s_storingNew);
        } else {
            handle = tmcMoveMessage(data, channel, index, TMC_LIST_CURRENT, TMC_LIST_PENDING);
            message.m_flags.m_counted = 0;
            tmcTrace(&tmcTraceInfo, s_storingPending);
        }
        if (handle && tmcMessageAdded(data, handle, &message) == 1)
            changes |= TMC_CHANGE_ADDED;
    }
    return changes;
}

static inline int decodeAllGroups(TmcData *data, unsigned channel, int isUpdate)
{
    for (;;) {
        const unsigned changes = decodeGroups(data, channel);
        if (!(changes >> 12 & 1))
            return 0;
        if (!isUpdate && (changes >> 14 & 1))
            return 1;
    }
}

static inline unsigned messageHandle(unsigned index, unsigned channel, unsigned list)
{
    return (index << 6 | channel) << 4 | list;
}

static inline unsigned moveSingle(TmcData *data, unsigned channel, unsigned index, unsigned list)
{
    if (list == TMC_LIST_SINGLES)
        return messageHandle(index, channel, TMC_LIST_SINGLES);
    TmcChannel *const entry = &data->m_channels[channel];
    unsigned next = entry->m_lists[TMC_LIST_SINGLES];
    TmcDataMessage *moved;
    if (next == index) {
        moved = &data->m_messages[index];
        entry->m_lists[TMC_LIST_SINGLES] = moved->m_next;
    } else {
        TmcDataMessage *const wanted = &data->m_messages[index];
        while (next) {
            moved = &data->m_messages[next];
            next = moved->m_next;
            if (next == index) {
                moved->m_next = wanted->m_next;
                break;
            }
        }
        if (!next)
            return ~0u;
        moved = wanted;
    }
    moved->m_next = entry->m_lists[list];
    entry->m_lists[list] = next;
    return messageHandle(next, channel, list);
}

static inline int areAny(int first, int second)
{
    return first | second;
}

static inline int decodeSingles(TmcData *data, unsigned channel, int isUpdate)
{
    unsigned index = data->m_channels[channel].m_lists[TMC_LIST_SINGLES];
    while (index) {
        TmcMessageData message;
        const TmcDataMessage *const stored = &data->m_messages[index];
        const unsigned next = stored->m_next;
        const int kind = stored->m_kind;
        switch (kind) {
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15: {
            unsigned changes;
            tmcUnpackSingle(data, channel, index, &message);
            if (tmcIsEmptyMessage(&message))
                changes = TMC_CHANGE_CANCELLED;
            else
                changes = tmcCancelMessages(data, channel, &message, index);
            if (changes >> 13 & 1) {
                changes |= tmcRemoveEntry(data, channel, TMC_LIST_SINGLES, index, 0);
            } else {
                const unsigned handle = moveSingle(data, channel, index, s_locationLists[message.m_location & 3]);
                if (tmcMessageAdded(data, handle, &message) == 1)
                    changes |= TMC_CHANGE_ADDED;
            }
            if (!isUpdate && (changes >> 14 & 1))
                return 1;
            break;
        }
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            tmcTrace(&tmcTraceEvent, s_unexpectedGroups, kind, TMC_LIST_SINGLES);
        default:
            tmcRemoveEntry(data, channel, TMC_LIST_SINGLES, index, 0);
            break;
        }
        index = next;
    }
    return 0;
}

int tmcDecodeChannel(TmcData *data, unsigned channel, int isUpdate)
{
    int isAdded = decodeAllGroups(data, channel, isUpdate);
    if (areAny(isUpdate != 0, !isAdded))
        isAdded = decodeSingles(data, channel, isUpdate);
    return isAdded;
}
