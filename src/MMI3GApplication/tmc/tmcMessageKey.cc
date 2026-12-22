/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface
#include "tmcStoredMessage.h"

struct STmcMessageKey {
    unsigned m_location : 16;
    unsigned m_table : 6;
    unsigned m_negative : 1;
    unsigned m_country : 4;
    unsigned m_extent : 5;
    unsigned m_events : 31;
    unsigned m_isRemote : 1;
};

struct STmcKeyWords {
    unsigned m_low;
    unsigned m_high;
};

union UTmcKey {
    unsigned long long m_key;
    STmcKeyWords m_words;
};

struct STmcLocation {
    int m_0;
    unsigned short m_type;
    int m_8[8];
};

extern signed char tmcExactDelays __asm__("d_0987498b");

void tmcGetMessageKey(STmcMessageKey *key, const STmcMessageData *message) __asm__("FUN_08264164");
void tmcGetMessageWeight(unsigned *weight, const STmcMessageData *message, unsigned length) __asm__("FUN_0826426c");
int tmcIsKeyLess(UTmcKey left, UTmcKey right) __asm__("FUN_082642f8");
int tmcHasVisibleEvent(const STmcMessageData *message) __asm__("FUN_08264a80");
int tmcIsVisibleEvent(const STmcEvent *event) __asm__("FUN_08264590");
int tmcFindLocation(int country, int table, unsigned short location, STmcLocation *result) __asm__("FUN_08277910");
int tmcIsArea(unsigned short type) __asm__("FUN_08275a24");
void tmcGetEventSet(const STmcMessageData *message, unsigned *events) __asm__("FUN_08255c0c");
int tmcQuantifierDelay(unsigned short quantifier) __asm__("FUN_0824b5a4");
int tmcKindDelay(int kind) __asm__("FUN_0824b63c");

void tmcGetMessageKey(STmcMessageKey *key, const STmcMessageData *message)
{
    int isArea = 0;
    if (message) {
        STmcMessageKey result = {0};
        STmcLocation location;
        if (!tmcFindLocation(message->m_country, message->m_table, message->m_location, &location))
            isArea = tmcIsArea(location.m_type);
        unsigned events;
        result.m_country = message->m_country;
        result.m_table = message->m_table;
        result.m_negative = isArea ? 0 : message->m_negative;
        result.m_extent = message->m_extent;
        result.m_location = message->m_location;
        tmcGetEventSet(message, &events);
        result.m_events = events;
        if (key)
            *key = result;
    }
}

static inline int isMissing(const STmcMessageData *message, unsigned *weight)
{
    return !message || !weight;
}

void tmcGetMessageWeight(unsigned *weight, const STmcMessageData *message, unsigned length)
{
    if (isMissing(message, weight))
        return;
    unsigned value = 0;
    if (message->m_hasDelay) {
        int delay = tmcMessageDelay(message, length);
        if (delay < 0) {
            delay = -delay;
            value = 1;
        }
        if (delay > 0xfffff)
            delay = 0xfffff;
        value <<= 20;
        value |= delay;
    }
    value <<= 1;
    value |= message->m_isClosed;
    value <<= 2;
    value |= message->m_urgency;
    value <<= 2;
    value |= message->m_lastEvent;
    value <<= 1;
    value |= 1;
    *weight = value;
}

int tmcIsKeyLess(UTmcKey left, UTmcKey right)
{
    left.m_words.m_high &= 0x80000000;
    right.m_words.m_high &= 0x80000000;
    return right.m_key > left.m_key;
}

static inline int eventDelay(const STmcEvent *event, unsigned length)
{
    if (!event)
        return 0;
    const STmcEventInfo *info = tmcEventInfo(event->m_code);
    if (!info)
        return 0;
    int saves = 0;
    switch (info->m_kind) {
    case 5:
    case 7:
    case 9 ... 15:
        saves = 1;
        break;
    }
    if (event->m_length)
        length = event->m_length;
    if (!length)
        length = 1000;
    else if (length > 100000)
        length = 100000;
    int delay = tmcQuantifierDelay(event->m_quantifier);
    if (delay <= 0 && (delay = tmcKindDelay(info->m_kind)) <= 0)
        delay = 0;
    else
        delay = delay * (length >> 3) >> 7;
    return saves ? (delay ? -delay : -1) : delay;
}

int tmcMessageDelay(const STmcMessageData *message, unsigned length)
{
    int result = 0;
    if (message && message->m_hasDelay) {
        int total = 0;
        int saves = 0;
        if (tmcExactDelays && message->m_isExact) {
            saves = 1;
            total = 1;
        }
        if (!length)
            length = 5000;
        unsigned i = 0;
        do {
            int delay = eventDelay(&message->m_events[i], length);
            if (delay < 0) {
                saves = 1;
                delay = -delay;
            }
            total += delay;
            i++;
        } while (i <= message->m_lastEvent);
        if (saves)
            return -total;
        result = total;
    }
    return result;
}

int tmcHasVisibleEvent(const STmcMessageData *message)
{
    if (message) {
        for (unsigned i = 0; i <= message->m_lastEvent; i++) {
            if (tmcIsVisibleEvent(&message->m_events[i]))
                return 1;
        }
    }
    return 0;
}
