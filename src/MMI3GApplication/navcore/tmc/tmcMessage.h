#ifndef TMCMESSAGE_H
#define TMCMESSAGE_H

typedef struct TmcMessageEvent {
    unsigned m_length;
    short m_quantifier;
    unsigned short m_code;
    int m_data;
} TmcMessageEvent;

typedef struct TmcMessage {
    int m_data[4];
    unsigned short m_location;
    short m_extent;
    union {
        unsigned m_bits;
        struct {
            unsigned m_reserved0 : 1;
            unsigned m_diversion : 1;
            unsigned m_reserved2 : 1;
            unsigned m_interRoad : 1;
            unsigned m_countryCode : 4;
            unsigned m_direction : 2;
            unsigned m_tableNumber : 6;
            unsigned m_urgent : 1;
            unsigned m_xUrgent : 1;
            unsigned m_spoken : 1;
            unsigned m_duration : 5;
            unsigned m_reserved24 : 2;
            unsigned m_lastEvent : 2;
            unsigned m_reserved28 : 4;
        };
    };
    int m_time;
    TmcMessageEvent m_events[4];
} TmcMessage;

static __inline__ unsigned locationOf(const TmcMessage *message)
{
    return message->m_location;
}

static __inline__ unsigned short eventCodeOf(const TmcMessage *message, int index)
{
    return message->m_events[index].m_code;
}

typedef struct TmcAffectedLocationTable {
    unsigned m_count;
    short m_locations[64];
    short m_flags[64];
} TmcAffectedLocationTable;

#endif
