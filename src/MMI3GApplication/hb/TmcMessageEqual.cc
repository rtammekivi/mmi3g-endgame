/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct TextList {
    bool operator==(const TextList &other) const __asm__("FUN_081d7d04");

    int m_0[4];
};

struct IdList {
    bool operator==(const IdList &other) const __asm__("FUN_0860e960");

    int m_0[4];
};

struct EventList {
    bool operator==(const EventList &other) const __asm__("FUN_081481a8");

    int m_0[4];
};

struct TmcMessage {
    bool operator==(const TmcMessage &other) const __asm__("FUN_09050c30");

    int m_messageType;
    unsigned m_id;
    unsigned m_eventCode;
    CHBString m_roadNumber;
    CHBString m_direction;
    TextList m_texts;
    IdList m_iconIds;
    int m_isOnRoute;
    int m_isUrgent;
    int m_isRead;
    unsigned m_distance;
    unsigned m_length;
    unsigned m_speed;
    unsigned m_delay;
    unsigned m_duration;
    CHBString m_startLocation;
    CHBString m_endLocation;
    unsigned m_longitude;
    unsigned m_latitude;
    unsigned m_startTime;
    unsigned m_endTime;
    unsigned m_updateTime;
    CHBString m_areaName;
    unsigned m_areaId;
    CHBString m_countryName;
    int m_hasStart;
    int m_hasEnd;
    CHBString m_stationName;
    int m_isEncrypted;
    unsigned m_service;
    unsigned m_provider;
    CHBString m_providerName;
    unsigned char m_priority;
    CHBString m_comment;
    EventList m_events;
    CHBString m_phonemes;
    unsigned m_sequence;
};

bool TmcMessage::operator==(const TmcMessage &other) const
{
    return m_id == other.m_id
        && m_eventCode == other.m_eventCode
        && m_roadNumber == other.m_roadNumber
        && m_direction == other.m_direction
        && m_texts == other.m_texts
        && m_iconIds == other.m_iconIds
        && m_isOnRoute == other.m_isOnRoute
        && m_isUrgent == other.m_isUrgent
        && m_isRead == other.m_isRead
        && m_distance == other.m_distance
        && m_length == other.m_length
        && m_speed == other.m_speed
        && m_delay == other.m_delay
        && m_duration == other.m_duration
        && m_startLocation == other.m_startLocation
        && m_endLocation == other.m_endLocation
        && m_longitude == other.m_longitude
        && m_latitude == other.m_latitude
        && m_startTime == other.m_startTime
        && m_endTime == other.m_endTime
        && m_updateTime == other.m_updateTime
        && m_areaName == other.m_areaName
        && m_areaId == other.m_areaId
        && m_countryName == other.m_countryName
        && m_hasStart == other.m_hasStart
        && m_hasEnd == other.m_hasEnd
        && m_stationName == other.m_stationName
        && m_isEncrypted == other.m_isEncrypted
        && m_service == other.m_service
        && m_provider == other.m_provider
        && m_providerName == other.m_providerName
        && m_priority == other.m_priority
        && m_comment == other.m_comment
        && m_events == other.m_events
        && m_phonemes == other.m_phonemes
        && m_sequence == other.m_sequence;
}
