/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 longjmp=0x08049cac */
extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void longjmp(int *context, int error);

typedef struct RoadAttributes {
    unsigned char m_values[4];
} RoadAttributes;

typedef struct RoadRestrictions {
    unsigned char m_values[4];
} RoadRestrictions;

typedef struct RoadPlace {
    int m_values[3];
} RoadPlace;

typedef struct RoadLink {
    unsigned m_link;
    RoadPlace m_place;
    union {
        unsigned m_options;
        struct {
            unsigned short m_roadClass : 3;
            unsigned short m_direction : 2;
            unsigned short m_speed : 3;
            unsigned short m_closed : 2;
            unsigned short m_lanes : 3;
            unsigned short m_reserved13 : 3;
            unsigned short m_reserved16 : 2;
            unsigned short m_isToll : 1;
            unsigned short m_reserved19 : 2;
            unsigned short m_reserved21 : 2;
            unsigned short m_reserved23 : 1;
            unsigned short m_urban : 2;
            unsigned short m_reserved26 : 6;
        };
    };
    unsigned short m_reservedWay0 : 7;
    unsigned short m_isGuided : 1;
    unsigned short m_reservedWay8 : 8;
    unsigned short m_reservedWay16 : 3;
    unsigned short m_isSeasonal : 1;
    unsigned short m_reservedWay20 : 12;
    int m_reserved24;
    unsigned short m_reservedSurface0 : 9;
    unsigned short m_surface : 2;
    unsigned short m_reservedSurface11 : 5;
    unsigned short m_reservedSurface16 : 16;
    int m_reserved32[5];
    char m_reserved52[2];
    signed char m_isReverse;
} RoadLink;

typedef struct ScoutCosts {
    int m_cost;
    int m_costLimit;
    int m_driven;
    int m_remaining;
    int m_penalty;
} ScoutCosts;

typedef struct ScoutStep {
    int m_reserved0[4];
    unsigned short m_roadClass : 3;
    unsigned short m_lanes : 3;
    unsigned short m_speed : 3;
    unsigned short m_state : 4;
    unsigned short m_isGuided : 1;
    unsigned short m_isSeasonal : 1;
    unsigned short m_isPassed : 1;
    unsigned short m_isWrongWay : 1;
    unsigned short m_isTunnel : 1;
    unsigned short m_isToll : 1;
    unsigned short m_isReverse : 1;
    unsigned short m_reserved20 : 1;
    unsigned short m_isBackward : 1;
    unsigned short m_reserved22 : 3;
    unsigned short m_isSpecial : 1;
    unsigned short m_isUrban : 1;
    unsigned short m_turn : 3;
    unsigned short m_reserved30 : 1;
    unsigned short m_isRestricted : 1;
    unsigned short m_wasRestricted : 1;
    unsigned short m_reservedFlag1 : 4;
    unsigned short m_isUnpaved : 1;
    unsigned short m_isAvoided : 1;
    unsigned short m_reservedFlag7 : 9;
    unsigned short m_reservedFlag16 : 16;
} ScoutStep;

typedef struct ScoutLabel {
    int m_reserved0[4];
    char m_kind;
    unsigned char m_targets;
    unsigned char m_segment;
    char m_reserved19;
    int m_position;
    unsigned m_previousLink;
    int m_reserved28[3];
    ScoutCosts m_costs;
    int m_cost;
    ScoutStep m_step;
    int m_reserved88[10];
    short m_angle;
    short m_block;
    short m_depth;
    short m_firstRegion;
    short m_reserved136;
    unsigned short m_lastRegion;
    unsigned short m_length;
} ScoutLabel;

typedef struct ScoutPenalty {
    int m_perLength;
    int m_change;
} ScoutPenalty;

typedef struct ScoutVia {
    int m_reserved0[7];
} ScoutVia;

enum { ROAD_FERRY = 5, ROAD_TUNNEL = 6, ROAD_TRAIN = 7, SCOUT_ERROR_LINK = 27, SCOUT_LONGEST = 0xffff, LINK_SPECIAL_FORWARD = 0x200000, LINK_SPECIAL_REVERSE = 0x400000 };

extern int s_errorContext[] __asm__("d_09c42608");
extern int s_isEstimated __asm__("d_09c43e44");
extern ScoutPenalty s_sharpTurnPenalty __asm__("d_09c45364");
extern ScoutPenalty s_ferryPenalty __asm__("d_09c4536c");
extern ScoutPenalty s_tollPenalty __asm__("d_09c45374");
extern ScoutPenalty s_tunnelPenalty __asm__("d_09c4537c");
extern ScoutPenalty s_turnPenalty __asm__("d_09c45384");
extern ScoutPenalty s_wrongWayPenalty __asm__("d_09c45398");
extern ScoutPenalty s_trainPenalty __asm__("d_09c453a0");
extern ScoutVia s_vias[] __asm__("d_09c45818");
extern ScoutVia s_startPlace __asm__("d_09c43e90");
extern ScoutVia s_targetPlace __asm__("d_09c43ee8");
extern const char s_tunnelDirections[][2] __asm__("d_094329f8");

int roadIsRestricted(int isClosed, RoadRestrictions way, RoadRestrictions surface) __asm__("FUN_08273c08");
int distanceBetween(const ScoutVia *via, const RoadPlace *place) __asm__("FUN_0827c6ac");
int scoutLinkCost(const RoadLink *link) __asm__("FUN_08240254");
int scoutLowestCost(int length, RoadAttributes road) __asm__("FUN_082405e0");
void scoutUpdatePriority(ScoutLabel *label) __asm__("FUN_082408fc");
void scoutEnterLink(ScoutLabel *label, const RoadLink *link, int length, int angle, short isFirst, short isKept)
    __asm__("FUN_082409fc");

static inline unsigned hasOption(const unsigned options, const unsigned mask)
{
    return options & mask;
}

static inline int isUnpaved(const unsigned surface)
{
    return surface != 1;
}

static inline int changeCost(const ScoutLabel *const label)
{
    int cost = 0;
    if (label->m_step.m_isWrongWay)
        cost = s_wrongWayPenalty.m_change;
    if (label->m_step.m_roadClass == ROAD_FERRY)
        cost += s_ferryPenalty.m_change;
    if (label->m_step.m_isTunnel)
        cost += s_tunnelPenalty.m_change;
    if (label->m_step.m_roadClass == ROAD_TRAIN)
        cost += s_trainPenalty.m_change;
    if (label->m_step.m_isToll)
        cost += s_tollPenalty.m_change;
    if (label->m_step.m_isWrongWay)
        cost += s_wrongWayPenalty.m_change;
    return cost;
}

void scoutEnterLink(ScoutLabel *label, const RoadLink *link, int length, int angle, short isFirst, short isKept)
{
    ScoutCosts costs;
    int cost;
    int total;
    if (!label)
        longjmp(s_errorContext, SCOUT_ERROR_LINK);
    if (!link)
        longjmp(s_errorContext, SCOUT_ERROR_LINK);
    if (isKept)
        isFirst = 0;
    costs = label->m_costs;
    label->m_previousLink = link->m_link;
    label->m_step.m_isReverse = link->m_isReverse;
    label->m_step.m_roadClass = link->m_roadClass;
    if ((((int)link->m_urban - 1) & 3) + 1 > 2)
        label->m_step.m_isUrban = 1;
    if (!isKept && link->m_isGuided)
        label->m_step.m_isGuided = 1;
    label->m_step.m_lanes = link->m_lanes;
    label->m_step.m_speed = link->m_speed;
    label->m_step.m_isRestricted = roadIsRestricted(link->m_closed, *(const RoadRestrictions *)((const int *)link + 5),
                                                    *(const RoadRestrictions *)((const int *)link + 6)) != 0;
    label->m_step.m_isPassed = 0;
    label->m_step.m_isSeasonal = link->m_isSeasonal;
    label->m_step.m_isUnpaved = isUnpaved(link->m_surface);
    label->m_step.m_isAvoided = 0;
    label->m_step.m_isWrongWay = label->m_step.m_isBackward ? link->m_isReverse + (int)link->m_direction == 2
                                                            : (int)link->m_direction - link->m_isReverse == 1;
    label->m_step.m_isTunnel = link->m_roadClass == ROAD_TUNNEL ||
        s_tunnelDirections[link->m_direction][link->m_isReverse] == 2;
    label->m_step.m_isToll = link->m_isToll;
    label->m_step.m_isSpecial = (link->m_isReverse && hasOption(link->m_options, LINK_SPECIAL_REVERSE)) ||
        (!link->m_isReverse && hasOption(link->m_options, LINK_SPECIAL_FORWARD)) ? 1 : 0;
    if (isFirst) {
        cost = changeCost(label) / 2;
        label->m_costs.m_cost = cost;
        label->m_costs.m_costLimit = cost;
        label->m_angle = angle;
        label->m_step.m_wasRestricted = label->m_step.m_isRestricted;
        label->m_costs.m_driven = distanceBetween(&s_vias[label->m_segment], &link->m_place);
        if (label->m_step.m_isBackward) {
            label->m_costs.m_remaining = distanceBetween(&s_startPlace, &link->m_place);
            label->m_costs.m_penalty = label->m_costs.m_remaining * 100;
        } else {
            label->m_costs.m_remaining = distanceBetween(&s_targetPlace, &link->m_place);
            label->m_costs.m_penalty = 0;
        }
        scoutUpdatePriority(label);
        return;
    }
    if (!isKept) {
        switch (label->m_step.m_turn) {
        case 1:
            cost = 0;
            break;
        case 2:
            costs.m_cost += s_turnPenalty.m_change;
            break;
        case 3:
        case 4:
            costs.m_cost += s_sharpTurnPenalty.m_change;
            break;
        }
    }
    cost = scoutLinkCost(link);
    if (s_isEstimated)
        cost = 1;
    costs.m_cost += cost;
    costs.m_penalty += scoutLowestCost(length, *(const RoadAttributes *)((const int *)link + 4));
    total = label->m_length + length;
    if (total > SCOUT_LONGEST)
        total = SCOUT_LONGEST;
    label->m_length = total;
    if (!isKept) {
        costs.m_driven = distanceBetween(&s_vias[label->m_segment], &link->m_place);
        if (label->m_step.m_isBackward)
            costs.m_remaining = distanceBetween(&s_startPlace, &link->m_place);
        else
            costs.m_remaining = distanceBetween(&s_targetPlace, &link->m_place);
        costs.m_costLimit = costs.m_cost;
    }
    label->m_angle = angle;
    label->m_costs = costs;
}
