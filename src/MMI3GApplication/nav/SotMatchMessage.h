#ifndef SOTMATCHMESSAGE_H
#define SOTMATCHMESSAGE_H

#include "SotWayPointTracer.h"

struct SotMatch {
    int m_twid;
    char m_direction;
    char m_5[31];
};

struct SotMatchMessage {
    int m_0;
    int m_time;
    int m_8;
    short m_count;
    short m_14;
    int m_16[7];
    SNavPoint m_point;
    int m_56[7];
    SotMatch m_matches[10];
    int m_444[8];
    short m_476;
    short m_usage;
    int m_480;
};

struct SotPositionMessage {
    int m_state;
    SNavPoint m_point;
    int m_16[19];
};

class SotInput {
public:
    SotInput();
    int isNew() __asm__("FUN_08f41d0c");
    int read() __asm__("FUN_08f41e6c");
    const SotPositionMessage *position() const __asm__("FUN_08f3ac12");
    int isRead() const __asm__("FUN_08f41f58");

private:
    short m_matchCount;
    short m_positionCount;
    int m_time;
    int m_8;
    SotMatchMessage m_match;
    SotPositionMessage m_position;
    int m_isFailed;
};

#endif
