/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#pragma interface
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct SEventLog;
struct SGuidanceList;
struct SManeuverNames;

struct SNavPoint {
    int m_x;
    int m_y;
    char m_z;
    unsigned short m_scale;
};

struct SRouteTarget {
    int m_kind;
    union {
        int m_area;
        short m_side[2];
    };
    int m_8[2];
    int m_count;
    int m_20;
    int *m_twids;
    SNavPoint m_point;
    int m_40[10];
};

struct SDestination {
    int m_phase;
    unsigned int m_kind;
};

class CDestinationLock {
public:
    void open(SDestination *destination) __asm__("FUN_082c1e9e");
    void close() __asm__("FUN_082c1eae");
    void setKind(int kind) __asm__("FUN_082c1ebc");
    void setTwids(const int *twids, int count) __asm__("FUN_082c1fb0");
    void trace() __asm__("FUN_082c202c");

    char m_destination[4];
};

struct SRouteBasket {
    int m_0[6];
};

struct SGuidanceStatus {
    int m_0[94];
};

struct SGuidanceData {
    int m_0[2];
    int m_8;
    int m_12;
    int m_16[5];
};

struct SStartStamp {
    int m_count;
    int m_time;
    int m_8[4];
};

class CProfile {
public:
    void release() __asm__("FUN_0829b194");
    int store(int kind) __asm__("FUN_0829b1a8");
    void trace(const char *name) const __asm__("FUN_0829b2c8");
};

class CRouteOptions {
public:
    void setStart(int twid) __asm__("FUN_0829a940");

    int m_0[2];
    int m_hasStart;
};

class CWidgetScreen {
public:
    void requestUpdate() __asm__("FUN_082bf794");
};

extern SEventLog *const eventLog __asm__("d_09874e68");
extern int systemSettings[] __asm__("d_098749e8");
extern int routeTimer __asm__("d_09cb88a4");
extern SRouteBasket basket __asm__("d_09cb8ee8");
extern SRouteTarget target __asm__("d_09cb88c0");
extern SDestination destination __asm__("d_09cb8888");
extern SGuidanceStatus status __asm__("d_09cb8704");
extern char isRepeated __asm__("d_09cb86e8");
extern char isCalculated __asm__("d_09cb88af");
extern char isAnnouncementOpen __asm__("d_09cb88b0");
extern char isJamReady __asm__("d_09cb88ae");
extern char isJam __asm__("d_09cb88ad");
extern char isRepeatPending __asm__("d_09cb88ac");
extern int repeatTime __asm__("d_09cb86f4");
extern char isStatusSent __asm__("d_09cb8701");
extern char isStatusNew __asm__("d_09cb8700");
extern short basketState __asm__("d_09cb8ee4");
extern int targetJourney __asm__("d_09cb8910");
extern int basketJourney __asm__("d_09cb8f00");
extern char isRestarted __asm__("d_09cb88be");
extern char isArrowRequested __asm__("d_09cb88bd");
extern char isArrowShown __asm__("d_09cb88bc");
extern int guidanceState __asm__("d_09cafd3c");
extern int lastDistance __asm__("d_09cb8884");
extern int bestDistance __asm__("d_09cb8880");
extern int startDistance __asm__("d_09cb887c");
extern STraceChannel traceProblem __asm__("d_09cb7b64");

extern const char s_begin[] __asm__("s_09465620");
extern const char s_startTime[] __asm__("s_09465630");
extern const char s_noSpeech[] __asm__("s_09465640");
extern const char s_noBasket[] __asm__("s_09465664");
extern const char s_journey[] __asm__("s_0946568c");
extern const char s_noTarget[] __asm__("s_094656bc");
extern const char s_badCount[] __asm__("s_094656e4");
extern const char s_badScale[] __asm__("s_09465708");
extern const char s_newScale[] __asm__("s_0946572c");
extern const char s_oldPhase[] __asm__("s_09465754");
extern const char s_kind[] __asm__("s_09465780");
extern const char s_twids[] __asm__("s_094657a8");
extern const char s_point[] __asm__("s_094657b8");
extern const char s_profile[] __asm__("s_094657dc");
extern const char s_newTarget[] __asm__("s_094657e0");
extern const char s_noStart[] __asm__("s_094657f8");
extern const char s_emptyStart[] __asm__("s_09465848");
extern const char s_areaOrder[] __asm__("s_09465870");
extern const char s_areaRadius[] __asm__("s_09465898");
extern const char s_normalWithoutTwid[] __asm__("s_094658c0");
extern const char s_normal[] __asm__("s_094658f4");
extern const char s_vectorWithoutPoint[] __asm__("s_09465920");
extern const char s_vectorWithoutTwid[] __asm__("s_0946595c");
extern const char s_vector[] __asm__("s_09465998");
extern const char s_offroadWithoutPoint[] __asm__("s_094659cc");
extern const char s_offroadWithTwids[] __asm__("s_09465a08");
extern const char s_offroad[] __asm__("s_09465a44");
extern const char s_streetWithoutPoint[] __asm__("s_09465a80");
extern const char s_streetWithoutTwid[] __asm__("s_09465abc");
extern const char s_street[] __asm__("s_09465af8");
extern const char s_waypoint[] __asm__("s_09465b2c");
extern const char s_unknownKind[] __asm__("s_09465b50");
extern const char s_stamp[] __asm__("s_09465b90");
extern const char s_stampFailed[] __asm__("s_09465bc8");
extern const char s_arrows[] __asm__("s_09465be8");
extern const char s_precalculated[] __asm__("s_09465c04");
extern const char s_phaseNormal[] __asm__("s_09465c28");
extern const char s_phaseTwid[] __asm__("s_09465c68");
extern const char s_phasePoint[] __asm__("s_09465cb4");
extern const char s_phaseReached[] __asm__("s_09465cfc");
extern const char s_phaseAnnounced[] __asm__("s_09465d30");
extern const char s_phaseUnknown[] __asm__("s_09465d60");
extern const char s_noDatabase[] __asm__("s_09465d8c");
extern const char s_twidList[] __asm__("s_09465d98");
extern const char s_twid[] __asm__("s_09465dc0");
extern const char s_targetPoint[] __asm__("s_09465dd8");
extern const char s_side[] __asm__("s_09465df8");
extern const char s_reset[] __asm__("s_09465e08");
extern const char s_end[] __asm__("s_09465e34");

void logEvent(SEventLog *log, const char *text) __asm__("FUN_08e89ac0");
int taskPriority(int task) __asm__("FUN_08e854cc");
void setPriority(int priority) __asm__("FUN_082acbd8");
void initTimer(int *timer) __asm__("FUN_08e85a30");
SGuidanceList *guidanceList() __asm__("FUN_082c4948");
void resetGuidance(SGuidanceList *list) __asm__("FUN_082c6d84");
void resetTraffic() __asm__("FUN_082b2084");
void resetWay() __asm__("FUN_082b7fbc");
CProfile *currentProfile() __asm__("FUN_0829b208");
const SGuidanceStatus *defaultStatus() __asm__("FUN_082b6ab8");
void setTaskState(int state) __asm__("FUN_08ea9ba8");
void startSpeech() __asm__("FUN_082a4740");
const char *timeText() __asm__("FUN_082acfc8");
void resetScout() __asm__("FUN_082a3b38");
void resetPhase() __asm__("FUN_0829d578");
SRouteTarget *currentTarget() __asm__("FUN_082cbf8c");
void clearTarget(SRouteTarget *target) __asm__("FUN_082cbfc8");
void resetArrow() __asm__("FUN_082a51e0");
void resetScreen() __asm__("FUN_082a50e0");
int initSpeech(int mode) __asm__("FUN_082a8908");
CWidgetScreen *widgetScreen() __asm__("FUN_082bf704");
int readBasket(SRouteBasket *basket) __asm__("FUN_082acd20");
int selectBasket(int index) __asm__("FUN_082acd8c");
int journeyId() __asm__("FUN_08ed611c");
int kdvVersion() __asm__("FUN_08ed5fd8");
void readWaypoints() __asm__("FUN_082b07f4");
int readTarget(int kind, SRouteTarget *target) __asm__("FUN_08ecb728");
int hasNoPoint(const SNavPoint *point) __asm__("FUN_0827c2f0");
int initScale(SNavPoint *point) __asm__("FUN_0827c314");
short accessGuidanceData(SGuidanceData *data, unsigned int part) __asm__("FUN_0829c170");
void initDynaps(unsigned int level) __asm__("FUN_082b1e7c");
int zftools_get_old_zf_phase() __asm__("FUN_0829c354");
void setNewPhase(int phase) __asm__("FUN_0829c21c");
SManeuverNames *maneuverNames() __asm__("FUN_0829b4a0");
const char *kindName(SManeuverNames *names, int kind) __asm__("FUN_0829b4fc");
CRouteOptions *routeOptions() __asm__("FUN_0829a3ec");
void waitForStart(int seconds) __asm__("FUN_08ed6000");
void readTime(int *time) __asm__("FUN_082acffc");
int startCount() __asm__("FUN_0829d4bc");
int storeStamp(int index, const SStartStamp *stamp) __asm__("FUN_08ed6188");
void clearCounter(int index) __asm__("FUN_082a20e4");
void setDistance(int index, int distance) __asm__("FUN_082b216c");
void showArrows() __asm__("FUN_082a6d5c");
int sayArrow(int mode) __asm__("FUN_082a6654");
int isPrecalculated() __asm__("FUN_082cbf18");
void announceCalculation(int mode) __asm__("FUN_082a67ec");
int initDatabase() __asm__("FUN_08ec0e4c");
void resetNames() __asm__("FUN_0829b754");
int resetLanguage() __asm__("FUN_0829b6e0");
int openDatabase() __asm__("FUN_08ec0e3c");
int selectNames(int kind) __asm__("FUN_0829b77c");
int traceLevel() __asm__("FUN_082acc14");
int resetElements() __asm__("FUN_0829c5c8");
int resetWayState(int mode) __asm__("FUN_0829ce54");
void resetArrival() __asm__("FUN_082ad0dc");
void resetStatus() __asm__("FUN_082b6ba4");
int mainloop_init(void *unused, int isAnnounced) __asm__("FUN_082b827c");

int mainloop_init(void *unused, int isAnnounced)
{
    int phase;
    SGuidanceData data;
    CDestinationLock kindLock;
    char name[4];
    CDestinationLock twidLock;
    SRouteTarget start;
    SStartStamp stamp;
    CDestinationLock traceLock;
    logEvent(eventLog, s_begin);
    setPriority((signed char)taskPriority(2));
    initTimer(&routeTimer);
    resetGuidance(guidanceList());
    resetTraffic();
    resetWay();
    memset(&basket, 0, sizeof(basket));
    currentProfile()->release();
    memset(&target, 0, sizeof(target));
    isRepeated = 0;
    isCalculated = 0;
    isAnnouncementOpen = 0;
    isJamReady = 0;
    isJam = 0;
    isRepeatPending = 0;
    repeatTime = 0;
    status = *defaultStatus();
    setTaskState(2);
    startSpeech();
    isStatusSent = 0;
    isStatusNew = 0;
    rgTrace(&traceInfo, s_startTime, timeText());
    resetScout();
    resetPhase();
    clearTarget(currentTarget());
    resetArrow();
    if (systemSettings[4] != 1)
        resetScreen();
    if (!initSpeech(0)) {
        rgTrace(&traceSpeech, s_noSpeech);
        return -1;
    }
    widgetScreen()->requestUpdate();
    if (readBasket(&basket) < 0) {
        rgTrace(&traceSpeech, s_noBasket);
        return -1;
    }
    basketState = 1;
    selectBasket(0);
    int journey = journeyId();
    targetJourney = journey;
    basketJourney = journey;
    rgTrace(&traceInfo, s_journey, journey);
    currentProfile()->store(-2);
    if (kdvVersion() > 64 && kdvVersion() <= 114) {
        memset(&target, 0, sizeof(target));
        readWaypoints();
        target.m_kind = 14;
    } else if (readTarget(-2, &target) < 0) {
        rgTrace(&traceError, s_noTarget);
        memset(&target, 0, sizeof(target));
    }
    kindLock.open(&destination);
    kindLock.setKind(target.m_kind);
    kindLock.close();
    if (target.m_count < 0)
        rgTrace(&traceProblem, s_badCount);
    if (!hasNoPoint(&target.m_point) && !target.m_point.m_scale) {
        rgTrace(&traceSpeech, s_badScale, target.m_point.m_scale);
        initScale(&target.m_point);
        rgTrace(&traceDebug, s_newScale, target.m_point.m_scale);
    }
    accessGuidanceData(&data, 0);
    initDynaps(data.m_12);
    twidLock.open(&destination);
    twidLock.setTwids(target.m_twids, target.m_count);
    twidLock.close();
    phase = zftools_get_old_zf_phase();
    if (phase == 3 && hasNoPoint(&target.m_point)) {
        rgTrace(&traceInfo, s_oldPhase);
        phase = 0;
    }
    setNewPhase(phase);
    rgTrace(&traceInfo, s_kind, kindName(maneuverNames(), destination.m_kind));
    rgTrace(&traceInfo, s_twids, target.m_count);
    rgTrace(&traceInfo, s_point, target.m_point.m_x, target.m_point.m_y, target.m_point.m_z,
            target.m_point.m_scale);
    currentProfile()->trace(s_profile);
    rgTrace(&traceInfo, s_newTarget, targetJourney, destination.m_phase);
    if (routeOptions()->m_hasStart) {
        waitForStart(60);
        if (readTarget(-3, &start) < 0) {
            rgTrace(&traceProblem, s_noStart);
            return -1;
        }
        if (start.m_count <= 0) {
            rgTrace(&traceProblem, s_emptyStart);
            return -1;
        }
        if (target.m_kind != 14)
            routeOptions()->setStart(*start.m_twids);
    } else {
        routeOptions()->setStart(0);
    }
    if (!isRestarted || destination.m_phase == 0 || destination.m_phase == 6) {
        switch (destination.m_kind) {
        case 15:
            rgTrace(&traceInfo, s_areaOrder, target.m_area);
            break;
        case 16:
            rgTrace(&traceInfo, s_areaRadius, target.m_area);
            break;
        }
        switch (destination.m_kind) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 15:
        case 16:
            if (!target.m_count) {
                rgTrace(&traceProblem, s_normalWithoutTwid);
                return -1;
            }
            rgTrace(&traceInfo, s_normal);
            setNewPhase(1);
            break;
        case 13:
            if (hasNoPoint(&target.m_point)) {
                rgTrace(&traceProblem, s_vectorWithoutPoint);
                return -1;
            }
            if (!target.m_count) {
                rgTrace(&traceProblem, s_vectorWithoutTwid);
                return -1;
            }
            rgTrace(&traceInfo, s_vector);
            setNewPhase(2);
            break;
        case 6:
            if (hasNoPoint(&target.m_point)) {
                rgTrace(&traceProblem, s_offroadWithoutPoint);
                return -1;
            }
            if (target.m_count > 0) {
                rgTrace(&traceInfo, s_offroadWithTwids);
                setNewPhase(2);
            } else {
                rgTrace(&traceInfo, s_offroad);
                setNewPhase(3);
                setTaskState(1);
            }
            break;
        case 5:
            if (hasNoPoint(&target.m_point)) {
                rgTrace(&traceProblem, s_streetWithoutPoint);
                return -1;
            }
            if (!target.m_count) {
                rgTrace(&traceProblem, s_streetWithoutTwid);
                return -1;
            }
            rgTrace(&traceInfo, s_street);
            setNewPhase(1);
            break;
        case 14:
            rgTrace(&traceInfo, s_waypoint);
            setNewPhase(4);
            setTaskState(1);
            break;
        default:
            rgTrace(&traceProblem, s_unknownKind);
            return -1;
        }
    }
    isArrowShown = 0;
    if (!isRestarted) {
        readTime(&stamp.m_time);
        rgTrace(&traceInfo, s_stamp);
        stamp.m_count = startCount();
        if (storeStamp(0, &stamp) < 0)
            rgTrace(&traceError, s_stampFailed);
        clearCounter(0);
        setDistance(0, 0);
        clearCounter(1);
        if (isAnnounced) {
            if (destination.m_phase == 3 || destination.m_phase == 4) {
                rgTrace(&traceInfo, s_arrows);
                showArrows();
                isArrowRequested = 1;
                if (guidanceState != 3) {
                    sayArrow(1);
                    isArrowShown = 1;
                }
            } else if (isPrecalculated()) {
                rgTrace(&traceInfo, s_precalculated);
            } else {
                announceCalculation(0);
            }
        }
    } else {
        setDistance(0, data.m_8);
    }
    if (!isArrowShown)
        isCalculated = 1;
    traceLock.open(&destination);
    traceLock.trace();
    traceLock.close();
    lastDistance = -1;
    bestDistance = -1;
    startDistance = -1;
    switch (destination.m_phase) {
    case 1:
        if (!target.m_count) {
            rgTrace(&traceProblem, s_phaseNormal);
            return -1;
        }
        break;
    case 2:
        if (!target.m_count) {
            rgTrace(&traceProblem, s_phaseTwid);
            return -1;
        }
        break;
    case 3:
        if (hasNoPoint(&target.m_point)) {
            rgTrace(&traceProblem, s_phasePoint);
            return -1;
        }
        break;
    case 4:
        break;
    case 5:
        rgTrace(&traceWarning, s_phaseReached);
        break;
    case 6:
        rgTrace(&traceWarning, s_phaseAnnounced);
        break;
    default:
        rgTrace(&traceSpeech, s_phaseUnknown, destination.m_phase);
        return -1;
    }
    initDatabase();
    resetNames();
    resetLanguage();
    if (openDatabase()) {
        rgTrace(&traceProblem, s_noDatabase);
        return -1;
    }
    selectNames(2);
    if (traceLevel() > 0) {
        rgTrace(&traceDebug, s_twidList, target.m_count, target.m_twids);
        const int *twid = target.m_twids;
        for (short i = 0; i < target.m_count; i++) {
            int value = *twid++;
            rgTrace(&traceDebug, s_twid, i, value & 0xffff7ffe, value & 1);
        }
        rgTrace(&traceDebug, s_targetPoint, target.m_point.m_x, target.m_point.m_y, target.m_point.m_z,
            target.m_point.m_scale);
        rgTrace(&traceDebug, s_side, target.m_side[0], target.m_side[1]);
    }
    resetElements();
    resetWayState(1);
    resetArrival();
    resetStatus();
    rgTrace(&traceDebug, s_reset);
    logEvent(eventLog, s_end);
    return 0;
}
