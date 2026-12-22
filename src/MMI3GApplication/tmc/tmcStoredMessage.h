#ifndef TMCSTOREDMESSAGE_H
#define TMCSTOREDMESSAGE_H

struct STmcEvent {
    unsigned m_length;
    unsigned short m_quantifier;
    unsigned short m_code;
    unsigned short m_supplement;
};

struct STmcMessageData {
    unsigned char country() const { return m_country; }
    unsigned char table() const { return m_table; }

    int m_0[4];
    unsigned short m_location;
    unsigned short m_18;
    unsigned m_isLong : 1;
    unsigned m_negative : 1;
    unsigned m_flags : 2;
    unsigned m_country : 4;
    unsigned m_urgency : 2;
    unsigned m_table : 6;
    unsigned m_isClosed : 1;
    unsigned m_hasDelay : 1;
    unsigned m_isExact : 1;
    unsigned m_extent : 5;
    unsigned m_24 : 1;
    unsigned m_isNumbered : 1;
    unsigned m_lastEvent : 2;
    unsigned m_source : 4;
    int m_expiry;
    STmcEvent m_events[4];
};

struct STmcEventInfo {
    unsigned m_0 : 13;
    unsigned m_kind : 5;
};

const STmcEventInfo *tmcEventInfo(int code) __asm__("FUN_08255cac");
int tmcEventTextCode(int code) __asm__("FUN_08255c58");
int tmcMessageDelay(const STmcMessageData *message, unsigned length) __asm__("FUN_082643dc");

#endif
