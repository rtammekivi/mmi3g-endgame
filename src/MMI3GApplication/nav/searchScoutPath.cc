/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: longjmp=0x08049cac _setjmp=0x0804cb0c memset=0x0804b7cc memcpy=0x08049910 __sdivsi3_i4=0x08048e3c */
#include "scoutError.h"

extern "C" void longjmp(int *jump, int value);
extern "C" int _setjmp(int *jump);
void saveSignals(int *jump, int isSaved) __asm__("FUN_0804c578");
void *clearMemory(void *to, int value, unsigned int size) __asm__("memset");
void *copyMemory(void *to, const void *from, unsigned int size) __asm__("memcpy");

#define SAVE_JUMP(jump) (saveSignals(jump, 1), _setjmp(jump))

struct CWayPoint {
    int m_wayId;
    int m_segment;
    unsigned short m_offset;
    unsigned short m_length;
};

struct CScoutTarget {
    int m_type;
    int m_values[3];
    int m_wayCount;
    int m_value;
    const int *m_ways;
    CWayPoint m_point;
    int m_values2[10];
};

struct CScoutLink {
    int m_way;
    int m_points[3];
    unsigned int m_class : 3;
    unsigned int m_direction : 2;
    unsigned int m_unused : 27;
    int m_values[8];
    short m_heading;
    char m_isReverse;
};

struct CScoutHead {
    int m_values[3];
};

struct CScoutPart : public CScoutHead, public CScoutLink {
};

struct CScoutLabel {
    int m_values[20];
    union {
        unsigned int m_flags;
        struct {
            unsigned int m_kind : 3;
            unsigned int m_unused : 6;
            unsigned int m_state : 4;
            unsigned int m_isPending : 1;
            unsigned int m_unused2 : 18;
        };
    };

    int isPending() const { return (short)(m_flags >> 13) & 1; }
};

class CScoutTree;
struct CScoutPath;
struct CWayText;

struct CScoutOptions {
    int m_values[38];
    int m_start;
    int m_target;
    int m_value;
    int m_text;
    int m_values2[2];
    int m_mode;
};

struct CScoutTime {
    char m_day;
    char m_month;
    char m_minute;
    char m_hour;
};

struct CWeightPair {
    short m_first;
    short m_second;
};

struct CLevelWeight {
    CWeightPair m_pairs[2];
};

struct CScoutPenalty {
    int m_values[4];
    int m_cost;
};

struct CLengthCost {
    int m_limit;
    short m_cost;
};

extern int scoutJump[] __asm__("d_09c42608");
extern int scoutError __asm__("d_09c4528c");
extern int currentVersion __asm__("d_09c43f58");
extern short scoutBlockCount __asm__("d_09c43fc4");
extern short isThirdDoubled __asm__("d_09c4b968");
extern int scoutAllocations __asm__("d_09c43f5c");
extern const CNavTraceChannel *activeScoutTrace __asm__("d_09a32ac4");
extern CNavTraceChannel navTraceError __asm__("d_09a5b6a4");
extern CNavTraceChannel scoutTrace __asm__("d_09bf0114");
extern short scoutState __asm__("d_09c452bc");
extern unsigned short scoutReadCount __asm__("d_09c43e36");
extern unsigned short scoutUsedCount __asm__("d_09c43e38");
extern unsigned short scoutTroubleCount __asm__("d_09c43e3a");
extern short reverseLimit __asm__("d_09c43e3c");
extern unsigned short scoutOptionFlags __asm__("d_09c43e6a");
extern const CScoutOptions *scoutOptions __asm__("d_09c452c4");
extern char scoutText[] __asm__("d_09c43f3e");
extern short usesTraffic __asm__("d_09c43f3a");
extern short isLimited __asm__("d_09c43f3c");
extern int isEstimated __asm__("d_09c43e44");
extern int isCoarse __asm__("d_09c43e48");
extern int scoutRoot __asm__("d_09c43e4c");
extern CScoutTree *scoutTree __asm__("d_09c43e50");
extern CScoutTree *backwardQueue __asm__("d_09c43e54");
extern CScoutTree *forwardQueue __asm__("d_09c43e58");
extern short isReverseSearch __asm__("d_09c43e5c");
extern short currentLevel __asm__("d_09c43e5e");
extern short needsState __asm__("d_09c43e60");
extern short currentState __asm__("d_09c43e64");
extern short previousState __asm__("d_09c43e66");
extern short hasDropped __asm__("d_09c43e68");
extern char isLocalOpened __asm__("d_09c43e6c");
extern int isWeightFixed __asm__("d_09c43e70");
extern char avoidsMotorways __asm__("d_09c43e74");
extern char avoidsTolls __asm__("d_09c43e75");
extern char avoidsFerries __asm__("d_09c43e76");
extern char isLowestExcluded __asm__("d_09c43e77");
extern char scoutShowsStart __asm__("d_09c43e78");
extern char scoutIgnoresBlocks __asm__("d_09c43e79");
extern char scoutShowsLinks __asm__("d_09c43e7a");
extern unsigned char scoutAttempt __asm__("d_09c43e7b");
extern char hasVignetteWays __asm__("d_09c43e7c");
extern char isScoutBlocked __asm__("d_09c43e7d");
extern char scoutShowsNodes __asm__("d_09c43e7e");
extern char scoutRetries __asm__("d_09c43e7f");
extern short scoutPhase __asm__("d_09c43e80");
extern char isScoutBackward __asm__("d_09c43f38");
extern char speedMode __asm__("d_09c43f45");
extern const short *crossingTimes __asm__("d_09c43f60");
extern int scoutPenalty __asm__("d_09c43f64");
extern int crossingCost __asm__("d_09c43f68");
extern short startMinutes __asm__("d_09c43f7c");
extern CScoutTime scoutTime __asm__("d_09c43f7e");
extern unsigned short levelLimits[6] __asm__("d_09c43f8c");
extern short backwardCount __asm__("d_09c43f98");
extern unsigned short levelCount __asm__("d_09c43f9a");
extern short levelBackwardCount __asm__("d_09c43f9c");
extern short scoutLinkCount __asm__("d_09c43f9e");
extern short scoutNodeCount __asm__("d_09c43fa0");
extern unsigned short forwardCount __asm__("d_09c43fa2");
extern unsigned short scoutLabelCount __asm__("d_09c43fa4");
extern int penaltyState __asm__("d_09c43fa8");
extern int offroadWay __asm__("d_09c43fb0");
extern int worstCost __asm__("d_09c43fb4");
extern int bestCost __asm__("d_09c43fb8");
extern short completeCount __asm__("d_09c43fbc");
extern short scoutTargetKind __asm__("d_09c43fbe");
extern int meetingCount __asm__("d_09c43fc0");
extern short thirdLimits[6] __asm__("d_09c452c8");
extern short secondLimits[6] __asm__("d_09c452d4");
extern short firstLimits[6] __asm__("d_09c452e0");
extern const short *nodeStates __asm__("d_09c452ec");
extern short queueLimits[6] __asm__("d_09c452f0");
extern CLevelWeight levelWeights[6] __asm__("d_09c452fc");
extern CScoutPenalty scoutPenalties[3] __asm__("d_09c45468");
extern int scoutLengthFactor __asm__("d_09c454b8");
extern char isShortRoute __asm__("d_09a5b27a");
extern short scoutIgnoresLevels __asm__("d_09c41d04");
extern int scoutMeetings __asm__("d_09c41c78");
extern short scoutQueueCount __asm__("d_09c41634");
extern const char *scoutMode __asm__("d_09a32ac8");
extern const CLengthCost levelLengthCosts[4][4] __asm__("d_09a32ad0");
extern const CLengthCost lowerLengthCosts[4] __asm__("d_09a32b50");
extern const short defaultStates[6] __asm__("d_094275d6");
extern const short defaultQueueLimits[6] __asm__("d_094275e4");
extern const short defaultCrossingTimes[] __asm__("d_09427610");

extern const char s_notAllocated[] __asm__("s_09427384");
extern const char s_scoutError[] __asm__("s_0942728c");
extern const char s_shortRoute[] __asm__("s_09427400");
extern const char s_firstOption[] __asm__("s_09427424");
extern const char s_secondOption[] __asm__("s_09427454");
extern const char s_fixedWeight[] __asm__("s_09427478");
extern const char s_hasTarget[] __asm__("s_094274b4");
extern const char s_unknown[] __asm__("s_09427288");
extern const char s_begin[] __asm__("s_094274dc");
extern const char s_startWays[] __asm__("s_094274e4");
extern const char s_targetWays[] __asm__("s_094274f0");
extern const char s_bothEmpty[] __asm__("s_094274fc");
extern const char s_forwardEmpty[] __asm__("s_09427500");
extern const char s_limit[] __asm__("s_09427504");
extern const char s_backwardEmpty[] __asm__("s_09427508");
extern const char s_alternative[] __asm__("s_0942750c");
extern const char s_levelLimit[] __asm__("s_09427510");
extern const char s_maximum[] __asm__("s_09427514");
extern const char s_end[] __asm__("s_09427518");
extern const char s_extra[] __asm__("s_0942751c");

void updateScoutError() __asm__("FUN_082390c8");
int getMapVersion() __asm__("FUN_08eac4d4");
int readWayText(int text, char *result) __asm__("FUN_08ed3664");
void initScoutWeights() __asm__("FUN_0823f57c");
void createScoutList(const char *text) __asm__("FUN_0823ba80");
int initScoutBlocks() __asm__("FUN_08247788");
void applyTroubles() __asm__("FUN_08239698");
int readScoutTime(CScoutTime *time) __asm__("FUN_08e84320");
void initKnownWay() __asm__("FUN_08248480");
void initScoutEnds() __asm__("FUN_08249020");
void initScoutMemory() __asm__("FUN_08249268");
void initScoutVias() __asm__("FUN_082469f8");
void scoutLevelCosts() __asm__("FUN_0823fdc4");
int connectionTime(int length, unsigned int lanes, unsigned int roadClass, unsigned int speed) __asm__("FUN_082400f4");
int hasScoutOption(int option) __asm__("FUN_0823bdd8");
void removeScoutOption(int option) __asm__("FUN_0823bd64");
void printScout(const char *format, ...) __asm__("FUN_08e830f0");
CScoutTree *openScoutTree(int index) __asm__("FUN_0824599c");
void clearScoutTree(CScoutTree *tree) __asm__("FUN_0824593c");
void clearScoutStates() __asm__("FUN_0823da84");
void updateNodeState() __asm__("FUN_0823daa4");
int startScout(int segment, CScoutTree *tree, int isForward, CScoutTarget *target) __asm__("FUN_0823d8b8");
int readWayAt(int way, int isReverse, CScoutPart *part) __asm__("FUN_082731a4");
int getPointDistance(const CScoutPart *part, const int *points, const CWayPoint *from, CWayPoint *to)
    __asm__("FUN_0827ca2c");
int getPointIndex(const CScoutPart *part, const CWayPoint *point) __asm__("FUN_0827c6ac");
int getIndexCost(const CScoutLink *link, int index) __asm__("FUN_082402e0");
int getPenaltyCost(int length, int time, int penalty) __asm__("FUN_0823d558");
void setOffroadWay(int way, int cost) __asm__("FUN_08246910");
CScoutLabel *peekLabel(CScoutTree *tree) __asm__("FUN_082459ec");
CScoutLabel *takeLabel(CScoutTree *tree) __asm__("FUN_08245a00");
void dropLabel(CScoutTree *tree, CScoutLabel *label) __asm__("FUN_08245d20");
void sortTree(int state, CScoutTree *tree) __asm__("FUN_08245ee0");
int getLabelCount(CScoutTree *tree) __asm__("FUN_082460a4");
int getLowestLevel(CScoutTree *tree) __asm__("FUN_082460b8");
void getLevelLength(int reverse, int level, int *length, int *count) __asm__("FUN_0823d608");
void expandLabel(CScoutTree *tree, CScoutLabel *label) __asm__("FUN_08242688");
int isScoutRunning() __asm__("FUN_0821e4ec");
int isScoutAllowed() __asm__("FUN_0823bdf8");
CScoutPath *chooseMeeting() __asm__("FUN_08246930");
CScoutPath *searchScoutPath() __asm__("FUN_0823dba4");

inline int areBoth(bool first, bool second)
{
    return first & second;
}

inline int isEither(bool first, bool second)
{
    return first | second;
}

inline int getLevelCount()
{
    return levelCount + (levelBackwardCount >> 1);
}

inline int getTotalCount()
{
    return forwardCount + (backwardCount >> 1);
}

inline short getLengthCost(int first, int second, short level)
{
    short cost = 0;
    short previous = 0;
    short i;
    if (level > 3)
        return 0;
    for (i = 0; i < 4; i++) {
        const CLengthCost &step = levelLengthCosts[level][i];
        if (first < step.m_limit) {
            cost += step.m_cost * (first - previous);
            break;
        }
        cost += step.m_cost * (step.m_limit - previous);
        previous = step.m_limit;
    }
    second /= 8;
    if (second > 0) {
        for (i = 0; i < 4; i++) {
            const CLengthCost &step = lowerLengthCosts[i];
            if (second < step.m_limit) {
                cost += step.m_cost * (second - previous);
                break;
            }
            cost += step.m_cost * (step.m_limit - previous);
            previous = step.m_limit;
        }
    }
    return cost;
}

inline void extendLevel(short *reserve, short *extension)
{
    *extension = 0;
    *reserve = 0;
    int state = previousState;
    if (needsState ? state > 1 : state > 0) {
        int first = 0;
        int second = 0;
        for (char i = 0; i < 2; i++) {
            int length;
            int steps;
            int other;
            getLevelLength(i, previousState, &length, &steps);
            if (!steps)
                steps = 1;
            int average = length / steps;
            if (average > first)
                first = average;
            if (previousState == 2) {
                getLevelLength(i, 1, &other, &steps);
                if (!steps)
                    steps = 1;
                average = length / steps;
                if (average > second)
                    second = average;
            }
        }
        short lengthCost = getLengthCost(first, second, currentLevel);
        int cost = levelWeights[currentLevel].m_pairs[1].m_second * lengthCost;
        *extension += cost >> 4;
        *reserve += cost >> 3;
    }
}

inline bool checkCount(short count)
{
    if (count > 999)
        longjmp(scoutJump, 20);
    return true;
}

inline int hasMeetings(int doubled, int limit)
{
    if (isThirdDoubled)
        return meetingCount > doubled;
    return meetingCount > limit;
}

inline int isLevelFull(int isFull)
{
    int isOver = isFull || getLevelCount() >= secondLimits[currentLevel];
    return isOver || (levelLimits[5] && getTotalCount() > levelLimits[currentLevel]);
}

CScoutPath *searchScoutPath()
{
    int isReached;
    if ((scoutError = SAVE_JUMP(scoutJump)) != 0) {
        updateScoutError();
        return 0;
    }
    currentVersion = getMapVersion();
    scoutBlockCount = 0;
    isThirdDoubled = 0;
    scoutAllocations = 1;
    if (!activeScoutTrace) {
        navTrace(navTraceError, s_notAllocated, -1, 689);
        scoutError = 5;
        updateScoutError();
        return 0;
    }
    scoutState = 0;
    scoutReadCount = 0;
    scoutUsedCount = 0;
    scoutTroubleCount = 0;
    scoutOptionFlags = 0;
    if (readWayText(scoutOptions->m_text, scoutText)) {
        scoutError = 43;
        updateScoutError();
        return 0;
    }
    clearMemory(&usesTraffic, 0, sizeof(usesTraffic));
    isEstimated = isCoarse = 0;
    initScoutWeights();
    createScoutList(scoutText);
    if (!initScoutBlocks())
        SCOUT_ERROR(s_scoutError, 59, 724);
    applyTroubles();
    if (readScoutTime(&scoutTime))
        startMinutes = scoutTime.m_hour * 60 + scoutTime.m_minute;
    else
        startMinutes = 720;
    scoutShowsNodes = 0;
    isScoutBlocked = 0;
    hasVignetteWays = 0;
    scoutAttempt = 0;
    scoutShowsLinks = 0;
    scoutIgnoresBlocks = 0;
    scoutShowsStart = 0;
    isLowestExcluded = 0;
    avoidsFerries = 0;
    avoidsTolls = 0;
    avoidsMotorways = 0;
    isWeightFixed = isShortRoute && scoutPenalty > 156;
    if (isWeightFixed)
        navTrace(scoutOptionTrace, s_shortRoute);
    isLocalOpened = 0;
    initKnownWay();
    initScoutEnds();
    scoutLevelCosts();
    scoutPhase = 2;
    copyMemory(queueLimits, defaultQueueLimits, sizeof(queueLimits));
    nodeStates = defaultStates;
    for (int level = 0; level < 6; level++) {
        firstLimits[level] = levelWeights[level].m_pairs[0].m_first;
        secondLimits[level] = levelWeights[level].m_pairs[0].m_second;
        thirdLimits[level] = levelWeights[level].m_pairs[1].m_first;
    }
    crossingTimes = defaultCrossingTimes;
    if (speedMode == 3)
        crossingCost = connectionTime(1, 0, 0, 0) + scoutPenalties[0].m_cost;
    else if (speedMode == 1)
        crossingCost = connectionTime(1, 1, 0, 0);
    else
        crossingCost = connectionTime(1, 0, 0, 0);
    if ((scoutError = SAVE_JUMP(scoutJump)) != 0) {
        updateScoutError();
        switch (scoutError) {
        case 2:
        case 44:
        case 69:
        case 72:
            updateScoutError();
            return 0;
        }
        scoutState = 0;
        if (!currentLevel && !isReverseSearch && getTotalCount() > 4000)
            isLowestExcluded = 1;
        switch (scoutAttempt) {
        case 1:
            if (hasVignetteWays)
                break;
            scoutAttempt++;
        case 2:
            if (hasScoutOption(1)) {
                removeScoutOption(1);
                scoutIgnoresLevels = 0;
                printScout(s_firstOption);
                scoutLevelCosts();
                break;
            }
            scoutAttempt++;
        case 3: {
            isReached = 0;
            if (hasScoutOption(2)) {
                printScout(s_secondOption);
                removeScoutOption(2);
                scoutIgnoresLevels = 0;
                isReached = 1;
            }
            if (isWeightFixed) {
                printScout(s_fixedWeight);
                isWeightFixed = 0;
                isReached = 1;
            }
            if (isReached) {
                scoutLevelCosts();
                break;
            }
            scoutAttempt++;
        }
        case 4:
            isLocalOpened = 1;
            break;
        default:
            updateScoutError();
            if (!meetingCount)
                return 0;
            printScout(s_hasTarget);
            goto extra;
        }
        scoutShowsLinks = 1;
        scoutIgnoresBlocks = 1;
        scoutShowsStart = 1;
        avoidsFerries = 1;
        avoidsTolls = 1;
        avoidsMotorways = 1;
        if (scoutAttempt > 1) {
            if (currentLevel > 0) {
                queueLimits[currentLevel] += 3;
                firstLimits[currentLevel - 1] += 50;
                secondLimits[currentLevel - 1] += 200;
                if (secondLimits[currentLevel - 1] > thirdLimits[currentLevel - 1])
                    thirdLimits[currentLevel - 1] = secondLimits[currentLevel - 1];
            }
            if (currentLevel > 2) {
                queueLimits[currentLevel - 1] += 2;
                firstLimits[currentLevel - 2] += 50;
                secondLimits[currentLevel - 2] += 200;
                if (secondLimits[currentLevel - 2] > thirdLimits[currentLevel - 2])
                    thirdLimits[currentLevel - 2] = secondLimits[currentLevel - 2];
            }
        }
    }
    {
        scoutState = 0;
        scoutLabelCount = 0;
        forwardCount = 0;
        levelBackwardCount = 0;
        backwardCount = 0;
        scoutNodeCount = 0;
        scoutLinkCount = 0;
        scoutQueueCount = 0;
        scoutRetries = 0;
        scoutAttempt++;
        forwardQueue = openScoutTree(0);
        backwardQueue = openScoutTree(1);
        clearScoutTree(forwardQueue);
        clearScoutTree(backwardQueue);
        scoutError = 1;
        meetingCount = 0;
        scoutTargetKind = 0;
        completeCount = 0;
        bestCost = -1;
        worstCost = -1;
        offroadWay = 0;
        penaltyState = 0;
        scoutMode = s_unknown;
        initScoutMemory();
        initScoutEnds();
        initScoutVias();
        scoutError = 1;
        scoutPhase = 2;
        navTrace(scoutTrace, s_begin);

        CScoutLabel *label;
        bool isForwardDone;
        bool isBackwardDone;
        bool isOpen;
        int count;
        int directWay;
        int directCost;
        int i;
        int j;
        int isOffroad;
        short reserve;
        short extension;
        reserve = -1;
        extension = -1;
        count = 0;
        CScoutTarget start;
        CScoutTarget target;
        scoutRoot = 0;
        isCoarse = 0;
        isEstimated = 0;
        isScoutBackward = 0;
        levelCount = 0;
        levelBackwardCount = 0;
        scoutMeetings = 0;
        clearScoutStates();
        levelLimits[5] = 0;
        hasDropped = 0;
        currentLevel = 0;
        isReverseSearch = 0;
        updateNodeState();
        isScoutBackward = 0;
        if (scoutAttempt == 1)
            navTrace(scoutOptionTrace, s_startWays);
        if (!startScout(scoutOptions->m_start, forwardQueue, 0, &start))
            longjmp(scoutJump, 4);
        if (scoutAttempt == 1)
            navTrace(scoutOptionTrace, s_targetWays);
        if (!startScout(scoutOptions->m_target, backwardQueue, 1, &target))
            longjmp(scoutJump, 4);

        CScoutTarget *from = &start;
        CScoutTarget *to = &target;
        directWay = 0;
        directCost = 0;
        isOffroad = 0;
        if (from->m_type == 6 && to->m_type == 6)
            isOffroad = 1;
        CScoutPart part;
        for (i = 0; i < from->m_wayCount; i++) {
            for (j = 0; j < to->m_wayCount; j++) {
                int way = from->m_ways[i];
                if (way == to->m_ways[j] && !readWayAt(way & 0xffff7ffe, way & 1, &part)) {
                    if (isOffroad) {
                        CWayPoint startPoint;
                        CWayPoint targetPoint;
                        int distance = getPointDistance(&part, part.m_points, &from->m_point, &startPoint);
                        int targetDistance = getPointDistance(&part, part.m_points, &to->m_point, &targetPoint);
                        int startIndex = getPointIndex(&part, &startPoint);
                        int targetIndex = getPointIndex(&part, &targetPoint);
                        int index = -1;
                        if (startIndex < targetIndex) {
                            if (part.m_direction != 3 && (int)part.m_direction - part.m_isReverse != 1)
                                index = targetIndex - startIndex;
                        } else {
                            if (part.m_direction != 3 && part.m_isReverse + (int)part.m_direction != 2)
                                index = startIndex - targetIndex;
                        }
                        if (index >= 0) {
                            int total = distance + targetDistance;
                            int indexCost = getIndexCost(&part, index);
                            int length = scoutLengthFactor * total;
                            int time = total * 42;
                            int result = scoutPenalty ? getPenaltyCost(length, time, scoutPenalty) : length;
                            int cost = result + indexCost;
                            if (isEither(!directWay, directCost > cost)) {
                                directWay = way;
                                directCost = cost;
                            }
                        }
                    } else {
                        directWay = way;
                        directCost = -1;
                    }
                }
            }
        }
        if (directWay)
            setOffroadWay(directWay, directCost);

        isForwardDone = 0;
        isBackwardDone = 0;
        while (scoutError == 1) {
            if (isReverseSearch == 1) {
                int isFound = 0;
                for (int i = 0; i < 2; i++) {
                    CScoutTree *tree;
                    if (!i)
                        tree = forwardQueue;
                    else
                        tree = backwardQueue;
                    for (short j = 0; checkCount(j); j++) {
                        CScoutLabel *label = peekLabel(tree);
                        if (!label)
                            break;
                        if (label->m_state != 1 || label->m_kind == currentState) {
                            if (label->m_state > 1 || (label->m_state == 1 && label->m_isPending))
                                isFound = 1;
                            break;
                        }
                        dropLabel(tree, takeLabel(tree));
                    }
                next:;
                }
                if (!isFound && (getLevelCount() > reverseLimit ||
                                 ((!peekLabel(forwardQueue) || !peekLabel(forwardQueue)->m_state) &&
                                  (!peekLabel(backwardQueue) || !peekLabel(backwardQueue)->m_state)))) {
                    currentLevel++;
                    isReverseSearch = 0;
                    isBackwardDone = 0;
                    levelCount = 0;
                    isForwardDone = 0;
                    levelBackwardCount = 0;
                    reserve = -1;
                    extension = -1;
                    updateNodeState();
                    isScoutBackward = 1;
                    scoutTree = backwardQueue;
                    sortTree(currentState, scoutTree);
                    isScoutBackward = 0;
                    scoutTree = forwardQueue;
                    sortTree(currentState, scoutTree);
                }
            }
            if (!isReverseSearch) {
                CScoutLabel *forward = peekLabel(forwardQueue);
                CScoutLabel *backward = peekLabel(backwardQueue);
                int isForwardEmpty = !forward || !forward->m_state;
                int isBackwardEmpty = !backward || !backward->m_state;
                if (areBoth(isForwardEmpty, isBackwardEmpty) || (!meetingCount && (isForwardEmpty | isBackwardEmpty))) {
                    if (areBoth(isForwardEmpty, isBackwardEmpty))
                        scoutMode = s_bothEmpty;
                    else if (isForwardEmpty)
                        scoutMode = s_forwardEmpty;
                    else
                        scoutMode = s_backwardEmpty;
                    break;
                }
                if (currentVersion != getMapVersion() && scoutOptions->m_mode != 2 && scoutOptions->m_mode != 3)
                    longjmp(scoutJump, 44);
            }
            int direction = -1;
            CScoutLabel *forward = peekLabel(forwardQueue);
            CScoutLabel *backward = peekLabel(backwardQueue);
            int isForwardEmpty = !forward || !forward->m_state;
            int isBackwardEmpty = !backward || !backward->m_state;
            if (forward || backward) {
                if (!backward)
                    direction = 1;
                else if (!forward)
                    direction = 0;
                else if (forward->m_state > backward->m_state)
                    direction = 1;
                else if (backward->m_state > forward->m_state)
                    direction = 0;
                else if (forward->m_isPending)
                    direction = 1;
                else if (backward->m_isPending)
                    direction = 0;
            }
            if (meetingCount) {
                if (isForwardEmpty)
                    isForwardDone = 1;
                if (isBackwardEmpty)
                    isBackwardDone = 1;
            }
            if (direction == 1) {
                isScoutBackward = 0;
                isOpen = false;
                if (forward && (forward->m_state > 1 || forward->isPending()))
                    isOpen = true;
            } else if (direction == 0) {
                isScoutBackward = 1;
                isOpen = false;
                if (backward && (backward->m_state > 1 || backward->isPending()))
                    isOpen = true;
            } else {
                isOpen = false;
                if (isReverseSearch == 1)
                    isScoutBackward = !isScoutBackward;
                else if (isForwardDone)
                    isScoutBackward = 1;
                else if (isBackwardDone)
                    isScoutBackward = 0;
                else
                    isScoutBackward = !isScoutBackward;
                if (areBoth(isScoutBackward, !backward) || areBoth(!isScoutBackward, !forward))
                    isScoutBackward = !isScoutBackward;
            }
            if (isScoutBackward)
                scoutTree = backwardQueue;
            else
                scoutTree = forwardQueue;
            if (!isReverseSearch) {
                if (reserve == -1 && getLevelCount() >= firstLimits[currentLevel] && !levelLimits[5]) {
                    extendLevel(&reserve, &extension);
                    firstLimits[currentLevel] += extension;
                    secondLimits[currentLevel] += extension;
                }
                if (isLimited && currentLevel > 4 && getLevelCount() >= thirdLimits[currentLevel] && !meetingCount)
                    longjmp(scoutJump, 53);
                if (currentLevel <= 4) {
                    if (isScoutBackward) {
                        if (getLabelCount(backwardQueue) > 0) {
                            isReached = 0;
                            if (getLabelCount(backwardQueue) >= queueLimits[currentLevel + 1] &&
                                getLevelCount() >= firstLimits[currentLevel])
                                isReached = 1;
                            if (isLevelFull(isReached))
                                isBackwardDone = 1;
                        }
                    } else {
                        if (getLabelCount(forwardQueue) > 0) {
                            isReached = 0;
                            if (getLabelCount(forwardQueue) >= queueLimits[currentLevel + 1] &&
                                getLevelCount() >= firstLimits[currentLevel])
                                isReached = 1;
                            if (isLevelFull(isReached))
                                isForwardDone = 1;
                        }
                    }
                    if (areBoth(!isOpen, isForwardDone) && isBackwardDone) {
                        isReverseSearch = 1;
                        if (!currentLevel && getTotalCount() > 4000)
                            isLowestExcluded = 1;
                        reverseLimit = (levelBackwardCount >> 1) + levelCount + levelWeights[currentLevel].m_pairs[1].m_second;
                        if (!levelLimits[5])
                            reverseLimit += reserve;
                        else
                            reverseLimit = 0;
                        updateNodeState();
                        continue;
                    }
                } else if (completeCount || meetingCount > 79) {
                    if (hasMeetings(499, 249) && getLevelCount() >= firstLimits[currentLevel]) {
                        scoutMode = s_alternative;
                        scoutError = 0;
                        continue;
                    }
                    if (getLevelCount() >= secondLimits[currentLevel]) {
                        if (currentLevel == 5) {
                            if (!levelLimits[5]) {
                                if (penaltyState == 2)
                                    levelLimits[5] = (backwardCount >> 1) + forwardCount + (getTotalCount() * 7 >> 4);
                                else
                                    levelLimits[5] = (backwardCount >> 1) + forwardCount + (getTotalCount() * 3 >> 4);
                            }
                        } else {
                            scoutMode = s_levelLimit;
                            scoutError = 0;
                            continue;
                        }
                    }
                }
            }
            if (penaltyState == 1) {
                CScoutLabel *next = peekLabel(scoutTree);
                if (next && next->m_state == 1) {
                    penaltyState = 2;
                    sortTree(currentState, forwardQueue);
                    sortTree(currentState, backwardQueue);
                }
            }
            label = takeLabel(scoutTree);
            if (currentLevel || isReverseSearch) {
                scoutShowsLinks = 0;
                scoutIgnoresBlocks = 0;
            }
            levelCount++;
            forwardCount++;
            int total = getTotalCount();
            if (total > 18000 || scoutLabelCount > 41300) {
                scoutMode = s_maximum;
                scoutError = 42;
                break;
            }
            if (levelLimits[5] && total > levelLimits[5]) {
                scoutMode = s_limit;
                scoutError = 0;
                break;
            }
            int hasMany = hasMeetings(239, 119);
            if (!levelLimits[5]) {
                if (hasMany && completeCount > 0) {
                    short last = 0;
                    int forwardLevel = getLowestLevel(forwardQueue);
                    int backwardLevel = getLowestLevel(backwardQueue);
                    short i;
                    for (i = 5; i >= 0; i--) {
                        if (defaultStates[i] >= forwardLevel && defaultStates[i] >= backwardLevel) {
                            last = i;
                            break;
                        }
                    }
                    if (!isReverseSearch) {
                        if (extension >= 0)
                            firstLimits[currentLevel] -= extension;
                    } else {
                        reverseLimit = 0;
                    }
                    short rest = firstLimits[currentLevel] - ((levelBackwardCount >> 1) + levelCount);
                    if (rest < 0)
                        rest = 0;
                    short sum = rest;
                    for (i = currentLevel + 1; i <= last; i++)
                        sum += firstLimits[i];
                    if (sum <= 0)
                        sum = 1;
                    short more = (getTotalCount() * 7 >> 4) + 300;
                    if (currentLevel == last)
                        levelLimits[last] = (backwardCount >> 1) + forwardCount + more;
                    else
                        levelLimits[currentLevel] = (backwardCount >> 1) + forwardCount + rest * more / sum;
                    for (i = currentLevel + 1; i <= last; i++)
                        levelLimits[i] = levelLimits[i - 1] + firstLimits[i] * more / sum;
                    for (i = last + 1; i < 6; i++)
                        levelLimits[i] = levelLimits[i - 1];
                }
            }
            expandLabel(scoutTree, label);
            scoutRoot = 0;
            count = (short)(count + 1);
            if (!(count & 15)) {
                if (!isScoutRunning())
                    longjmp(scoutJump, 2);
                if (!isScoutAllowed())
                    longjmp(scoutJump, 45);
            }
            if (isScoutBackward)
                backwardQueue = scoutTree;
            else
                forwardQueue = scoutTree;
        }
        navTrace(scoutTrace, s_end);
        if (!meetingCount)
            longjmp(scoutJump, scoutError);
    }
extra:
    navTrace(scoutTrace, s_extra);
    int steps = 0;
    for (isScoutBackward = 0; isScoutBackward < 2; isScoutBackward++) {
        if (!isScoutBackward)
            scoutTree = forwardQueue;
        else
            scoutTree = backwardQueue;
        CScoutLabel *label;
        do {
            label = takeLabel(scoutTree);
            steps++;
            if (steps > 1200)
                longjmp(scoutJump, 69);
        } while (label && label->m_state > 4);
        while (label && label->m_state == 4) {
            expandLabel(scoutTree, label);
            steps++;
            label = takeLabel(scoutTree);
            if (steps > 1200)
                longjmp(scoutJump, 69);
        }
    }
    scoutError = 0;
    updateScoutError();
    return chooseMeeting();
}
