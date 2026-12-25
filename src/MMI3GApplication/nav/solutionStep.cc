/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRouteHandle.h"
#include "rgTrace.h"
#include "segmentPosition.h"

struct CRGRouteList;
struct SEventLog;
struct SGuidanceOptions;
struct SGuidanceTask;
struct SDestinationQueue;

enum {
    SOLUTION_OK,
    SOLUTION_OFFROAD_OK,
    SOLUTION_OFF_ROUTE,
    SOLUTION_INIT_ERROR,
    SOLUTION_WAIT,
    SOLUTION_ERROR,
    SOLUTION_HELP
};

enum {
    SCOUT_EXTRA = 10,
    SCOUT_TMC = 16,
    SCOUT_OFFROAD = 19
};

struct SRouteOptions {
    void setElement(int element) __asm__("FUN_08299ac8");

    int m_0[2];
    int m_isActive;
};

struct SDatabaseManager {
    int m_0[56];
    int m_job;
};

struct SManeuver {
    char m_0[636];
    int m_kind;
    int m_640;
    int m_turn;
    char m_648[2680];
    int m_element;
};

struct SGuidanceData {
    SManeuver *m_last;
    SManeuver *m_maneuver;
};

struct SGuidanceState {
    int m_0[10];
    int m_mode;
};

struct SVehicleSettings {
    int m_0[2];
    int m_kind;
};

class CWorkBasket {
public:
    int hasDynaps() __asm__("FUN_0829d4fc");
    int state() __asm__("FUN_0829d50c");
    void setState(int state) __asm__("FUN_082cc3cc");

    int m_0[64];
};

class CTmcWayListener {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void accept();

    void measure(int way) __asm__("FUN_082bbf18");
    void evaluate(int isForced) __asm__("FUN_082bc0bc");
    void start() __asm__("FUN_082bbfe8");
    int wayFlags() __asm__("FUN_082bbe68");
};

extern SEventLog *const eventLog __asm__("d_09874e68");
extern SVehicleSettings *const vehicleSettings __asm__("d_09874968");
extern char isSolutionTraced __asm__("d_098749a0");
extern SGuidanceState guidanceState __asm__("d_09a5b274");
extern short waitCount __asm__("d_09a32da4");
extern SNavPoint currentPoint __asm__("d_09cafd28");
extern int positionMode __asm__("d_09cafd3c");
extern int currentDistance __asm__("d_09cafe54");
extern int currentElement __asm__("d_09cafe60");
extern char startDirection __asm__("d_09cafe64");
extern int startTwid __asm__("d_09cafe68");
extern char sureMode __asm__("d_09cafec9");
extern CWorkBasket routeWork __asm__("d_09cb0424");
extern int tracedDistance __asm__("d_09cb0568");
extern int lastTwid __asm__("d_09cb056c");
extern int restLimit __asm__("d_09cb0574");
extern char isRepeated __asm__("d_09cb86e8");
extern char solutionState __asm__("d_09cb86e9");
extern char isWaiting __asm__("d_09cb86ea");
extern int bestRest __asm__("d_09cb86f8");
extern char isRouteLost __asm__("d_09cb8702");
extern char isWayChanged __asm__("d_09cb8703");
extern int startDistance __asm__("d_09cb887c");
extern int savedDistance __asm__("d_09cb8884");
extern int guidancePhase __asm__("d_09cb8888");
extern char mustBeQuiet __asm__("d_09cb88b1");
extern SNavPoint routeStart __asm__("d_09cb88dc");
extern SGuidanceData guidanceData __asm__("d_09cc74e0");
extern STraceChannel traceProblem __asm__("d_09cb7b64");

extern const char s_error[] __asm__("s_0945e700");
extern const char s_errorHelp[] __asm__("s_0945e730");
extern const char s_offOk[] __asm__("s_0945e744");
extern const char s_mark[] __asm__("s_0945e750");
extern const char s_ok[] __asm__("s_0945e764");
extern const char s_noLastTwid[] __asm__("s_0945e76c");
extern const char s_lastTwid[] __asm__("s_0945e7a4");
extern const char s_twidWorking[] __asm__("s_0945e7d0");
extern const char s_twidError[] __asm__("s_0945e814");
extern const char s_newDistance[] __asm__("s_0945e844");
extern const char s_phase[] __asm__("s_0945e880");
extern const char s_layerOnRoute[] __asm__("s_0945e8ac");
extern const char s_needBadRest[] __asm__("s_0945e8d8");
extern const char s_wait[] __asm__("s_0945e908");
extern const char s_initError[] __asm__("s_0945e910");
extern const char s_offroad[] __asm__("s_0945e920");
extern const char s_simulation[] __asm__("s_0945e930");
extern const char s_corridorSet[] __asm__("s_0945e984");
extern const char s_offRoute[] __asm__("s_0945e9a4");
extern const char s_default[] __asm__("s_0945e9b8");
extern const char s_increment[] __asm__("s_0945e9cc");
extern const char s_scoutUnusable[] __asm__("s_0945e9e8");
extern const char s_offRouteScout[] __asm__("s_0945ea18");
extern const char s_calculating[] __asm__("s_0945ea34");
extern const char s_alreadyThere[] __asm__("s_0945ea58");
extern const char s_offRoute1[] __asm__("s_0945ea70");
extern const char s_offRouteHandling[] __asm__("s_0945ea88");
extern const char s_offRoute2[] __asm__("s_0945ea9c");
extern const char s_waitStarted[] __asm__("s_0945eab4");
extern const char s_turnReset[] __asm__("s_0945eae4");
extern const char s_waitEnded[] __asm__("s_0945eb00");
extern const char s_startVector[] __asm__("s_0945eb40");
extern const char s_extraWay[] __asm__("s_0945eb78");
extern const char s_accepted[] __asm__("s_0945eb9c");
extern const char s_l234[] __asm__("s_0945ebc0");
extern const char s_noCodes[] __asm__("s_0945ebc8");
extern const char s_extraBetter[] __asm__("s_0945ebd8");
extern const char s_force[] __asm__("s_0945ebf4");
extern const char s_forceExtra[] __asm__("s_0945ec14");
extern const char s_forceDyn[] __asm__("s_0945ec44");
extern const char s_rejected[] __asm__("s_0945ec6c");
extern const char s_noEta[] __asm__("s_0945ec90");
extern const char s_noNew[] __asm__("s_0945ecc0");
extern const char s_announce[] __asm__("s_0945ecfc");
extern const char s_reset2[] __asm__("s_0945ed30");
extern const char s_extraLayer[] __asm__("s_0945ed4c");
extern const char s_reset3[] __asm__("s_0945ed78");
extern const char s_notOnWay[] __asm__("s_0945ed94");
extern const char s_reset4[] __asm__("s_0945edbc");
extern const char s_notGood[] __asm__("s_0945edd8");
extern const char s_notExtra[] __asm__("s_0945ee0c");
extern const char s_pointsOff[] __asm__("s_0945ee40");
extern const char s_maneuverOff[] __asm__("s_0945ee70");
extern const char s_best[] __asm__("s_0945eea8");
extern const char s_saveLast[] __asm__("s_0945eed4");
extern const char s_goodTime[] __asm__("s_0945ef08");
extern const char s_over64[] __asm__("s_0945ef1c");
extern const char s_reset6[] __asm__("s_0945ef40");
extern const char s_over128[] __asm__("s_0945ef5c");
extern const char s_reset7[] __asm__("s_0945ef84");
extern const char s_dynDone[] __asm__("s_0945efa0");
extern const char s_dynExtra[] __asm__("s_0945efb4");
extern const char s_dyn[] __asm__("s_0945efcc");

int optimizerState() __asm__("FUN_0829d5f4");
int snapPosition() __asm__("FUN_0829cab4");
int movePosition(int mode, int force) __asm__("FUN_0829cba4");
void updateSolution() __asm__("FUN_0829dd64");
void setSolutionLost(int isLost) __asm__("FUN_082a2030");
int countSolutionLost() __asm__("FUN_082a208c");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");
void mark(SEventLog *log, const char *text) __asm__("FUN_08e89ac0");
SGuidanceTask *guidanceTask() __asm__("FUN_082d19b8");
void startTask(SGuidanceTask *task) __asm__("FUN_082d1b64");
void stopTask(SGuidanceTask *task) __asm__("FUN_082d1ab4");
int setLastVector(int element) __asm__("FUN_0829c670");
int routeWay(int kind) __asm__("FUN_08ecfe04");
int layerFlags(int way) __asm__("FUN_08ecd79c");
int readVector(int twid, SSegmentPosition *position) __asm__("FUN_0829bdb0");
SDatabaseManager *databaseManager() __asm__("FUN_082b6af0");
int pointDistance(const SNavPoint *first, const SNavPoint *second) __asm__("FUN_0827c6ac");
SRouteOptions *updateOptions() __asm__("FUN_0829a3ec");
int isDatabaseBusy() __asm__("FUN_082b6658");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int isRouteUsable(CRGRouteList *list) __asm__("FUN_082976c0");
int elementId(CRGRouteList *list, int index) __asm__("FUN_08298b58");
int databaseState() __asm__("FUN_082b6604");
void setScoutMode(int mode) __asm__("FUN_082b6594");
int isScoutIdle() __asm__("FUN_082a39c8");
int requestScout(const char *caller, int scout) __asm__("FUN_082a2f98");
int same_class(int scout) __asm__("FUN_082a3a94");
void requestFullGuidance(int full) __asm__("FUN_082b661c");
SGuidanceOptions *navigationOptions() __asm__("FUN_0829ad48");
void updateNavigation(SGuidanceOptions *options) __asm__("FUN_0829d52c");
void countEvent(const char *event) __asm__("FUN_082acc2c");
int activeScout() __asm__("FUN_082a1ea0");
short zfsc_scout_isextra(int scout) __asm__("FUN_082a2e28");
short zfsc_scout_istmc(int scout) __asm__("FUN_082a2db4");
int startScout(int scout, int isOnRoute, int mode, int twid) __asm__("FUN_0829e6d4");
int zfsc_scout_weg2used() __asm__("FUN_082a3894");
int isScoutRunning() __asm__("FUN_082a3854");
void stopScout(int mode) __asm__("FUN_082a2c7c");
void resetScout(const char *caller) __asm__("FUN_082a2c64");
void useFirstScout(const char *caller) __asm__("FUN_0829e170");
int isScoutWanted() __asm__("FUN_082a38dc");
int chooseTouchPoint(void *position, int *twid, char *direction) __asm__("FUN_082b4400");
int zfsc_scout_issct2(int scout) __asm__("FUN_082a38fc");
int currentSpeed() __asm__("FUN_0829d4d4");
int isExtraScout() __asm__("FUN_082a3814");
int zfsc_scout_running() __asm__("FUN_082a2f58");
void initWayInfo(CWorkBasket *basket, int number) __asm__("FUN_082cc280");
void updateMemoryState() __asm__("FUN_082b19cc");
CTmcWayListener *wayListener() __asm__("FUN_082bbd44");
int scoutWay() __asm__("FUN_082a19e0");
int zfsc_scout_done() __asm__("FUN_082a2f18");
void *rerouteResult(const CTmcWayListener *listener) __asm__("FUN_082bbe9c");
int resultKind(void *result) __asm__("FUN_0829d558");
const char *resultName(int kind) __asm__("FUN_082bbbd8");
SDestinationQueue *destinationQueue() __asm__("FUN_082bb6c8");
int isCalculationForced(SDestinationQueue *queue) __asm__("FUN_0829d568");
int writeWayPosition(CRouteHandle *way) __asm__("FUN_082b04d0");
int travelTime(CRouteHandle *way, int kind) __asm__("FUN_08ecf7e0");
int tmcReason() __asm__("FUN_082b18f0");
void announceTmc(int level) __asm__("FUN_082a7d4c");
void repeatTmc(int level) __asm__("FUN_082a7cf0");
int isgoodso(int twid, int isReversed, int offset, int isBestOnly) __asm__("FUN_0829c830");
int isSameWay(int first, int last, int limit, int kind) __asm__("FUN_0829c978");
int copyManeuver(SManeuver *to, const SManeuver *from) __asm__("FUN_0829dbb0");
void clearManeuver(SManeuver *maneuver) __asm__("FUN_0828c14c");
void adoptScoutWay(int source, int target, int hasPrediction, int mode) __asm__("FUN_0829d738");
int tmcMode() __asm__("FUN_082b18d8");
int checkTmc() __asm__("FUN_082b1a30");
int sorge_fuer_so_und_route(int mode) __asm__("FUN_0829ec78");

static inline int hasFlag(int flags, int flag)
{
    return flags & flag;
}

static inline int isChangeAnnounced()
{
    if (guidanceState.m_mode == 4)
        return 1;
    if (guidanceState.m_mode == 2 && vehicleSettings->m_kind == 1)
        return 1;
    if (guidanceState.m_mode == 3 && vehicleSettings->m_kind == 2)
        return 1;
    return 0;
}

static inline short compareWays(int flags, int count, short *accepted, short *isExtra, short *isTmc)
{
    wayListener()->evaluate(*isExtra != 0);
    if (!count)
        wayListener()->start();
    int kind = resultKind(rerouteResult(wayListener()));
    switch (kind) {
    case 0:
        wayListener()->accept();
        *accepted = 0;
        if (routeWork.state() == 1)
            routeWork.setState(2);
        break;
    case 2:
    case 5:
        *accepted = 0;
        if (routeWork.state() == 1)
            routeWork.setState(2);
        break;
    }
    const char *reason = resultName(kind);
    if (*accepted)
        rgTrace(&traceDebug, s_accepted, reason);
    if (*isExtra) {
        if (hasFlag(flags, 2) && !(wayListener()->wayFlags() & 2)) {
            reason = s_l234;
            *accepted = 0;
        } else if (!hasFlag(flags, 0x2000)) {
            *accepted = 0;
            reason = s_noCodes;
        } else if (*accepted) {
            rgTrace(&traceDebug, s_extraBetter);
        }
    }
    if (!*accepted) {
        if (kind == 0 && isCalculationForced(destinationQueue())) {
            resetScout(s_force);
            if (*isExtra)
                requestScout(s_forceExtra, SCOUT_EXTRA);
            else
                requestScout(s_forceDyn, SCOUT_TMC);
            return 0;
        }
        if (reason)
            rgTrace(&traceInfo, s_rejected, reason);
        if (isChangeAnnounced()) {
            CRouteHandle way;
            way.openCurrent();
            writeWayPosition(&way);
            if (!way.check() && travelTime(&way, 4) <= 0) {
                rgTrace(&traceInfo, s_noEta);
            } else if (tmcReason() != 3) {
                rgTrace(&traceInfo, s_noNew);
            } else {
                rgTrace(&traceInfo, s_announce);
                announceTmc(mustBeQuiet ? 2 : 3);
                repeatTmc(mustBeQuiet ? 2 : 3);
            }
        }
        *isTmc = 0;
        resetScout(s_reset2);
    }
    return 1;
}

int sorge_fuer_so_und_route(int mode)
{
    if (optimizerState() > 5) {
        int solution;
        if (positionMode == 3)
            solution = snapPosition();
        else
            solution = movePosition(mode, 0);
        updateSolution();
        switch (solution) {
        case SOLUTION_ERROR:
        case SOLUTION_HELP:
            setSolutionLost(0);
            rgTrace(&traceInfo, s_error);
            setOptimizerState(s_errorHelp, 10);
            break;
        case SOLUTION_OFFROAD_OK:
            setSolutionLost(0);
            setOptimizerState(s_offOk, 7);
            isRepeated = 0;
            goto found;
        case SOLUTION_OK:
            if (optimizerState() != 12) {
                setSolutionLost(0);
                mark(eventLog, s_mark);
            }
            setOptimizerState(s_ok, 12);
            startTask(guidanceTask());
            if (currentElement > 2)
                isRepeated = 1;
        found:
            setLastVector(currentElement);
            savedDistance = 0;
            switch (guidancePhase) {
            case 2: {
                savedDistance = 999;
                CRouteHandle way;
                way.open(routeWay(3));
                int twid = way.getLastLink();
                if (!twid) {
                    rgTrace(&traceError, s_noLastTwid);
                } else {
                    if (lastTwid != twid) {
                        rgTrace(&traceInfo, s_lastTwid, twid & ~0x8001, twid & 1);
                        lastTwid = twid;
                    }
                    SSegmentPosition position;
                    if (readVector(twid, &position)) {
                        if (databaseManager()->m_job)
                            rgTrace(&traceInfo, s_twidWorking);
                        else
                            rgTrace(&traceProblem, s_twidError);
                    } else {
                        startDistance = pointDistance(&routeStart, &position.m_part.m_end);
                    }
                }
                if (tracedDistance != startDistance) {
                    rgTrace(&traceInfo, s_newDistance, startDistance);
                    tracedDistance = startDistance;
                }
                break;
            }
            case 1:
                break;
            default:
                rgTrace(&traceSpeech, s_phase, guidancePhase);
            }
            updateOptions()->setElement(currentElement);
            if (!isDatabaseBusy() && isRouteUsable(routeList()))
                rgTrace(&traceWarning, s_layerOnRoute);
            if (bestRest < 0 || bestRest > currentDistance) {
                bestRest = currentDistance;
                restLimit = bestRest / 16;
                if (restLimit < 3000)
                    restLimit = 3000;
                if (databaseState() == 2)
                    setScoutMode(1);
            } else if (restLimit > 3000 && currentDistance <= bestRest + 3000) {
                restLimit = 3000;
            } else if (!updateOptions()->m_isActive) {
                int limit = restLimit;
                if (limit < 10000 && optimizerState() == 7)
                    limit = 10000;
                if (limit < bestRest / 50)
                    limit = bestRest / 50;
                if (currentDistance > bestRest + limit && databaseState() <= 1) {
                    rgTrace(&traceInfo, s_needBadRest, currentDistance, bestRest, limit);
                    setScoutMode(2);
                }
            }
            break;
        case SOLUTION_WAIT:
            startScout(13, 1, 2, 0);
            setOptimizerState(s_wait, 11);
            break;
        case SOLUTION_INIT_ERROR:
            setSolutionLost(0);
            setOptimizerState(s_initError, 10);
            break;
        case SOLUTION_OFF_ROUTE:
            countSolutionLost();
            if (optimizerState() == 7) {
                if (isScoutIdle()) {
                    requestScout(s_offroad, SCOUT_OFFROAD);
                    goto scout;
                }
                if (same_class(20))
                    break;
            }
            setSolutionLost(0);
            if (updateOptions()->m_isActive && isRouteUsable(routeList()) && guidanceData.m_maneuver->m_kind != 4) {
                rgTrace(&traceState, s_simulation);
                if (!databaseManager()->m_job) {
                    requestFullGuidance(1);
                    rgTrace(&traceState, s_corridorSet);
                }
                break;
            }
            rgTrace(&traceState, s_offRoute);
            setOptimizerState(s_default, 8);
            updateNavigation(navigationOptions());
            stopTask(guidanceTask());
            if (updateOptions()->m_isActive)
                countEvent(s_increment);
            {
                int active = activeScout();
                short isExtra = zfsc_scout_isextra(active);
                short isTmc = zfsc_scout_istmc(active);
                int isOnRoute = 1;
                if (positionMode == 3)
                    isOnRoute = 0;
                startScout(0, isOnRoute, 0, 0);
                updateSolution();
                if (zfsc_scout_weg2used()) {
                    if (isExtra || isTmc) {
                        rgTrace(&traceInfo, s_scoutUnusable, isExtra, isTmc);
                        stopScout(2);
                        resetScout(s_offRouteScout);
                    } else {
                        if (isScoutRunning())
                            rgTrace(&traceInfo, s_calculating);
                        else
                            rgTrace(&traceInfo, s_alreadyThere);
                        useFirstScout(s_offRoute1);
                    }
                } else {
                    setOptimizerState(s_offRouteHandling, 0);
                    if (startScout(19, 0, 3, 0))
                        useFirstScout(s_offRoute2);
                }
            }
            break;
        }
        if (isSolutionTraced) {
            if (solution == SOLUTION_WAIT) {
                if (!solutionState) {
                    solutionState = 1;
                    rgTrace(&traceInfo, s_waitStarted);
                }
            } else if (solutionState) {
                if (solutionState == 2 && guidanceData.m_maneuver->m_kind == 4) {
                    rgTrace(&traceInfo, s_turnReset);
                    guidanceData.m_maneuver->m_turn = 0;
                }
                rgTrace(&traceInfo, s_waitEnded);
                solutionState = 0;
            }
        }
        if ((optimizerState() == 12 && isScoutWanted()) || activeScout() == SCOUT_OFFROAD) {
        scout:
            waitCount = 0;
            int isNeeded = 0;
            int twid = 0;
            int active = activeScout();
            if (activeScout() == SCOUT_OFFROAD) {
                if (chooseTouchPoint(&currentPoint, &startTwid, &startDirection) < 0) {
                    rgTrace(&traceError, s_startVector);
                } else {
                    twid = startTwid | (startDirection == 1);
                    if (activeScout() == SCOUT_OFFROAD && optimizerState() == 7)
                        isNeeded = 1;
                }
            }
            if (!isNeeded && zfsc_scout_istmc(active)) {
                isNeeded = zfsc_scout_issct2(active);
                if (!isNeeded && !isWaiting && (sureMode == 6 || (sureMode == 7 && !currentSpeed())))
                    isNeeded = 1;
            }
            if (!isNeeded && isExtraScout() && sureMode == 6 && !isWaiting)
                isNeeded = 1;
            if (isExtraScout() || zfsc_scout_istmc(active))
                twid = elementId(routeList(), currentElement);
            if (isNeeded) {
                rgTrace(&traceInfo, s_extraWay);
                startScout(active, 0, 1, twid);
                if (zfsc_scout_istmc(active) && zfsc_scout_running()) {
                    CWorkBasket basket;
                    initWayInfo(&basket, 0);
                    if (basket.hasDynaps())
                        updateMemoryState();
                    wayListener()->measure(scoutWay());
                }
            }
        }
        if (zfsc_scout_done() && zfsc_scout_weg2used()) {
            short accepted = 2;
            short isExtra = zfsc_scout_isextra(activeScout());
            short isTmc = zfsc_scout_istmc(activeScout());
            int flags = layerFlags(routeWay(0));
            if (((accepted != 0) & (isTmc != 0)) != 0) {
                if (compareWays(flags, waitCount, &accepted, &isExtra, &isTmc) <= 0)
                    return 0;
            }
            if (accepted && isExtra && hasFlag(flags, 2)) {
                rgTrace(&traceInfo, s_extraLayer);
                resetScout(s_reset3);
                accepted = 0;
            }
            if (accepted && optimizerState() != 12 && isExtra) {
                rgTrace(&traceInfo, s_notOnWay);
                resetScout(s_reset4);
                accepted = 0;
            }
            if (optimizerState() != 7) {
                if (accepted && !isExtra && !isTmc) {
                    if (!isgoodso(startTwid, startDirection, 7, 0)) {
                        rgTrace(&traceInfo, s_notGood);
                        accepted = 1;
                    } else if (!updateOptions()->m_isActive) {
                        rgTrace(&traceInfo, s_notExtra);
                        accepted = 0;
                    }
                }
                if (accepted && !isSameWay(currentElement, currentElement, 50, 0)) {
                    rgTrace(&traceInfo, s_pointsOff);
                    accepted = 0;
                }
            }
            if (accepted && positionMode != 3 && guidanceData.m_maneuver->m_kind == 4
                && (guidanceData.m_maneuver->m_turn == 4 || guidanceData.m_maneuver->m_turn == 5) && (!isTmc || isExtra)
                && sureMode != 6 && !isSameWay(currentElement + 1, guidanceData.m_maneuver->m_element, 30, 0)) {
                rgTrace(&traceInfo, s_maneuverOff);
                accepted = 1;
            }
            if (accepted > 1) {
                rgTrace(&traceInfo, s_best);
                if (isTmc)
                    wayListener()->accept();
                if (optimizerState() > 5) {
                    rgTrace(&traceDebug, s_saveLast);
                    copyManeuver(guidanceData.m_last, guidanceData.m_maneuver);
                    clearManeuver(guidanceData.m_last);
                }
                setOptimizerState(s_goodTime, 3);
                bestRest = -1;
                if (databaseState() == 2)
                    setScoutMode(1);
                adoptScoutWay(0, 3, 1, 2);
                isWayChanged = 1;
                requestFullGuidance(2);
                isRouteLost = 0;
                waitCount = 0;
                return zfsc_scout_isextra(activeScout()) ? 1 : 2;
            }
            if (!accepted) {
                if (++waitCount > 64) {
                    rgTrace(&traceInfo, s_over64);
                    resetScout(s_reset6);
                }
            } else {
                if (++waitCount > 128) {
                    rgTrace(&traceInfo, s_over128);
                    resetScout(s_reset7);
                }
            }
            if (isScoutIdle()) {
                waitCount = 0;
                if (isTmc && tmcMode() > 1) {
                    if (!checkTmc())
                        rgTrace(&traceInfo, s_dynDone);
                    else if (isExtra)
                        requestScout(s_dynExtra, SCOUT_EXTRA);
                    else
                        requestScout(s_dyn, SCOUT_TMC);
                }
            }
        }
    }
    return 0;
}
