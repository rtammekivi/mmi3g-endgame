#ifndef NAV_MANEUVERRECORD_H
#define NAV_MANEUVERRECORD_H

#include "CRGSegInfo.h"

struct SManeuverPart {
    int m_twid;
    int m_position[3];
    int m_attributes;
    int m_restrictions;
    int m_24;
    unsigned char m_numbering;
    unsigned char m_isRamp : 1;
    char m_30[26];
};

struct SManeuverLane {
    short m_0;
    char m_2;
    char m_direction;
};

struct SManeuverRecord {
    char m_0[636];
    int m_route;
    int m_640[2];
    int m_phase;
    int m_652;
    short m_laneCount;
    short m_658;
    short m_id;
    signed char m_isStraight;
    char m_663;
    char m_664[4];
    int m_laneKind;
    char m_672[825];
    char m_isGuided;
    char m_1498[6];
    int m_kind;
    int m_1508;
    int m_side;
    int m_street;
    int m_turn;
    short m_exitNumber;
    short m_1526;
    short m_lane;
    short m_1530;
    int m_announcement;
    CRGSegInfo m_next;
    signed char m_isStreetSpoken;
    char m_isSignposted;
    int m_way[3];
    int m_repeatedTurn;
    int m_isSpoken;
    CRGSegInfo m_previous;
    int m_2072[3];
    char m_symbols[224];
    char m_hasSymbols;
    short m_hasSignpost;
    char m_2312[8];
    char m_signpost[920];
    int m_announced;
    int m_3244;
    int m_first;
    int m_3252[3];
    SManeuverPart m_from;
    int m_3320;
    int m_start;
    int m_last;
    SManeuverPart m_to;
    int m_3388[2];
    int m_exitDistance;
};

struct SStreetRecord {
    int m_id;
    unsigned short m_number;
    char m_6;
    char m_name[229];
    char m_isNumbered;
    char m_237[7];
};

struct SAnnouncement {
    int m_distance;
    SStreetRecord m_record;
    int m_side;
    int m_street;
    short m_exitNumber;
    short m_road;
    char m_direction;
    char m_isRamp;
    int m_phase[2];
    const char *m_signpost;
    const char *m_symbols;
    int m_hasSymbols;
    int m_284[6];
    int m_numbering;
    short m_lane;
};

const char *signpostText(const SManeuverRecord *maneuver, const SManeuverRecord *other) __asm__("FUN_082a47a8");
void fillAnnouncement(SAnnouncement *data, SManeuverRecord *maneuver) __asm__("FUN_082a4ac0");
int isLast(const SManeuverRecord *maneuver) __asm__("FUN_0828b5bc");

#endif
