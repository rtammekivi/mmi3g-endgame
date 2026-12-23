/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-exceptions -fno-rtti */
#include "tmcData.h"

enum {
    TMC_EVENT_CANCEL = 2047,
    TMC_LOCATION_ALL = 0xffff,
    TMC_LOCATION_FOREIGN_FIRST = 0xfc00,
    TMC_LOCATION_FOREIGN_LAST = 0xfffc,
    TMC_LIST_FOREIGN = 10,
    TMC_LIST_COUNTRY = 11,
    TMC_CHANGE_CANCELLED = 0x2000
};

extern const int s_locationLists[4] __asm__("d_09427fd4");
extern const int s_groupLists[6] __asm__("d_09427fe4");
extern const char s_nextCondition[] __asm__("s_09428620");
extern const char s_dataSource[] __asm__("s_0942843c");

int assertionFailed(const char *condition, const char *file, const char *function, int line) __asm__("FUN_08e787bc");
unsigned tmcCancelMessages(TmcData *data, unsigned channel, const TmcMessageData *message, unsigned keptIndex)
    __asm__("FUN_0825342c");

static inline int isSpoken(const TmcDataFlags *flags)
{
    return *(const unsigned *)flags & 8;
}

static inline int cancelsEvents(const TmcMessageData *message)
{
    int i;
    for (i = message->m_flags.m_eventIndex; i >= 0; i--) {
        if (message->m_events[i].m_event == TMC_EVENT_CANCEL)
            return 1;
    }
    return 0;
}

static inline bool areSet(bool first, bool second)
{
    return first & second;
}

static inline int isForeignList(const unsigned list)
{
    return list >= TMC_LIST_FOREIGN && list <= TMC_LIST_COUNTRY;
}

static inline int isForeign(const unsigned location)
{
    if (location < TMC_LOCATION_FOREIGN_FIRST)
        return 0;
    if (location > TMC_LOCATION_FOREIGN_LAST)
        return 0;
    return 1;
}

static inline int sharesClass(const TmcDataFlags *first, const TmcDataFlags *second)
{
    return (first->m_classes & second->m_classes) != 0;
}

static inline int isNamed(const TmcDataMessage *stored, const TmcDataFlags *flags)
{
    if (!stored->m_next)
        assertionFailed(s_nextCondition, s_dataSource, 0, 4764);
    return flags->m_country == (stored->m_location >> 6 & 15) && flags->m_table == (stored->m_location & 63);
}

static inline unsigned foreignLocation(const TmcDataMessage *stored)
{
    return (stored->m_event & 0xfff) << 4 | (stored->m_location >> 12 & 15);
}

unsigned tmcCancelMessages(TmcData *data, unsigned channel, const TmcMessageData *message, unsigned keptIndex)
{
    TmcMessageData unpacked;
    unsigned result;
    int singleList;
    TmcDataFlags flags;
    unsigned i;
    TmcChannel *const entry = &data->m_channels[channel];
    int isEveryLocation = 0;
    int isEveryEvent = 0;
    int isEveryDirection = 0;
    bool isSameTable;
    int groupList;
    unsigned index;
    unsigned next;
    result = 0;
    const int cancelled = cancelsEvents(message);
    const unsigned location = message->m_location;
    const int isAll = message->m_location == TMC_LOCATION_ALL;

    if (cancelled & isAll) {
        isEveryLocation = 1;
        isEveryEvent = 1;
        isEveryDirection = 1;
        result |= TMC_CHANGE_CANCELLED;
        keptIndex = 0;
    } else if (cancelled) {
        isEveryEvent = 1;
        isEveryDirection = 1;
        result |= TMC_CHANGE_CANCELLED;
        keptIndex = 0;
    } else if (message->m_flags.m_spoken & isAll) {
        isEveryLocation = 1;
        isEveryDirection = 1;
        result |= TMC_CHANGE_CANCELLED;
        keptIndex = 0;
    } else if (isSpoken(&message->m_flags)) {
        result |= TMC_CHANGE_CANCELLED;
    }

    isSameTable = false;
    if (entry->m_decoder.m_country == message->m_flags.m_country && entry->m_decoder.m_table == message->m_flags.m_table)
        isSameTable = true;
    groupList = s_groupLists[message->m_location & 3];
    for (i = 0; i < 6; i++) {
        const int list = s_groupLists[i];
        if (isEveryLocation || areSet(groupList == list, isSameTable) || isForeignList(list)) {
            index = entry->m_lists[list];
            while (index) {
                const TmcDataMessage *stored = &data->m_messages[index];
                bool isMatching = isEveryLocation;
                if (!isMatching) {
                    if (isForeign(stored->m_location)) {
                        if (isNamed(stored, &message->m_flags)) {
                            stored = &data->m_messages[stored->m_next];
                            if (foreignLocation(stored) == location)
                                isMatching = true;
                        }
                    } else if (isSameTable && stored->m_location == location) {
                        isMatching = true;
                    }
                }
                if (isMatching) {
                    next = tmcUnpackGroups(data, channel, index, list, &unpacked);
                    if ((isEveryDirection || unpacked.m_flags.m_direction == message->m_flags.m_direction)
                        && (isEveryEvent || sharesClass(&unpacked.m_flags, &message->m_flags))) {
                        result |= 1 << list;
                        tmcRemoveMessage(data, channel, list, index, &unpacked, &result);
                    }
                    index = next;
                } else {
                    index = tmcSkipContinuations(data, index);
                }
            }
        }
    }

    if (isEveryLocation | isSameTable) {
        const int *lists = s_locationLists;
        unsigned count = 4;
        if (!isEveryLocation) {
            singleList = s_locationLists[location & 3];
            lists = &singleList;
            count = 1;
        }
        while (count--) {
            const int list = *lists++;
            index = entry->m_lists[list];
            while (index) {
                const TmcDataMessage *stored = &data->m_messages[index];
                next = stored->m_next;
                if (index != keptIndex && (isEveryLocation || stored->m_location == location)
                    && (isEveryDirection || (stored->m_event >> 14 & 1) == message->m_flags.m_direction)) {
                    if (!isEveryEvent) {
                        const unsigned event = stored->m_event;
                        flags.m_classes = 0;
                        tmcSetEventClass(event & 0x7ff, &flags);
                    }
                    if (isEveryEvent || sharesClass(&flags, &message->m_flags))
                        result |= tmcRemoveEntry(data, channel, list, index, 1);
                }
                index = next;
            }
        }
    }
    return result;
}
