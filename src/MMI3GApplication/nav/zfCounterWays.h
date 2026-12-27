#ifndef ZFCOUNTERWAYS_H
#define ZFCOUNTERWAYS_H

struct SWayPoint {
    int m_0[3];
};

struct SCrossWay {
    int m_id;
    SWayPoint m_point;
    unsigned int m_flags;
    int m_20;
    char m_24[4];
    int m_28;
    char m_32[12];
    int m_length;
    char m_48[4];
    short m_heading;
    signed char m_isForward;
    char m_37;
};

struct SCounterWay {
    short m_end;
    short m_start;
    short m_turn;
    char m_6[2];
    SWayPoint m_point;
    SCrossWay m_way;
    char m_4c[2];
    short m_place;
    int m_flags;
};

struct SCrossTree {
    char m_0[12];
    int m_position;
    char m_10[48];
    short m_heading;
    char m_42[2];
    short m_count;
    char m_46[2];
    SCrossWay m_ways[12];
};

struct SCross {
    int m_index;
    short m_4;
    short m_heading;
    short m_turnedHeading;
    char m_a[14];
    SCrossWay m_next;
    int m_wayIndex;
    char m_54[2];
    short m_to;
    short m_from;
    char m_5a[6];
    SWayPoint m_point;
    SCrossWay m_way;
    short m_start;
    short m_total;
    short m_place;
    char m_aa[2];
    SWayPoint m_center;
    char m_b8;
    char m_isMotorway;
    char m_isRamp;
    char m_isDouble;
    short m_doubleCount;
    char m_be[2];
    char m_isParallel;
    char m_c1;
    char m_isShifted;
    char m_c3[9];
    short m_turn;
};

extern int s_infoTrace[] __asm__("d_09cb7b44");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
void dropCounterWays(short *count, void *route, SCross *cross, SCounterWay *ways) __asm__("FUN_082ca694");
int findCounterWay(short *count, SCross *cross, const SCrossWay *way, int isPair, int attempt) __asm__("FUN_082ca558");
int takeCounterWay(short *count, SCross *cross, SCounterWay *ways, int way, const int *start, short *heading) __asm__("FUN_082c8f8c");

static inline int isSet(int flags, int mask)
{
    return flags & mask;
}

#endif
