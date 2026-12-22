/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-omit-frame-pointer */
#include "scoutLabel.h"

struct RoadAttributes {
    unsigned short m_roadClass : 3;
    unsigned short m_reserved3 : 2;
    unsigned short m_speed : 3;
    unsigned short m_reserved8 : 2;
    unsigned short m_lanes : 3;
    unsigned short m_reserved13 : 3;
    unsigned short m_reserved2;
};

struct RoadLink {
    int m_reserved0[4];
    unsigned m_roadClass : 3;
    unsigned m_direction : 2;
    unsigned m_speed : 3;
    unsigned m_reserved8 : 2;
    unsigned m_lanes : 3;
    unsigned m_reserved13 : 5;
    unsigned m_isToll : 1;
    unsigned m_reserved19 : 13;
    int m_reserved20[6];
    int m_length;
    int m_travelTime;
    char m_reserved52[2];
    signed char m_isReverse;
};

struct RoadConnection {
    unsigned m_kind : 3;
    unsigned m_reserved3 : 14;
    unsigned m_isPenalised : 1;
    unsigned m_reserved18 : 6;
    signed char m_flags;
    int m_reserved4;
    int m_travelTime;
    int m_length;
};

enum {
    ROAD_FERRY = 5,
    ROAD_TUNNEL = 6,
    ROAD_TRAIN = 7,
    FAST_LIMIT = 156,
    LENGTH_FACTOR = 42
};

extern int s_minimumPace __asm__("d_09a32bb0");
extern int s_isEstimated __asm__("d_09c43e44");
extern int s_isCoarse __asm__("d_09c43e48");
extern short s_searchLevel __asm__("d_09c43e5e");
extern short s_highestClass __asm__("d_09c43e66");
extern char s_isBackward __asm__("d_09c43f38");
extern int *s_crossingTimes __asm__("d_09c43f60");
extern int s_economy __asm__("d_09c43f64");
extern int s_ferryPenalty __asm__("d_09c4536c");
extern int s_tollPenalty __asm__("d_09c45374");
extern int s_tunnelPenalty __asm__("d_09c4537c");
extern int s_wrongWayPenalty __asm__("d_09c45398");
extern int s_trainPenalty __asm__("d_09c453a0");
extern int s_crossingPenalty __asm__("d_09c454a0");
extern int s_lowerPace __asm__("d_09c454c0");
extern int s_upperPace __asm__("d_09c454c4");
extern const char s_tunnelDirections[][2] __asm__("d_094329f8");
extern const char s_file[] __asm__("s_094276f4");

int economicCost(int time, int length, int economy) __asm__("FUN_0823d558");
int travelTime(int length, unsigned lanes, unsigned roadClass, unsigned speed) __asm__("FUN_0827e410");
int connectionTime(int length, unsigned lanes, unsigned roadClass, unsigned speed) __asm__("FUN_082400f4");
int scoutIsCheaper(const ScoutLabel *label, int cost, const ScoutLabel *other) __asm__("FUN_08240130");
int scoutAvoidCost(const RoadLink *link, int length) __asm__("FUN_08240180");
int scoutLinkCost(const RoadLink *link) __asm__("FUN_08240254");
int scoutPartCost(const RoadLink *link, int length) __asm__("FUN_082402e0");
int scoutLowestCost(int length, RoadAttributes road) __asm__("FUN_082405e0");
int scoutTrainCost(const RoadConnection *connection, RoadAttributes from, RoadAttributes to) __asm__("FUN_082406ac");
int scoutConnectionCost(const RoadConnection *connection, RoadAttributes from, RoadAttributes to, int length)
    __asm__("FUN_08240710");
int scoutLowestConnectionCost(const RoadConnection *connection, RoadAttributes from, RoadAttributes to)
    __asm__("FUN_08240828");

static inline int adaptCost(const int time, const int length)
{
    int result = time;
    if (s_economy)
        result = economicCost(time, length, s_economy);
    return result;
}

static inline int isWrongWay(const RoadLink *const link)
{
    if (s_isBackward)
        return link->m_isReverse + (int)link->m_direction == 2;
    return (int)link->m_direction - link->m_isReverse == 1;
}

int scoutIsCheaper(const ScoutLabel *label, int cost, const ScoutLabel *other)
{
    int result = 0;
    if (!label)
        longjmp(s_errorContext, SCOUT_ERROR_ARGUMENT);
    if (!other)
        longjmp(s_errorContext, SCOUT_ERROR_ARGUMENT);
    const int limit = other->m_costOffset + other->m_cost;
    if (label->m_reserved40 + label->m_costOffset + label->m_cost + cost < limit)
        result = 1;
    return result;
}

int scoutAvoidCost(const RoadLink *link, int length)
{
    int cost = 0;
    switch (link->m_roadClass) {
    case ROAD_FERRY:
        cost = s_ferryPenalty * length;
        break;
    case ROAD_TRAIN:
        cost = s_trainPenalty * length;
        break;
    }
    if (link->m_roadClass == ROAD_TUNNEL ||
        (link->m_roadClass != ROAD_TRAIN && s_tunnelDirections[link->m_direction][link->m_isReverse] == 2))
        cost += s_tunnelPenalty * length;
    if (link->m_isToll)
        cost += s_tollPenalty * length;
    if (isWrongWay(link))
        cost += s_wrongWayPenalty * length;
    return cost;
}

int scoutLinkCost(const RoadLink *link)
{
    int cost;
    if (link->m_travelTime > 0)
        cost = adaptCost(link->m_travelTime, link->m_length * LENGTH_FACTOR);
    else
        cost = adaptCost(travelTime(link->m_length, link->m_lanes, link->m_roadClass, link->m_speed), link->m_length * LENGTH_FACTOR);
    return cost + scoutAvoidCost(link, link->m_length);
}

int scoutPartCost(const RoadLink *link, int length)
{
    int cost = adaptCost(travelTime(length, link->m_lanes, link->m_roadClass, link->m_speed), length * LENGTH_FACTOR);
    return cost + scoutAvoidCost(link, length);
}

int scoutLowestCost(int length, RoadAttributes road)
{
    int cost;
    if (s_searchLevel > 3 && road.m_roadClass == 0 && road.m_lanes == 0 && road.m_speed <= 1 && s_economy <= FAST_LIMIT)
        cost = length * s_minimumPace;
    else if (road.m_roadClass > s_highestClass)
        cost = length * s_lowerPace;
    else
        cost = length * s_upperPace;
    if (length > 50000 && road.m_speed > 4)
        cost = (cost >> 4) * 19;
    if (s_isCoarse || s_isEstimated)
        cost >>= 5;
    return cost;
}

int scoutTrainCost(const RoadConnection *connection, RoadAttributes from, RoadAttributes to)
{
    const int cost = adaptCost(connection->m_travelTime, connection->m_length * LENGTH_FACTOR);
    if (connection->m_kind != 7)
        assertionFailed(0, s_file, 446);
    return cost;
}

int scoutConnectionCost(const RoadConnection *connection, RoadAttributes from, RoadAttributes to, int length)
{
    int cost = connectionTime(length, from.m_lanes, from.m_roadClass, from.m_speed);
    cost = (cost + connectionTime(length, to.m_lanes, to.m_roadClass, to.m_speed)) >> 1;
    if (connection->m_kind != 2)
        assertionFailed(0, s_file, 460);
    if ((connection->m_flags >> 4) & 1)
        cost += adaptCost((s_crossingTimes[from.m_roadClass] + s_crossingTimes[to.m_roadClass]) >> 1, 0);
    if (connection->m_isPenalised && !s_isCoarse && !s_isEstimated)
        cost += s_crossingPenalty;
    return cost;
}

int scoutLowestConnectionCost(const RoadConnection *connection, RoadAttributes from, RoadAttributes to)
{
    int cost;
    if (s_searchLevel > 3 && from.m_roadClass == 0 && from.m_lanes == 0 && from.m_speed <= 1 && s_economy <= FAST_LIMIT)
        cost = connection->m_length * s_minimumPace;
    else if (from.m_roadClass > s_highestClass)
        cost = connection->m_length * s_lowerPace;
    else
        cost = connection->m_length * s_upperPace;
    if (connection->m_length > 100000 && from.m_speed > 4)
        cost = (cost >> 4) * 19;
    if (s_isCoarse || s_isEstimated)
        cost >>= 5;
    return cost;
}
