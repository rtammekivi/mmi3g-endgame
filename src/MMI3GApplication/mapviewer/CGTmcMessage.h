#ifndef CGTMCMESSAGE_H
#define CGTMCMESSAGE_H

struct CGTmcEventList {
    CGTmcEventList(int count);
    ~CGTmcEventList();
    CGTmcEventList &operator=(const CGTmcEventList &other) __asm__("FUN_0808ab5c");
    void insert(int index, int n, const unsigned short *events) __asm__("FUN_08064668");

    int m_count;
    int m_capacity;
    unsigned short *m_data;
    unsigned short m_default;
};

struct CGTmcTileId {
    CGTmcTileId() : m_x(0), m_y(0) {}
    CGTmcTileId(const CGTmcTileId &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGTmcTileId &operator=(const CGTmcTileId &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct CGTmcMessage {
    CGTmcMessage(const CGTmcTileId &tile, const unsigned short *events, int count, int start, int end);

    CGTmcTileId m_tile;
    unsigned short m_event;
    CGTmcEventList m_events;
    int m_start;
    int m_end;
};

struct CGTmcMessageEntry {
    CGTmcMessageEntry &operator=(const CGTmcMessageEntry &other) __asm__("FUN_0934db08");

    unsigned char m_kind;
    CGTmcMessage m_message;
};

struct CGTmcMessageHead {
    CGTmcMessageHead();

    CGTmcTileId m_tile;
    int m_time;
    short m_event;
    char m_direction;
    char m_extent;
    char m_kind;
};

struct CGTmcMessageKey {
    CGTmcMessageKey();

    short m_event;
    char m_direction;
    char m_extent;
    char m_kind;
    int m_time;
};

#endif
