/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "scoutRoadLink.h"
#include "scoutTree.h"

typedef struct CrossingHead {
    int m_values[3];
} CrossingHead;

typedef struct ScoutCrossing {
    CrossingHead m_head;
    RoadLink m_road;
    short m_count;
    RoadLink m_links[12];
} ScoutCrossing;

typedef struct ScoutHeading {
    unsigned m_link;
    char m_isReverse;
    short m_angle;
    short m_roadClass;
} ScoutHeading;

typedef struct ScoutHeadings {
    ScoutHeading m_entries[44];
    ScoutHeading *m_end;
    ScoutHeading *m_next;
    short m_roadClass;
} ScoutHeadings;

typedef struct ScoutBranch {
    int m_length;
    short m_angle;
    short m_isSeasonal;
    short m_isRestricted;
    short m_isPrivate;
    short m_isGuided;
    unsigned m_link;
    ScoutTurnCosts m_turn;
    int m_change;
    int m_endCost;
    int m_cost;
    int m_lowestCost;
    int m_leadLength;
    char m_priority;
    RoadPart m_part;
    short m_segment;
    int m_viaCost;
    ScoutRestrictionState m_restriction;
    short m_minimumClass;
    short m_isLocal;
    short m_isBetter;
    short m_isMeeting;
    short m_context;
    int m_linkCost;
    int m_linkLimit;
    int m_blockedCost;
    short m_isBlocked;
    ScoutHeading *m_heading;
} ScoutBranch;

enum {
    HEADINGS_COLLECTED = 2,
    ROAD_CLOSED = 3,
    MODE_NONE = 0,
    MODE_WAITING = 2,
    MODE_DONE = 3,
    MODE_JOINED = 4,
    MODE_MINOR = 5,
    MODE_LOWER = 6,
    MODE_LIMITED = 7,
    MODE_LOCKED = 8,
    MODE_PASSED = 9,
    MODE_CLOSED = 10
};

enum {
    LABEL_SLOW = 0x2000,
    LABEL_TOLL = 0x40000,
    LABEL_REVERSE = 0x80000,
    LABEL_TURNED = 0x100000,
    LABEL_JOINED = 0x800000,
    LABEL_MEETING = 0x1000000,
    LABEL_LOCAL = 0x4000000
};

enum {
    FLAG_START = 1,
    FLAG_TURN = 2,
    FLAG_PENALISED = 4,
    FLAG_BETTER = 0x80,
    FLAG_MINOR = 0x100,
    FLAG_HIGH = 0x200,
    FLAG_KEPT = 0x400,
    FLAG_TARGET = 0x800,
    FLAG_EXPANDED = 0x4000
};

extern short s_expanded __asm__("d_09c43fa4");
extern ScoutBranch *s_levels __asm__("d_09c45720");
extern ScoutBranch *s_branch __asm__("d_09c45724");
extern short s_level __asm__("d_09c4571c");
extern int s_isCoarse __asm__("d_09c43e48");
extern int s_isAtEnd __asm__("d_09c43e40");
extern int s_isEstimated __asm__("d_09c43e44");
extern short s_keepsClass __asm__("d_09c454f6");
extern short s_allowsMinor __asm__("d_09c454f8");
extern short s_isMinorChecked __asm__("d_09c454fa");
extern int s_regionMode __asm__("d_09c454fc");
extern short s_openCount __asm__("d_09c43f9a");
extern short s_totalCount __asm__("d_09c43fa2");
extern short s_limitedCount __asm__("d_09c43f9e");
extern short s_totalLimitedCount __asm__("d_09c43fa0");
extern short s_slowCount __asm__("d_09c43f98");
extern short s_totalSlowCount __asm__("d_09c43f9c");
extern ScoutLabel *s_targetBranch __asm__("d_09c454c8");
extern short s_targetLinkCount __asm__("d_09c454cc");
extern int s_targetLinks[] __asm__("d_09c454d0");
extern ScoutLabel *s_target __asm__("d_09c41c78");
extern unsigned s_forcedLink __asm__("d_09c454ec");
extern short s_isJoined __asm__("d_09c454f0");
extern short s_isTargetKept __asm__("d_09c454f2");
extern short s_isTargetFound __asm__("d_09c454f4");
extern short s_highestClass __asm__("d_09c43e66");
extern short s_currentClass __asm__("d_09c43e64");
extern char s_isLocalOpened __asm__("d_09c43e6c");
extern int s_bestCost __asm__("d_09c43fb8");
extern int s_drivenWeight __asm__("d_09c43f68");
extern ScoutQueue *s_openQueue __asm__("d_09c43e50");
extern ScoutHeadings s_headings __asm__("d_09c45500");
extern char s_headingMode __asm__("d_09c43f51");
extern short s_lastLevel __asm__("d_09c8928a");
extern short s_hasTurns __asm__("d_09c89288");
extern char s_ignoresPriority __asm__("d_09c43e78");
extern char s_ignoresBlocks __asm__("d_09c43e79");
extern char s_ignoresDirection __asm__("d_09c43e7a");
extern char s_isMarkBlocked __asm__("d_09c43e7c");
extern char s_isBlocked __asm__("d_09c43e7d");
extern char s_hasEmptyLink __asm__("d_09c43e7e");
extern char s_ignoresClass __asm__("d_09c43e7f");
extern short s_crossingCount __asm__("d_09c43e38");
extern int s_crossingPenalty __asm__("d_09c454a0");
extern int s_meetingPenalty __asm__("d_09c4548c");
extern short s_avoidsLower __asm__("d_09c41d04");
extern int s_economy __asm__("d_09c43f64");
extern const char s_tunnelDirections[][2] __asm__("d_094329f8");
extern const int s_turnTimes[] __asm__("d_09427610");
extern const int s_headingTimes[] __asm__("d_094275f0");
extern const char s_exFile[] __asm__("s_094277b8");
extern const char s_exError[] __asm__("s_09427810");

void *memcpy(void *to, const void *from, unsigned size);
int scoutIsOpened(unsigned link) __asm__("FUN_08248160");
int scoutIsStart(unsigned link) __asm__("FUN_082470c8");
int scoutIsEnd(unsigned link) __asm__("FUN_082470e4");
int scoutIsAvoided(unsigned link) __asm__("FUN_08248180");
int scoutIsMarkBlocked(unsigned link) __asm__("FUN_08248140");
void scoutEnterLevel(int step) __asm__("FUN_082423f8");
void scoutCheckLevel(const ScoutBranch *branch) __asm__("FUN_08242524");
void scoutReadLeads(int isStart) __asm__("FUN_0824a458");
int readScoutCrossing(const RoadPart *part, ScoutCrossing *crossing, int limit,
                      int isTurnSkipped) __asm__("FUN_0827074c");
int getScoutCrossingPart(const ScoutCrossing *crossing, int index, RoadPart *part) __asm__("FUN_0827076c");
int scoutCrossingKind(const ScoutCrossing *crossing) __asm__("FUN_082425e0");
short turnAngle(int from, int to) __asm__("FUN_08e80cf8");
int hasRestriction(int isClosed, int way, int state) __asm__("FUN_08273c08");
int scoutIsSingle(const ScoutLabel *label) __asm__("FUN_0823d590");
int findTurnCost(int *cost, int *limit, const RoadLink *from, const RoadLink *to, int length, int isBackward,
                 const void *fromState, void *toState) __asm__("FUN_0823bce4");
int scoutIsAgainstHeading(const RoadLink *link, int angle, int isReverse) __asm__("FUN_0824261c");
int scoutChangeCost(int *endCost, const ScoutLabel *label, const RoadLink *link, int isStart) __asm__("FUN_08240350");
int interpolateLength(int first, int second, int weight) __asm__("FUN_0823d558");
int readNoTurns(unsigned from, int direction, int size, int *vectorCount, int *pairCount, unsigned *vectors,
                char *starts, unsigned char *pairs, unsigned *regions) __asm__("FUN_082707e8");
int scoutAddMeeting(ScoutLabel *label, ScoutLabel *other, int extra) __asm__("FUN_0824649c");
int scoutIsCheaper(const ScoutLabel *label, int cost, const ScoutLabel *other) __asm__("FUN_08240130");
void scoutMoveBranch(ScoutLabel *label, ScoutLabel *branch, int cost, int limit) __asm__("FUN_082498e8");
void scoutAppendBranch(ScoutLabel *label, ScoutLabel *branch) __asm__("FUN_082492dc");
void scoutUpdatePriority(ScoutLabel *label) __asm__("FUN_082408fc");
void scoutEnterLink(ScoutLabel *label, const RoadLink *link, int length, int angle, short isFirst,
                    short isKept) __asm__("FUN_082409fc");
void scoutSortQueue(ScoutQueue *queue) __asm__("FUN_08245dec");
void processScoutQueue(void) __asm__("FUN_08239f28");
unsigned scoutFollowMark(unsigned link, int isReverse) __asm__("FUN_0823c844");
unsigned scoutFollowRoad(unsigned link, int isReverse) __asm__("FUN_0823c7d0");
void scoutExpandLabel(ScoutQueue *queue, ScoutLabel *label) __asm__("FUN_08242688");

static __inline__ int isOne(int value)
{
    if (value == 1)
        return 1;
    return 0;
}

static __inline__ unsigned labelLink(const ScoutLabel *label)
{
    unsigned link = label->m_previousLink;
    if (s_isBackward ? !hasOption(label->m_options, LABEL_REVERSE) : isOne((label->m_options >> 19) & 1))
        link |= 1;
    return link;
}

static __inline__ unsigned roadLinkOf(const RoadLink *road)
{
    unsigned link = road->m_link;
    if (s_isBackward ? !road->m_isReverse : isOne(road->m_isReverse))
        link |= 1;
    return link;
}

static __inline__ int adaptCost(const int time, const int length)
{
    if (s_economy)
        return interpolateLength(time, length, s_economy);
    return time;
}

static __inline__ int isLinkAhead(const RoadLink *link)
{
    const unsigned state = link->m_reserved24 & 0xc0;
    if (state == 0xc0)
        return 1;
    if (link->m_isReverse == 1)
        return state == 0x80;
    return state == 0x40;
}

static __inline__ int isStateAhead(const RoadLink *const link)
{
    {
        RoadLink road = *link;
        return isLinkAhead(&road);
    }
}

static __inline__ int isStateBehind(const RoadLink road)
{
    const unsigned state = road.m_reserved24 & 0xc0;
    if (state == 0xc0)
        return 1;
    if (road.m_isReverse == 1)
        return state == 0x40;
    return state == 0x80;
}

static __inline__ void removeLink(ScoutCrossing *crossing, int index)
{
    if (index < crossing->m_count - 1)
        crossing->m_links[index] = crossing->m_links[crossing->m_count - 1];
    crossing->m_count--;
}

static __inline__ int removeStateLinks(ScoutCrossing *crossing)
{
    int isReduced = 0;
    const int isAhead = isStateAhead(&crossing->m_road);
    short i;
    for (i = 0; i < crossing->m_count;) {
        const int isRemoved =
            isAhead ? crossing->m_links[i].m_link != crossing->m_road.m_link : isStateBehind(crossing->m_links[i]);
        if (isRemoved) {
            removeLink(crossing, i);
            isReduced = 1;
        } else {
            i++;
        }
    }
    return isReduced;
}

static __inline__ int roadSurface(const RoadLink *link)
{
    return link->m_surface;
}

static __inline__ int isNarrow(const RoadLink *const link)
{
    return link->m_lanes == 1 || link->m_lanes == 3 || link->m_lanes == 0 || link->m_lanes == 5;
}

static __inline__ int isRoadRestricted(const RoadLink *link)
{
    const int isClosed = link->m_closed;
    {
        RoadAttributes way;
        RoadAttributes state;
        way = *(const RoadAttributes *)&link->m_wayOptions;
        state = *(const RoadAttributes *)&link->m_reserved24;
        return hasRestriction(isClosed, *(int *)&way, *(int *)&state);
    }
}

static __inline__ int isRestrictionChange(const RoadLink *road, const RoadLink *previous)
{
    const unsigned to = hasOption(road->m_wayOptions, 0x600);
    const int isRestricted = to != 0;
    const unsigned from = hasOption(previous->m_wayOptions, 0x600);
    if (from) {
        if (!to)
            return 1;
        return 0;
    }
    return to != 0;
}

static __inline__ void updateEstimated(unsigned link)
{
    if (s_isAtEnd || !s_isCoarse)
        s_isEstimated = scoutIsOpened(link);
    else
        s_isEstimated = s_isCoarse;
}

static __inline__ void indexLinks(const ScoutCrossing *crossing, const unsigned *vectors, char *indexes)
{
    int i;
    for (i = 0; i < crossing->m_count; i++) {
        const unsigned link = crossing->m_links[i].m_link;
        int j;
        indexes[i] = 12;
        for (j = 0; j < 12; j++) {
            if (vectors[j] == link) {
                indexes[i] = j;
                break;
            }
        }
    }
}

static __inline__ int isDirectionOpen(const RoadLink *link)
{
    return (link->m_options & 24) != 24 && link->m_isReverse + (int)link->m_direction != 2;
}

static __inline__ int hasSingleExit(const ScoutCrossing *crossing, const char *indexes, const unsigned char *pairs,
                                    int count, short roadClass, int from, int isTurned)
{
    short exits = 0;
    int i;
    const unsigned char fromPair = indexes[from] << 4;
    for (i = 0; i < crossing->m_count; i++) {
        if (i != from && (int)crossing->m_links[i].m_roadClass <= roadClass && isDirectionOpen(&crossing->m_links[i])) {
            if (count > 0) {
                const unsigned pair = (unsigned char)(fromPair | indexes[i]);
                if ((unsigned char)indexes[i] > 11)
                    assertionFailed(0, s_exFile, 247);
                if ((unsigned char)indexes[from] > 11)
                    assertionFailed(0, s_exFile, 248);
                int j;
                for (j = 0; j < count; j++)
                    if (pairs[j] == pair)
                        break;
                if (j >= count)
                    exits++;
            } else {
                exits++;
            }
        }
    }
    if (!isTurned)
        exits++;
    return exits == 1;
}

static __inline__ int hasSingleEntry(const ScoutCrossing *crossing, short roadClass)
{
    short entries = 0;
    int i;
    for (i = 0; i < crossing->m_count; i++) {
        const RoadLink *const link = &crossing->m_links[i];
        if (link->m_link != crossing->m_road.m_link && (int)link->m_roadClass <= roadClass &&
            (link->m_options & 24) != 24 && link->m_isReverse + (int)link->m_direction != 2 &&
            hasOption(link->m_options, 0x8000))
            entries++;
    }
    return entries == 1;
}

static __inline__ void setState(ScoutLabel *label, unsigned state)
{
    label->m_state = state >> 9;
}

static __inline__ void dequeue(ScoutLabel *label)
{
    if (hasOption(label->m_flags, SCOUT_LABEL_QUEUED))
        scoutRemoveLabel(s_openQueue, label);
    else if (hasOption(label->m_flags, SCOUT_LABEL_WAITING))
        scoutRemoveWaiting(s_openQueue, label);
}

static __inline__ int storedClass(const ScoutLabel *label)
{
    return label->m_targets == 1 ? (short)label->m_links[1] : (int)(label->m_options & 7);
}

static __inline__ int min(int first, int second)
{
    return first < second ? first : second;
}

static __inline__ void keepLinks(const ScoutLabel *label, int *links)
{
    int j;
    for (j = 1; j < label->m_targets; j++) {
        const int k = j - 1;
        links[k] = label->m_links[j];
    }
}

void scoutExpandLabel(ScoutQueue *queue, ScoutLabel *label)
{
    ScoutBranch levels[41];
    ScoutCrossing crossing;
    RoadPart part;
    ScoutTraffic *traffic;
    int previousAngle;
    int angle;
    short i;
    int lowestAngle;
    int isReverseKept;
    int isTurnNeeded;
    ScoutBranch *reverse;
    int hasPlain;
    int isLowerAvoided;
    int hasBetter;
    int isRestrictionChanged;
    short betterCount;
    short loops;
    unsigned firstLink;
    int lowestLevel;
    short highest;
    int isClassLimited;
    int hasHigh;
    int isTurned;
    int isNew;
    int isLocal = 0;
    int isAvoided = 0;
    int isMarkBlocked = 0;
    int isCoarse = 0;
    int isTurnedBack;
    int isReal;
    int isTargetReached = 0;
    unsigned improvedLink = 0;
    const ScoutLabel *passed;
    unsigned mainLink = 0;
    int isRepeated;
    int hasChoice;
    short isBlocked;
    short step;
    int kind = 0;
    ScoutLabel *found;
    s_expanded++;
    s_levels = levels;
    s_rootLabel = label;
    isTurnedBack = 0;
    {
        const unsigned link = labelLink(s_rootLabel);
        s_isCoarse = ((s_rootLabel->m_flags >> 20) & 1) || scoutIsOpened(link);
        if (s_isBackward)
            s_isAtEnd = scoutIsStart(link);
        else
            s_isAtEnd = scoutIsEnd(link);
    }
    isRepeated = 0;
    isNew = !((s_rootLabel->m_flags >> 14) & 1);
    s_rootLabel->m_flags |= FLAG_EXPANDED;
    s_regionMode = (s_rootLabel->m_options >> 9) & 15;
    if (s_regionMode == MODE_PASSED || s_regionMode == MODE_CLOSED)
        s_keepsClass = 1;
    else
        s_keepsClass = 0;
    switch (s_regionMode) {
    case MODE_NONE:
        scoutFreeLabel(s_rootLabel, 0);
        s_totalCount--;
        s_openCount--;
        return;
    case MODE_LOCKED:
        s_rootLabel->m_flags &= ~FLAG_KEPT;
        scoutFreeLabel(s_rootLabel, 0);
        s_totalCount--;
        s_openCount--;
        return;
    case MODE_DONE:
        scoutFreeLabel(s_rootLabel, 0);
        s_totalCount--;
        s_openCount--;
        return;
    }
    const int isMinor = s_regionMode == MODE_LIMITED || s_regionMode == MODE_MINOR;
    if (isMinor || s_regionMode == MODE_CLOSED || s_regionMode == MODE_PASSED) {
        s_totalCount--;
        s_openCount--;
        s_totalLimitedCount++;
        s_limitedCount++;
        s_allowsMinor = 1;
        s_isMinorChecked = s_regionMode != MODE_PASSED;
    } else {
        if (hasOption(s_rootLabel->m_options, LABEL_SLOW)) {
            s_totalCount--;
            s_openCount--;
            s_slowCount++;
            s_totalSlowCount++;
        }
        s_allowsMinor = s_isMinorChecked = isMinor;
    }
    s_targetBranch = 0;
    passed = 0;
    s_target = 0;
    s_forcedLink = 0;
    if (s_regionMode == MODE_PASSED) {
        s_targetLinkCount = 0;
        setState(s_rootLabel, SCOUT_LABEL_NEW);
        ScoutLabel *branch;
        branch = s_rootLabel->m_children;
        if (branch) {
            ScoutLabel *next;
            do {
                if (branch->m_kind == SCOUT_LABEL_OPEN && hasOption(branch->m_flags, FLAG_TARGET)) {
                    if (!s_forcedLink) {
                        branch->m_flags &= ~FLAG_TARGET;
                        s_forcedLink = branch->m_links[0];
                        keepLinks(branch, s_targetLinks);
                        s_targetLinkCount = branch->m_targets - 1;
                        s_targetBranch = branch;
                        s_target = (ScoutLabel *)branch->m_limit;
                    } else {
                        setState(s_rootLabel, SCOUT_LABEL_DROPPED);
                        break;
                    }
                }
                next = branch->m_sibling;
                branch = next;
            } while (next);
        }
        if (!s_forcedLink)
            longjmp(s_errorContext, 66);
    } else {
        s_target = s_regionMode == MODE_CLOSED ? (ScoutLabel *)s_rootLabel->m_limit : 0;
    }
    if (s_target && (s_target->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_PASSED) {
        passed = s_target;
        s_target = 0;
    }
    hasBetter = 0;
    betterCount = 0;
    isRestrictionChanged = 0;
    s_isTargetKept = 0;
    s_isTargetFound = 0;
    s_isJoined = 0;
    if (s_regionMode == MODE_LIMITED &&
        (s_limitedCount > 3000 || s_totalLimitedCount > 900 ||
         s_rootLabel->m_priority >= ((s_rootLabel->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_LIMITED ||
                                             (s_rootLabel->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_PASSED
                                         ? s_rootLabel->m_limit
                                         : 0))) {
        s_totalLimitedCount--;
        s_limitedCount--;
        if (!s_rootLabel->m_children) {
            if ((int)(s_rootLabel->m_options & 7) <= s_currentClass ||
                (s_isLocalOpened && (s_rootLabel->m_options & (LABEL_LOCAL | 7)) == (LABEL_LOCAL | 1))) {
                setState(s_rootLabel, 0xc00);
                s_rootLabel->m_reserved136 = 1;
                scoutUpdatePriority(s_rootLabel);
            } else {
                setState(s_rootLabel, 0x600);
            }
            scoutInsertLabel(queue, s_rootLabel);
            processScoutQueue();
            return;
        }
    } else {
        if (!s_isCoarse && s_bestCost > 0 && s_regionMode <= MODE_WAITING &&
            s_rootLabel->m_reserved40 + s_rootLabel->m_costOffset + s_rootLabel->m_cost +
                    s_rootLabel->m_driven * s_drivenWeight >
                s_bestCost &&
            (s_regionMode != MODE_LIMITED || !scoutHasLiveBranch(s_rootLabel))) {
            scoutFreeLabel(s_rootLabel, 1);
            processScoutQueue();
            return;
        }
        loops = 0;
        firstLink = ((s_rootLabel->m_options >> 19) & 1) | s_rootLabel->m_previousLink;
        lowestLevel = 8;
        isBlocked = (s_rootLabel->m_flags >> 21) & 1;
        step = -1;
        do {
            step++;
            if (step == 0 || s_rootLabel->m_depth <= 1) {
                const unsigned link = labelLink(s_rootLabel);
                s_rootLabel->m_isAvoided = s_rootLabel->m_isAvoided || scoutIsAvoided(link);
                s_rootLabel->m_isMarkBlocked = s_rootLabel->m_isMarkBlocked || scoutIsMarkBlocked(link);
            }
            loops++;
            if (loops > 8000)
                longjmp(s_errorContext, 40);
            scoutEnterLevel(0);
            s_headings.m_end = &s_headings.m_entries[44];
            s_headings.m_next = s_headings.m_entries;
            s_headings.m_roadClass = s_rootLabel->m_options & 7;
            s_branch->m_restriction.m_state = 2;
            s_branch->m_isMeeting = 0;
            s_branch->m_isBetter = 0;
            s_branch->m_lowestCost = 0;
            s_branch->m_isBlocked = 0;
            hasChoice = 0;
            reverse = 0;
            isReverseKept = 0;
            isClassLimited = 0;
            isTurned = ((s_rootLabel->m_options >> 20) & 1) || (s_isBackward && s_rootLabel->m_depth <= 4);
            isLowerAvoided = 0;
            scoutReadLeads(s_rootLabel->m_depth == 0 && step == 0);
            if (s_lastLevel == -1 || hasOption(s_rootLabel->m_options, LABEL_TURNED)) {
                s_branch->m_isMeeting = isLowerAvoided;
                if (!readRoadPart(s_rootLabel->m_previousLink, (s_rootLabel->m_options >> 19) & 1, &part)) {
                    int limit;
                    if ((int)part.m_road.m_roadClass > s_highestClass)
                        highest = part.m_road.m_roadClass;
                    else
                        highest = s_highestClass;
                    if (highest > s_currentClass)
                        highest = s_currentClass;
                    if (highest > 3)
                        s_rootLabel->m_flags |= FLAG_HIGH;
                    if (!s_forcedLink && s_regionMode != MODE_CLOSED && !s_ignoresBlocks &&
                        !hasOption(s_rootLabel->m_flags, FLAG_START) && !s_ignoresClass && !s_isCoarse) {
                        limit = 7;
                        if (hasOption(s_rootLabel->m_flags, FLAG_HIGH))
                            limit = 7;
                        else
                            limit = 3;
                        if (!s_allowsMinor && !(s_regionMode == MODE_JOINED)) {
                            limit = highest;
                            isClassLimited = 1;
                        }
                    } else
                        limit = 7;
                    if (s_isLocalOpened && limit == 0) {
                        limit = 1;
                        isLocal = 1;
                    }
                    s_crossingCount++;
                    const int error = readScoutCrossing(&part, &crossing, limit, !isTurned);
                    if (!error || s_rootLabel->m_depth <= 0) {
                        if (error) {
                            tmcTrace(&scoutTraceError, s_exError, 62, 1372, errorText(62));
                            {
                                const RoadPart *const from = &part;
                                crossing.m_head = *(const CrossingHead *)from;
                                memcpy(&crossing.m_road, &from->m_road, sizeof crossing.m_road);
                            }
                            crossing.m_count = 1;
                            {
                                RoadPart next;
                                if (readRoadPart(crossing.m_road.m_link, !crossing.m_road.m_isReverse, &next) == -1)
                                    longjmp(s_errorContext, 63);
                                memcpy(&crossing.m_links[0], &next.m_road, sizeof crossing.m_road);
                            }
                        }
                        const int isReduced = removeStateLinks(&crossing);
                        if (s_hasTurns) {
                            int k;
                            const ScoutCrossing *c;
                            for (k = 0; c = &crossing, k < c->m_count; k++) {
                                const RoadLink *const road = &c->m_links[k];
                                ScoutBranch *lead;
                                for (lead = levels; lead < s_branch; lead++)
                                    if ((lead->m_link & ROAD_LINK_MASK) == road->m_link &&
                                        lead->m_cost < s_crossingPenalty)
                                        lead->m_cost += s_crossingPenalty;
                            }
                        }
                        if (s_hasTurns) {
                            ScoutBranch *lead;
                            for (lead = levels; lead < s_branch; lead++) {
                                if ((lead->m_link & ROAD_LINK_MASK) == crossing.m_road.m_link &&
                                    lead->m_cost >= s_crossingPenalty) {
                                    kind = scoutCrossingKind(&crossing);
                                    if (kind)
                                        lead->m_cost -= s_crossingPenalty;
                                    break;
                                }
                            }
                        }
                        if (s_headingMode == HEADINGS_COLLECTED && !kind)
                            kind = scoutCrossingKind(&crossing);
                        const RoadLink *road;
                        const RoadLink *other = crossing.m_links;
                        const RoadLink *const end = &crossing.m_links[crossing.m_count];
                        mainLink = 0;
                        if (!isReduced) {
                            for (; other != end; other++) {
                                if (other->m_link == crossing.m_road.m_link)
                                    continue;
                                const unsigned roadClass = other->m_roadClass;
                                if (roadClass < crossing.m_road.m_roadClass) {
                                    mainLink = 0;
                                    break;
                                }
                                if (roadClass == crossing.m_road.m_roadClass) {
                                    if (!mainLink) {
                                        mainLink = other->m_link |
                                                   (s_isBackward ? !other->m_isReverse : other->m_isReverse == 1);
                                    } else {
                                        mainLink = 0;
                                        break;
                                    }
                                }
                            }
                        }
                        short j;
                        if (s_isCoarse ? crossing.m_count > (isTurned ? 2 : 1) : isLocal) {
                            ScoutCrossing *c;
                            for (j = 0; c = &crossing, j < c->m_count;) {
                                RoadLink *const link = &c->m_links[j];
                                if ((int)link->m_roadClass <= highest ||
                                    (s_isCoarse && scoutIsOpened(roadLinkOf(link))) ||
                                    (isLocal && (((int)link->m_urban - 1) & 3) + 1 > 2 && link->m_roadClass < 2)) {
                                    j++;
                                } else {
                                    if (j < crossing.m_count - 1)
                                        memcpy(link, &crossing.m_links[crossing.m_count - 1], sizeof *link);
                                    crossing.m_count--;
                                }
                            }
                        }
                        if (crossing.m_count > 1)
                            hasChoice = 1;
                        isTurnNeeded = 0;
                        if (s_isBackward && s_rootLabel->m_depth <= 4 &&
                            !s_tunnelDirections[(&crossing.m_road)->m_direction][(&crossing.m_road)->m_isReverse])
                            isTurnNeeded = 1;
                        lowestAngle = -50;
                        previousAngle = s_rootLabel->m_angle;
                        hasPlain = 0;
                        isLowerAvoided = 0;
                        hasBetter = 0;
                        betterCount = 0;
                        if (crossing.m_road.m_lanes == 1 || crossing.m_road.m_lanes == 3 ||
                            crossing.m_road.m_lanes == 0) {
                            for (road = crossing.m_links, i = crossing.m_count - 1; i != -1; i--, road++) {
                                if (!road->m_direction) {
                                    hasPlain = 1;
                                    break;
                                }
                            }
                        }
                        if (s_avoidsLower && !crossing.m_road.m_lanes) {
                            for (road = crossing.m_links, i = crossing.m_count - 1; i != -1; i--, road++) {
                                if (road->m_roadClass > crossing.m_road.m_roadClass && road->m_roadClass < 4 &&
                                    (s_isBackward ? road->m_direction != ROAD_CLOSED &&
                                                        road->m_isReverse + (int)road->m_direction != 2
                                                  : road->m_direction != ROAD_CLOSED &&
                                                        (int)road->m_direction - road->m_isReverse != 1)) {
                                    isLowerAvoided = 1;
                                    break;
                                }
                            }
                        }
                        road = crossing.m_links;
                        isReal = isTurned ? crossing.m_count != 2 : crossing.m_count != 1;
                        for (i = 0; i < crossing.m_count; i++, road++) {
                            s_branch->m_isMeeting = 0;
                            s_branch->m_isBetter = 0;
                            s_branch->m_lowestCost = 0;
                            s_branch->m_isBlocked = 0;
                            if (s_headingMode == HEADINGS_COLLECTED && s_headings.m_next < s_headings.m_end &&
                                !(s_hasTurns && isRoadRestricted(road))) {
                                const short turn = turnAngle(road->m_angle, crossing.m_road.m_angle);
                                s_headings.m_next->m_angle =
                                    s_isBackward == crossing.m_road.m_isStoredReverse ? turn : -turn;
                                s_headings.m_next->m_link = road->m_link;
                                s_headings.m_next->m_isReverse = road->m_isReverse;
                                s_headings.m_next->m_roadClass = road->m_roadClass;
                                s_branch->m_heading = s_headings.m_next;
                                s_headings.m_next++;
                            }
                            if (s_allowsMinor && !s_keepsClass && !hasOption(road->m_options, 0x80000) &&
                                !((int)road->m_roadClass <= highest && road->m_roadClass <= 1))
                                continue;
                            const unsigned link =
                                road->m_link | (s_isBackward ? !road->m_isReverse : road->m_isReverse == 1);
                            updateEstimated(link);
                            if (isRoadRestricted(road) && (s_hasTurns || isBlocked)) {
                                if (!s_isCoarse || !s_isEstimated)
                                    continue;
                                s_branch->m_isBlocked = 1;
                            }
                            if (s_forcedLink && road->m_link != (s_forcedLink & ROAD_LINK_MASK))
                                continue;
                            if (road->m_roadClass < crossing.m_road.m_roadClass) {
                                hasBetter = 1;
                                s_branch->m_isBetter = hasBetter;
                            }
                            if (road->m_roadClass <= crossing.m_road.m_roadClass) {
                                betterCount++;
                                s_branch->m_isBetter = 1;
                            }
                            if (isRestrictionChange(road, &crossing.m_road)) {
                                isRestrictionChanged = 1;
                                s_branch->m_isBetter = isRestrictionChanged;
                            }
                            short turn;
                            int length = road->m_length;
                            angle = road->m_angle;
                            if (!length) {
                                length = 1;
                                angle = s_rootLabel->m_angle;
                                s_hasEmptyLink = 1;
                            }
                            if (s_forcedLink) {
                                isReverseKept = 1;
                            } else if (isTurnNeeded && isReal && road->m_link != crossing.m_road.m_link) {
                                turn = crossing.m_road.m_isStoredReverse ? turnAngle(angle, previousAngle)
                                                                         : -turnAngle(angle, previousAngle);
                                if (turn < lowestAngle) {
                                    lowestAngle = turn;
                                    isReverseKept =
                                        (int)road->m_options < 0 && (int)road->m_direction - road->m_isReverse != 1;
                                }
                            }
                            if (road->m_isToll && !hasOption(s_rootLabel->m_options, LABEL_TOLL) && !s_ignoresBlocks &&
                                !hasOption(s_rootLabel->m_flags, FLAG_START))
                                continue;
                            if (s_isBackward) {
                                if (!s_ignoresDirection && !hasOption(road->m_options, 0x8000))
                                    continue;
                                if (road->m_isReverse + (int)road->m_direction == 2 &&
                                    (!s_ignoresDirection || road->m_roadClass <= 3))
                                    continue;
                            } else {
                                if (!s_ignoresDirection && (int)road->m_options >= 0)
                                    continue;
                                if ((int)road->m_direction - road->m_isReverse == 1 &&
                                    (!s_ignoresDirection || road->m_roadClass <= 3))
                                    continue;
                            }
                            if ((s_branch->m_priority = scoutMarkPriority(link)) == 2) {
                                if (!s_isBackward && scoutIsSingle(s_rootLabel) && !isReal) {
                                    s_branch->m_priority = 0;
                                } else {
                                    s_isMarkBlocked = 1;
                                    if (!s_ignoresDirection)
                                        continue;
                                }
                            }
                            if (!s_branch->m_priority)
                                s_branch->m_priority = 0;
                            if (findTurnCost(&s_branch->m_linkCost, &s_branch->m_linkLimit, &crossing.m_road, road, 0,
                                             s_isBackward, &s_rootLabel->m_context, &s_branch->m_context) &&
                                !s_ignoresBlocks && !hasOption(s_rootLabel->m_flags, FLAG_START))
                                continue;
                            if (isLowerAvoided && !road->m_lanes && ((s_rootLabel->m_flags >> 22) & 3) <= 1)
                                continue;
                            if (road->m_wayOptions && !s_ignoresBlocks &&
                                scoutIsAgainstHeading(road, angle, s_isBackward)) {
                                s_isBlocked = 1;
                                continue;
                            }
                            if (road->m_link == crossing.m_road.m_link) {
                                if ((!((s_rootLabel->m_options >> 20) & 1) & !isTurnNeeded) ||
                                    ((&crossing.m_road)->m_lanes == 5 ||
                                     hasOption((&crossing.m_road)->m_wayOptions, 0xc000000))) {
                                    if (hasOption(s_rootLabel->m_options, LABEL_TURNED))
                                        isTurnedBack = 1;
                                    continue;
                                }
                                reverse = s_branch;
                            } else if (!s_ignoresPriority && roadSurface(road) == 1 &&
                                       (!((s_rootLabel->m_flags >> 5) & 1) & (isReal != 0))) {
                                if (isNarrow(&crossing.m_road) && isNarrow(road) && crossing.m_road.m_roadClass < 5 &&
                                    road->m_roadClass < 5) {
                                    turn = turnAngle(angle, previousAngle);
                                    if (s_isBackward != road->m_isStoredReverse)
                                        turn = -turn;
                                    if (turn > 100) {
                                        if (hasPlain)
                                            continue;
                                    }
                                }
                            }
                            if (!length) {
                                length = 1;
                                angle = s_rootLabel->m_angle;
                                s_hasEmptyLink = 1;
                            }
                            if (getScoutCrossingPart(&crossing, i, &s_branch->m_part) == -1)
                                break;
                            s_branch->m_link = link;
                            s_branch->m_length = length;
                            s_branch->m_isSeasonal = s_branch->m_part.m_road.m_isSeasonal;
                            s_branch->m_isRestricted = s_branch->m_part.m_road.m_restriction != 0;
                            s_branch->m_isPrivate = s_branch->m_part.m_road.m_isPrivate;
                            s_branch->m_isGuided = s_branch->m_part.m_road.m_isRoundabout;
                            {
                                ScoutRestrictionState state;
                                state.m_state = (s_rootLabel->m_flags >> 3) & 3;
                                state.m_restriction = s_rootLabel->m_reserved92;
                                s_branch->m_turn =
                                    scoutTurnCost(&s_branch->m_blockedCost, s_rootLabel, &s_branch->m_part.m_road,
                                                  isReal, angle, s_branch->m_isSeasonal, s_branch->m_isRestricted,
                                                  s_branch->m_isPrivate, s_branch->m_isGuided, &state,
                                                  &s_branch->m_restriction, s_branch->m_lowestCost, 0, 0);
                            }
                            s_branch->m_change =
                                scoutChangeCost(&s_branch->m_endCost, s_rootLabel, &s_branch->m_part.m_road,
                                                s_rootLabel->m_depth == 0 && step == 0);
                            s_branch->m_turn.m_cost += s_branch->m_change;
                            if (s_branch->m_turn.m_cost == -1)
                                continue;
                            s_branch->m_turn.m_cost += s_branch->m_linkLimit;
                            if (isReal) {
                                unsigned vectors[12];
                                char starts[20];
                                unsigned char pairs[100];
                                char indexes[12];
                                int pairCount = -1;
                                int vectorCount;
                                const unsigned lowest = road->m_roadClass > crossing.m_road.m_roadClass
                                                            ? road->m_roadClass
                                                            : crossing.m_road.m_roadClass;
                                int k;
                                const ScoutCrossing *c;
                                for (k = 0; c = &crossing, k < c->m_count; k++) {
                                    if (c->m_links[k].m_link != road->m_link &&
                                        c->m_links[k].m_link != c->m_road.m_link &&
                                        c->m_links[k].m_roadClass <= lowest) {
                                        const int turnClass = s_isBackward ? road->m_roadClass : c->m_road.m_roadClass;
                                        int cost = adaptCost(s_turnTimes[turnClass], 0);
                                        if (s_isCoarse && s_isEstimated)
                                            cost = 1;
                                        if (!s_isBackward) {
                                            if (pairCount == -1) {
                                                if (!readNoTurns(crossing.m_road.m_link, crossing.m_road.m_isReverse,
                                                                 100, &vectorCount, &pairCount, vectors, starts, pairs,
                                                                 0)) {
                                                    if (pairCount > 0)
                                                        indexLinks(&crossing, vectors, indexes);
                                                } else {
                                                    pairCount = 0;
                                                }
                                            }
                                            if (hasSingleExit(&crossing, indexes, pairs, pairCount, lowest, i,
                                                              isTurned))
                                                cost = 0;
                                        } else {
                                            if (hasSingleEntry(&crossing, lowest))
                                                cost = 0;
                                        }
                                        s_branch->m_turn.m_cost += cost;
                                        s_branch->m_turn.m_penalty += cost >> 3;
                                        break;
                                    }
                                }
                            }
                            s_branch->m_segment = scoutNextVia(s_rootLabel->m_segment, &s_branch->m_part, s_isBackward,
                                                               &s_branch->m_viaCost);
                            s_branch->m_cost = 0;
                            s_branch->m_lowestCost = 0;
                            s_branch->m_leadLength = 0;
                            s_branch->m_minimumClass = -1;
                            s_branch->m_isLocal = 0;
                            s_branch->m_angle = angle;
                            scoutEnterLevel(1);
                        }
                        if (reverse && (!((s_rootLabel->m_options >> 20) & 1) & !isReverseKept)) {
                            s_branch--;
                            *reverse = *s_branch;
                            s_level--;
                            betterCount--;
                        }
                    }
                }
            }
            s_branch = s_levels;
            if (s_level != 1 || s_branch->m_segment != s_rootLabel->m_segment || s_branch->m_priority > 0 ||
                hasBetter || isRestrictionChanged || betterCount > 1 || s_forcedLink || !isNew || s_isTargetFound ||
                (hasOption(s_rootLabel->m_options, LABEL_SLOW) && !s_branch->m_part.m_road.m_isGuided))
                break;
            if (((s_rootLabel->m_options >> 13) & 1) & (hasChoice != 0)) {
                s_branch->m_isBetter = 1;
                break;
            }
            if (s_rootLabel->m_targets > 7)
                break;
            if (s_isAtEnd || !s_isCoarse)
                s_isEstimated = scoutIsOpened(s_branch->m_link);
            else
                s_isEstimated = s_isCoarse;
            if (s_regionMode != MODE_PASSED && s_regionMode != MODE_CLOSED) {
                found = scoutFindLabel(!s_isBackward, s_branch->m_link, SCOUT_ANY_SEGMENT);
                if (found) {
                    int cost = s_branch->m_turn.m_cost;
                    if (!found->m_depth) {
                        cost -= s_branch->m_change;
                        if (s_rootLabel->m_depth || step)
                            cost += s_branch->m_endCost;
                    }
                    scoutAddMeeting(s_rootLabel, found, s_branch->m_cost + cost);
                    s_branch->m_isMeeting = 1;
                    break;
                }
            }
            if (s_target && (unsigned)s_target->m_links[0] == s_branch->m_link) {
                found = s_target;
            } else if (passed && (unsigned)passed->m_links[0] == s_branch->m_link) {
                found = (ScoutLabel *)passed;
            } else {
                found = scoutFindLabel(s_isBackward, s_branch->m_link, s_branch->m_segment);
                if (found && !found->m_parent && !found->m_children)
                    found = 0;
            }
            if (found && s_allowsMinor && !hasOption(found->m_flags, FLAG_MINOR) && found != s_target &&
                found != passed) {
                if (hasOption(found->m_flags, FLAG_KEPT))
                    improvedLink = found->m_links[0];
                if (s_regionMode != MODE_JOINED && found->m_parent && found->m_parent->m_kind == SCOUT_LABEL_OPEN &&
                    !scoutIsCheaper(s_rootLabel, s_branch->m_cost + s_branch->m_turn.m_cost, found)) {
                    dequeue(found->m_parent);
                    setState(found->m_parent, 0x800);
                    if (found->m_parent != s_rootLabel)
                        scoutInsertLabel(s_openQueue, found->m_parent);
                    else
                        s_isJoined = 1;
                }
                break;
            }
            if ((s_regionMode == MODE_PASSED || s_regionMode == MODE_CLOSED) && found != s_target && found != passed)
                found = 0;
            if (s_regionMode == MODE_JOINED) {
                if (found && found->m_parent != s_rootLabel &&
                    scoutIsCheaper(s_rootLabel, s_branch->m_cost + s_branch->m_turn.m_cost, found)) {
                    scoutMoveBranch(s_rootLabel, found, s_branch->m_cost + s_branch->m_turn.m_cost,
                                    s_branch->m_lowestCost + s_branch->m_turn.m_penalty);
                    scoutSortQueue(s_openQueue);
                    s_level = 0;
                    break;
                }
            }
            if (found) {
                int isKept = 0;
                if (s_regionMode == MODE_CLOSED && found->m_parent && found->m_parent->m_kind == SCOUT_LABEL_OPEN &&
                    ((found->m_parent->m_flags >> 10) & 1))
                    isKept = 1;
                {
                    int isReached = 0;
                    if (found == s_target || found == passed)
                        isReached = 1;
                    isTargetReached = isReached;
                }
                if (isKept || scoutIsCheaper(s_rootLabel, s_branch->m_cost + s_branch->m_turn.m_cost, found)) {
                    scoutMoveBranch(s_rootLabel, found, s_branch->m_cost + s_branch->m_turn.m_cost,
                                    s_branch->m_lowestCost + s_branch->m_turn.m_penalty);
                    scoutUpdatePriority(found);
                    scoutSortQueue(s_openQueue);
                } else {
                    traffic = scoutAllocateTraffic(
                        s_branch->m_link, s_branch->m_segment, s_branch->m_part.m_road.m_roadClass,
                        found->m_costOffset + found->m_cost, s_branch->m_cost + s_branch->m_turn.m_cost,
                        s_branch->m_lowestCost + s_branch->m_turn.m_penalty, s_branch->m_context, s_isBackward,
                        s_regionMode == MODE_LIMITED);
                    if (traffic) {
                        ((ScoutLabel *)traffic)->m_sibling = s_rootLabel->m_children;
                        s_rootLabel->m_children = (ScoutLabel *)traffic;
                    }
                }
                s_level = 0;
                break;
            }
            if (s_regionMode != MODE_PASSED && s_regionMode != MODE_CLOSED &&
                scoutImproveTraffic(s_isBackward, s_branch->m_link,
                                    s_rootLabel->m_reserved40 + s_rootLabel->m_costOffset + s_rootLabel->m_cost +
                                        s_branch->m_cost + s_branch->m_turn.m_cost,
                                    s_branch->m_segment, s_branch->m_part.m_road.m_roadClass,
                                    s_branch->m_cost + s_branch->m_turn.m_cost,
                                    s_branch->m_lowestCost + s_branch->m_turn.m_penalty, s_branch->m_context,
                                    s_regionMode == MODE_LIMITED, &traffic)) {
                if (traffic) {
                    ((ScoutLabel *)traffic)->m_sibling = s_rootLabel->m_children;
                    s_rootLabel->m_children = (ScoutLabel *)traffic;
                }
                s_level = 0;
                break;
            }
            if (scoutIsRestricted(s_isBackward, s_branch->m_link,
                                  s_rootLabel->m_reserved40 + s_rootLabel->m_costOffset + s_rootLabel->m_cost +
                                      s_branch->m_cost + s_branch->m_turn.m_cost,
                                  s_branch->m_segment, s_allowsMinor)) {
                s_level = 0;
                break;
            }
            {
                const int isMain = s_lastLevel != -1 || s_branch->m_link == mainLink;
                if (isRepeated && isMain)
                    s_rootLabel->m_links[s_rootLabel->m_targets - 1] = s_branch->m_link;
                else
                    s_rootLabel->m_links[s_rootLabel->m_targets++] = s_branch->m_link;
                isRepeated = isMain;
            }
            s_rootLabel->m_isTurn = s_branch->m_isRestricted;
            s_rootLabel->m_context = s_branch->m_context;
            s_rootLabel->m_restrictionState = s_branch->m_restriction.m_state;
            s_rootLabel->m_reserved92 = s_branch->m_restriction.m_restriction;
            scoutEnterLink(s_rootLabel, &s_branch->m_part.m_road, s_branch->m_length, s_branch->m_angle, 0, 1);
            s_rootLabel->m_reserved40 += s_branch->m_cost;
            s_rootLabel->m_penalty += s_branch->m_lowestCost;
            s_rootLabel->m_reserved40 += s_branch->m_turn.m_cost;
            s_rootLabel->m_penalty += s_branch->m_turn.m_penalty;
            s_rootLabel->m_reserved40 += s_branch->m_blockedCost;
            s_rootLabel->m_reserved40 += s_branch->m_linkCost;
            if (s_rootLabel->m_reserved40 < 0)
                s_rootLabel->m_reserved40 = 0;
            if (hasOption(s_rootLabel->m_flags, FLAG_TURN) && s_rootLabel->m_penalty > 9999999)
                s_rootLabel->m_flags |= FLAG_PENALISED;
            if (s_branch->m_isMeeting) {
                s_rootLabel->m_options |= LABEL_MEETING;
                s_rootLabel->m_penalty += s_meetingPenalty;
            }
            {
                const unsigned link = ((s_rootLabel->m_options >> 19) & 1) | s_rootLabel->m_previousLink;
                if (loops > 1 && link == firstLink) {
                    s_level = 0;
                    break;
                }
                if (s_lastLevel != -1 && s_lastLevel < lowestLevel) {
                    firstLink = link;
                    lowestLevel = s_lastLevel;
                }
            }
            if (s_level == 1) {
                s_isCoarse = s_isEstimated;
                if (s_isBackward)
                    s_isAtEnd = scoutIsStart(s_branch->m_link);
                else
                    s_isAtEnd = scoutIsEnd(s_branch->m_link);
            }
        } while (s_level == 1);
        if (s_branch != s_levels)
            assertionFailed(0, s_exFile, 2637);
        if (s_level == 1) {
            isCoarse = (short)s_isCoarse;
            isAvoided = s_rootLabel->m_isAvoided;
            isMarkBlocked = s_rootLabel->m_isMarkBlocked;
        }
        if (s_headingMode == HEADINGS_COLLECTED && kind == 1) {
            for (i = 0; i < s_level; i++) {
                ScoutBranch *const branch = &s_branch[i];
                if (branch && branch->m_heading) {
                    const short turn = branch->m_heading->m_angle;
                    int best = -181;
                    if (turn >= 15 && turn <= 174) {
                        const ScoutHeading *nearest = 0;
                        const ScoutHeading *heading;
                        for (heading = s_headings.m_entries; heading < s_headings.m_next; heading++) {
                            if (heading->m_roadClass <= s_headings.m_roadClass && heading->m_angle < turn &&
                                heading->m_angle > best) {
                                best = heading->m_angle;
                                nearest = heading;
                            }
                        }
                        if (nearest && (nearest->m_roadClass < branch->m_heading->m_roadClass ||
                                        nearest->m_roadClass < s_headings.m_roadClass)) {
                            const int roadClass = min(branch->m_heading->m_roadClass, s_headings.m_roadClass);
                            branch->m_turn.m_cost += adaptCost(s_headingTimes[roadClass], 0);
                        }
                    }
                }
            }
        }
        hasHigh = 0;
        for (i = 0; i < s_level; i++) {
            if ((int)s_branch[i].m_part.m_road.m_roadClass <= s_highestClass &&
                s_branch[i].m_part.m_road.m_lanes != 5 && !hasOption(s_branch[i].m_part.m_road.m_options, 0x2000)) {
                hasHigh = 1;
                break;
            }
        }
        for (i = 0; i < s_level; s_branch++, i++) {
            if (!s_branch->m_link)
                continue;
            if (s_rootLabel->m_reserved40 + s_rootLabel->m_costOffset + s_rootLabel->m_cost + s_branch->m_cost < 0)
                longjmp(s_errorContext, 41);
            if (s_isAtEnd || !s_isCoarse)
                s_isEstimated = scoutIsOpened(s_branch->m_link);
            else
                s_isEstimated = s_isCoarse;
            if (s_regionMode != MODE_PASSED && s_regionMode != MODE_CLOSED) {
                found = scoutFindLabel(!s_isBackward, s_branch->m_link, SCOUT_ANY_SEGMENT);
                if (found) {
                    int cost = s_branch->m_turn.m_cost;
                    if (!found->m_depth) {
                        cost -= s_branch->m_change;
                        if (s_rootLabel->m_depth || step)
                            cost += s_branch->m_endCost;
                    }
                    scoutAddMeeting(s_rootLabel, found, s_branch->m_cost + cost);
                    s_branch->m_isMeeting = 1;
                }
            }
            if (s_target && (unsigned)s_target->m_links[0] == s_branch->m_link) {
                found = s_target;
            } else if (passed && (unsigned)passed->m_links[0] == s_branch->m_link) {
                found = (ScoutLabel *)passed;
            } else {
                found = scoutFindLabel(s_isBackward, s_branch->m_link, s_branch->m_segment);
                if (found && !found->m_parent && !found->m_children)
                    found = 0;
            }
            if (found && s_allowsMinor && !hasOption(found->m_flags, FLAG_MINOR) && found != s_target &&
                found != passed) {
                if (hasOption(found->m_flags, FLAG_KEPT))
                    improvedLink = found->m_links[0];
                if (s_regionMode != MODE_JOINED && found->m_parent && found->m_parent->m_kind == SCOUT_LABEL_OPEN &&
                    !scoutIsCheaper(s_rootLabel, s_branch->m_cost + s_branch->m_turn.m_cost, found)) {
                    dequeue(found->m_parent);
                    setState(found->m_parent, 0x800);
                    if (found->m_parent != s_rootLabel)
                        scoutInsertLabel(s_openQueue, found->m_parent);
                    else
                        s_isJoined = 1;
                }
                found = 0;
            }
            if ((s_regionMode == MODE_PASSED || s_regionMode == MODE_CLOSED) && found != s_target && found != passed)
                found = 0;
            if (s_regionMode == MODE_JOINED) {
                if (found && found->m_parent != s_rootLabel &&
                    scoutIsCheaper(s_rootLabel, s_branch->m_cost + s_branch->m_turn.m_cost, found)) {
                    scoutMoveBranch(s_rootLabel, found, s_branch->m_cost + s_branch->m_turn.m_cost,
                                    s_branch->m_lowestCost + s_branch->m_turn.m_penalty);
                    scoutUpdatePriority(found);
                    scoutSortQueue(s_openQueue);
                }
            } else if (found) {
                int isKept = 0;
                if (s_regionMode == MODE_CLOSED && found->m_parent && found->m_parent->m_kind == SCOUT_LABEL_OPEN &&
                    ((found->m_parent->m_flags >> 10) & 1))
                    isKept = 1;
                isTargetReached = isTargetReached || found == s_target || found == passed;
                if (isKept || scoutIsCheaper(s_rootLabel, s_branch->m_cost + s_branch->m_turn.m_cost, found)) {
                    scoutMoveBranch(s_rootLabel, found, s_branch->m_cost + s_branch->m_turn.m_cost,
                                    s_branch->m_lowestCost + s_branch->m_turn.m_penalty);
                    scoutUpdatePriority(found);
                    scoutSortQueue(s_openQueue);
                } else {
                    traffic = scoutAllocateTraffic(
                        s_branch->m_link, s_branch->m_segment, s_branch->m_part.m_road.m_roadClass,
                        found->m_costOffset + found->m_cost, s_branch->m_cost + s_branch->m_turn.m_cost,
                        s_branch->m_lowestCost + s_branch->m_turn.m_penalty, s_branch->m_context, s_isBackward,
                        s_regionMode == MODE_LIMITED);
                    if (traffic) {
                        ((ScoutLabel *)traffic)->m_sibling = s_rootLabel->m_children;
                        s_rootLabel->m_children = (ScoutLabel *)traffic;
                    }
                }
            } else if (s_regionMode != MODE_PASSED && s_regionMode != MODE_CLOSED &&
                       scoutImproveTraffic(s_isBackward, s_branch->m_link,
                                           s_rootLabel->m_reserved40 + s_rootLabel->m_costOffset + s_rootLabel->m_cost +
                                               s_branch->m_cost + s_branch->m_turn.m_cost,
                                           s_branch->m_segment, s_branch->m_part.m_road.m_roadClass,
                                           s_branch->m_cost + s_branch->m_turn.m_cost,
                                           s_branch->m_lowestCost + s_branch->m_turn.m_penalty, s_branch->m_context,
                                           s_regionMode == MODE_LIMITED, &traffic)) {
                if (traffic) {
                    ((ScoutLabel *)traffic)->m_sibling = s_rootLabel->m_children;
                    s_rootLabel->m_children = (ScoutLabel *)traffic;
                }
            } else {
                if (!s_forcedLink && s_regionMode != MODE_CLOSED && s_regionMode != MODE_PASSED &&
                    scoutIsRestricted(s_isBackward, s_branch->m_link,
                                      s_rootLabel->m_reserved40 + s_rootLabel->m_costOffset + s_rootLabel->m_cost +
                                          s_branch->m_cost + s_branch->m_turn.m_cost,
                                      s_branch->m_segment, s_isMinorChecked))
                    continue;
                if (isClassLimited && hasHigh && s_currentClass <= 4 &&
                    (int)s_branch->m_part.m_road.m_roadClass > s_highestClass)
                    continue;
                scoutCheckLevel(s_branch);
                ScoutLabel *created =
                    scoutCreateLabel(&s_branch->m_part, s_branch->m_priority, 0, s_branch->m_segment, s_rootLabel);
                if (!created)
                    longjmp(s_errorContext, 5);
                if (isCoarse)
                    created->m_flags |= 0x100000;
                if (isAvoided)
                    created->m_flags |= 0x40000;
                if (isMarkBlocked)
                    created->m_flags |= 0x80000;
                if (s_branch->m_isBlocked)
                    created->m_flags |= 0x200000;
                if (isTurnedBack)
                    created->m_options |= LABEL_TURNED;
                created->m_isStart = hasOption(s_rootLabel->m_flags, FLAG_START) && (int)created->m_options < 0;
                if (isLowerAvoided && hasOption(created->m_flags, 0xc00000))
                    created->m_lowerCount--;
                if (s_branch->m_minimumClass > (int)(created->m_options & 7)) {
                    if (created->m_targets != 1)
                        assertionFailed(0, s_exFile, 3028);
                    created->m_links[1] = s_branch->m_minimumClass;
                } else {
                    if (created->m_targets != 1)
                        assertionFailed(0, s_exFile, 3030);
                    created->m_links[1] = created->m_options & 7;
                }
                if (s_branch->m_isLocal)
                    created->m_options |= LABEL_LOCAL;
                created->m_isMinor = s_allowsMinor;
                if (s_branch->m_isBetter)
                    created->m_flags |= FLAG_BETTER;
                if (s_regionMode == MODE_LOWER && s_rootLabel->m_reserved136 > 0) {
                    setState(created, 0xc00);
                    created->m_reserved136 = s_rootLabel->m_reserved136 - 1;
                } else if (s_regionMode == MODE_MINOR && s_rootLabel->m_reserved136 > 0) {
                    setState(created, 0xa00);
                    created->m_reserved136 = s_rootLabel->m_reserved136 - 1;
                } else {
                    setState(created, SCOUT_LABEL_NEW);
                }
                created->m_turnTime += s_branch->m_viaCost;
                created->m_context = s_branch->m_context;
                created->m_leadLength = s_branch->m_leadLength;
                created->m_costOffset = s_branch->m_cost + s_branch->m_turn.m_cost;
                created->m_startCost = s_branch->m_lowestCost + s_branch->m_turn.m_penalty;
                created->m_reserved40 += s_branch->m_blockedCost;
                created->m_reserved40 += s_branch->m_linkCost;
                if (created->m_reserved40 < 0)
                    created->m_reserved40 = 0;
                created->m_reserved44 += s_branch->m_blockedCost;
                created->m_reserved44 += s_branch->m_linkCost;
                if (created->m_reserved44 < 0)
                    created->m_reserved44 = 0;
                if (s_branch->m_isMeeting)
                    created->m_penalty += s_meetingPenalty;
                scoutAppendBranch(s_rootLabel, created);
                if (s_branch->m_isMeeting)
                    created->m_options |= LABEL_MEETING;
                scoutUpdatePriority(created);
                scoutInsertLabel(queue, created);
            }
        }
    }
    if (((s_target != 0) | (passed != 0)) && (isTargetReached || s_isTargetKept)) {
        if (s_targetBranch)
            s_targetBranch->m_limit = 0;
        else
            s_rootLabel->m_limit = 0;
    }
    processScoutQueue();
    if (s_regionMode == MODE_JOINED)
        return;
    if ((s_rootLabel->m_options & SCOUT_LABEL_STATE) == SCOUT_LABEL_DROPPED)
        scoutInsertLabel(s_openQueue, s_rootLabel);
    if (!scoutHasLiveBranch(s_rootLabel) && !hasOption(s_rootLabel->m_options, LABEL_JOINED)) {
        if (s_regionMode == MODE_PASSED)
            longjmp(s_errorContext, 66);
        scoutFreeBranches(s_rootLabel);
        if (hasOption(s_rootLabel->m_flags, 0x18400)) {
            if (s_regionMode != MODE_CLOSED)
                s_rootLabel->m_flags &= ~FLAG_MINOR;
            setState(s_rootLabel, SCOUT_LABEL_PASSED);
            scoutInsertLabel(s_openQueue, s_rootLabel);
        } else if (s_regionMode == MODE_LIMITED && s_isJoined && !s_isTargetKept) {
            scoutInsertLabel(s_openQueue, s_rootLabel);
        } else {
            scoutFreeLabel(s_rootLabel, 1);
        }
    } else if (s_regionMode == MODE_PASSED || s_regionMode == MODE_CLOSED) {
        if (isTargetReached || s_isTargetKept)
            return;
        ScoutLabel *next;
        int isAmbiguous;
        int attempt;
        if (s_forcedLink)
            improvedLink = s_forcedLink;
        for (attempt = 1; attempt <= 7; attempt++) {
            int best;
            ScoutLabel *branch;
            short j;
            next = 0;
            isAmbiguous = 0;
            best = 8;
            switch (attempt) {
            case 1:
                if (passed) {
                    for (branch = s_rootLabel->m_children; branch; branch = branch->m_sibling) {
                        if (branch->m_kind == SCOUT_LABEL_OPEN && hasOption(branch->m_flags, FLAG_MINOR) &&
                            branch->m_links[0] == passed->m_links[0]) {
                            next = branch;
                            passed = 0;
                            break;
                        }
                    }
                }
                break;
            case 2:
                if (improvedLink) {
                    for (branch = s_rootLabel->m_children; branch; branch = branch->m_sibling) {
                        if (branch->m_kind == SCOUT_LABEL_OPEN && hasOption(branch->m_flags, FLAG_MINOR) &&
                            branch->m_links[0] == (int)improvedLink) {
                            next = branch;
                            break;
                        }
                    }
                }
                break;
            case 3:
                for (j = 0; j < s_targetLinkCount; j++) {
                    for (branch = s_rootLabel->m_children; branch; branch = branch->m_sibling) {
                        if (branch->m_kind == SCOUT_LABEL_OPEN && hasOption(branch->m_flags, FLAG_MINOR) &&
                            branch->m_links[0] == s_targetLinks[j]) {
                            next = branch;
                            goto found;
                        }
                    }
                }
                break;
            case 4:
            case 5:
                for (branch = s_rootLabel->m_children; branch; branch = branch->m_sibling) {
                    if (branch->m_kind == SCOUT_LABEL_OPEN && hasOption(branch->m_flags, FLAG_MINOR) &&
                        branch->m_targets == 1 &&
                        (branch->m_links[0] & ROAD_LINK_MASK) !=
                            (s_rootLabel->m_links[s_rootLabel->m_targets - 1] & ROAD_LINK_MASK) &&
                        !(attempt == 5 && s_isLocalOpened && (branch->m_options & (LABEL_LOCAL | 7)) == 1)) {
                        const int roadClass = storedClass(branch);
                        if (roadClass < best) {
                            best = roadClass;
                            next = branch;
                            isAmbiguous = 0;
                        } else if (roadClass == best && next && branch->m_links[0] != next->m_links[0]) {
                            isAmbiguous = 1;
                        }
                    }
                }
                break;
            case 6: {
                const unsigned last = s_rootLabel->m_links[s_rootLabel->m_targets - 1];
                int isReverse = last & 1;
                if (s_isBackward)
                    isReverse = !isReverse;
                const unsigned link = last & ROAD_LINK_MASK;
                unsigned target = scoutFollowMark(link, isReverse);
                if (!target)
                    target = scoutFollowRoad(link, isReverse);
                if (!target)
                    break;
                ScoutLabel *sibling;
                branch = s_rootLabel->m_children;
                if (branch)
                    do {
                        if (branch->m_kind == SCOUT_LABEL_OPEN && hasOption(branch->m_flags, FLAG_MINOR) &&
                            branch->m_targets == 1 &&
                            (branch->m_links[0] & ROAD_LINK_MASK) !=
                                (s_rootLabel->m_links[s_rootLabel->m_targets - 1] & ROAD_LINK_MASK) &&
                            (branch->m_links[0] & ROAD_LINK_MASK) == target) {
                            if (!next)
                                next = branch;
                            else
                                isAmbiguous = 1;
                        }
                        sibling = branch->m_sibling;
                        branch = sibling;
                    } while (sibling);
                break;
            }
            default:
                longjmp(s_errorContext, 65);
            }
found:
            if (next && !isAmbiguous)
                break;
        }
        if (next) {
            dequeue(next);
            setState(next, SCOUT_LABEL_CLOSED);
            next->m_limit = (int)(passed ? passed : s_target);
            scoutInsertLabel(s_openQueue, next);
        }
    }
}
