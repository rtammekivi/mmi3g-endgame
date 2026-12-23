/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

typedef struct ScoutPenalty {
    int m_perLength;
    int m_change;
} ScoutPenalty;

typedef struct ScoutStep {
    int m_reserved0[4];
    union {
        struct {
            unsigned m_roadClass : 3;
            unsigned m_direction : 2;
            unsigned m_reserved5 : 27;
        };
        unsigned m_options;
    };
} ScoutStep;

typedef struct ScoutLabel {
    int m_reserved0[16];
    ScoutStep m_step;
} ScoutLabel;

typedef struct RoadLink {
    ScoutStep m_step;
    int m_reserved20[8];
    char m_reserved52[2];
    signed char m_isReverse;
} RoadLink;

enum { STEP_WRONG_WAY = 0x10000, STEP_TUNNEL = 0x20000, STEP_TOLL = 0x40000 };
enum { ROAD_FERRY = 5, ROAD_TUNNEL = 6, ROAD_TRAIN = 7 };

extern char s_isBackward __asm__("d_09c43f38");
extern ScoutPenalty s_ferryPenalty __asm__("d_09c4536c");
extern ScoutPenalty s_tollPenalty __asm__("d_09c45374");
extern ScoutPenalty s_tunnelPenalty __asm__("d_09c4537c");
extern ScoutPenalty s_wrongWayPenalty __asm__("d_09c45398");
extern ScoutPenalty s_trainPenalty __asm__("d_09c453a0");
extern const char s_tunnelDirections[][2] __asm__("d_094329f8");

int scoutChangeCost(int *endCost, const ScoutLabel *label, const RoadLink *link, int isStart) __asm__("FUN_08240350");

static __inline__ unsigned hasOption(const unsigned options, const unsigned mask)
{
    return options & mask;
}

static __inline__ int isWrongWay(const RoadLink *const link)
{
    if (s_isBackward)
        return link->m_isReverse + (int)link->m_step.m_direction == 2;
    return (int)link->m_step.m_direction - link->m_isReverse == 1;
}

int scoutChangeCost(int *endCost, const ScoutLabel *label, const RoadLink *link, int isStart)
{
    int end = 0;
    int cost = 0;
    int isTunnel = 0;
    if (link->m_step.m_roadClass == ROAD_TUNNEL ||
        (link->m_step.m_roadClass != ROAD_TRAIN && s_tunnelDirections[link->m_step.m_direction][link->m_isReverse] == 2))
        isTunnel = 1;
    if (s_isBackward ? link->m_step.m_roadClass == ROAD_FERRY && (label->m_step.m_roadClass != ROAD_FERRY || isStart)
                     : !isStart && label->m_step.m_roadClass == ROAD_FERRY && link->m_step.m_roadClass != ROAD_FERRY)
        cost = s_ferryPenalty.m_change;
    else if (s_isBackward ? isTunnel && (!(label->m_step.m_options & STEP_TUNNEL) || isStart)
                          : !isStart && (label->m_step.m_options & STEP_TUNNEL) && !isTunnel)
        cost = s_tunnelPenalty.m_change;
    else if (s_isBackward ? link->m_step.m_roadClass == ROAD_TRAIN && (label->m_step.m_roadClass != ROAD_TRAIN || isStart)
                          : !isStart && label->m_step.m_roadClass == ROAD_TRAIN && link->m_step.m_roadClass != ROAD_TRAIN)
        cost = s_trainPenalty.m_change;
    if (!s_isBackward && label->m_step.m_roadClass == ROAD_FERRY)
        end = s_ferryPenalty.m_change;
    else if (!s_isBackward && hasOption(label->m_step.m_options, STEP_TUNNEL))
        end = s_tunnelPenalty.m_change;
    else if (!s_isBackward && label->m_step.m_roadClass == ROAD_TRAIN)
        end = s_trainPenalty.m_change;
    if (s_isBackward ? hasOption(link->m_step.m_options, STEP_TOLL) && (!(label->m_step.m_options & STEP_TOLL) || isStart)
                     : !isStart && hasOption(label->m_step.m_options, STEP_TOLL) && !hasOption(link->m_step.m_options, STEP_TOLL))
        cost += s_tollPenalty.m_change;
    if (!s_isBackward && hasOption(label->m_step.m_options, STEP_TOLL))
        end += s_tollPenalty.m_change;
    const int isWrong = isWrongWay(link);
    if (s_isBackward ? isWrong && (!(label->m_step.m_options & STEP_WRONG_WAY) || isStart)
                     : !isStart && (label->m_step.m_options & STEP_WRONG_WAY) && !isWrong)
        cost += s_wrongWayPenalty.m_change;
    if (!s_isBackward && hasOption(label->m_step.m_options, STEP_WRONG_WAY))
        end += s_wrongWayPenalty.m_change;
    *endCost = end;
    return cost;
}
