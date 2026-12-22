/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "tmcData.h"
#include "tmcJobs.h"

extern const char s_getNext[] __asm__("s_09428698");
extern const char s_invalidChannel[] __asm__("s_094286cc");

static __inline__ int isFirstLists(const unsigned list)
{
    return list - 1 <= 3;
}

static __inline__ int isGroups(const unsigned list)
{
    return list - 6 <= 5;
}

static __inline__ int isDataReady(void)
{
    return s_dataState > 1;
}

static __inline__ int isMessageList(const unsigned list)
{
    return list >= 10 && list <= 11;
}

int tmcNextDataMessage(int id, int handle, TmcMessageData *message, const unsigned char *filters, unsigned count)
{
    TmcData *data;
    TmcChannel *channel;
    unsigned list;
    unsigned index;
    unsigned entry;
    int result;
    int isFound;
    tmcTrace(&tmcTraceDebug, s_getNext, id, handle, message, count);
    if (handle < 0)
        return -1;
    if (!message)
        return -5;
    data = s_data;
    if (!data)
        return -2;
    if (!isDataReady())
        return -3;
    list = handle & 15;
    index = ((unsigned)handle >> 4) & 63;
    entry = (handle >> 10) & 0x3fff;
    isFound = 0;
    for (;;) {
        int isHit = 0;
        result = 0;
        if (index >= TMC_MAX_CHANNELS) {
            tmcTrace(&tmcTraceWarning, s_invalidChannel, id, index);
            return -2008;
        }
        channel = &data->m_channels[index];
        do {
            if (channel->m_id != id) {
                if (isFound) {
                    result = -6;
                    break;
                }
                index++;
                list = 0;
                channel++;
                entry = 0;
                continue;
            }
            isFound = 1;
            if (!isFirstLists(list) && !isGroups(list)) {
                list = 0;
                entry = 0;
            }
            if (filters && !entry && !list
                && !tmcMatchesFilter(channel->m_decoder.m_country, channel->m_decoder.m_table, filters, count)) {
                entry = channel->m_lists[10];
                list = 10;
                if (entry) {
                    isHit = 1;
                    break;
                }
                index++;
                list = 0;
                channel++;
                continue;
            } else {
                if (!entry) {
                    if (list - 1 <= 2)
                        list++;
                    else if (list == 4)
                        list = 6;
                    else if (list - 6 <= 4)
                        list++;
                    else if (list == 11) {
                        index++;
                        list = 0;
                        channel++;
                        entry = 0;
                        continue;
                    } else
                        list = 1;
                    entry = channel->m_lists[list];
                    if (entry) {
                        isHit = 1;
                        break;
                    }
                    continue;
                } else if (isFirstLists(list)) {
                    entry = data->m_messages[entry].m_next;
                } else {
                    entry = tmcSkipContinuations(data, entry);
                }
            }
            if (entry) {
                isHit = 1;
                break;
            }
        } while (index < TMC_MAX_CHANNELS);
        if (!isHit)
            break;
        if (tmcUnpackMessage(data, index, entry, list, message) >= 0) {
            if (!filters || !isMessageList(list)
                || tmcMatchesFilter(message->m_flags.m_country, message->m_flags.m_table, filters, count)) {
                tmcExpandEvents(message);
                result = 1;
                break;
            }
        } else {
            result = -1;
            break;
        }
    }
    if (result < 0)
        return result;
    if (result == 0)
        return -4;
    return (((entry << 6) | index) << 4) | list;
}
