#ifndef XACLANES_H
#define XACLANES_H

enum { XAC_MAX_LANES = 16 };

typedef struct {
    short m_level;
    int m_hasLinks;
    unsigned char m_count;
    unsigned m_lanes[XAC_MAX_LANES];
    unsigned m_way;
    unsigned short m_chunk;
    unsigned m_linkOffset;
} SXacLaneRecord;

typedef struct {
    unsigned m_way;
    unsigned char m_side;
    unsigned char m_lane;
    unsigned char m_isForced;
} SXacLaneLink;

typedef struct {
    unsigned m_way;
    unsigned char m_side;
    unsigned char m_lane;
    unsigned char m_count;
    SXacLaneLink m_links[XAC_MAX_LANES];
} SXacLaneLinks;

#endif
