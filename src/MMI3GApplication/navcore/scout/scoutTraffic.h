#ifndef SCOUTTRAFFIC_H
#define SCOUTTRAFFIC_H

#include "scoutLabel.h"

typedef struct ScoutTraffic {
    ScoutLinkMark m_mark;
    char m_isUsed;
    char m_reserved17[3];
    unsigned m_target;
    int m_cost;
    int m_costOffset;
    int m_startCost;
    short m_index;
    short m_context;
    unsigned m_roadClass : 3;
    unsigned m_segment : 4;
    unsigned char m_isActive;
} ScoutTraffic;

typedef struct ScoutRestriction {
    ScoutLinkMark m_mark;
    unsigned m_target;
    unsigned char m_segment;
    unsigned char m_roadClass;
    unsigned char m_isActive;
    unsigned char m_isReverse;
} ScoutRestriction;

enum { SCOUT_TRAFFICS = 800, SCOUT_RESTRICTIONS = 9000, SCOUT_ANY_SEGMENT = -1 };

typedef struct ScoutRestrictions {
    ScoutRestriction m_entries[SCOUT_RESTRICTIONS];
    short m_count;
    short m_isValid;
} ScoutRestrictions;

ScoutTraffic *scoutNextTraffic(ScoutTraffic *traffic) __asm__("FUN_082483f8");
void scoutResetTraffic(void) __asm__("FUN_0824899c");
ScoutTraffic *scoutAllocateTraffic(unsigned target, int segment, int roadClass, int cost, int costOffset, int startCost,
                                   short context, short isReverse, short isActive) __asm__("FUN_082489f8");
void scoutFreeTraffic(ScoutTraffic *traffic, int isReverse) __asm__("FUN_08248ae0");
ScoutTraffic *scoutCloseLabel(ScoutLabel *label, int isKept) __asm__("FUN_08248bcc");
ScoutLabel *scoutFindLabel(int isReverse, unsigned target, int segment) __asm__("FUN_08248ca8");
int scoutImproveTraffic(short isReverse, unsigned target, int cost, int segment, short roadClass, int costOffset,
                        int startCost, short context, short isActive, ScoutTraffic **result) __asm__("FUN_08248d5c");
int scoutIsRestricted(int isReverse, unsigned target, int cost, int segment, short isActive) __asm__("FUN_08248e3c");

#endif
