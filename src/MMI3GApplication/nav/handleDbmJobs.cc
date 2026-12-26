/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc _ZN15CScoutModeNamesC1EPK10SValueNamei=0x082b654c */
#include "rgTrace.h"
#include "segmentPosition.h"

struct CWayElement;
struct SManeuver;
struct SScout;
struct SValueName;

typedef void (*DatabaseHandler)();

enum {
    JOB_NONE = 0,
    JOB_OPTIMIZED = 0x11,
    JOB_START_CHUNK = 0x33,
    JOB_FULL_SCOUT = 0x34,
    JOB_CORRIDOR = 0x35
};

enum {
    JOB_STATE_IDLE,
    JOB_STATE_STARTED,
    JOB_STATE_WORKING,
    JOB_STATE_WAITING,
    JOB_STATE_OK,
    JOB_STATE_ERROR
};

enum {
    REJECT_NONE,
    REJECT_REQUESTED,
    REJECT_CANCELED,
    REJECT_CANCELED_PREVIOUS
};

struct SDbmStatus {
    int isJob(int job) const { return m_job == job; }

    int m_job;
    int m_4[55];
    int m_jobState;
    int m_228[2];
    short m_navCd;
    short m_238;
    int m_240[31];
    short m_state;
    short m_366;
    int m_368;
    int m_part;
};

struct SRouteOptions {
    int m_0[2];
    int m_isActive;
};

struct SDestination {
    int m_phase;
    int m_kind;
};

struct SRouteTarget {
    int m_0[4];
    int m_twidCount;
    int m_20;
    const unsigned int *m_twids;
};

struct SLongJourney {
    int m_isActive;
    int m_isNew;
    int m_isMeasured;
    int m_12;
    int m_distance;
    int m_limit;
    int m_twid;
};

struct SWayInfo {
    char m_0[128];
    unsigned short m_twidCount;
    char m_130[78];
};

struct SGuidanceData {
    SManeuver *m_last;
    SManeuver *m_maneuver;
};

class CScoutModeNames {
public:
    CScoutModeNames(const SValueName *names, int count);

    const char *name(int mode) const __asm__("FUN_082b6560");

    const SValueName *m_names;
    int m_count;
};

extern SDbmStatus dbmStatus __asm__("d_09cb852c");
extern SDbmStatus acceptedStatus __asm__("d_09cb8704");
extern SDestination destination __asm__("d_09cb8888");
extern SRouteTarget target __asm__("d_09cb88c0");
extern SLongJourney longJourney __asm__("d_09cb86b0");
extern SGuidanceData guidanceData __asm__("d_09cc74e0");
extern SNavPoint currentPoint __asm__("d_09cafd28");
extern int positionState __asm__("d_09cafd38");
extern int positionMode __asm__("d_09cafd3c");
extern int currentElement __asm__("d_09cafe60");
extern int targetVersion __asm__("d_09cb86a8");
extern int wayVersion __asm__("d_09cb86ac");
extern char isCorridorOptimized __asm__("d_09cb86cc");
extern int isOptimizeForced __asm__("d_09cb86d0");
extern int rejectState __asm__("d_09cb86f4");
extern int lastJam __asm__("d_09cb86f8");
extern int routeValid __asm__("d_09cb86fc");
extern char isStatusSent __asm__("d_09cb8701");
extern char isRouteLost __asm__("d_09cb8702");
extern char isWayChanged __asm__("d_09cb8703");
extern int scoutState __asm__("d_09cb88a4");
extern signed char newestPart __asm__("d_09cb88b5");
extern char isResetFailed __asm__("d_09a32e98");
extern int requestDelay __asm__("d_09a32ea0");
extern int lastJob __asm__("d_09a32ea8");
extern int startChunkMode __asm__("d_09a32eac");
extern int measureDelay __asm__("d_09a32eb4");
extern const SValueName scoutModeNames[] __asm__("d_094655f8");

extern const char s_jobs1[] __asm__("s_09464d40");
extern const char s_unsure[] __asm__("s_09464d54");
extern const char s_checkTarget[] __asm__("s_09464d74");
extern const char s_longRoute[] __asm__("s_09464d88");
extern const char s_longJourney[] __asm__("s_09464db4");
extern const char s_twidError[] __asm__("s_09464df4");
extern const char s_fullNeeded[] __asm__("s_09464e34");
extern const char s_noFullScout[] __asm__("s_09464e70");
extern const char s_endOnxy[] __asm__("s_09464e9c");
extern const char s_leaveOnxy[] __asm__("s_09464ec8");
extern const char s_state[] __asm__("s_09464f24");
extern const char s_newWay[] __asm__("s_09464f7c");
extern const char s_otherJob[] __asm__("s_09464fa8");
extern const char s_suppressed[] __asm__("s_09464fe8");
extern const char s_ok[] __asm__("s_09465020");
extern const char s_fullDone[] __asm__("s_09465038");
extern const char s_badRest[] __asm__("s_09465074");
extern const char s_fullScoutDone[] __asm__("s_094650b8");
extern const char s_scoutActive[] __asm__("s_094650d0");
extern const char s_optimizedDone[] __asm__("s_094650f4");
extern const char s_optimizedPart[] __asm__("s_0946512c");
extern const char s_optimizedFull[] __asm__("s_09465160");
extern const char s_oldWay[] __asm__("s_09465190");
extern const char s_corridor[] __asm__("s_094651c0");
extern const char s_corridorDone[] __asm__("s_094651cc");
extern const char s_fullZfDone[] __asm__("s_09465204");
extern const char s_partCorridor[] __asm__("s_0946521c");
extern const char s_fullZfBreak[] __asm__("s_0946522c");
extern const char s_jamNeeded[] __asm__("s_09465244");
extern const char s_startDone[] __asm__("s_09465274");
extern const char s_wrongWork[] __asm__("s_09465298");
extern const char s_loading[] __asm__("s_094652b8");
extern const char s_notFull[] __asm__("s_094652e0");
extern const char s_needCd[] __asm__("s_094652f8");
extern const char s_delayed[] __asm__("s_09465308");
extern const char s_jobs2[] __asm__("s_09465338");
extern const char s_rejected[] __asm__("s_0946534c");
extern const char s_jobs3[] __asm__("s_09465390");
extern const char s_needFull[] __asm__("s_094653a4");
extern const char s_forced[] __asm__("s_094653b4");
extern const char s_optimize[] __asm__("s_09464ccc");
extern const char s_jobs4[] __asm__("s_094653d4");
extern const char s_corridorError[] __asm__("s_094653e8");
extern const char s_lastJob[] __asm__("s_09465430");
extern const char s_jobs5[] __asm__("s_0946544c");
extern const char s_canceledPrevious[] __asm__("s_09465460");
extern const char s_jobs6[] __asm__("s_09465488");
extern const char s_resetFailed[] __asm__("s_0946549c");
extern const char s_cancelJob[] __asm__("s_094654c0");
extern const char s_reject[] __asm__("s_094654f0");
extern const char s_corridorCleared[] __asm__("s_09465504");
extern const char s_wish[] __asm__("s_09465520");
extern const char s_noJob[] __asm__("s_09465554");

extern "C" void *memcpy(void *to, const void *from, unsigned int size) __asm__("FUN_08049910");
void get_dbm_status(const char *caller) __asm__("FUN_082b6768");
SRouteOptions *updateOptions() __asm__("FUN_0829a3ec");
int isGuidanceActive() __asm__("FUN_0829b7e0");
int requestChunksOfIds(short count, const unsigned int *ids) __asm__("FUN_08ebd820");
int optimizerState() __asm__("FUN_0829d5f4");
int isPrecalculated() __asm__("FUN_082cbf18");
int isDatabaseReady() __asm__("FUN_082b6670");
CWayElement *routeWay(int kind) __asm__("FUN_08ecfe04");
int readWayInfo(const CWayElement *way, SWayInfo *info) __asm__("FUN_08ecd8e0");
int getBlockedLength(const CWayElement *way, int first, int count) __asm__("FUN_08ecc444");
int twidAt(const CWayElement *way, int index) __asm__("FUN_08ecc568");
int readVector(int twid, SSegmentPosition *position) __asm__("FUN_0829bdb0");
void measure(const SNavPoint *target, const SNavPoint *point, int *distance, short *heading) __asm__("FUN_082c31c8");
int isDatabaseBusy() __asm__("FUN_082b6658");
void requestFullGuidance(int full) __asm__("FUN_082b661c");
void setScoutMode(int mode) __asm__("FUN_082b6594");
void stopDatabase() __asm__("FUN_082b6ce0");
int databaseState() __asm__("FUN_082b6604");
int traceLevel() __asm__("FUN_082acc14");
int timeNow() __asm__("FUN_082ad058");
int announceNavCd(unsigned int flags, int cd) __asm__("FUN_082a65b0");
int copyManeuver(SManeuver *to, const SManeuver *from) __asm__("FUN_0829dbb0");
void clearManeuver(SManeuver *maneuver) __asm__("FUN_0828c14c");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");
int copyWayInfo(int from, int to) __asm__("FUN_082cc320");
int layerFlags(const CWayElement *way) __asm__("FUN_08ecd79c");
int isTwidLoaded(const int *twid) __asm__("FUN_08ea78a0");
void setWorkState(int state) __asm__("FUN_082b93d4");
int wayState(const CWayElement *way) __asm__("FUN_08ecc760");
void setTaskState(int state) __asm__("FUN_08ea9ba8");
void breakCorridor(const char *cause, int level) __asm__("FUN_082b6dfc");
int isScoutIdle() __asm__("FUN_082a39c8");
int readNavCdState() __asm__("FUN_082ad094");
void stopScout(int mode) __asm__("FUN_082a2c7c");
void resetScout(const char *caller) __asm__("FUN_082a2c64");
SScout *activeScout() __asm__("FUN_082a1ea0");
int isMultipleScout(SScout *scout) __asm__("FUN_082a3938");
void wakeDatabaseTask() __asm__("FUN_08e85b10");
int prepareStartChunkJob(DatabaseHandler handler, int *state) __asm__("FUN_08ebd208");
int prepareFullScoutJob(DatabaseHandler handler, int *state) __asm__("FUN_08ebd03c");
void copyWay(CWayElement *to, CWayElement *from) __asm__("FUN_08ecc65c");
void prepare_full_zf(const char *cause, int count, int isPartial) __asm__("FUN_082b6d1c");
int isPriorityRaised() __asm__("FUN_082ace98");
int changedCategory() __asm__("FUN_082b7ff0");
void setCategoryStart(int element) __asm__("FUN_082b8014");
void startSpeech() __asm__("FUN_082a4740");
int breakDatabaseJob() __asm__("FUN_08ebca54");
int cancelDatabaseJob(int level) __asm__("FUN_08ebc958");
void setFullScout(int isAllowed) __asm__("FUN_0829d624");
void handleDbmJobs() __asm__("FUN_082b6f94");

static inline int isTargetLoading()
{
    if (dbmStatus.m_jobState != JOB_STATE_IDLE || !isGuidanceActive() || destination.m_kind == 14
        || target.m_twidCount <= 0 || targetVersion == dataVersion())
        return 0;
    if (requestChunksOfIds(target.m_twidCount, target.m_twids))
        return 1;
    get_dbm_status(s_checkTarget);
    if (dbmStatus.m_jobState)
        return 1;
    return 0;
}

static inline void setFlag(char &flag, int value)
{
    flag = value;
}

static inline int isComplete(int flags)
{
    return flags & 1;
}

static inline int isPartial(int flags)
{
    return flags & 2;
}

void handleDbmJobs()
{
    SDbmStatus accepted;
    int isReady;
    memcpy(&accepted, &dbmStatus, sizeof(accepted));
    get_dbm_status(s_jobs1);
    if (!updateOptions()->m_isActive && !positionMode) {
        rgTrace(&traceDebug, s_unsure);
        return;
    }
    if (isTargetLoading())
        isReady = 0;
    else if (optimizerState() > 5 || isPrecalculated())
        isReady = 2;
    else
        isReady = isDatabaseReady();
    if (longJourney.m_isActive) {
        if (longJourney.m_isNew) {
            rgTrace(&traceWarning, s_longRoute);
            longJourney.m_isNew = 0;
            longJourney.m_isMeasured = 0;
            longJourney.m_12 = 0;
            longJourney.m_limit = 50000;
        }
        if (!longJourney.m_isMeasured) {
            SWayInfo info;
            CWayElement *way = routeWay(3);
            readWayInfo(way, &info);
            int length = getBlockedLength(way, currentElement, 2);
            if (length < 0) {
                longJourney.m_isActive = 0;
                longJourney.m_limit = 0;
            }
            longJourney.m_distance = 0;
            rgTrace(&traceDebug, s_longJourney, length, currentElement, info.m_twidCount);
            longJourney.m_twid = 0;
            if (length > 0)
                longJourney.m_twid = twidAt(way, length - 1);
            longJourney.m_isMeasured = 1;
            measureDelay = 0;
        }
        if (measureDelay-- <= 0) {
            measureDelay = 16;
            if (longJourney.m_twid) {
                SSegmentPosition position;
                if (readVector(longJourney.m_twid, &position)) {
                    rgTrace(&traceSpeech, s_twidError);
                    return;
                }
                CNavPoint point(position.m_part.m_end);
                short heading;
                int distance;
                measure(&point, &currentPoint, &distance, &heading);
                if (distance > 0)
                    longJourney.m_distance = distance;
            }
        }
        if (longJourney.m_distance < longJourney.m_limit && !isDatabaseBusy()) {
            requestFullGuidance(1);
            rgTrace(&traceDebug, s_fullNeeded, longJourney.m_distance, longJourney.m_limit);
            longJourney.m_limit /= 5;
            if (longJourney.m_limit < 1000)
                longJourney.m_limit = 0;
        }
    }
    if (destination.m_phase != 1 && destination.m_phase != 2) {
        rgTrace(&traceDebug, s_noFullScout);
        setScoutMode(0);
    }
    if (positionMode == 4 && positionState == 3) {
        if (destination.m_phase != 3 && optimizerState() == 7) {
            rgTrace(&traceInfo, s_endOnxy, isDatabaseBusy());
            requestFullGuidance(0);
        } else if (!optimizerState() && dbmStatus.m_navCd && dbmStatus.m_job == JOB_FULL_SCOUT) {
            rgTrace(&traceInfo, s_leaveOnxy);
            stopDatabase();
        }
    }
    int isBusy = 0;
    if (isDatabaseBusy() && optimizerState() > 6)
        isBusy = isDatabaseBusy();
    int wrongJob = 0;
    if (!isReady) {
        if (((dbmStatus.m_job != JOB_FULL_SCOUT) & (dbmStatus.m_job != JOB_OPTIMIZED)) != 0)
            wrongJob = 2;
    } else if (positionMode == 3) {
        if (dbmStatus.m_job != JOB_START_CHUNK && dbmStatus.m_job != JOB_FULL_SCOUT && optimizerState() != 7)
            wrongJob = 3;
    } else if (databaseState() > 1) {
        if (((dbmStatus.m_job != JOB_FULL_SCOUT) & (dbmStatus.m_job != JOB_OPTIMIZED)) != 0)
            wrongJob = 4;
    } else if (isBusy) {
        if (dbmStatus.m_job != JOB_CORRIDOR)
            wrongJob = 5;
    } else if (isCorridorOptimized) {
        if (dbmStatus.m_job != JOB_CORRIDOR)
            wrongJob = 6;
    } else {
        if (dbmStatus.m_job != JOB_OPTIMIZED)
            wrongJob = 1;
    }
    if (traceLevel() > 0
        && (((positionMode == 3) | (isBusy != 0)) != 0 || (wrongJob > 1 || databaseState() > 0 || startChunkMode > 0
            || dbmStatus.m_jobState))) {
        volatile CScoutModeNames names(scoutModeNames, 5);
        rgTrace(&traceDebug, s_state, positionMode == 3, ((CScoutModeNames &)names).name(databaseState()), isBusy, wrongJob, startChunkMode,
                isReady, destination.m_phase, dbmStatus.m_jobState, dbmStatus.m_state, acceptedStatus.m_jobState);
    }
    switch (dbmStatus.m_jobState) {
    case JOB_STATE_STARTED:
        if (wrongJob)
            goto reset;
        if (dbmStatus.m_job == JOB_CORRIDOR && isWayChanged) {
            rgTrace(&traceDebug, s_newWay);
            goto reset;
        }
        if (dbmStatus.m_navCd && (!acceptedStatus.m_navCd || dbmStatus.m_part != acceptedStatus.m_part)) {
            int job = dbmStatus.m_job;
            if (job != JOB_FULL_SCOUT || databaseState() > 1) {
                if (requestDelay && lastJob && lastJob != job) {
                    rgTrace(&traceInfo, s_otherJob, timeNow(), requestDelay);
                    requestDelay = 0;
                }
                if (!requestDelay)
                    announceNavCd(1, dbmStatus.m_part);
                else
                    rgTrace(&traceInfo, s_suppressed, timeNow(), requestDelay);
            }
            accepted.m_navCd = dbmStatus.m_navCd;
            accepted.m_part = dbmStatus.m_part;
        }
        break;
    case JOB_STATE_OK:
        rgTrace(&traceDebug, s_ok);
        if (dbmStatus.m_job == JOB_FULL_SCOUT) {
            rgTrace(&traceDebug, s_fullDone);
            if (databaseState() == 2) {
                copyManeuver(guidanceData.m_last, guidanceData.m_maneuver);
                clearManeuver(guidanceData.m_last);
                rgTrace(&traceDebug, s_badRest);
            }
            setScoutMode(0);
            lastJam = -1;
            routeValid = 1;
            if (optimizerState() != 1 && optimizerState() != 3)
                setOptimizerState(s_fullScoutDone, 0);
            else
                rgTrace(&traceInfo, s_scoutActive);
        }
        if (dbmStatus.m_job == JOB_CORRIDOR) {
            CWayElement *way = routeWay(2);
            copyWayInfo(1, 2);
            int flags = layerFlags(way);
            if (isCorridorOptimized) {
                copyManeuver(guidanceData.m_last, guidanceData.m_maneuver);
                clearManeuver(guidanceData.m_last);
                rgTrace(&traceDebug, s_optimizedDone);
                setFlag(isCorridorOptimized, 0);
                if (isComplete(flags)) {
                    if (!isTwidLoaded(&longJourney.m_twid)) {
                        setOptimizerState(s_optimizedPart, 4);
                        longJourney.m_isActive = 1;
                        setWorkState(4);
                    } else {
                        setOptimizerState(s_optimizedFull, 5);
                        longJourney.m_isActive = 0;
                        setWorkState(5);
                    }
                    if (longJourney.m_isActive)
                        longJourney.m_isNew = 1;
                }
                goto finish;
            }
            if (!isComplete(flags) || !wayState(way)) {
                rgTrace(&traceDebug, s_oldWay);
                requestFullGuidance(0);
                setTaskState(1);
                if (!isTwidLoaded(&longJourney.m_twid) && !longJourney.m_isActive) {
                    longJourney.m_isActive = 1;
                    longJourney.m_isNew = 1;
                }
                setWorkState(5);
            } else {
                if (!isPartial(flags)) {
                    rgTrace(&traceDebug, s_corridorDone, s_corridor);
                    copyManeuver(guidanceData.m_last, guidanceData.m_maneuver);
                    clearManeuver(guidanceData.m_last);
                    setOptimizerState(s_fullZfDone, 5);
                    requestFullGuidance(0);
                    setTaskState(1);
                    longJourney.m_isActive = 0;
                    setWorkState(5);
                } else if (newestPart >= 0) {
                    rgTrace(&traceDebug, s_corridorDone, s_partCorridor);
                    copyManeuver(guidanceData.m_last, guidanceData.m_maneuver);
                    clearManeuver(guidanceData.m_last);
                    setOptimizerState(s_fullZfBreak, 4);
                    requestFullGuidance(1);
                    if (!isTwidLoaded(&longJourney.m_twid))
                        longJourney.m_isActive = 1;
                    if (longJourney.m_isActive)
                        longJourney.m_isNew = 1;
                    setWorkState(3);
                } else {
                    rgTrace(&traceDebug, s_jamNeeded, s_partCorridor);
                }
            }
            isStatusSent = 0;
        }
        if (dbmStatus.m_job == JOB_START_CHUNK) {
            rgTrace(&traceDebug, s_startDone);
            if (wayVersion != dataVersion())
                setScoutMode(3);
        }
        if (dbmStatus.m_job == JOB_OPTIMIZED)
            targetVersion = dataVersion();
        goto finish;
    case JOB_STATE_WORKING:
        switch (dbmStatus.m_job) {
        case JOB_CORRIDOR:
            if (wrongJob)
                breakCorridor(s_wrongWork, 1);
            break;
        case JOB_FULL_SCOUT:
            if (!isScoutIdle() && readNavCdState()) {
                stopScout(0);
                resetScout(s_loading);
            }
            setOptimizerState(s_notFull, 0);
            break;
        }
        if (dbmStatus.m_navCd) {
            if (!acceptedStatus.m_navCd || dbmStatus.m_part != acceptedStatus.m_part) {
                if (!requestDelay)
                    announceNavCd(1, dbmStatus.m_part);
                accepted.m_navCd = dbmStatus.m_navCd;
                accepted.m_part = dbmStatus.m_part;
            }
            if (optimizerState() != 12 && optimizerState() != 11 && optimizerState() != 7)
                setOptimizerState(s_needCd, 0);
        }
        break;
    case JOB_STATE_WAITING:
        break;
    case JOB_STATE_IDLE:
        if (wrongJob && isMultipleScout(activeScout())) {
            rgTrace(&traceInfo, s_delayed);
            break;
        }
        if (isReady && positionMode == 3 && startChunkMode > 1) {
            if (rejectState != REJECT_CANCELED_PREVIOUS) {
                wayVersion = dataVersion();
                prepareStartChunkJob(wakeDatabaseTask, &scoutState);
                get_dbm_status(s_jobs2);
                isWayChanged = 1;
                startChunkMode = 0;
            } else {
                rgTrace(&traceInfo, s_rejected, startChunkMode);
            }
        } else if (!isReady || databaseState() > 1) {
            wayVersion = dataVersion();
            prepareFullScoutJob(wakeDatabaseTask, &scoutState);
            get_dbm_status(s_jobs3);
            isWayChanged = 1;
            startChunkMode = 0;
            setWorkState(2);
        } else if (isBusy) {
            int start = 0;
            int isPartial = 0;
            copyWay(routeWay(1), routeWay(3));
            setFlag(isCorridorOptimized, 0);
            if (longJourney.m_isActive && currentElement > 64) {
                start = currentElement - 16;
                isPartial = 1;
            }
            prepare_full_zf(s_needFull, start, isPartial);
        } else {
            int start;
            int prio = isPriorityRaised();
            int isNeeded = !prio && optimizerState() == 12 && (destination.m_phase == 1 || destination.m_phase == 2);
            if (isNeeded) {
                if (isOptimizeForced) {
                    isOptimizeForced = prio;
                    rgTrace(&traceInfo, s_forced);
                    start = 0;
                    goto do_opt;
                }
                start = changedCategory();
                isNeeded = start > 0 && readNavCdState();
            }
            if (isNeeded) {
            do_opt:
                copyWay(routeWay(1), routeWay(3));
                setCategoryStart(start);
                isRouteLost = 0;
                prepare_full_zf(s_optimize, start, 0);
                isCorridorOptimized = 1;
            } else if (isReady && positionMode == 3 && startChunkMode > 0) {
                wayVersion = dataVersion();
                prepareStartChunkJob(wakeDatabaseTask, &scoutState);
                get_dbm_status(s_jobs4);
                startChunkMode = isNeeded;
                isWayChanged = 1;
            } else {
                isWayChanged = 1;
                if ((optimizerState() == 12 || optimizerState() == 7) && !isRouteLost) {
                    isRouteLost = 1;
                    setTaskState(1);
                    startSpeech();
                }
            }
        }
        break;
    case JOB_STATE_ERROR:
        if (dbmStatus.m_job == JOB_CORRIDOR && rejectState != REJECT_CANCELED && !isResetFailed
            && wayVersion != dataVersion()) {
            rgTrace(&traceWarning, s_corridorError, wayVersion);
            setScoutMode(4);
        }
    finish:
        if (dbmStatus.m_job) {
            lastJob = dbmStatus.m_job;
            rgTrace(&traceInfo, s_lastJob, dbmStatus.m_job);
        }
        breakDatabaseJob();
        get_dbm_status(s_jobs5);
        isRouteLost = 0;
        if (rejectState == REJECT_CANCELED) {
            rgTrace(&traceInfo, s_canceledPrevious);
            rejectState = REJECT_CANCELED_PREVIOUS;
        }
        isWayChanged = 1;
        setFlag(isCorridorOptimized, 0);
        setFlag(isResetFailed, 0);
        break;
    default:
    reset:
        cancelDatabaseJob(1);
        get_dbm_status(s_jobs6);
        isWayChanged = 1;
        setFlag(isCorridorOptimized, 0);
        if (breakDatabaseJob()) {
            rgTrace(&traceWarning, s_resetFailed);
            isResetFailed = 1;
        } else {
            isResetFailed = 0;
        }
        isRouteLost = 0;
    }
    if (rejectState == REJECT_REQUESTED) {
        if (dbmStatus.m_jobState) {
            rgTrace(&traceDebug, s_cancelJob);
            rejectState = REJECT_CANCELED;
            if (dbmStatus.m_job == JOB_CORRIDOR) {
                breakCorridor(s_reject, 4);
                requestFullGuidance(0);
                rgTrace(&traceInfo, s_corridorCleared);
            } else {
                stopDatabase();
            }
            if (dbmStatus.m_job == JOB_FULL_SCOUT && databaseState() > 1) {
                setScoutMode(1);
                lastJam = -1;
                rgTrace(&traceInfo, s_wish);
                setFullScout(0);
            }
        } else {
            rgTrace(&traceDebug, s_noJob);
            rejectState = REJECT_NONE;
        }
    }
    memcpy(&acceptedStatus, &accepted, sizeof(accepted));
}
