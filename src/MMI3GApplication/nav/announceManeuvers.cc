/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c memcmp=0x0804b44c */
#include "rgTrace.h"

struct CRGRouteList;
struct SGuidanceList;
struct SGuidanceOptions;
struct SGuidanceTask;
struct SProfile;
struct SSpeechJobs;

enum {
    MANEUVER_ACTIVE = 4,
    ACTION_TARGET = 2,
    ACTION_SPLIT = 7,
    ACTION_LEAVE = 8,
    ACTION_TURN_AROUND = 9,
    ACTION_CHAIN = 20,
    OPTIMIZER_REROUTE = 11,
    UNKNOWN_REST = 0x7fffffff
};

enum {
    PHASE_NEW,
    PHASE_FOLLOW,
    PHASE_EARLY,
    PHASE_MAIN,
    PHASE_NOW,
    PHASE_CLEAR,
    PHASE_END
};

enum {
    FLAG_FOLLOW = 1,
    FLAG_EARLY = 2,
    FLAG_MAIN = 4,
    FLAG_NOW = 8,
    FLAG_RESTRICTION = 32
};

enum { DIRECTION_SPEECH = 1, DIRECTION_DISPLAY = 2 };

enum { FOLLOW_NONE, FOLLOW_SAY, FOLLOW_SUPPRESS };

enum { QUALITY_WAIT, QUALITY_SURE, QUALITY_UNSURE = 3 };

enum { SOLUTION_OFF_ROUTE = 1, SOLUTION_OFF_ROUTE_WAIT };

struct SAnnounced {
    unsigned char m_flags;
};

struct SChainEntry {
    int m_distance;
    int m_4[3];
};

struct SAnnounceDistances {
    int m_0;
    short m_4;
    short m_chainIndex;
    int m_follow;
    int m_now;
    int m_main;
    int m_mainMotorway;
    int m_early;
    char m_isEarly;
    char m_isMainForced;
    char m_30[6];
    int m_action;
    int m_40[6];
};

struct SManeuverWay {
    int m_index;
    int m_flags;
    int m_x[3];
    unsigned int m_0 : 5;
    unsigned int m_kind : 3;
    unsigned int m_rest : 24;
    int m_24[8];
    short m_heading;
    char m_end;
    char m_59;
    int m_position;
};

struct SManeuver {
    char m_0[636];
    int m_kind;
    int m_length;
    int m_phase;
    int m_kindLength;
    int m_28c;
    short m_count;
    char m_isFollowed;
    char m_293;
    short m_id;
    signed char m_isLinked;
    char m_isClose;
    int m_298;
    int m_followKind;
    SChainEntry m_chain[49];
    char m_5b0[12];
    SAnnounceDistances m_distances;
    char m_5fc[276];
    int m_restriction[2];
    char m_718[260];
    int m_exitElement;
    char m_820[1168];
    int m_element;
    char m_cb4[8];
    SManeuverWay m_way;
    int m_nextOffset;
    int m_endElement;
    char m_d04[52];
    short m_nextHeading;
    char m_d3a[10];
    int m_viaPosition;
};

struct SManeuverList {
    SManeuver *m_last;
    SManeuver *m_maneuver;
    SManeuver *m_next;
};

struct SDatabaseManager {
    int m_0[56];
    int m_job;
};

struct SSolution {
    int m_way;
    char m_isReverse;
    char m_quality;
    char m_6[14];
    int m_rest;
    int m_24[3];
};

struct SMatch {
    int m_0[3];
    short m_count;
    char m_14[70];
    SSolution m_solutions[8];
};

struct SEndSettings {
    int m_distance;
    int m_isChecked;
};

struct SGuidanceSwitches {
    int m_0[63];
    SEndSettings m_end;
};


extern SGuidanceSwitches guidanceSwitches __asm__("d_0987496c");
extern char isWaitShown __asm__("d_098749a0");
extern char isMainSuppressed __asm__("d_098749a3");
extern int invalidTime __asm__("d_09a32e50");
extern int lastJob __asm__("d_09a32e54");
extern short lastJobManeuver __asm__("d_09a32e58");
extern short checkedManeuver __asm__("d_09a32e5a");
extern int checkStart __asm__("d_09a32e5c");
extern int checkTime __asm__("d_09a32e60");
extern int checkLimit __asm__("d_09a32e64");
extern short currentHeading __asm__("d_09cafd24");
extern char isLeaving __asm__("d_09cafe3b");
extern int remainingDistance __asm__("d_09cafe50");
extern int currentDistance __asm__("d_09cafe54");
extern int currentElement __asm__("d_09cafe60");
extern SMatch match __asm__("d_09cafec8");
extern char solutionState __asm__("d_09cb86e9");
extern int displayClear __asm__("d_09cb86ec");
extern char isBasketHeld __asm__("d_09cb86f0");
extern char wasTurnAround __asm__("d_09cb88b0");
extern char isArrowShown __asm__("d_09cb88bc");
extern char isStartPending __asm__("d_09cb7bd0");
extern STraceChannel traceDisplay __asm__("d_09cb7b24");
extern SManeuverList maneuvers __asm__("d_09cc74e0");

extern const char s_startOptimize[] __asm__("s_0946229c");
extern const char s_announce[] __asm__("s_094622c4");
extern const char s_delayed[] __asm__("s_094622d8");
extern const char s_invalid[] __asm__("s_094622f4");
extern const char s_newManeuver[] __asm__("s_0946231c");
extern const char s_maximum[] __asm__("s_09462340");
extern const char s_noGreyArea[] __asm__("s_09462374");
extern const char s_driven[] __asm__("s_0946238c");
extern const char s_routes[] __asm__("s_094623a8");
extern const char s_solutions[] __asm__("s_094623d4");
extern const char s_farBehind[] __asm__("s_09462404");
extern const char s_insideGreyArea[] __asm__("s_09462424");
extern const char s_bestRoute[] __asm__("s_09462440");
extern const char s_maximumDistance[] __asm__("s_0946245c");
extern const char s_initialDistance[] __asm__("s_09462474");
extern const char s_maximumTime[] __asm__("s_09462494");
extern const char s_behind[] __asm__("s_094624ac");
extern const char s_badMatch[] __asm__("s_094624c4");
extern const char s_notOnRoute[] __asm__("s_094624e8");
extern const char s_inCrossing[] __asm__("s_0946251c");
extern const char s_firstLate[] __asm__("s_0946254c");
extern const char s_follow1[] __asm__("s_09462560");
extern const char s_follow2[] __asm__("s_0946257c");
extern const char s_compare[] __asm__("s_09462598");
extern const char s_maneuver[] __asm__("s_094625c0");
extern const char s_setCount[] __asm__("s_094625c4");
extern const char s_lastRemoved[] __asm__("s_094625dc");
extern const char s_noFollow[] __asm__("s_094625f8");
extern const char s_noFollowDistance[] __asm__("s_09462614");
extern const char s_followAfterDeviation[] __asm__("s_09462638");
extern const char s_followSuppressed[] __asm__("s_09462654");
extern const char s_lastDifferent[] __asm__("s_09462674");
extern const char s_noStart[] __asm__("s_09462690");
extern const char s_mainTooClose[] __asm__("s_094626a4");
extern const char s_firstTooClose[] __asm__("s_094626c4");
extern const char s_clearDelayed[] __asm__("s_094626f4");
extern const char s_negativeCount[] __asm__("s_09462704");
extern const char s_impossibleCount[] __asm__("s_09462754");
extern const char s_forceEnd[] __asm__("s_09462778");
extern const char s_waitDetected[] __asm__("s_0946279c");
extern const char s_arrows[] __asm__("s_094627cc");
extern const char s_startSuppressed[] __asm__("s_094627ec");
extern const char s_leaveNetwork[] __asm__("s_09462814");
extern const char s_followAgain[] __asm__("s_0946282c");
extern const char s_restriction[] __asm__("s_09462848");
extern const char s_displayDisabled[] __asm__("s_09462880");
extern const char s_mainNotEarly[] __asm__("s_094628b0");
extern const char s_earlySuppressed[] __asm__("s_094628d0");
extern const char s_clearNeeded[] __asm__("s_09462900");
extern const char s_clearHeld[] __asm__("s_09462938");
extern const char s_clearDone[] __asm__("s_0946296c");

extern "C" int memcmp(const void *first, const void *second, unsigned int size);
void rgTraceHex(STraceChannel *channel, const char *text, const void *data, int length) __asm__("FUN_08e82d44");
int isActive(const SManeuver *maneuver) __asm__("FUN_0821e930");
int isLast(const SManeuver *maneuver) __asm__("FUN_0828b5bc");
int isPlainTurn(const SManeuver *maneuver) __asm__("FUN_0828b498");
int isTurn(const SManeuver *maneuver) __asm__("FUN_0828b578");
int isStraightOn(const SManeuver *maneuver) __asm__("FUN_0828b668");
int isWithoutTurn(const SManeuver *maneuver) __asm__("FUN_0828b7a8");
int distanceToAction(const SManeuver *maneuver, int isLater) __asm__("FUN_0828bed4");
void resetPhase(SManeuver *maneuver) __asm__("FUN_0828c14c");
SAnnounced *announcedOf(SManeuver *maneuver) __asm__("FUN_0828c430");
SAnnounced *plannedOf(SManeuver *maneuver) __asm__("FUN_082ad9dc");
SAnnounced *announcedFlags(SManeuver *maneuver) __asm__("FUN_082ad9b8");
SAnnounced *plannedFlags(SManeuver *maneuver) __asm__("FUN_082ad9ca");
int hasFlag(const SAnnounced *announced, int flag) __asm__("FUN_0828b5a4");
void setFlag(SAnnounced *announced, int flag) __asm__("FUN_0828b5d4");
void clearFlag(SAnnounced *announced, int flag) __asm__("FUN_0828b84c");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int isSpecial(CRGRouteList *list, int index) __asm__("FUN_082981ec");
int isMotorwayLike(CRGRouteList *list, int index) __asm__("FUN_0829827c");
int roadClassOf(CRGRouteList *list, int index) __asm__("FUN_08298750");
int roadKindOf(CRGRouteList *list, int index) __asm__("FUN_08298804");
int elementId(CRGRouteList *list, int index) __asm__("FUN_08298b58");
int movePosition(int mode, int force) __asm__("FUN_0829cba4");
SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
int isMainPreferred(SGuidanceOptions *options) __asm__("FUN_0829acb8");
int isStartQuiet(SGuidanceOptions *options) __asm__("FUN_0829acd4");
int isNetworkLeavingAllowed(SGuidanceOptions *options) __asm__("FUN_0829acf0");
SGuidanceOptions *navigationOptions() __asm__("FUN_0829ad48");
int isPositionDriven(SGuidanceOptions *options) __asm__("FUN_082870e8");
SProfile *currentProfile() __asm__("FUN_0829b208");
int isFollowWanted(SProfile *profile) __asm__("FUN_0829b3c0");
int currentSpeed() __asm__("FUN_0829d4d4");
int optimizerState() __asm__("FUN_0829d5f4");
int isAnnouncing() __asm__("FUN_082a4708");
void stopAnnouncement() __asm__("FUN_082a4740");
int zfsage_strassennetzverlassen(unsigned int flags) __asm__("FUN_082a6654");
void clearDisplay() __asm__("FUN_082a7b84");
int activateSpeech() __asm__("FUN_082a7c44");
void announceArrows(int direction) __asm__("FUN_082a7c74");
int followRoute(int direction, int isLater, int isForced, SManeuver *maneuver) __asm__("FUN_082a7e10");
int announceMain(int direction, int isAnyCase, SManeuver *maneuver, SManeuver *next) __asm__("FUN_082a8af8");
int announceNow(int direction, SManeuver *maneuver, SManeuver *next) __asm__("FUN_082aa088");
int announceEarly(int direction, int isAnyCase, SManeuver *maneuver, SManeuver *next) __asm__("FUN_082aab1c");
int timeNow() __asm__("FUN_082ad058");
int readNavCdState() __asm__("FUN_082ad094");
int jobNumber(SSpeechJobs *jobs) __asm__("FUN_082ad9ee");
void tracePhase(const char *caller, unsigned int phase, const char *comment) __asm__("FUN_082ada00");
void setPhase(int phase) __asm__("FUN_082adaac");
void forceDisplayClear() __asm__("FUN_082adad8");
void announceStart() __asm__("FUN_082adb24");
int traceDecision(int isDone, const char *reason) __asm__("FUN_082ae2c8");
int displayDistance(int distance, int *unit, int *value) __asm__("FUN_082afb00");
SDatabaseManager *databaseManager() __asm__("FUN_082b6af0");
void startOptimize() __asm__("FUN_082b6cc8");
void breakCorridor(const char *cause, int level) __asm__("FUN_082b6dfc");
int areFollowsCounted() __asm__("FUN_082b9460");
SGuidanceList *guidanceList() __asm__("FUN_082c4948");
int isTripStarted(SGuidanceList *list) __asm__("FUN_082c56a0");
void restartGuidance(SGuidanceList *list) __asm__("FUN_082c6d50");
SGuidanceTask *guidanceTask() __asm__("FUN_082d19b8");
int isAfterDeviation(SGuidanceTask *task) __asm__("FUN_082d1bc4");
SSpeechJobs *speechJobs() __asm__("FUN_082d2948");
void prepareSpeech(SSpeechJobs *jobs, SManeuver *maneuver, SManeuver *next) __asm__("FUN_082d2b3c");
int headingDifference(short left, short right) __asm__("FUN_08e80d30");
void announceManeuvers(int isQuiet) __asm__("FUN_082ae2f4");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline short isAny(int main, int now, int early, int follow)
{
    return main | now | early | follow;
}



static inline int isTooClose(SManeuver *maneuver)
{
    return !hasFlag(announcedFlags(maneuver), FLAG_NOW) && !hasFlag(plannedFlags(maneuver), FLAG_NOW) && !isLast(maneuver)
        && isPlainTurn(maneuver) && remainingDistance - maneuver->m_way.m_position < 50;
}

static inline int isBehindManeuver()
{
    if (!guidanceSwitches.m_end.m_isChecked)
        return 1;
    int isNew = 0;
    if (checkedManeuver != maneuvers.m_maneuver->m_id) {
        rgTrace(&traceInfo, s_newManeuver, checkedManeuver, maneuvers.m_maneuver->m_id, currentDistance);
        checkStart = currentDistance;
        checkedManeuver = maneuvers.m_maneuver->m_id;
        checkTime = timeNow();
        checkLimit = 50;
        int element = maneuvers.m_maneuver->m_exitElement;
        if (element == -1)
            element = maneuvers.m_maneuver->m_element;
        if (roadClassOf(routeList(), element) <= 3)
            checkLimit += 30;
        if (!roadKindOf(routeList(), element) || roadKindOf(routeList(), element) == 5)
            checkLimit += 30;
        if (isActive(maneuvers.m_next)) {
            const int distance = maneuvers.m_maneuver->m_viaPosition - maneuvers.m_next->m_nextOffset;
            if (distance > 600)
                checkLimit += 20;
            if (distance > 1200)
                checkLimit += 20;
            if (checkLimit > distance / 2)
                checkLimit = distance / 2;
            rgTrace(&traceInfo, s_maximum, distance, element, checkLimit);
        }
        isNew = 1;
    }
    const int driven = checkStart - currentDistance;
    const int elapsed = timeNow() - checkTime;
    if (guidanceSwitches.m_end.m_distance <= 0)
        return traceDecision(1, s_noGreyArea);
    rgTrace(&traceInfo, s_driven, driven, elapsed);
    int i;
    int way = 0;
    int rest = 0;
    int quality = 0;
    int bestWay = 0;
    int bestRest = UNKNOWN_REST;
    int bestQuality = 0;
    int sureCount = 0;
    int waitCount = 0;
    int unsureCount = 0;
    int nextRest = UNKNOWN_REST;
    for (i = 0; i < match.m_count; i++) {
        const int isReverse = match.m_solutions[i].m_isReverse == 1;
        const int solution = match.m_solutions[i].m_way | isReverse;
        if (elementId(routeList(), currentElement) == solution) {
            way = solution;
            rest = match.m_solutions[i].m_rest;
            quality = match.m_solutions[i].m_quality;
        }
        if (match.m_solutions[i].m_rest < bestRest) {
            if (bestWay)
                nextRest = bestRest;
            bestWay = solution;
            bestRest = match.m_solutions[i].m_rest;
            bestQuality = match.m_solutions[i].m_quality;
        }
        if (match.m_solutions[i].m_quality == QUALITY_SURE)
            sureCount++;
        else if (match.m_solutions[i].m_quality == QUALITY_UNSURE)
            unsureCount++;
        else if (match.m_solutions[i].m_quality == QUALITY_WAIT)
            waitCount++;
    }
    rgTrace(&traceInfo, s_routes, way, rest, quality, bestWay, bestRest, bestQuality);
    rgTrace(&traceInfo, s_solutions, match.m_count, sureCount, unsureCount, waitCount);
    if (isNew) {
        if (rest && currentDistance < maneuvers.m_maneuver->m_viaPosition - 100)
            return traceDecision(1, s_farBehind);
    }
    if (driven <= guidanceSwitches.m_end.m_distance)
        return traceDecision(0, s_insideGreyArea);
    const int ratio = bestRest < 8 ? rest / 8 : rest / bestRest;
    if (way == bestWay && rest + 10 < nextRest)
        return traceDecision(1, s_bestRoute);
    if (areBoth(ratio <= 2, driven > 50))
        return traceDecision(1, s_maximumDistance);
    if (driven > checkLimit)
        return traceDecision(1, s_initialDistance);
    if (elapsed > 500)
        return traceDecision(1, s_maximumTime);
    return 0;
}

void announceManeuvers(int isQuiet)
{
    SAnnounced announced;
    SAnnounced planned;
    if (maneuvers.m_maneuver->m_kind != MANEUVER_ACTIVE && !isTripStarted(guidanceList())) {
        if (maneuvers.m_maneuver->m_kind <= 0 || maneuvers.m_maneuver->m_length < 15000) {
            if (!invalidTime || timeNow() - invalidTime > 1500) {
                invalidTime = timeNow();
                if (!databaseManager()->m_job && readNavCdState()) {
                    rgTrace(&traceInfo, s_startOptimize);
                    startOptimize();
                } else {
                    breakCorridor(s_announce, 2);
                }
            } else {
                rgTrace(&traceInfo, s_delayed);
            }
        }
        rgTrace(&traceInfo, s_invalid);
    } else {
        invalidTime = 0;
    }
    if (maneuvers.m_maneuver->m_kind == MANEUVER_ACTIVE) {
        if (!maneuvers.m_maneuver->m_phase || lastJobManeuver != maneuvers.m_maneuver->m_id
            || lastJob != jobNumber(speechJobs())) {
            lastJobManeuver = maneuvers.m_maneuver->m_id;
            lastJob = jobNumber(speechJobs());
            prepareSpeech(speechJobs(), maneuvers.m_maneuver, maneuvers.m_next);
        }
    }
    announced = *announcedOf(maneuvers.m_maneuver);
    planned = *plannedOf(maneuvers.m_maneuver);
    int clear = 0;
    int now = 0;
    int follow = 0;
    int early = 0;
    int main = 0;
    int last = 0;
    int isDelayed = 0;
    if (maneuvers.m_maneuver->m_kind == MANEUVER_ACTIVE) {
        tracePhase(0, maneuvers.m_maneuver->m_phase, 0);
        if (!isLast(maneuvers.m_maneuver) && currentElement >= maneuvers.m_maneuver->m_endElement) {
            if (movePosition(0, 1) == movePosition(0, 0) && currentDistance <= maneuvers.m_maneuver->m_viaPosition) {
                if (isBehindManeuver()) {
                    rgTrace(&traceDebug, s_behind);
                    if (maneuvers.m_maneuver->m_phase < PHASE_END) {
                        clear = 1;
                        setPhase(PHASE_END);
                    }
                    goto finish;
                }
                rgTrace(&traceInfo, s_badMatch);
            } else {
                rgTrace(&traceInfo, s_notOnRoute);
            }
            isDelayed = 1;
        }
        if (maneuvers.m_maneuver->m_kind == MANEUVER_ACTIVE
            && maneuvers.m_maneuver->m_endElement - maneuvers.m_maneuver->m_element > 1
            && currentDistance - maneuvers.m_maneuver->m_way.m_position <= -10
            && !isStraightOn(maneuvers.m_maneuver)) {
            const int turn = headingDifference(maneuvers.m_maneuver->m_way.m_heading, maneuvers.m_maneuver->m_nextHeading);
            const int left = headingDifference(currentHeading, maneuvers.m_maneuver->m_nextHeading);
            if (left <= 25 && !areBoth(left > 15, turn < 70)) {
                rgTrace(&traceDebug, s_inCrossing);
                if (maneuvers.m_maneuver->m_phase < PHASE_END) {
                    clear = 1;
                    setPhase(PHASE_END);
                }
                goto finish;
            }
        }
        if (wasTurnAround && currentSpeed() > 14 && maneuvers.m_maneuver->m_distances.m_action != ACTION_TURN_AROUND
            && !isTurn(maneuvers.m_maneuver) && remainingDistance < maneuvers.m_maneuver->m_viaPosition + 30) {
            rgTrace(&traceDebug, s_firstLate);
            clear = 2;
            goto finish;
        }
        int isOther = 0;
        switch (maneuvers.m_maneuver->m_phase) {
        case PHASE_NEW: {
            int mode = FOLLOW_NONE;
            if (!isPositionDriven(navigationOptions())) {
                if (!isArrowShown) {
                    mode = FOLLOW_SUPPRESS;
                } else if (isFollowWanted(currentProfile()) && maneuvers.m_maneuver->m_distances.m_follow > 0
                           && remainingDistance > maneuvers.m_maneuver->m_distances.m_follow) {
                    mode = FOLLOW_SAY;
                } else if (isFollowWanted(currentProfile()) && maneuvers.m_maneuver->m_distances.m_follow > 0) {
                    if (hasFlag(&announced, FLAG_EARLY) && hasFlag(&planned, FLAG_EARLY)
                        && remainingDistance > maneuvers.m_maneuver->m_distances.m_main + 250) {
                        rgTrace(&traceInfo, s_follow1, maneuvers.m_maneuver->m_distances.m_main);
                        mode = FOLLOW_SAY;
                    } else if (remainingDistance > maneuvers.m_maneuver->m_distances.m_early + 250) {
                        rgTrace(&traceInfo, s_follow2, maneuvers.m_maneuver->m_distances.m_early);
                        mode = FOLLOW_SAY;
                    }
                }
            }
            if (maneuvers.m_last->m_kind == MANEUVER_ACTIVE && !isLast(maneuvers.m_maneuver)) {
                int isSame = 0;
                if (maneuvers.m_last->m_way.m_flags == maneuvers.m_maneuver->m_way.m_flags
                    && maneuvers.m_last->m_way.m_end == maneuvers.m_maneuver->m_way.m_end
                    && !memcmp(&maneuvers.m_last->m_distances.m_action, &maneuvers.m_maneuver->m_distances.m_action, 28)
                    && !memcmp(maneuvers.m_last->m_restriction, maneuvers.m_maneuver->m_restriction, 8))
                    isSame = 1;
                else
                    isOther = 1;
                rgTrace(&traceInfo, s_compare, isSame, maneuvers.m_last->m_way.m_flags, maneuvers.m_last->m_way.m_end,
                        maneuvers.m_maneuver->m_way.m_flags, maneuvers.m_maneuver->m_way.m_end);
                rgTraceHex(&traceInfo, s_maneuver, &maneuvers.m_last->m_distances.m_action, 28);
                rgTraceHex(&traceInfo, s_maneuver, &maneuvers.m_maneuver->m_distances.m_action, 28);
                rgTraceHex(&traceInfo, s_maneuver, maneuvers.m_last->m_restriction, 8);
                rgTraceHex(&traceInfo, s_maneuver, maneuvers.m_maneuver->m_restriction, 8);
                clear = 1;
                switch (maneuvers.m_last->m_phase) {
                case PHASE_EARLY:
                    if (isSame)
                        mode = FOLLOW_NONE;
                    break;
                case PHASE_MAIN:
                    if (isSame) {
                        setFlag(&announced, FLAG_EARLY);
                        mode = FOLLOW_NONE;
                    }
                    break;
                case PHASE_NOW:
                    if (isSame) {
                        mode = FOLLOW_NONE;
                        setFlag(&announced, FLAG_EARLY);
                        setFlag(&announced, FLAG_MAIN);
                        goto takeCount;
                    }
                    break;
                case PHASE_CLEAR:
                    clear = 2;
                    if (isSame) {
                        mode = FOLLOW_NONE;
                        setFlag(&announced, FLAG_EARLY);
                        setFlag(&announced, FLAG_MAIN);
                        setFlag(&announced, FLAG_NOW);
takeCount:
                        rgTrace(&traceDebug, s_setCount);
                        maneuvers.m_maneuver->m_id = maneuvers.m_last->m_id;
                        resetPhase(maneuvers.m_maneuver);
                        wasTurnAround = 0;
                    }
                    break;
                }
                if (maneuvers.m_last->m_kind) {
                    maneuvers.m_last->m_kind = 0;
                    resetPhase(maneuvers.m_last);
                    rgTrace(&traceDebug, s_lastRemoved);
                }
            }
            *announcedOf(maneuvers.m_maneuver) = announced;
            if (mode == FOLLOW_SUPPRESS) {
                follow = 2;
                setPhase(PHASE_EARLY);
                rgTrace(&traceInfo, s_noFollow);
                goto checkEarly;
            }
            if (mode == FOLLOW_SAY) {
                int unit;
                int value;
                if (!displayDistance(distanceToAction(maneuvers.m_maneuver, 1), &unit, &value) || value <= 0) {
                    mode = FOLLOW_NONE;
                    rgTrace(&traceInfo, s_noFollowDistance, value, unit);
                }
            }
            if (!mode) {
                setPhase(PHASE_EARLY);
                goto checkEarly;
            }
            setPhase(PHASE_FOLLOW);
        }
        case PHASE_FOLLOW:
            if (maneuvers.m_maneuver->m_distances.m_follow > 0
                && remainingDistance > maneuvers.m_maneuver->m_distances.m_follow) {
                if (isSpecial(routeList(), currentElement))
                    goto checkEarly;
                if (isAfterDeviation(guidanceTask()) && isMainPreferred(currentOptions())) {
                    if (hasFlag(&announced, FLAG_FOLLOW))
                        clearFlag(&announced, FLAG_FOLLOW);
                    if (hasFlag(&planned, FLAG_FOLLOW))
                        clearFlag(&planned, FLAG_FOLLOW);
                    rgTrace(&traceInfo, s_followAfterDeviation);
                }
                follow = 1;
                if (optimizerState() == OPTIMIZER_REROUTE) {
                    setFlag(announcedOf(maneuvers.m_maneuver), FLAG_FOLLOW);
                    break;
                }
            } else if (isMainPreferred(currentOptions())) {
                setFlag(plannedOf(maneuvers.m_maneuver), FLAG_EARLY);
                rgTrace(&traceInfo, s_followSuppressed);
            }
            setPhase(PHASE_EARLY);
            break;
        case PHASE_EARLY:
checkEarly:
            if (maneuvers.m_maneuver->m_distances.m_isEarly || isAnnouncing()) {
                if (remainingDistance < maneuvers.m_maneuver->m_distances.m_early
                    && !isMotorwayLike(routeList(), currentElement)) {
                    if (remainingDistance > maneuvers.m_maneuver->m_distances.m_main + 250) {
                        early = 1;
                    } else if (isOther) {
                        rgTrace(&traceInfo, s_lastDifferent);
                        early = 1;
                    } else if (!isArrowShown) {
                        rgTrace(&traceInfo, s_noStart);
                        early = 1;
                    }
                    setPhase(PHASE_MAIN);
                }
            } else {
                setPhase(PHASE_MAIN);
            }
        case PHASE_MAIN:
            if (remainingDistance > maneuvers.m_maneuver->m_distances.m_main && maneuvers.m_maneuver->m_distances.m_main > 0
                && (currentElement || maneuvers.m_maneuver->m_distances.m_action != ACTION_TARGET
                    || maneuvers.m_maneuver->m_followKind != 4))
                break;
            if (isMotorwayLike(routeList(), currentElement))
                break;
            if (remainingDistance > maneuvers.m_maneuver->m_distances.m_mainMotorway
                && !maneuvers.m_maneuver->m_distances.m_isMainForced && areFollowsCounted()
                && maneuvers.m_maneuver->m_distances.m_action == ACTION_TARGET && !maneuvers.m_maneuver->m_followKind
                && (maneuvers.m_maneuver->m_isFollowed || maneuvers.m_maneuver->m_count > 3))
                break;
            if (currentSpeed() <= 14 || isLast(maneuvers.m_maneuver) || maneuvers.m_maneuver->m_isLinked <= 0
                || !maneuvers.m_maneuver->m_isClose) {
                if (isMainSuppressed && isTooClose(maneuvers.m_maneuver)) {
                    rgTrace(&traceInfo, s_mainTooClose);
                    setFlag(&announced, FLAG_MAIN);
                    main = 1;
                    setPhase(PHASE_NOW);
                } else {
                    if (isMainSuppressed && !hasFlag(announcedOf(maneuvers.m_maneuver), FLAG_NOW)
                        && !hasFlag(plannedOf(maneuvers.m_maneuver), FLAG_NOW) && !isLast(maneuvers.m_maneuver)) {
                        int unit;
                        int value;
                        const int isShown = displayDistance(remainingDistance - maneuvers.m_maneuver->m_way.m_position, &unit, &value);
                        if ((isEither(unit == 1, unit == 3) || unit == 4) && isShown && value <= 0 && currentSpeed() > 5) {
                            rgTrace(&traceInfo, s_firstTooClose);
                            setFlag(&announced, FLAG_MAIN);
                        }
                    }
                    main = 1;
                    setPhase(PHASE_NOW);
                }
            }
        case PHASE_NOW: {
            int isNear = 1;
            if (isLast(maneuvers.m_maneuver))
                break;
            if (maneuvers.m_maneuver->m_distances.m_now > 0) {
                if (remainingDistance > maneuvers.m_maneuver->m_distances.m_now) {
                    if (!isMotorwayLike(routeList(), currentElement))
                        now = 1;
                    break;
                }
                if (maneuvers.m_maneuver->m_distances.m_action != ACTION_CHAIN && maneuvers.m_maneuver->m_count <= 2) {
                    int distance = maneuvers.m_maneuver->m_distances.m_chainIndex;
                    if (distance > 0) {
                        distance = maneuvers.m_maneuver->m_chain[distance - 1].m_distance;
                        if (remainingDistance > distance + 15 || remainingDistance < distance)
                            isNear = 0;
                    } else {
                        isNear = 0;
                    }
                }
            }
            if (isNear && maneuvers.m_maneuver->m_count) {
                now = 1;
                break;
            }
            if (isMotorwayLike(routeList(), currentElement))
                break;
            if (isNear && maneuvers.m_maneuver->m_isFollowed && maneuvers.m_maneuver->m_kindLength > 30) {
                now = 1;
                break;
            }
            last = 1;
            setPhase(PHASE_CLEAR);
        }
        case PHASE_CLEAR:
            if (isDelayed) {
                rgTrace(&traceInfo, s_clearDelayed);
                now = 2;
                break;
            }
            if (currentDistance < maneuvers.m_maneuver->m_viaPosition - guidanceSwitches.m_end.m_distance) {
                if (maneuvers.m_maneuver->m_count < 0)
                    rgTrace(&traceInfo, s_negativeCount);
                clear = 1;
                setPhase(PHASE_END);
                break;
            }
            if (maneuvers.m_maneuver->m_count < 0) {
                rgTrace(&traceSpeech, s_impossibleCount);
                clear = 2;
                restartGuidance(guidanceList());
                goto finish;
            }
            now = 2;
            break;
        }
    }
    if (isActive(maneuvers.m_maneuver) && maneuvers.m_maneuver->m_phase < PHASE_END) {
        if (!isDelayed && currentDistance < maneuvers.m_maneuver->m_viaPosition - guidanceSwitches.m_end.m_distance) {
            rgTrace(&traceDebug, s_forceEnd);
            setPhase(PHASE_END);
            activateSpeech();
            now = 0;
            clear = 2;
        }
    }
    {
        int direction = DIRECTION_DISPLAY;
        if (!isQuiet)
            direction = DIRECTION_DISPLAY | DIRECTION_SPEECH;
        if (isWaitShown && solutionState == SOLUTION_OFF_ROUTE && (main | early)) {
            solutionState = SOLUTION_OFF_ROUTE_WAIT;
            main = 0;
            early = 0;
            rgTrace(&traceInfo, s_waitDetected);
        }
        if (!isArrowShown || !isStartPending) {
            rgTrace(&traceInfo, s_arrows, isArrowShown, isStartPending);
            if (isStartQuiet(currentOptions())) {
                rgTrace(&traceInfo, s_startSuppressed);
                announceStart();
                announceArrows(DIRECTION_DISPLAY);
            } else if (!isAny(main, last, early, follow)) {
                announceStart();
                forceDisplayClear();
                if (isNetworkLeavingAllowed(currentOptions()) && isPositionDriven(navigationOptions())) {
                    rgTrace(&traceInfo, s_leaveNetwork);
                    zfsage_strassennetzverlassen(direction);
                } else {
                    announceArrows(direction);
                }
                clear = 0;
            }
        }
        if (isLeaving && isNetworkLeavingAllowed(currentOptions())
            && (!main || hasFlag(&announced, FLAG_MAIN) || hasFlag(&planned, FLAG_MAIN))
            && (!last || hasFlag(&announced, FLAG_NOW) || hasFlag(&planned, FLAG_NOW))
            && (!early || hasFlag(&announced, FLAG_EARLY) || hasFlag(&planned, FLAG_EARLY)) && !follow) {
            rgTrace(&traceInfo, s_followAgain);
            follow = 1;
        }
        while (main && !hasFlag(&announced, FLAG_MAIN) && !hasFlag(&planned, FLAG_MAIN) && last
            && !hasFlag(&announced, FLAG_NOW) && !hasFlag(&planned, FLAG_NOW)) {
            if (wasTurnAround && !isWithoutTurn(maneuvers.m_maneuver))
                break;
            if (isLast(maneuvers.m_maneuver))
                setFlag(&announced, FLAG_MAIN);
            else if (maneuvers.m_maneuver->m_isLinked > 0)
                setFlag(&announced, FLAG_MAIN);
            else
                setFlag(&announced, FLAG_NOW);
            break;
        }
        if (main) {
            follow = 0;
            early = 0;
            clear = 0;
            now = 0;
            forceDisplayClear();
            if (hasFlag(&announced, FLAG_MAIN) || hasFlag(&planned, FLAG_MAIN))
                announceMain(DIRECTION_DISPLAY, 0, maneuvers.m_maneuver, maneuvers.m_next);
            else
                announceMain(direction, 0, maneuvers.m_maneuver, maneuvers.m_next);
            announceStart();
        }
        if (last) {
            int nowDirection = direction;
            if (hasFlag(&announced, FLAG_NOW) || hasFlag(&planned, FLAG_NOW))
                nowDirection = DIRECTION_DISPLAY;
            follow = 0;
            early = 0;
            clear = 0;
            now = 0;
            forceDisplayClear();
            if ((direction & DIRECTION_SPEECH) && !hasFlag(announcedOf(maneuvers.m_maneuver), FLAG_RESTRICTION)
                && maneuvers.m_maneuver->m_restriction[0]) {
                rgTrace(&traceInfo, s_restriction);
                announceMain(nowDirection, 0, maneuvers.m_maneuver, maneuvers.m_next);
            }
            announceNow(nowDirection, maneuvers.m_maneuver, maneuvers.m_next);
            announceStart();
        }
        if (isWaitShown && areBoth(solutionState == SOLUTION_OFF_ROUTE_WAIT, now != 0)) {
            rgTrace(&traceInfo, s_displayDisabled);
        } else if (now) {
            clear = 0;
            forceDisplayClear();
            if (now == 2)
                announceNow(DIRECTION_DISPLAY, maneuvers.m_maneuver, maneuvers.m_next);
            else
                announceMain(DIRECTION_DISPLAY, 0, maneuvers.m_maneuver, maneuvers.m_next);
            announceStart();
        }
        if (early) {
            clear = 0;
            forceDisplayClear();
            if (isMainPreferred(currentOptions())) {
                bool isLocal = true;
                if (maneuvers.m_maneuver->m_way.m_kind > 3)
                    isLocal = false;
                if (maneuvers.m_maneuver->m_distances.m_action != ACTION_LEAVE && isLocal) {
                    rgTrace(&traceInfo, s_mainNotEarly);
                    if (maneuvers.m_maneuver->m_distances.m_action == ACTION_SPLIT && maneuvers.m_maneuver->m_count > 1)
                        announceEarly(direction, 0, maneuvers.m_maneuver, maneuvers.m_next);
                    else
                        announceMain(DIRECTION_SPEECH, 0, maneuvers.m_maneuver, maneuvers.m_next);
                    setFlag(plannedOf(maneuvers.m_maneuver), FLAG_MAIN);
                }
                rgTrace(&traceInfo, s_earlySuppressed);
                setFlag(&planned, FLAG_EARLY);
            }
            if (hasFlag(&announced, FLAG_EARLY) || hasFlag(&planned, FLAG_EARLY))
                announceEarly(DIRECTION_DISPLAY, 0, maneuvers.m_maneuver, maneuvers.m_next);
            else
                announceEarly(direction, 0, maneuvers.m_maneuver, maneuvers.m_next);
            announceStart();
        } else if (follow) {
            clear = 0;
            forceDisplayClear();
            if (hasFlag(&announced, FLAG_FOLLOW) || hasFlag(&planned, FLAG_FOLLOW))
                followRoute(DIRECTION_DISPLAY, follow > 1, 1, maneuvers.m_maneuver);
            else
                followRoute(direction, follow > 1, 1, maneuvers.m_maneuver);
            announceStart();
        }
    }
finish:
    if (displayClear) {
        displayClear++;
        rgTrace(&traceDisplay, s_clearNeeded);
    }
    displayClear += clear;
    if (displayClear == 1 && maneuvers.m_maneuver->m_phase == PHASE_END && isActive(maneuvers.m_next)) {
        isBasketHeld = 1;
        rgTrace(&traceDisplay, s_clearHeld);
        clearDisplay();
    } else if (displayClear) {
        rgTrace(&traceDisplay, s_clearDone);
        activateSpeech();
        stopAnnouncement();
    }
}
