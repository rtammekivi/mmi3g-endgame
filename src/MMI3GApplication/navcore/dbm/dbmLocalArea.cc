/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmDatabase.h"
#include "dbmTrace.h"

struct SNavState {
    char m_unknown0[224];
    int m_jobStatus;
    char m_unknown228[16];
    short m_startFe;
};

enum { JOB_WAITING = 1, JOB_RUNNING = 2, START_FE_MISSING = 32 };

enum EAreaMode { AREA_FROM_DISC = 1, AREA_IF_INSERTED = 2, AREA_FROM_MEMORY = 3 };

enum {
    PART_NAMES = 0x1000000,
    PART_POIS = 0x2000000,
    PART_POSTCODES = 0x4000000,
    GROUP_PARTS = PART_NAMES | PART_POIS | PART_POSTCODES,
    GLOBAL_PART = 0x800000,
    FE_PARTS = 0x13fe,
    REQUIRED_PARTS = 0x13d2
};

extern SNavState s_navState __asm__("d_09d22aa4");
extern short s_startFe __asm__("d_09d22b98");
extern int s_startFlags __asm__("d_09d11b3c");
extern const char s_prepareStart[] __asm__("s_09896988");
extern const char s_prepareStartError[] __asm__("s_098969bc");
extern const char s_loadAborted[] __asm__("s_09896d6c");
extern const char s_prepareTargets[] __asm__("s_09896e34");
extern const char s_noTargets[] __asm__("s_09896e50");
extern const char s_targetFailed[] __asm__("s_09896e70");
extern const char s_waitFailed[] __asm__("s_09896fa0");
extern const char s_loadXac[] __asm__("s_09896fc8");
extern const char s_blockNotFree[] __asm__("s_09896fd8");
extern const char s_temporary[] __asm__("s_09897048");
extern const char s_noFileName[] __asm__("s_09897054");
extern const char s_xacCancelled[] __asm__("s_098970c4");
extern const char s_xacFailed[] __asm__("s_098970e4");
extern const char s_distributeFailed[] __asm__("s_09897160");
extern const char s_loadArea[] __asm__("s_098973f4");
extern const char s_localArea[] __asm__("s_09897410");
extern const char s_illegalMode[] __asm__("s_09897420");
extern const char s_scoutFlag[] __asm__("s_09897498");
extern const char s_skipArea[] __asm__("s_098974d4");
extern const char s_noGroup[] __asm__("s_098974f4");
extern const char s_areaLoaded[] __asm__("s_09897568");
extern const char s_areaCancelled[] __asm__("s_09897590");

int testFlag(int *flags, int value) __asm__("FUN_0804b36c");
int waitTicks(int ticks) __asm__("FUN_08e880d8");
int loadStartFe() __asm__("FUN_08eac30c");
const char *printAreas(const SAreaList *areas, char *to, int size) __asm__("FUN_08ea9380");
int isListEmpty(const SAreaList *areas) __asm__("FUN_08ea91d0");
int loadFe(int fe, int layer, int parts, int optionalParts) __asm__("FUN_08eb6678");
int distributeXacFile(int parts, SMemoryBlock *block, int mode, int group, int fe, int layer) __asm__("FUN_08eb9ec0");
void traceStartArea() __asm__("FUN_08eac3a8");
int isScoutFe(int fe) __asm__("FUN_08eb4c78");
int loadScoutView() __asm__("FUN_08eb5868");
int xacGetAreaGroupOf(int fe) __asm__("FUN_0827dc60");
int loadNeighbours(int mode) __asm__("FUN_08ec8c24");

int prepareStartFe(int error) __asm__("FUN_08ec09a0");
int areaError(int error, int mode) __asm__("FUN_08ec1330");
int prepareTargetFes() __asm__("FUN_08ec1388");
void finishStartJob() __asm__("FUN_08ec14d0");
int loadXacFile(int parts, const char *file, int group, int fe, short layer) __asm__("FUN_08ec15e0");
int loadXacParts(int group, int fe, int layer, int parts, int optionalParts) __asm__("FUN_08ec1724");
int loadLocalArea(int mode) __asm__("FUN_08ec1988");

struct SLayerHeader {
    char m_unknown0[26];
    signed char m_high;
    unsigned char m_low;
};

int firstLayerHeader(SLayerHeader **header) __asm__("FUN_08ea3f00");
int groupCount() __asm__("FUN_08ec1b6c");

static inline short isSet(int flags)
{
    return flags != 0;
}

int prepareStartFe(int error)
{
    while (error && !jobError(0) && isSet(testFlag(&s_startFlags, 0) & START_FE_MISSING)) {
        if (s_navState.m_startFe < 0)
            dbmTrace(&traceDbm, s_prepareStart);
        else
            dbmTrace(&traceNavError, s_prepareStartError, error, 1060);
        waitTicks(100);
        error = loadStartFe();
    }
    return error;
}

int areaError(int error, int mode)
{
    if (error)
        return error;
    error = jobError(0);
    if (error)
        return error;
    if (mode == AREA_IF_INSERTED && s_navState.m_jobStatus == JOB_WAITING) {
        dbmTrace(&traceDbm, s_loadAborted);
        return -1;
    }
    return 0;
}

int prepareTargetFes()
{
    char text[40];
    dbmTrace(&traceDbm, s_prepareTargets, printAreas(&s_dbmData->m_targetFes, text, 40));
    if (isListEmpty(&s_dbmData->m_targetFes)) {
        dbmTrace(&traceDbm, s_noTargets);
        return -1;
    }
    SAreaIterator iterator;
    for (iterator.m_index = 0; iterator.m_index < s_dbmData->m_targetFes.m_count; iterator.m_index++) {
        int fe = s_dbmData->m_targetFes.m_areas[iterator.m_index];
        int error = loadFe(fe, 1, 0x58, 0x13d8);
        if (error) {
            dbmTrace(&traceDbm, s_targetFailed, fe);
            return error;
        }
    }
    return 0;
}

int beginLoading(const char *reason)
{
    if (s_navState.m_jobStatus == JOB_RUNNING)
        return 0;
    int error = waitForNavDisc(reason);
    if (error) {
        dbmTrace(&traceDbm, s_waitFailed, error);
        return error;
    }
    finishStartJob();
    return jobError(0);
}

int loadXacFile(int parts, const char *file, int group, int fe, short layer)
{
    int error = beginLoading(s_loadXac);
    if (error)
        return error;
    SMemoryBlock *block = &s_dbmData->m_temporaryBlock;
    if (block->m_address) {
        dbmTrace(&traceNavError, s_blockNotFree, -1, 1651);
        traceBlock(s_temporary, block);
        freeBlock(block);
    }
    if (!file) {
        dbmTrace(&traceNavError, s_noFileName, -1, 1658);
        return -1;
    }
    if (!loadFile(block, file)) {
        if (jobError(0) || s_dbmData->m_state != INSTALLED) {
            dbmTrace(&traceDbm, s_xacCancelled, file);
            return DBM_LOAD_FAILED;
        }
        dbmTrace(&traceNavError, s_xacFailed, DBM_LOAD_FAILED, 1672, file);
        return DBM_LOAD_FAILED;
    }
    error = distributeXacFile(parts, block, 0, group, fe, layer);
    if (error) {
        dbmTrace(&traceNavError, s_distributeFailed, error, 1680, parts, group, fe, layer);
        return -1;
    }
    return 0;
}

int loadLocalArea(int mode)
{
    int error;
    dbmTrace(0, s_loadArea, mode);
    switch (mode) {
    case AREA_FROM_DISC:
        error = waitForNavDisc(s_localArea);
        if (error || jobError(0))
            goto cancelled;
        traceStartArea();
        clearDbmStatus(1);
        break;
    case AREA_IF_INSERTED:
        if (!isExternalDiscInserted())
            return -1;
        traceStartArea();
        clearDbmStatus(1);
        break;
    case AREA_FROM_MEMORY:
        break;
    default:
        dbmTrace(&traceNavError, s_illegalMode, -1, 2408, mode);
        error = -1;
        goto cancelled;
    }
    error = isScoutFe(s_startFe);
    dbmTrace(&traceDbm, s_scoutFlag, s_startFe, error);
    if (error > 0) {
        dbmTrace(&traceDbm, s_skipArea);
        return 0;
    }
    error = areaError(loadScoutView(), mode);
    if (error)
        goto cancelled;
    error = areaError(loadStartFe(), mode);
    if (error)
        goto cancelled;
    error = areaError(prepareTargetFes(), mode);
    if (error)
        goto cancelled;
    if (mode != AREA_FROM_MEMORY) {
        int group = xacGetAreaGroupOf(s_startFe);
        if (group == -1) {
            dbmTrace(&traceNavError, s_noGroup, -1, 2452);
        } else {
            error = areaError(loadXacParts(group, -1, -1, GROUP_PARTS, error), mode);
            if (error)
                goto cancelled;
        }
    }
    error = areaError(loadNeighbours(4), mode);
    if (error)
        goto cancelled;
    dbmTrace(0, s_areaLoaded, mode);
    return 0;
cancelled:
    error = jobError(error);
    dbmTrace(0, s_areaCancelled, mode, error);
    return error;
}

int groupCount()
{
    SLayerHeader *header;
    if (!s_isDbmValid)
        return 0;
    if (firstLayerHeader(&header) || !header)
        return 0;
    return (short)(header->m_high << 8 | header->m_low);
}
