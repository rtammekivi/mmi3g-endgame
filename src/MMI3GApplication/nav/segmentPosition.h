#ifndef NAV_SEGMENTPOSITION_H
#define NAV_SEGMENTPOSITION_H

#include "navPoint.h"

struct SSegmentPart {
    int m_twid;
    SNavPoint m_end;
    int m_attributes;
    int m_restrictions;
    char m_24[20];
    int m_length;
    int m_48;
    short m_heading;
    signed char m_direction;
    char m_55;
};

struct SSegmentPosition {
    SNavPoint m_start;
    SSegmentPart m_part;
};

struct SCrossing : public SSegmentPosition {
    short m_count;
    SSegmentPart m_parts[12];
};

int readPosition(int twid, SSegmentPosition *position) __asm__("FUN_0829bc60");
int readPosition(int twid, int direction, SSegmentPosition *position) __asm__("FUN_0829bd50");
int readCrossing(int twid, SCrossing *crossing) __asm__("FUN_0829bb04");
int readCrossing(int twid, int direction, SCrossing *crossing) __asm__("FUN_0829bc30");
int dataVersion() __asm__("FUN_082b6b38");
int databaseId() __asm__("FUN_08eb9f90");

#endif
