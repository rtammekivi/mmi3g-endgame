#ifndef SCOUTROADLINK_H
#define SCOUTROADLINK_H

#include "scoutLabel.h"

typedef struct RoadPlace {
    int m_values[3];
} RoadPlace;

typedef struct RoadAttributes {
    unsigned char m_values[4];
} RoadAttributes;

typedef struct RoadLink {
    unsigned m_link;
    RoadPlace m_place;
    union {
        unsigned m_options;
        RoadAttributes m_attributes;
        struct {
            unsigned short m_roadClass : 3;
            unsigned short m_direction : 2;
            unsigned short m_speed : 3;
            unsigned short m_closed : 2;
            unsigned short m_lanes : 3;
            unsigned short m_reserved13 : 3;
            unsigned short m_reserved16 : 2;
            unsigned short m_isToll : 1;
            unsigned short m_reserved19 : 5;
            unsigned short m_urban : 2;
            unsigned short m_reserved26 : 6;
        };
    };
    union {
        unsigned m_wayOptions;
        struct {
            unsigned short m_reservedWay0 : 7;
            unsigned short m_isGuided : 1;
            unsigned short m_isRoundabout : 1;
            unsigned short m_restriction : 2;
            unsigned short m_reservedWay11 : 5;
            unsigned short m_reservedWay16 : 3;
            unsigned short m_isSeasonal : 1;
            unsigned short m_reservedWay20 : 7;
            unsigned short m_isPrivate : 1;
            unsigned short m_reservedWay28 : 4;
        };
    };
    int m_reserved24;
    unsigned short m_reservedSurface0 : 8;
    unsigned short m_isStoredReverse : 1;
    unsigned short m_surface : 2;
    unsigned short m_reservedSurface11 : 5;
    unsigned short m_reservedSurface16 : 16;
    short m_region;
    short m_reserved34;
    int m_reserved36[2];
    int m_length;
    int m_travelTime;
    int m_angle : 16;
    int m_isReverse : 8;
} RoadLink;

typedef struct RoadPart {
    int m_reserved0[3];
    RoadLink m_road;
} RoadPart;

typedef struct RoadEnds {
    int m_from[4];
    RoadPlace m_place;
    RoadAttributes m_attributes;
    int m_reserved32[9];
} RoadEnds;

typedef struct RoadCrossing {
    int m_reserved0[17];
    short m_count;
    RoadLink m_links[10];
} RoadCrossing;

typedef struct RoadLead {
    union {
        unsigned m_options;
        struct {
            unsigned m_kind : 3;
            unsigned m_reserved3 : 6;
            unsigned m_restriction : 2;
            unsigned m_reserved11 : 5;
            unsigned m_isReverse : 1;
            unsigned m_reserved17 : 1;
            unsigned m_ownRestriction : 2;
            unsigned m_reserved20 : 4;
            unsigned char m_scale;
        };
    };
    int m_reserved4[2];
    int m_length;
    unsigned m_link;
} RoadLead;

typedef struct RoadLeads {
    signed char m_count;
    RoadLead m_leads[32];
} RoadLeads;

typedef struct ScoutTurnCosts {
    int m_cost;
    int m_penalty;
} ScoutTurnCosts;

typedef struct ScoutRestrictionState {
    int m_restriction;
    short m_state;
} ScoutRestrictionState;

typedef struct ScoutSearchLevel {
    int m_reserved0[10];
    unsigned m_target;
    int m_reserved44[26];
    int m_cost;
    int m_limit;
    int m_blockedCost;
    int m_reserved160;
    const void *m_heading;
} ScoutSearchLevel;

extern char s_isBackward __asm__("d_09c43f38");
extern ScoutSearchLevel *s_currentLevel __asm__("d_09c45724");
extern ScoutLabel *s_rootLabel __asm__("d_09c43e4c");

enum { ROAD_LEAD_TURN = 2, ROAD_LEAD_TRAIN = 7, ROAD_LINK_MASK = 0xffff7ffe };

int readRoadPart(unsigned link, int isReverse, RoadPart *part) __asm__("FUN_082731bc");
int readRoadEnds(unsigned link, signed char isReverse, RoadEnds *ends) __asm__("FUN_082731a4");
int readRoadLeads(unsigned link, int isReverse, RoadLeads *leads) __asm__("FUN_08273434");
int readRoadCrossing(unsigned link, int isReverse, RoadCrossing *crossing) __asm__("FUN_082700f0");
int distanceBetween(const void *from, const void *to) __asm__("FUN_0827c6ac");
int scaleLength(int factor, int length) __asm__("FUN_08273c4c");
int scoutMarkPriority(unsigned link) __asm__("FUN_0824751c");
int scoutLowestCost(int length, RoadAttributes road) __asm__("FUN_082405e0");
ScoutLabel *scoutCreateLabel(RoadPart *part, int priority, int isRoot, int via, const ScoutLabel *parent)
    __asm__("FUN_08249a08");
int scoutNextVia(int via, const RoadPart *part, int isReverse, int *next) __asm__("FUN_08246d74");
ScoutTurnCosts scoutTurnCost(int *cost, ScoutLabel *label, const RoadLink *link, int isTurn, short angle, short isSeasonal,
                             short isRestricted, short isPrivate, short isGuided, const ScoutRestrictionState *from,
                             ScoutRestrictionState *to, unsigned target, short isPassed, short isPlain)
    __asm__("FUN_08240fd4");

#endif
