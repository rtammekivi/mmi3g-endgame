/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "rgTrace.h"

struct CRGRouteList;
struct SGuidanceOptions;
struct SVoice;
struct SWindow;
struct SWorkBasket;
struct SManeuverQueue;
struct SDestinationQueue;
struct SLaneSender;

struct SGuidanceState {
    int m_phase;
    int m_status;
};

struct SPositionState {
    int m_0[9];
    int m_mode;
};

struct SRouteOptions {
    int m_0[2];
    int m_isActive;
};

struct SManeuver {
    char m_0[636];
    int m_kind;
    int m_640[2];
    int m_distance;
};

struct SGuidanceData {
    int m_0;
    SManeuver *m_maneuver;
    SManeuver *m_next;
};

struct SGuidanceBasket {
    int m_state;
};

struct SMainLoop {
    int m_0;
    int m_lastStart;
    int m_start;
    int m_end;
};

enum {
    MODE_OFF_MAP = 3,
    PHASE_OFFROAD = 3,
    PHASE_GUIDING = 4,
    PHASE_REACHED = 6,
    CALCULATION_OVERRUN = -20,
    CALCULATION_DATABASE_ERROR = -16
};

extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern SPositionState positionState __asm__("d_09cb87c0");
extern SGuidanceData guidanceData __asm__("d_09cc74e0");
extern SWorkBasket routeWork __asm__("d_09cb0424");
extern int positionTime __asm__("d_09cafd34");
extern int positionMode __asm__("d_09cafd3c");
extern int remainingDistance __asm__("d_09cafe50");
extern int currentDistance __asm__("d_09cafe54");
extern int currentOffset __asm__("d_09cafe58");
extern int currentElement __asm__("d_09cafe60");
extern unsigned short positionStamp __asm__("d_09cafed6");
extern char isWaiting __asm__("d_09cb86ea");
extern int displayClear __asm__("d_09cb86ec");
extern char isBasketHeld __asm__("d_09cb86f0");
extern int lastJam __asm__("d_09cb86f8");
extern int routeValid __asm__("d_09cb86fc");
extern signed char blockedLoops __asm__("d_09cb8701");
extern char isRouteLost __asm__("d_09cb8702");
extern char isWayChanged __asm__("d_09cb8703");
extern char isRepeatPending __asm__("d_09cb88ac");
extern signed char scoutOkCount __asm__("d_09cb88ad");
extern signed char turnAroundCount __asm__("d_09cb88ae");
extern signed char calculationState __asm__("d_09cb88b0");
extern signed char mustBeQuiet __asm__("d_09cb88b1");
extern char isOffroad __asm__("d_09cb88b2");
extern char isFerry __asm__("d_09cb88b3");
extern char isTunnel __asm__("d_09cb88b4");
extern char newestPart __asm__("d_09cb88b5");
extern int newestTrip __asm__("d_09cb88b8");
extern char isArrowShown __asm__("d_09cb88bc");
extern char isStartAnnounced __asm__("d_09cb88bd");
extern char isRestarted __asm__("d_09cb88be");
extern int isMainLoopStopped __asm__("d_09cb8ed4");
extern int isTargetPending __asm__("d_09cb8edc");
extern short routeMode __asm__("d_09cb8ee0");
extern char inputError __asm__("d_09cb8f04");

extern const char s_loop2[] __asm__("s_09466274");
extern const char s_init[] __asm__("s_09466280");
extern const char s_mainlp[] __asm__("s_09466288");
extern const char s_initial[] __asm__("s_09466290");
extern const char s_reached[] __asm__("s_09466298");
extern const char s_abort[] __asm__("s_094662dc");
extern const char s_stop[] __asm__("s_0946630c");
extern const char s_restart[] __asm__("s_09466330");
extern const char s_loop3[] __asm__("s_09466354");
extern const char s_wrongDynaps[] __asm__("s_09466360");
extern const char s_negativeTime[] __asm__("s_0946638c");
extern const char s_offRoad[] __asm__("s_094663b0");
extern const char s_mainlpZm[] __asm__("s_094663bc");
extern const char s_loopTimes[] __asm__("s_094663c8");
extern const char s_quiet[] __asm__("s_09466410");
extern const char s_blocked[] __asm__("s_09466430");
extern const char s_overrun[] __asm__("s_0946643c");
extern const char s_databaseError[] __asm__("s_09466468");
extern const char s_farAway[] __asm__("s_09466494");
extern const char s_wayThere[] __asm__("s_094664c4");
extern const char s_clearDisplay[] __asm__("s_09466504");
extern const char s_waitDisplay[] __asm__("s_0946651c");
extern const char s_held[] __asm__("s_09466538");

extern "C" void *memset(void *data, int value, unsigned int size);
void savePriority(const char *cause) __asm__("FUN_082acf48");
void resetStreets(const char *cause) __asm__("FUN_082b60f8");
void resetSymbols(const char *cause) __asm__("FUN_082b5fb8");
void sendSymbols(const char *cause) __asm__("FUN_082b6008");
void resetLanes(const char *cause) __asm__("FUN_082b6058");
void resetTimes(const char *cause) __asm__("FUN_082b5f6c");
void sendTimes(const char *cause) __asm__("FUN_082b5f20");
SWindow &window() __asm__("FUN_082bc688");
void clearWindow(SWindow &window) __asm__("FUN_082bc748");
void setFullScout(int isAllowed) __asm__("FUN_0829d624");
void chooseScoutMode(int isForced, int *mode) __asm__("FUN_0829d660");
void setScoutMode(int mode) __asm__("FUN_082b6594");
int resetOffroad() __asm__("FUN_082b418c");
void requestFullGuidance(int full) __asm__("FUN_082b661c");
SVoice &voice() __asm__("FUN_082c4948");
void restartVoice(SVoice &voice) __asm__("FUN_082c6d50");
int calculateManeuvers(SVoice &voice) __asm__("FUN_082c6930");
void setOffroadState(const char *cause, int state) __asm__("FUN_082b43e0");
void setOffroadSymbol(const char *cause, int state) __asm__("FUN_082b43c0");
void setOffroadEntry(const char *cause, int state) __asm__("FUN_082b456c");
void resetScout(const char *caller) __asm__("FUN_082a2c64");
CRGRouteList *routeList() __asm__("FUN_0829908c");
void clearRouteList(CRGRouteList *list) __asm__("FUN_08297328");
int routeId(CRGRouteList *list) __asm__("FUN_082976f8");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");
int optimizerState() __asm__("FUN_0829d5f4");
void initSpecialRoads(int isContinued) __asm__("FUN_082b2b80");
void checkSpecialRoads() __asm__("FUN_082b2b10");
void clearNrm(const char *reason) __asm__("FUN_082a1e48");
void setNrmReason(const char *reason) __asm__("FUN_082a2368");
void leaveNrm(int level, const char *reason) __asm__("FUN_082a23ac");
int isMediumKnown() __asm__("FUN_082a1eb8");
void zf_stop_wegen_amziel(int reached) __asm__("FUN_082b8fa0");
void setWorkState(int state) __asm__("FUN_082b93d4");
void updateManeuvers() __asm__("FUN_082b6f94");
int timeStamp() __asm__("FUN_08e882c4");
int timeNow() __asm__("FUN_082ad058");
void prepareShortRun() __asm__("FUN_082b8c68");
void runShort() __asm__("FUN_082b9288");
int isTargetChanged() __asm__("FUN_082b8c88");
int taskPriority(int task) __asm__("FUN_08e854cc");
void setPriority(signed char priority) __asm__("FUN_082acbd8");
void waitForPower(SMainLoop *loop) __asm__("FUN_082b9608");
int isPrioritySaved() __asm__("FUN_082acf30");
void updateQuiet(SMainLoop *loop) __asm__("FUN_082b94a8");
int test_zf_new_input(SMainLoop *loop, int isForced) __asm__("FUN_082b8d4c");
void checkNewOptions() __asm__("FUN_0829e2ec");
void updateDynaps() __asm__("FUN_082b1f2c");
int updateRoute() __asm__("FUN_0829fbac");
void checkRoute() __asm__("FUN_0829df80");
void checkNavCd() __asm__("FUN_0829e244");
SGuidanceOptions *navigationOptions() __asm__("FUN_0829ad48");
void handleEvents(SGuidanceOptions *options) __asm__("FUN_0829ae90");
int isRouteReplaced() __asm__("FUN_0829e030");
int updateSpeedLimit(int mode) __asm__("FUN_082b5690");
SManeuverQueue *maneuverQueue() __asm__("FUN_082bb1d4");
void updateQueue(SManeuverQueue *queue, const SManeuver *maneuver, int isForced) __asm__("FUN_082bb208");
void triggerArrival(SManeuverQueue *queue, const SManeuver *maneuver) __asm__("FUN_082bb480");
SDestinationQueue *destinationQueue() __asm__("FUN_082bb6c8");
void updateDestinations(SDestinationQueue *queue) __asm__("FUN_082bb7fc");
int dynapsHandling() __asm__("FUN_082b1920");
void setDynapsActive(int active) __asm__("FUN_082b1908");
void sayFinished(unsigned int flags, int complete) __asm__("FUN_082a7da8");
SRouteOptions *updateOptions() __asm__("FUN_0829a3ec");
int speedDistance(short time) __asm__("FUN_0829c138");
int offroadLength() __asm__("FUN_082b3f5c");
int traceLevel() __asm__("FUN_082acc14");
int currentSpeed() __asm__("FUN_0829d4d4");
void publishPosition() __asm__("FUN_082b063c");
void sendRouteSummary() __asm__("FUN_082b61b8");
void scanRouteOptions(int way, int isNew) __asm__("FUN_082b3638");
void sendRouteOptions(int isQuiet) __asm__("FUN_082b35c8");
void blockJam(int current, int distance, int *blockedDistance) __asm__("FUN_082b21ec");
void requestAfterDatabase() __asm__("FUN_082b6c58");
int isActive(const SManeuver *maneuver) __asm__("FUN_0821e930");
void updateDistance(SManeuver *maneuver, int distance, int remaining) __asm__("FUN_0828c2cc");
int hasDynaps(SWorkBasket *basket) __asm__("FUN_0829d4fc");
void waitTicks(int ticks) __asm__("FUN_082ad030");
SLaneSender *laneSender() __asm__("FUN_082d214c");
int updateDistances(SLaneSender *sender) __asm__("FUN_082d2690");
int readArrow(SLaneSender *sender, short *angle, int *distance) __asm__("FUN_082d27b4");
int zfdoit_onxy(int isReached, int isDemo) __asm__("FUN_082b4658");
SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
int isNetworkLeavingAllowed(SGuidanceOptions *options) __asm__("FUN_0829acf0");
int isPositionDriven(SGuidanceOptions *options) __asm__("FUN_082870e8");
int drivingState(SGuidanceOptions *options) __asm__("FUN_082ad0cc");
void resetAnnouncements(int kind, short angle, int distance, int isFlushed) __asm__("FUN_082a8330");
void zfdoit_mache_ggf_startansage(int isQuiet) __asm__("FUN_082adb80");
void watchCategory() __asm__("FUN_082b8050");
void announceManeuvers(int isQuiet) __asm__("FUN_082ae2f4");
int databaseState() __asm__("FUN_082b6604");
int isDigitizing() __asm__("FUN_082b4554");
int activateSpeech() __asm__("FUN_082a7c44");
int checkArrival(int isQuiet) __asm__("FUN_082adcbc");
void updateBasket(SMainLoop *loop) __asm__("FUN_082b9524");
int isBasketChanged(SMainLoop *loop, SGuidanceBasket *basket) __asm__("FUN_082b9030");
void clearAnnouncements() __asm__("FUN_082ad6e4");
void flushSpeech() __asm__("FUN_082a7ad0");
void sendBasket(SMainLoop *loop, SGuidanceBasket *basket) __asm__("FUN_082b8cac");
int endMainLoop(SMainLoop *loop, int *count) __asm__("FUN_082b9074");
int runMainLoop(SMainLoop *loop, int isForced) __asm__("FUN_082b96c4");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int runMainLoop(SMainLoop *loop, int isForced)
{
    short angle;
    int mode;
    SGuidanceBasket basket;
    int distance;
    int count;
    int result;
    savePriority(s_loop2);
    resetStreets(s_loop2);
    resetSymbols(s_loop2);
    resetLanes(s_loop2);
    resetTimes(s_loop2);
    clearWindow(window());
    isArrowShown = 0;
    isStartAnnounced = 0;
    isWayChanged = 1;
    setFullScout(0);
    routeValid = 0;
    chooseScoutMode(isForced, &mode);
    setScoutMode(mode);
    resetOffroad();
    lastJam = -1;
    requestFullGuidance(0);
    isRouteLost = 0;
    restartVoice(voice());
    mustBeQuiet = 0;
    setOffroadState(s_init, 0);
    setOffroadSymbol(s_init, 0);
    setOffroadEntry(s_init, 0);
    resetScout(s_mainlp);
    clearRouteList(routeList());
    setOptimizerState(s_initial, 0);
    isMainLoopStopped = 0;
    inputError = 0;
    newestTrip = 0;
    newestPart = 0;
    if (guidanceState.m_phase == 1 || guidanceState.m_phase == 2) {
        isTunnel = 1;
        isOffroad = isRestarted != 0;
    } else {
        isTunnel = 0;
        isOffroad = 0;
    }
    if (isRestarted && !routeMode) {
        isFerry = 0;
        initSpecialRoads(1);
    } else {
        isFerry = isTunnel;
        initSpecialRoads(0);
    }
    clearNrm(s_initial);
    setNrmReason(s_initial);
    calculationState = 0;
    turnAroundCount = 0;
    scoutOkCount = 0;
    isRepeatPending = 0;
    displayClear = 0;
    memset(&basket, 0, sizeof(basket));
    if (guidanceState.m_phase == PHASE_REACHED) {
        rgTrace(&traceSpeech, s_reached);
        rgTrace(&traceError, s_abort);
        zf_stop_wegen_amziel(1);
        return -10;
    }
    int loops;
    int deadline;
    deadline = 0;
    loops = 0;
    if (isRestarted) {
        setWorkState(1);
    } else {
        setWorkState(0);
        updateManeuvers();
    }
    loop->m_lastStart = loop->m_end = loop->m_start = timeStamp();
    prepareShortRun();
    count = 0;
    do {
        if (isTargetChanged()) {
            if (timeStamp() - loop->m_start < 50) {
                runShort();
                continue;
            }
            prepareShortRun();
        }
        loop->m_lastStart = loop->m_start;
        loop->m_start = timeStamp();
        setPriority(taskPriority(2));
        waitForPower(loop);
        isBasketHeld = 0;
        loops++;
        if (!isPrioritySaved())
            savePriority(s_loop3);
        updateQuiet(loop);
        if (mustBeQuiet)
            resetSymbols(s_loop3);
        else
            sendSymbols(s_loop3);
        checkSpecialRoads();
        if (test_zf_new_input(loop, 1)) {
            rgTrace(&traceState, s_stop);
            return -14;
        }
        checkNewOptions();
        updateDynaps();
        result = updateRoute();
        if (result) {
            rgTrace(&traceWarning, s_restart, result);
            return result;
        }
        checkRoute();
        clearWindow(window());
        checkNavCd();
        handleEvents(navigationOptions());
        if (isRouteReplaced())
            restartVoice(voice());
        updateSpeedLimit(0);
        updateQueue(maneuverQueue(), guidanceData.m_maneuver, 0);
        triggerArrival(maneuverQueue(), guidanceData.m_maneuver);
        updateDestinations(destinationQueue());
        switch (dynapsHandling()) {
        case 0:
        case 1:
            break;
        case 2:
            setDynapsActive(1);
            deadline = timeStamp() + 500;
            {
                int parts = 2;
                if (!mustBeQuiet)
                    parts = 3;
                sayFinished(parts, 1);
            }
            break;
        default:
            rgTrace(&traceSpeech, s_wrongDynaps, dynapsHandling());
            setDynapsActive(0);
            break;
        }
        unsigned int delay = (unsigned short)(timeNow() - positionStamp);
        if (delay > 0xff00) {
            delay = 0;
            rgTrace(&traceInfo, s_negativeTime, timeNow(), positionStamp);
        }
        const int age = delay & 0xffff;
        isWaiting = 0;
        if (guidanceState.m_phase <= PHASE_GUIDING && !updateOptions()->m_isActive && (int)delay > 350)
            isWaiting = 1;
        const int way = speedDistance(age + 75);
        remainingDistance = currentDistance - way;
        if (isMediumKnown() && offroadLength() > 120)
            clearNrm(s_offRoad);
        leaveNrm(currentDistance, s_mainlpZm);
        if (traceLevel() > 0) {
            rgTrace(&traceInfo, s_loopTimes, count, loop->m_end - loop->m_lastStart, loop->m_start - loop->m_end, currentSpeed(),
                age, way, currentElement, currentOffset, currentDistance, positionTime);
            if (mustBeQuiet || isWaiting)
                rgTrace(&traceDebug, s_quiet, mustBeQuiet, 0, isWaiting);
        }
        publishPosition();
        if (optimizerState() == 12)
            sendTimes(s_loop3);
        else
            resetTimes(s_loop3);
        sendRouteSummary();
        if (optimizerState() > 5)
            scanRouteOptions(routeId(routeList()), guidanceState.m_phase > PHASE_GUIDING);
        sendRouteOptions(mustBeQuiet);
        if (guidanceState.m_phase <= PHASE_GUIDING) {
            if (inputError) {
                int isFinished = 0;
                if (optimizerState() == 12)
                    isFinished = 1;
                if ((optimizerState() > 4 && inputError == 2) || isFinished) {
                    blockJam(currentElement, currentDistance, &newestTrip);
                    inputError = 0;
                }
            }
            if (optimizerState() == 7 || optimizerState() > 10) {
                newestPart = 1;
                isTunnel = 0;
                isFerry = 0;
                isOffroad = 0;
                if (blockedLoops > 0) {
                    blockedLoops--;
                    rgTrace(&traceWarning, s_blocked);
                } else {
                    result = calculateManeuvers(voice());
                    switch (result) {
                    case 0:
                        break;
                    case CALCULATION_OVERRUN:
                        rgTrace(&traceWarning, s_overrun);
                        blockedLoops = 5;
                        break;
                    case CALCULATION_DATABASE_ERROR:
                        rgTrace(&traceWarning, s_databaseError);
                        requestAfterDatabase();
                        if (positionState.m_mode != 2)
                            blockedLoops = 0;
                        else
                            blockedLoops = 5;
                        break;
                    default:
                        restartVoice(voice());
                        break;
                    }
                    if (isActive(guidanceData.m_maneuver))
                        updateDistance(guidanceData.m_maneuver, currentDistance, remainingDistance);
                    if (isActive(guidanceData.m_next))
                        updateDistance(guidanceData.m_next, currentDistance, remainingDistance);
                    if (calculationState > 1) {
                        if (isMediumKnown() > 0
                            && (calculationState == 3
                                || (calculationState == 2 && guidanceData.m_maneuver->m_kind == 4
                                    && guidanceData.m_maneuver->m_distance > 4999))
                            && !hasDynaps(&routeWork))
                            rgTrace(&traceInfo, s_farAway);
                        calculationState = 1;
                    }
                }
            }
            if (optimizerState() == 11 || optimizerState() == 10) {
                newestPart = 1;
                isTunnel = 0;
                isFerry = 0;
                isOffroad = 0;
            }
        }
        result = timeNow() - loop->m_start;
        if (result > 100 && test_zf_new_input(loop, 1)) {
            rgTrace(&traceState, s_stop);
            return -14;
        }
        if (areBoth(loops <= 2, result > 1000))
            continue;
        if (dynapsHandling() == 1) {
            const short left = deadline - timeStamp();
            if (left > 20)
                waitTicks(left);
            setDynapsActive(0);
        }
        if (guidanceState.m_phase <= PHASE_GUIDING && !isWaiting) {
            updateDistances(laneSender());
            result = zfdoit_onxy(mustBeQuiet != 0, isTargetPending);
            if (result)
                return result;
            if (isNetworkLeavingAllowed(currentOptions())
                && (isPositionDriven(navigationOptions()) || drivingState(navigationOptions()) == 6)) {
                readArrow(laneSender(), &angle, &distance);
                resetAnnouncements(2, angle, distance, 1);
                isBasketHeld = 1;
            }
        }
        if (guidanceState.m_phase <= PHASE_GUIDING && !isWaiting && (positionMode == MODE_OFF_MAP || optimizerState() > 5))
            zfdoit_mache_ggf_startansage(mustBeQuiet);
        watchCategory();
        updateManeuvers();
        if (optimizerState() == 4 || optimizerState() == 5) {
            rgTrace(&traceDebug, s_wayThere);
            continue;
        }
        if (guidanceState.m_phase <= PHASE_GUIDING && !isWaiting) {
            if (optimizerState() > 10)
                announceManeuvers(mustBeQuiet);
            else if (positionMode != MODE_OFF_MAP && guidanceState.m_phase != PHASE_OFFROAD && databaseState() <= 3 && !isDigitizing()
                && !isFerry && !isTunnel)
                displayClear = 2;
        }
        if (displayClear > 1) {
            result = activateSpeech();
            rgTrace(&traceDebug, s_clearDisplay, result);
            isBasketHeld = 0;
            displayClear = 0;
        } else if (displayClear) {
            rgTrace(&traceDebug, s_waitDisplay);
        }
        if (!isWaiting) {
            result = checkArrival(mustBeQuiet);
            if (result)
                return result;
        }
        updateBasket(loop);
        if (!isWaiting && isBasketChanged(loop, &basket)) {
            if (isBasketHeld) {
                rgTrace(&traceDebug, s_held);
            } else {
                clearAnnouncements();
                flushSpeech();
                sendBasket(loop, &basket);
            }
        }
        isBasketHeld = 0;
        loops = 0;
    } while (endMainLoop(loop, &count));
    return 0;
}
