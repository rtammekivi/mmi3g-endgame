/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-omit-frame-pointer */
#include "scoutRoadLink.h"

struct RoadCrossingLink {
    union {
        unsigned m_options;
        struct {
            unsigned short m_kind : 3;
            unsigned short m_reserved3 : 13;
            unsigned short m_isReverse : 1;
            unsigned short m_reserved17 : 15;
        };
    };
    int m_reserved4[2];
    int m_length;
    unsigned m_link;
};

struct ScoutHeading {
    unsigned m_link;
    char m_isReverse;
    short m_angle;
    short m_roadClass;
};

struct ScoutHeadings {
    int m_reserved0[5];
    ScoutHeading *m_end;
    ScoutHeading *m_next;
};

struct ScoutBranch {
    int m_length;
    short m_angle;
    short m_isSeasonal;
    short m_isRestricted;
    short m_isPrivate;
    short m_isGuided;
    unsigned m_link;
    ScoutTurnCosts m_turn;
    int m_reserved28[5];
    char m_priority;
    RoadPart m_part;
    short m_segment;
    int m_viaCost;
    ScoutRestrictionState m_restriction;
    short m_reserved136;
    short m_reserved138;
    int m_reserved140;
    int m_state[2];
    int m_extraCost;
};

enum { CROSSING_TURN = 2, CROSSING_REVERSE = 0x10000, ROAD_TOLL = 0x40000, ROAD_CLOSED = 3, HEADINGS_COLLECTED = 2 };

extern char s_headingMode __asm__("d_09c43f51");
extern ScoutHeadings s_headings __asm__("d_09c456fc");
extern char s_ignoresBlocks __asm__("d_09c43e79");
extern char s_isBlocked __asm__("d_09c43e7d");
extern char s_hasEmptyLink __asm__("d_09c43e7e");
extern int s_isCoarse __asm__("d_09c43e48");
extern short s_allowsMinor __asm__("d_09c454f8");
extern int s_blockedPenalty __asm__("d_09c4535c");

void measureRange(const RoadPlace *from, const RoadPlace *to, int *range, short *angle) __asm__("FUN_0827c708");
int turnAngle(short from, short to) __asm__("FUN_08e80cf8");
int scoutIsOpened(unsigned link) __asm__("FUN_08248160");
int scoutMarkPriority(unsigned link) __asm__("FUN_0824751c");
int findTurnCost(int *cost, int *limit, const RoadLink *from, const RoadLink *to, int length, int isBackward,
                 const void *fromState, void *toState) __asm__("FUN_0823bce4");
int scoutIsAgainstHeading(const RoadLink *link, short angle, int isReverse) __asm__("FUN_0824261c");
int regionIsKnown(short region) __asm__("FUN_0824895c");
int regionIsAvoided(short region) __asm__("FUN_0824897c");
int scoutReadBranch(ScoutLabel *label, const RoadPart *part, const RoadCrossingLink *crossing, int roadLevel, int isLocal,
                    ScoutBranch *branch) __asm__("FUN_0824a030");

static inline int isOne(int value)
{
    if (value == 1)
        return 1;
    return 0;
}

static inline int isCrossingOpened(const RoadCrossingLink *crossing)
{
    unsigned link = crossing->m_link;
    if (s_isBackward ? !hasOption(crossing->m_options, CROSSING_REVERSE) : isOne(crossing->m_isReverse))
        link |= 1;
    return scoutIsOpened(link);
}

int scoutReadBranch(ScoutLabel *label, const RoadPart *part, const RoadCrossingLink *crossing, int roadLevel, int isLocal,
                    ScoutBranch *branch)
{
    branch->m_link = s_isBackward ? !crossing->m_isReverse | crossing->m_link : crossing->m_isReverse | crossing->m_link;
    if (readRoadPart(crossing->m_link, crossing->m_isReverse, &branch->m_part) == -1)
        return 0;
    if (s_headingMode == HEADINGS_COLLECTED && s_headings.m_next < s_headings.m_end && crossing->m_kind == CROSSING_TURN) {
        short angle;
        measureRange(&branch->m_part.m_road.m_place, &part->m_road.m_place, 0, &angle);
        const int turn = turnAngle(angle, part->m_road.m_angle);
        s_headings.m_next->m_angle = s_isBackward == part->m_road.m_isStoredReverse ? turn : -turn;
        s_headings.m_next->m_link = branch->m_part.m_road.m_link;
        s_headings.m_next->m_isReverse = branch->m_part.m_road.m_isReverse;
        s_headings.m_next->m_roadClass = branch->m_part.m_road.m_roadClass;
        s_currentLevel->m_heading = s_headings.m_next;
        s_headings.m_next++;
    }
    if (!s_ignoresBlocks) {
        if (branch->m_part.m_road.m_roadClass > roadLevel &&
            !(s_allowsMinor && hasOption(branch->m_part.m_road.m_options, 0x80000))) {
            if (!s_isCoarse || !isCrossingOpened(crossing))
                return 0;
        }
        if (s_isBackward ? branch->m_part.m_road.m_direction == ROAD_CLOSED ||
                    branch->m_part.m_road.m_isReverse + (int)branch->m_part.m_road.m_direction == 2
                         : branch->m_part.m_road.m_direction == ROAD_CLOSED ||
                    (int)branch->m_part.m_road.m_direction - branch->m_part.m_road.m_isReverse == 1)
            return 0;
    }
    if (findTurnCost(&s_currentLevel->m_cost, &s_currentLevel->m_limit, &part->m_road, &branch->m_part.m_road,
                     crossing->m_kind == CROSSING_TURN ? 1 : crossing->m_length, s_isBackward, &s_rootLabel->m_context,
                     branch->m_state) &&
        !s_ignoresBlocks)
        return 0;
    s_currentLevel->m_limit += s_currentLevel->m_cost;
    s_currentLevel->m_cost = 0;
    if (!s_ignoresBlocks) {
        branch->m_priority = scoutMarkPriority(branch->m_link);
        if (!branch->m_priority)
            branch->m_priority = 0;
        if (branch->m_part.m_road.m_wayOptions &&
            scoutIsAgainstHeading(&branch->m_part.m_road, branch->m_part.m_road.m_angle, s_isBackward)) {
            s_isBlocked = 1;
            return 0;
        }
        if (hasOption(branch->m_part.m_road.m_options, ROAD_TOLL) && !hasOption(label->m_options, ROAD_TOLL) &&
            !hasOption(label->m_flags, 1))
            return 0;
    } else {
        branch->m_priority = 0;
    }
    if (crossing->m_kind != CROSSING_TURN) {
        const short region = branch->m_part.m_road.m_region;
        if (regionIsKnown(region) && regionIsAvoided(region)) {
            RoadLink *road = &branch->m_part.m_road;
            __asm__ __volatile__("");
            const int crossingLength = crossing->m_length;
            __asm__ __volatile__("");
            const int length = crossingLength + road->m_length;
            s_currentLevel->m_blockedCost += s_blockedPenalty * length;
        }
    }
    branch->m_isSeasonal = branch->m_part.m_road.m_isSeasonal;
    branch->m_isRestricted = branch->m_part.m_road.m_restriction != 0;
    branch->m_isPrivate = branch->m_part.m_road.m_isPrivate;
    if (crossing->m_kind == CROSSING_TURN) {
        ScoutRestrictionState state;
        state.m_state = (label->m_flags >> 3) & 3;
        state.m_restriction = label->m_reserved92;
        branch->m_turn = scoutTurnCost(&s_currentLevel->m_blockedCost, label, &branch->m_part.m_road, 1,
                                       branch->m_part.m_road.m_angle, branch->m_isSeasonal, branch->m_isRestricted,
                                       branch->m_isPrivate, branch->m_isGuided, &state, &branch->m_restriction, 0, 0, 1);
        if (branch->m_turn.m_cost == -1)
            return 0;
    } else {
        branch->m_turn.m_cost = 0;
        branch->m_turn.m_penalty = 0;
    }
    branch->m_length = branch->m_part.m_road.m_length;
    branch->m_angle = branch->m_part.m_road.m_angle;
    if (!branch->m_length) {
        branch->m_length = 1;
        branch->m_angle = label->m_angle;
        s_hasEmptyLink = 1;
    }
    branch->m_segment = scoutNextVia(label->m_segment, &branch->m_part, s_isBackward, &branch->m_viaCost);
    branch->m_reserved136 = -1;
    branch->m_reserved138 = 0;
    branch->m_turn.m_cost += branch->m_extraCost;
    return 1;
}
