#ifndef SDEVIATIONREQUEST_H
#define SDEVIATIONREQUEST_H

#pragma interface

enum {
    DEVIATION_UNBLOCK_ALL,
    DEVIATION_BLOCK_AHEAD,
    DEVIATION_BLOCK_WAY,
    DEVIATION_SEGMENT,
    DEVIATION_FROM_TO,
    DEVIATION_DISTANCE
};

enum {
    DEVIATION_SILENT = 0x1000,
    DEVIATION_PREVIEW = 0x2000,
    DEVIATION_CLEAR = 0x8000
};

struct SDeviationRequest {
    int m_type;
    union {
        struct {
            int m_distance;
        } m_ahead;
        struct {
            int m_0[3];
            int m_flags;
            char m_handle[12];
        } m_way;
        struct {
            int m_isBlocked;
            int m_flags;
            int m_from[4];
            int m_to[4];
        } m_segment;
        struct {
            int m_flags;
            int m_from[4];
            int m_start;
            int m_length;
        } m_distance;
    };
};

#endif
