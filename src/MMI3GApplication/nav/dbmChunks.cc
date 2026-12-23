/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

enum { ALL_GROUPS = 0x7000000, MAX_GROUPS = 128, NO_GROUP = -1 };

enum { CORRIDOR_RECORD = 45, FULL_CHUNK = 82, CORRIDOR_CHUNK = 5, ALL_PARTS = 0x13d8, KEEP_LAYERS = 0x1380 };

int xacGetFirstBlock(int group) __asm__("FUN_08ea48a8");
int xacAreNeighbours(int chunk, int other) __asm__("FUN_08278248");
int releaseBlock(SXacRecord *record) __asm__("FUN_08eae890");
void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
int waitForDisc(const char *name) __asm__("FUN_08ec1580");
void setDatabaseEvent(int event) __asm__("FUN_08ec0ad8");
int getMountedPartNumber() __asm__("FUN_08ead7ac");
int hasPartNumber(short chunk, int number) __asm__("FUN_08f4a8fc");
int getLoadedLayers(int parts, int chunk, int layer) __asm__("FUN_08ebd3ec");
int getCorridorParts(short chunk) __asm__("FUN_08ec3488");
int reduceChunk(int chunk, int level) __asm__("FUN_08ea5abc");
int expandChunk(int chunk, int kind, int options) __asm__("FUN_08eb631c");
int unloadCorridor() __asm__("FUN_08eb5868");
int releaseGroupRecords(short group, unsigned int flags) __asm__("FUN_08eb59e0");
int releaseGroups(unsigned int flags) __asm__("FUN_08eb5a9c");
int releaseUnusedGroups(unsigned int flags, int group) __asm__("FUN_08eb5af4");
const SXacChunk *getChunk(short chunk) __asm__("FUN_08eb5ba4");
int checkChunk(int chunk) __asm__("FUN_08eb5bf4");
int releaseChunkCorridor(int chunk) __asm__("FUN_08eb6550");
int releaseLayerCorridor(int chunk, short layer) __asm__("FUN_08eb65dc");

extern const char releaseRecordsLock[] __asm__("d_0988e450");
extern const char releaseGroupsLock[] __asm__("d_0988e478");
extern const char releaseUnusedLock[] __asm__("d_0988e4b4");

extern const char unloadKorridorText[] __asm__("s_0988e2ec");
extern const char acdbmUnloadKorridorIgnoresStartText[] __asm__("s_0988e2fc");
extern const char acdbmUnloadKorridorReducesFeText[] __asm__("s_0988e32c");
extern const char acdbmUnloadKorridorProtectsCorridorText[] __asm__("s_0988e368");
extern const char removeUnusedFegroupsProtectFegroupText[] __asm__("s_0988e424");
extern const char databaseInvalidText[] __asm__("s_0988e4c0");
extern const char feNumInvalidText[] __asm__("s_0988e530");

int unloadCorridor()
{
    int isStarted = 0;
    for (short chunk = 0; chunk < getDatabaseChunkCount(); chunk++) {
        const SXacRecord *record = &xacChunks[chunk].m_records[XAC_STREET];
        if (!record->m_data || record->m_kind != CORRIDOR_RECORD)
            continue;
        if (!isStarted) {
            int error = waitForDisc(unloadKorridorText);
            if (error < 0)
                return error;
            setDatabaseEvent(259);
            isStarted = 1;
        }
        if (hasPartNumber(chunk, getMountedPartNumber()) > 0 && (getLoadedLayers(-1, chunk, 1) & FULL_CHUNK) == FULL_CHUNK) {
            if (chunk == getStartChunk() || isChunkListed(&navDatabase->m_kept, chunk))
                continue;
        }
        if (chunk == getStartChunk()) {
            navTrace(navInfo, acdbmUnloadKorridorIgnoresStartText, chunk);
            continue;
        }
        if (xacAreNeighbours(chunk, getStartChunk()) > 0) {
            if (NAV_BIT(getCorridorParts(chunk), 2)) {
                navTrace(*(const CNavTraceChannel *)0, acdbmUnloadKorridorReducesFeText, chunk);
                reduceChunk(chunk, 2);
            }
            if (NAV_BIT(getCorridorParts(chunk), 1)) {
                navTrace(navInfo, acdbmUnloadKorridorProtectsCorridorText, chunk);
                continue;
            }
        }
        expandChunk(chunk, 1, ALL_PARTS);
    }
    return 0;
}

int releaseGroupRecords(short group, unsigned int flags)
{
    int size = 0;
    if (group >= 0 && group < MAX_GROUPS) {
        SXacPlaces *places = &xacHeader->m_places[group];
        lockNdl(releaseRecordsLock);
        if (NAV_BIT(flags, 25) && places->m_poi.m_memory) {
            size += places->m_poi.m_size;
            releaseBlock(&places->m_poi);
        }
        if (NAV_BIT(flags, 24) && places->m_place.m_memory) {
            size += places->m_place.m_size;
            releaseBlock(&places->m_place);
        }
        if (NAV_BIT(flags, 26) && places->m_zipCode.m_memory) {
            size += places->m_zipCode.m_size;
            releaseBlock(&places->m_zipCode);
        }
        unlockNdl(releaseRecordsLock, 75);
    }
    return size;
}

int releaseGroups(unsigned int flags)
{
    int size = 0;
    lockNdl(releaseGroupsLock);
    for (short group = 0; group < MAX_GROUPS; group++)
        size += releaseGroupRecords(group, flags);
    unlockNdl(releaseGroupsLock, 103);
    return size;
}

int releaseUnusedGroups(unsigned int flags, int group)
{
    int size = 0;
    if (group == NO_GROUP && navJob.m_sections & ALL_GROUPS)
        group = xacGetFirstBlock(navJob.m_chunk);
    navTrace(navInfo, removeUnusedFegroupsProtectFegroupText, group);
    lockNdl(releaseUnusedLock);
    for (short i = 0; i < MAX_GROUPS; i++) {
        if (group == i)
            continue;
        size += releaseGroupRecords(i, flags);
    }
    unlockNdl(releaseUnusedLock, 146);
    return size;
}

const SXacChunk *getChunk(short chunk)
{
    if (__builtin_expect(!isXacLoaded || chunk < 0, 0) || xacHeader->m_chunkCount <= chunk)
        return 0;
    return &xacChunks[chunk];
}

int checkChunk(int chunk)
{
    if (!isXacLoaded) {
        navTrace(xacTraceChannel, databaseInvalidText, -1, 99);
        return -1;
    }
    if (chunk >= 0 && xacHeader->m_chunkCount > chunk)
        return 0;
    XAC_TRACE(feNumInvalidText, -1, 104, chunk);
    return -1;
}

int releaseChunkCorridor(int chunk)
{
    int size = 0;
    if (xacChunks[chunk].m_records[XAC_STREET].m_memory && xacChunks[chunk].m_records[XAC_STREET].m_kind == 44
        && xacChunks[chunk].m_records[XAC_STREET].m_part > 1) {
        size = xacChunks[chunk].m_records[XAC_STREET].m_size;
        releaseBlock(&xacChunks[chunk].m_records[XAC_STREET]);
    }
    if (xacChunks[chunk].m_records[XAC_NAME].m_memory && xacChunks[chunk].m_records[XAC_NAME].m_part > 1) {
        size += xacChunks[chunk].m_records[XAC_NAME].m_size;
        releaseBlock(&xacChunks[chunk].m_records[XAC_NAME]);
    }
    return size;
}

int releaseLayerCorridor(int chunk, short layer)
{
    int size = 0;
    if (layer < 1 || layer > 4)
        return 0;
    if (xacChunks[chunk].m_records[XAC_STREET].m_memory && xacChunks[chunk].m_records[XAC_STREET].m_kind == 44
        && xacChunks[chunk].m_records[XAC_STREET].m_part == layer) {
        size = xacChunks[chunk].m_records[XAC_STREET].m_size;
        releaseBlock(&xacChunks[chunk].m_records[XAC_STREET]);
    }
    if (xacChunks[chunk].m_records[XAC_NAME].m_memory && xacChunks[chunk].m_records[XAC_NAME].m_part == layer) {
        size += xacChunks[chunk].m_records[XAC_NAME].m_size;
        releaseBlock(&xacChunks[chunk].m_records[XAC_NAME]);
    }
    return size;
}
