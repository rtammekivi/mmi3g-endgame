#ifndef CGMMEZONENOTIFYEVENT_H
#define CGMMEZONENOTIFYEVENT_H

struct CEventWords {
    int m_low;
    unsigned m_high;
};

struct CEventPayload {
    int m_0;
    int m_type;
    unsigned long long m_data;
    int type() const { return m_type; }
    unsigned long long data() const { return m_data; }
    const CEventWords &words() const { return *(const CEventWords *)&m_data; }
};

struct CGMmeZoneNotifyEvent {
    char m_pad0[20];
    CEventPayload m_ev;
    const CEventPayload &payload() const { return m_ev; }
};

#endif
