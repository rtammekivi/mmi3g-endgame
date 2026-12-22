#ifndef STRIPINFO_H
#define STRIPINFO_H

struct STripInfo {
    enum { eSegments = 60 };

    struct SSegment {
        int m_destination;
        int m_trip;
        int m_8;
        int m_type;
    };

    int isActive() const { return m_flags & 1; }

    int m_segmentCount;
    int m_segment;
    int m_8;
    int m_lastSegment;
    int m_16;
    int m_flags;
    SSegment m_segments[eSegments];
    int m_changeCount;
};

int readTrip(int trip, STripInfo *info) __asm__("FUN_08ed0c8c");

#endif
