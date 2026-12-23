/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN17CScoutRouteCursorD1Ev=0x08eccc4c */
#include "navDatabase.h"

class CScoutRouteCursor {
public:
    ~CScoutRouteCursor();
};

struct SNavWay;
struct SNavRoute;

enum {
    CORRIDOR_JOB = 53,
    STOP_LONG_CORRIDOR = 0x1000,
    MAX_DISTANCE = 0x7cff,
    UNREACHED_DISTANCE = 0x7d01,
    EXPAND_LIMIT = 0x7cfd,
    MAX_LEVEL = 4,
    ALL_PARTS = 0x13d8,
    MAX_ATTEMPTS = 4
};

void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
int findStreet(int chunk, int part) __asm__("FUN_08ea36f0");
int findStreetPart(int chunk, int part) __asm__("FUN_08ea3760");
int freeXacRecord(SXacRecord *record) __asm__("FUN_08eae890");
int getCorridorDistance(SNavRoute *route, int chunk) __asm__("FUN_08ebf4bc");
int reduceChunk(int chunk, int level) __asm__("FUN_08ea5abc");
int checkJobError() __asm__("FUN_08ec445c");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int getFreeMemory() __asm__("FUN_08ead8e4");
void endCorridorLoad() __asm__("FUN_08ead938");
void waitForMemory() __asm__("FUN_08eb4a34");
int fitsMemory(int chunk, int size) __asm__("FUN_08f4a8fc");
int loadLayers(int chunk, int part, int required, int optional) __asm__("FUN_08eb6678");
int reduceChunkToLayer(int chunk, int part) __asm__("FUN_08ea5f44");
void expandChunk(int chunk, int kind, int options) __asm__("FUN_08eb631c");
void clearCorridor(CScoutRouteCursor *cursor) __asm__("FUN_08ea9d38");
int getSegment(CScoutRouteCursor *cursor) __asm__("FUN_08eccd98");
void copyCorridor(CScoutRouteCursor *cursor, SNavWay *way) __asm__("FUN_08ea9e6c");
void clearWay(SNavWay *way, int kind) __asm__("FUN_08ecc294");
void setCorridorState(int state) __asm__("FUN_08ec1018");
void setDatabaseEvent(int event) __asm__("FUN_08ec0ad8");

int freeCorridorNames() __asm__("FUN_08ea557c");
int freeUnusedChunks(int isSingle) __asm__("FUN_08ea5658");
int getMinimumCorridorSize(int chunk, int layer) __asm__("FUN_08ea57c4");
int getNormalCorridorSize(int chunk, int layer) __asm__("FUN_08ea58c4");
int useFirstLayer(CScoutRouteCursor *cursor, SNavWay *way) __asm__("FUN_08ea59c4");
int isLayerInMemory(int chunk, int layer) __asm__("FUN_08235bd4");
int hasCenter(int chunk) __asm__("FUN_08235b8c");
int hasHouseNumbers(int chunk) __asm__("FUN_08235b44");
int hasCategories(int chunk) __asm__("FUN_08235afc");
int hasPoi(int chunk) __asm__("FUN_08235ab4");
int releaseChunkCorridor(int chunk) __asm__("FUN_08eb6550");
int getLoadedSize(int chunk, short layer, int parts) __asm__("FUN_08eb609c");
int unloadChunk(int chunk, int layer, int parts) __asm__("FUN_08ec4430");
int freeOffRoute(int level) __asm__("FUN_08ea6bf8");
int freeForCorridor(int level, int distance) __asm__("FUN_08ea5e64");
void stopLoadingCorridor(int level) __asm__("FUN_08ea628c");
int isCorridorStopped(int bit) __asm__("FUN_08ea63cc");
int isCorridorJobStopped() __asm__("FUN_08ea64d8");
int isCorridorNameStopped() __asm__("FUN_08ea6540");
int loadChunkAsCorridor(int chunk) __asm__("FUN_08ea658c");
int loadAdditionalChunk(int chunk) __asm__("FUN_08ea672c");
void expandCorridorChunk(SNavRoute *route, int chunk, int kind, int options) __asm__("FUN_08ea6824");

extern const char freeNamesLock[] __asm__("d_098831e8");
extern const char freeCenterLock[] __asm__("d_09883224");
extern const char freePoiLock[] __asm__("d_09883230");
extern const char offRouteLock[] __asm__("d_098832dc");
extern const short stopMasks[] __asm__("d_098832ac");
extern short isLongCorridor __asm__("d_09d22594");
extern int corridorLevel __asm__("d_09d22598");
extern short isLoadStopped __asm__("d_09d2259c");
extern volatile short stopMask __asm__("d_09d2259e");
extern SNavRoute *corridorRoute __asm__("d_09d225ac");

extern const char illegalFeNumText[] __asm__("s_09880f0c");
extern const char unexpectedLayerNumText[] __asm__("s_09880f80");
extern const char illegalLayerNumText[] __asm__("s_09880ff8");
extern const char feNumLayerMinkorrSizeText[] __asm__("s_0988106c");
extern const char feNumLayerNormkorrSizeText[] __asm__("s_09881094");
extern const char neuerKorridorWegKommtBereitsText[] __asm__("s_098810bc");
extern const char freeForCorridorFEsReducedText[] __asm__("s_09881510");
extern const char stopLoadingCorridorCalledText[] __asm__("s_09881558");
extern const char unexpectedJobStatusText[] __asm__("s_0988157c");
extern const char illegalLevelText[] __asm__("s_0988120c");
extern const char unexpectedDbmStopLoadingCorridorText[] __asm__("s_098815f8");
extern const char stopLoadingCorridorAlreadyActiveText[] __asm__("s_0988168c");
extern const char loadingOfVeryLongCorridorText[] __asm__("s_098816b8");
extern const char loadingKorridorStoppedBitInText[] __asm__("s_098816e0");
extern const char dbmLoadOneFeAsText[] __asm__("s_09881714");
extern const char loadKorridorCanceledErrText[] __asm__("s_09881760");
extern const char loadKorridorStoppedErrText[] __asm__("s_09881784");
extern const char loadLayerFailedErrInText[] __asm__("s_098817a4");
extern const char fatalCouldNotLoadKorridorText[] __asm__("s_098817d8");
extern const char loadingOfAdditionalFEsStoppedText[] __asm__("s_09881858");
extern const char removeL234OffRouteUnknownText[] __asm__("s_09881b68");
extern const char freeForCorridorLayer1234Text[] __asm__("s_09881b90");

int freeCorridorNames()
{
    int size = 0;
    for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        lockNdl(freeNamesLock);
        if (xacChunks[chunk].m_records[XAC_CITY_CENTER].m_memory) {
            size += xacChunks[chunk].m_records[XAC_CITY_CENTER].m_size;
            freeXacRecord(&xacChunks[chunk].m_records[XAC_CITY_CENTER]);
        }
        if (xacChunks[chunk].m_records[XAC_HOUSE_NUMBER].m_memory) {
            size += xacChunks[chunk].m_records[XAC_HOUSE_NUMBER].m_size;
            freeXacRecord(&xacChunks[chunk].m_records[XAC_HOUSE_NUMBER]);
        }
        if (xacChunks[chunk].m_records[XAC_POI_CATEGORY].m_memory) {
            size += xacChunks[chunk].m_records[XAC_POI_CATEGORY].m_size;
            freeXacRecord(&xacChunks[chunk].m_records[XAC_POI_CATEGORY]);
        }
        unlockNdl(freeNamesLock, 427);
    }
    return size;
}

int freeUnusedChunks(int isSingle)
{
    int size = 0;
    for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        if (navJob.m_chunk == chunk || isChunkListed(&navDatabase->m_kept, chunk)
            || isChunkListed(&navDatabase->m_visited, chunk) || isChunkListed(&navJob.m_chunks, chunk))
            continue;
        if (xacChunks[chunk].m_records[XAC_CENTER].m_memory) {
            size += xacChunks[chunk].m_records[XAC_CENTER].m_size;
            lockNdl(freeCenterLock);
            freeXacRecord(&xacChunks[chunk].m_records[XAC_CENTER]);
            unlockNdl(freeCenterLock, 481);
        }
        if (xacChunks[chunk].m_records[XAC_POI].m_memory) {
            size += xacChunks[chunk].m_records[XAC_POI].m_size;
            lockNdl(freePoiLock);
            freeXacRecord(&xacChunks[chunk].m_records[XAC_POI]);
            unlockNdl(freePoiLock, 499);
        }
        if (__builtin_expect(isSingle && size > 0, 0))
            break;
    }
    return size;
}

int getMinimumCorridorSize(int chunk, int layer)
{
    int size = -1;
    if (chunk < 0 || xacHeader->m_chunkCount <= chunk) {
        XAC_TRACE(illegalFeNumText, -1, 5377, chunk);
    } else {
        switch (layer) {
        case 1:
            XAC_TRACE(unexpectedLayerNumText, -1, 5384, layer);
            size = xacChunks[chunk].m_firstLayerSize;
            break;
        case 2:
            size = xacChunks[chunk].m_sizes[0].m_minimum;
            break;
        case 3:
            size = xacChunks[chunk].m_sizes[1].m_minimum;
            break;
        case 4:
            size = xacChunks[chunk].m_sizes[2].m_minimum;
            break;
        default:
            XAC_TRACE(illegalLayerNumText, -1, 5397, layer);
            break;
        }
    }
    navTrace(*(const CNavTraceChannel *)0, feNumLayerMinkorrSizeText, chunk, layer, size);
    return size;
}

int getNormalCorridorSize(int chunk, int layer)
{
    int size = -1;
    if (chunk < 0 || xacHeader->m_chunkCount <= chunk) {
        XAC_TRACE(illegalFeNumText, -1, 5429, chunk);
    } else {
        switch (layer) {
        case 1:
            XAC_TRACE(unexpectedLayerNumText, -1, 5436, layer);
            size = xacChunks[chunk].m_firstLayerSize;
            break;
        case 2:
            size = xacChunks[chunk].m_sizes[0].m_normal;
            break;
        case 3:
            size = xacChunks[chunk].m_sizes[1].m_normal;
            break;
        case 4:
            size = xacChunks[chunk].m_sizes[2].m_normal;
            break;
        default:
            XAC_TRACE(illegalLayerNumText, -1, 5449, layer);
            break;
        }
    }
    navTrace(*(const CNavTraceChannel *)0, feNumLayerNormkorrSizeText, chunk, layer, size);
    return size;
}

int useFirstLayer(CScoutRouteCursor *cursor, SNavWay *way)
{
    navTrace(navInfo, neuerKorridorWegKommtBereitsText);
    clearCorridor(cursor);
    if (getSegment(cursor) != -1)
        copyCorridor(cursor, way);
    else
        clearWay(way, 0);
    setCorridorState(2);
    setDatabaseEvent(256);
    cursor->~CScoutRouteCursor();
    return 0;
}

int freeForCorridor(int level, int distance)
{
    if (distance <= 1)
        distance = 2;
    if (!corridorRoute)
        return 0;
    int size = 0;
    for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        if (findStreet(chunk, 1)) {
            int current = getCorridorDistance(corridorRoute, chunk);
            if (__builtin_expect(current >= distance && current <= MAX_DISTANCE, 0))
                size += reduceChunk(chunk, level);
        }
    }
    if (size > 0)
        XAC_INFO(freeForCorridorFEsReducedText, distance, level, size);
    return size;
}

void stopLoadingCorridor(int level)
{
    navTrace(navInfo, stopLoadingCorridorCalledText, level);
    navCoreLock();
    if (isNavJobActive == 1 && navJob.m_kind == CORRIDOR_JOB) {
        switch (navJob.m_status) {
        case 0:
        case 4:
        case 5:
            XAC_TRACE(unexpectedJobStatusText, -1, 4159, navJob.m_status);
            break;
        }
        if (level < 0) {
            XAC_TRACE(illegalLevelText, -1, 4167, level);
            level = 0;
        }
        if (level > MAX_LEVEL) {
            XAC_TRACE(illegalLevelText, -1, 4172, level);
            level = MAX_LEVEL;
        }
        int active;
        switch (stopMask) {
        case 31:
            active = 4;
            break;
        case 27:
            active = 3;
            break;
        case 0x11f:
            active = 2;
            break;
        case 0x118:
            active = 1;
            break;
        case 0:
            active = 0;
            break;
        default:
            XAC_TRACE(unexpectedDbmStopLoadingCorridorText, -1, 4216, stopMask);
            active = 0;
            break;
        }
        if (active < level)
            stopMask = stopMasks[level];
        else
            navTrace(navInfo, stopLoadingCorridorAlreadyActiveText, active);
    }
    navCoreUnlock();
}

int isCorridorStopped(int bit)
{
    if (isNavJobActive != 1 || navJob.m_kind != CORRIDOR_JOB)
        return 0;
    if (checkJobError() >= 0)
        return 0;
    if (isLoadStopped)
        return 1;
    if (corridorLevel > 3)
        return 0;
    if (NAV_BIT(bit, 12) && isLongCorridor) {
        navTrace(navInfo, loadingOfVeryLongCorridorText);
        isLoadStopped = 1;
        return 1;
    }
    navCoreLock();
    int mask = stopMask;
    navCoreUnlock();
    if (!(mask & bit))
        return 0;
    if (corridorLevel > 0 && NAV_BIT(navDatabase->m_flags, 12))
        return 0;
    if (corridorLevel <= 2 && NAV_BIT(mask, 8))
        return 0;
    navTrace(navInfo, loadingKorridorStoppedBitInText, bit, mask);
    isLoadStopped = 1;
    return 1;
}

int isCorridorJobStopped()
{
    if (isNavJobActive == 1 && navJob.m_kind == CORRIDOR_JOB && xacHeader->m_corridorCount > 0) {
        if (corridorLevel <= 1)
            return isCorridorStopped(17);
        return isCorridorStopped(20);
    }
    return 0;
}

int isCorridorNameStopped()
{
    if (xacHeader->m_corridorCount > 0) {
        if (corridorLevel <= 1)
            return isCorridorStopped(1);
        return isCorridorStopped(4);
    }
    return 0;
}

int loadChunkAsCorridor(int chunk)
{
    int attempts = 0;
    int required = 0xd8;
    int optional = 0x13d8;
    for (;;) {
        if (NAV_BIT(navDatabase->m_flags, 3))
            optional = required;
        if (NAV_BIT(navDatabase->m_flags, 5)) {
            optional = (required & ~8) | 4;
            required = optional;
        }
        if (NAV_BIT(navDatabase->m_flags, 7)) {
            optional = (required & ~12) | 2;
            required = optional;
        }
        if (NAV_BIT(navDatabase->m_flags, 9)) {
            optional = required & ~16;
            optional &= ~128;
            required = optional;
        }
        navDatabase->m_flags |= 0x2000;
        if (fitsMemory(chunk, getFreeMemory()) > 0) {
            navTrace(navInfo, dbmLoadOneFeAsText);
            optional = (required & ~0x138c) | 2;
            required = optional;
        }
        int error = loadLayers(chunk, 1, required, optional);
        endCorridorLoad();
        navDatabase->m_flags &= ~0x2000;
        if (!error)
            return 0;
        if (getLoadError(0)) {
            error = getLoadError(-1);
            navTrace(navInfo, loadKorridorCanceledErrText, error);
            return error;
        }
        if (isCorridorStopped(STOP_LONG_CORRIDOR)) {
            navTrace(navInfo, loadKorridorStoppedErrText, error);
            return error;
        }
        navTrace(navInfo, loadLayerFailedErrInText, error);
        if (NAV_BIT(navDatabase->m_flags, 14))
            return error;
        if (++attempts > MAX_ATTEMPTS) {
            navTrace(xacTraceChannel, fatalCouldNotLoadKorridorText, -1, 3528);
            return -1;
        }
        waitForMemory();
    }
}

static inline short getChunkPart(int chunk)
{
    short part = -1;
    if (chunk >= 0 && xacHeader->m_chunkCount > chunk) {
        if (findStreet(chunk, 1))
            part = 1;
        else if (findStreetPart(chunk, 2))
            part = 2;
        else if (findStreetPart(chunk, 3))
            part = 3;
        else if (findStreetPart(chunk, 4))
            part = 4;
    }
    return part;
}

int loadAdditionalChunk(int chunk)
{
    int result = 0;
    if (getCorridorDistance(corridorRoute, chunk) == UNREACHED_DISTANCE) {
        int part = getChunkPart(chunk);
        if (part > 1) {
            result = loadChunkAsCorridor(chunk);
            if (!result) {
                if (NAV_BIT(navDatabase->m_flags, 6))
                    reduceChunkToLayer(chunk, part);
            } else {
                navTrace(navInfo, loadingOfAdditionalFEsStoppedText);
            }
        }
    }
    return result;
}

void expandCorridorChunk(SNavRoute *route, int chunk, int kind, int options)
{
    if (NAV_BIT(options, 5) == 0)
        return;
    int distance = getCorridorDistance(route, chunk);
    if ((unsigned short)(distance - 2) > EXPAND_LIMIT)
        expandChunk(chunk, kind, 32);
}

inline int isAnyPartLoaded(int chunk)
{
    if (chunk < 0 || xacHeader->m_chunkCount <= chunk)
        return 0;
    if (findStreet(chunk, 1) || isLayerInMemory(chunk, 1) || hasCenter(chunk) || hasHouseNumbers(chunk) || hasCategories(chunk)
        || hasPoi(chunk))
        return 1;
    return 0;
}

int freeOffRoute(int level)
{
    int limit;
    int reduction;
    if (!level) {
        limit = 32100;
        reduction = 4;
    } else if (level == 1) {
        limit = 32002;
        reduction = 2;
    } else {
        limit = 32001;
        reduction = 2;
    }
    int size = 0;
    if (corridorRoute) {
        lockNdl(offRouteLock);
        for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
            int distance = getCorridorDistance(corridorRoute, chunk);
            if (__builtin_expect(distance >= limit && distance <= 32100, 0)) {
                size += releaseChunkCorridor(chunk);
                if (isAnyPartLoaded(chunk)) {
                    size += getLoadedSize(chunk, 1, ALL_PARTS);
                    unloadChunk(chunk, 1, ALL_PARTS);
                }
            } else if (__builtin_expect(distance > 32000 && distance < limit, 0)) {
                if (findStreet(chunk, 1))
                    size += reduceChunk(chunk, reduction);
            }
        }
        unlockNdl(offRouteLock, 1851);
    } else {
        navTrace(navInfo, removeL234OffRouteUnknownText);
    }
    navTrace(navInfo, freeForCorridorLayer1234Text, level, size);
    if (size > 0)
        setDatabaseEvent(1);
    return size;
}
