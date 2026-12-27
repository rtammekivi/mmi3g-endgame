/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-omit-frame-pointer */
#include "scoutRoadLink.h"

struct ScoutPenalty {
    int m_pace;
    int m_fixed;
};

struct ScoutVariant {
    int m_reserved0[2];
    int m_region;
};

enum {
    REGION_MODE_OPEN = 4,
    REGION_MODE_TOWN = 6,
    REGION_MODE_LIMITED = 7,
    REGION_MODE_ANY = 9,
    REGION_MODE_CLOSED = 10
};
enum { DETOUR_NONE, DETOUR_SHORT, DETOUR_QUEUED, DETOUR_IGNORED };
enum { REGION_JAPAN = 2, NO_LIMIT = -1, ROAD_CITY = 3, ROAD_LOCAL = 4, LONGEST_DELAY = 210000, LONGEST_BLOCK = 50000 };
enum { LINK_SEASONAL_START = 0x8000, LANES_MASK = 0x1c00, LANES_RAMP = 0x1400 };
enum { LABEL_LANES_MASK = 0x38, LABEL_LANES_RAMP = 0x28, LABEL_PASSED = 0x8000 };
enum { FLAG_PLAIN = 0x20, FLAG_KEPT = 0x100, FLAG_NEAR = 0x40000, FLAG_LEFT = 0x80000 };

extern short s_hasTraffic __asm__("d_09c41cd4");
extern int s_ignoresDetours __asm__("d_09c41c78");
extern int s_economy __asm__("d_09c43f64");
extern int s_isCoarse __asm__("d_09c43e48");
extern int s_isEstimated __asm__("d_09c43e44");
extern char s_showsStart __asm__("d_09c43e78");
extern char s_showsLinks __asm__("d_09c43e7a");
extern char s_isDynamicShort __asm__("d_09a5b278");
extern short s_usesTraffic __asm__("d_09c43f3a");
extern short s_detourState __asm__("d_09c43fa0");
extern short s_hasDetour __asm__("d_09c454f4");
extern short s_isDetourLimited __asm__("d_09c454f2");
extern short s_isAvoiding __asm__("d_09c4b968");
extern int s_regionMode __asm__("d_09c454fc");
extern int s_farPaceDriven __asm__("d_09c43f70");
extern int s_nearPaceDriven __asm__("d_09c43f78");
extern int s_farPaceRemaining __asm__("d_09c43f6c");
extern int s_nearPaceRemaining __asm__("d_09c43f74");
extern int s_paceFactor __asm__("d_09a32bac");
extern int s_paceShift __asm__("d_09a32ba8");
extern const ScoutVariant *s_variant __asm__("d_09874968");
extern ScoutPenalty s_shortPenalty __asm__("d_09c4535c");
extern ScoutPenalty s_middlePenalty __asm__("d_09c45364");
extern int s_blockedPenalty __asm__("d_09c4538c");
extern ScoutPenalty s_restrictedPenalty __asm__("d_09c45390");
extern int s_basePenalty __asm__("d_09c45480");
extern int s_turnPenalty __asm__("d_09c45494");
extern int s_uTurnPenalty __asm__("d_09c4549c");
extern int s_avoidPenalty __asm__("d_09c454a4");
extern int s_startTurnFar __asm__("d_09c454ac");
extern int s_startTurnNear __asm__("d_09c454b0");
extern int s_paceStep __asm__("d_09c454bc");
extern int s_upperPace __asm__("d_09c454c4");
extern const ScoutTurnCosts s_noTurn __asm__("d_094276ec");
extern const char s_costsError[] __asm__("s_09427750");

int trafficDelay(int isBackward, unsigned from, int isFromReverse, int isFirst, unsigned to, int isToReverse,
                 int isUrban, unsigned *delays, const ScoutRestrictionState *state, ScoutRestrictionState *next,
                 int isLead) __asm__("FUN_0823a090");
int travelTime(int length, unsigned lanes, unsigned roadClass, unsigned speed) __asm__("FUN_0827e410");
int interpolateLength(int first, int second, int weight) __asm__("FUN_0823d558");
int tmcDelayAt(int passed, unsigned key, int *length) __asm__("FUN_0824cce0");
int isSingle(const ScoutLabel *label) __asm__("FUN_0823d590");
int scoutLimitOf(unsigned link) __asm__("FUN_082481a0");
int scoutIsLimitKept(unsigned link) __asm__("FUN_08248180");
int scoutIsAvoided(unsigned link) __asm__("FUN_08248140");
int regionIsKnown(int region) __asm__("FUN_0824895c");
int regionIsAvoided(int region) __asm__("FUN_0824897c");
int scoutEstimate(const ScoutLabel *label, int base) __asm__("FUN_08240e7c");
int queueDetour(ScoutLabel *previous, ScoutLabel *label, int cost, int direction,
                unsigned short length) __asm__("FUN_08239dc0");
short turnAngle(short from, short to) __asm__("FUN_08e80cf8");
int headingDifference(short left, short right) __asm__("FUN_08e80d30");
int scaleTurn(int angle, short roadClass) __asm__("FUN_0827e49c");

static inline int adaptCost(const int time, const int length)
{
    if (s_economy)
        return interpolateLength(time, length, s_economy);
    return time;
}

static inline int areBoth(const int first, const int second)
{
    return first & second;
}

static inline int isEither(const int first, const int second)
{
    return first | second;
}

static inline int detourCost(const ScoutLabel *label, unsigned target, int longest, char isBackward)
{
    const int drivenPace = (s_farPaceDriven * 7 + s_nearPaceDriven) >> 3;
    const int remainingPace = (s_farPaceRemaining * 7 + s_nearPaceRemaining) >> 3;
    const int cost = scoutEstimate(label, target);
    if (isBackward) {
        const int driven = drivenPace * (longest + 15000);
        const int remaining = remainingPace * (longest + 15000);
        return (((longest + 30000) * s_paceFactor >> s_paceShift) + longest + 19000) * s_upperPace + cost - driven -
               remaining;
    } else {
        const int driven = drivenPace * 15000;
        const int remaining = remainingPace * 15000;
        return (((longest + 30000) * s_paceFactor >> s_paceShift) + 19000) * s_upperPace + cost - driven - remaining;
    }
}

#define QUEUE_DETOUR(detour, label, cost, longest)                                                                     \
    if (s_isBackward) {                                                                                                \
        const unsigned state = label->m_options & SCOUT_LABEL_STATE;                                                   \
        if (isEither(state == SCOUT_LABEL_LIMITED, state == SCOUT_LABEL_PASSED) ? label->m_limit + 5000 < cost         \
                                                                                : cost > 5000) {                       \
            detour = queueDetour(0, label, cost, 200, 15000) ? DETOUR_NONE : DETOUR_QUEUED;                            \
        } else {                                                                                                       \
            detour = DETOUR_SHORT;                                                                                     \
        }                                                                                                              \
    } else {                                                                                                           \
        const unsigned state = label->m_options & SCOUT_LABEL_STATE;                                                   \
        if (isEither(state == SCOUT_LABEL_LIMITED, state == SCOUT_LABEL_PASSED) ? label->m_limit + 5000 < cost         \
                                                                                : cost > 5000) {                       \
            detour = queueDetour(0, label, cost, 200, longest + 15000 > 0xffff ? 0xffff : longest + 15000)             \
                         ? DETOUR_NONE                                                                                 \
                         : DETOUR_QUEUED;                                                                              \
        } else {                                                                                                       \
            detour = DETOUR_SHORT;                                                                                     \
        }                                                                                                              \
    }

ScoutTurnCosts scoutTurnCost(int *cost, ScoutLabel *label, const RoadLink *link, int isTurn, short angle,
                             short isSeasonal, short isRestricted, short isPrivate, short isGuided,
                             const ScoutRestrictionState *from, ScoutRestrictionState *to, unsigned target,
                             short isPassed, short isPlain)
{
    unsigned delays[10];
    int length[1];
    ScoutTurnCosts costs = {0, 0};
    int isBlocked = 0;
    int total = 0;
    int longest = 0;
    int isClosed;
    int mode;
    if (!link) {
        tmcTrace(&scoutTraceError, s_costsError, SCOUT_ERROR_ARGUMENT, 878, errorText(SCOUT_ERROR_ARGUMENT));
        return costs;
    }
    if (!cost) {
        tmcTrace(&scoutTraceError, s_costsError, SCOUT_ERROR_ARGUMENT, 879, errorText(SCOUT_ERROR_ARGUMENT));
        return costs;
    }
    if (!label) {
        tmcTrace(&scoutTraceError, s_costsError, SCOUT_ERROR_ARGUMENT, 880, errorText(SCOUT_ERROR_ARGUMENT));
        return costs;
    }
    if (label == s_rootLabel)
        mode = s_regionMode;
    else
        mode = (label->m_options >> 9) & 15;
    if (areBoth(s_hasTraffic != 0, !isPassed)) {
        const int count =
            trafficDelay(s_isBackward, label->m_previousLink, (label->m_options >> 19) & 1, 1, link->m_link,
                         link->m_isReverse, (link->m_options >> 26) & 1, delays, from, to, 0);
        if (count > 0) {
            int time = travelTime(1, s_isBackward ? (link->m_options >> 10) & 7 : (label->m_options >> 3) & 7,
                                  s_isBackward ? link->m_options & 7 : label->m_options & 7,
                                  s_isBackward ? (link->m_options >> 5) & 7 : (label->m_options >> 6) & 7);
            time = adaptCost(time, s_isDynamicShort ? 30 : 0);
            const unsigned *const end = delays + count;
            for (const unsigned *key = delays; key < end; key++) {
                length[0] = 0;
                const int delay = tmcDelayAt(time, *key, length);
                if (areBoth(label->m_isInherited, delay != 0))
                    return s_noTurn;
                if (delay) {
                    s_usesTraffic = 1;
                    if (delay < 0)
                        isBlocked = 1;
                    else
                        total += delay;
                    if (length[0] > longest)
                        longest = length[0];
                }
            }
            if (isBlocked && (s_showsStart || isSingle(s_rootLabel))) {
                total = s_restrictedPenalty.m_fixed;
                isBlocked = 0;
            }
            if (areBoth(!longest, isBlocked))
                longest = LONGEST_BLOCK;
            costs.m_cost += total;
        }
    } else if (to) {
        to->m_state = 2;
    }
    const unsigned first =
        s_isBackward ? link->m_link | (link->m_isReverse == 0) : ((label->m_options >> 19) & 1) | label->m_previousLink;
    const unsigned second = s_isBackward ? (((label->m_options >> 19) ^ 1) & 1) | label->m_previousLink
                                         : link->m_link | (link->m_isReverse == 1);
    const int region = link->m_region;
    int limit = scoutLimitOf(first);
    const int isLimited = limit != NO_LIMIT;
    isClosed = isLimited;
    if (!isLimited) {
        if ((s_showsStart || (s_rootLabel->m_depth <= 1 && isSingle(s_rootLabel))) &&
            hasOption(label->m_flags, FLAG_NEAR))
            *cost += s_middlePenalty.m_pace * link->m_length;
    } else {
        if (!scoutIsLimitKept(second))
            costs.m_cost += s_middlePenalty.m_fixed;
    }
    if (!isLimited) {
        if (regionIsKnown(region)) {
            if (regionIsAvoided(region))
                *cost += s_shortPenalty.m_pace * link->m_length;
        } else {
            limit = scoutBlockedLength(first);
            if (areBoth(label->m_flags >> 19, !isTurn) || scoutIsAvoided(s_isBackward ? first : second))
                *cost += s_shortPenalty.m_pace * link->m_length;
            if (isTurn) {
                if (s_isBackward ? scoutIsAvoided(first) && !hasOption(label->m_flags, FLAG_LEFT)
                                 : hasOption(label->m_flags, FLAG_LEFT) && !scoutIsAvoided(second))
                    costs.m_cost += s_shortPenalty.m_fixed;
            }
        }
    }
    int detour = DETOUR_NONE;
    if (isLimited) {
        if (s_showsStart || isSingle(s_rootLabel) || limit == NO_LIMIT)
            isClosed = 0;
    }
    if (isEither(total > LONGEST_DELAY, isBlocked) || total > longest * 14 || (limit != NO_LIMIT && !s_isAvoiding)) {
        int length = longest;
        if (length < limit)
            length = limit;
        if (areBoth(mode != REGION_MODE_ANY, mode != REGION_MODE_OPEN)) {
            const int gain = detourCost(label, target, length, s_isBackward);
            s_detourState = 0;
            if (mode == REGION_MODE_LIMITED) {
                QUEUE_DETOUR(detour, label, gain, length)
            } else if (mode == REGION_MODE_CLOSED && s_ignoresDetours)
                detour = DETOUR_IGNORED;
            else {
                QUEUE_DETOUR(detour, label, gain, length)
            }
            if (isEither(isBlocked, isClosed)) {
                s_hasDetour = 1;
                if (detour != DETOUR_IGNORED)
                    s_isDetourLimited = 1;
                return s_noTurn;
            }
            if (mode == REGION_MODE_LIMITED || (mode == REGION_MODE_TOWN && hasOption(label->m_flags, FLAG_KEPT))) {
                if (!detour) {
                    s_isDetourLimited = 1;
                    s_hasDetour = 1;
                }
            } else {
                s_hasDetour = 1;
                if (detour != DETOUR_IGNORED) {
                    s_isDetourLimited = 1;
                    if (areBoth(mode != REGION_MODE_CLOSED, !detour))
                        return s_noTurn;
                }
            }
        }
    } else if (areBoth(isClosed != 0, limit != NO_LIMIT) && s_isAvoiding) {
        s_hasDetour = 1;
        return s_noTurn;
    }
    if (s_showsLinks) {
        if (s_isBackward) {
            if (!hasOption(link->m_options, LINK_SEASONAL_START))
                costs.m_cost += s_blockedPenalty;
        } else {
            if (!hasOption(link->m_options, 0x80000000))
                costs.m_cost += s_blockedPenalty;
        }
    }
    if (isSeasonal != (int)((label->m_options >> 14) & 1)) {
        if ((isSeasonal ? link->m_options & 7 : label->m_options & 7) == ROAD_LOCAL) {
            short turn = turnAngle(angle, label->m_angle);
            if (s_isBackward != link->m_isStoredReverse)
                turn = -turn;
            if (turn > 0 && (!s_isCoarse || !s_isEstimated))
                costs.m_cost += s_turnPenalty;
        }
    }
    if (!isPlain) {
        if (!hasOption(label->m_flags, FLAG_PLAIN) && (link->m_surface & 3) == 1 &&
            (s_isBackward || !hasOption(label->m_options, LABEL_PASSED))) {
            const int difference = headingDifference(label->m_angle, angle);
            int turn = adaptCost(scaleTurn(difference, s_isBackward ? link->m_options & 7 : label->m_options & 7), 0);
            if (s_isCoarse && s_isEstimated)
                turn = 1;
            costs.m_cost += turn;
            if ((label->m_options & LABEL_LANES_MASK) != LABEL_LANES_RAMP &&
                (link->m_options & LANES_MASK) != LANES_RAMP) {
                int penalty = s_paceStep * difference;
                if (s_rootLabel->m_depth <= 3) {
                    if (s_rootLabel->m_depth <= 1)
                        penalty = 0;
                    else
                        penalty >>= 1;
                }
                costs.m_penalty += penalty;
            }
        }
        if (label->m_previousLink == link->m_link) {
            const int start = !s_rootLabel->m_parent ? s_startTurnNear : s_startTurnFar;
            if (s_variant->m_region == REGION_JAPAN && (link->m_options & 7) <= ROAD_CITY) {
                if (!s_isCoarse || !s_isEstimated) {
                    if (s_isBackward || s_uTurnPenalty > start)
                        costs.m_cost += s_uTurnPenalty;
                    else
                        costs.m_cost += start;
                }
            } else if (s_isBackward) {
                if (!s_isCoarse || !s_isEstimated)
                    costs.m_cost += s_avoidPenalty;
            } else {
                if (!s_isCoarse || !s_isEstimated)
                    costs.m_cost += start;
            }
        }
        if (s_isBackward ? areBoth(label->m_flags >> 1, !isRestricted)
                         : areBoth(!((label->m_flags >> 1) & 1), isRestricted != 0)) {
            if (!s_isCoarse || !s_isEstimated)
                costs.m_cost += s_basePenalty;
        }
    }
    return costs;
}
