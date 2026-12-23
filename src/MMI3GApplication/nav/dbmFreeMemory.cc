/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"
#include "navLists.h"

enum EDeleteMode { DELETE_NOTHING, DELETE_CACHE, DELETE_NORMAL, DELETE_CORRIDOR, DELETE_CAREFUL };
enum ERemovedParts { REMOVED_LOWER = 1, REMOVED_CHUNKS = 2, REMOVED_GROUPS = 4 };
enum { PART_GROUPS = 0x7000000, PART_CENTERS = 0x1300, PART_NODES = 0x80, PART_CHUNK = 0x13d8, PART_ALL = 0x13fe };
enum { POI_JOB = 15, POI_LIST_JOB = 16, SCOUT_JOB = 60, MAX_ROUNDS = 1000, TEXT_SIZE = 40 };

int hasFreeMemory(int size, int *total, int isTraced) __asm__("FUN_08eb4ae8");
int checkFreeMemory(int size, int *total, int isTraced, int isFast) __asm__("FUN_08eb4a54");
short countPanic(const char *text, int count) __asm__("FUN_08ebfd24");
void dumpMemory(const char *text) __asm__("FUN_08eb8650");
int removeExternalPoi(SExternalPoi *poi) __asm__("FUN_08eb6f90");
int isCorridorReducible() __asm__("FUN_08ea9c88");
int reduceLoadingCorridor() __asm__("FUN_08ea6da8");
void freeScoutMemory(int size) __asm__("FUN_08eb454c");
int removeLowerVectors() __asm__("FUN_08eaf908");
int isMemoryMissing(int size) __asm__("FUN_08eb31c8");
unsigned int getCorridorFlags(int chunk) __asm__("FUN_08ec3488");
int reduceChunk(int chunk, int level) __asm__("FUN_08ea5abc");
int unloadChunk(int chunk, int layer, unsigned int parts) __asm__("FUN_08eb631c");
void setDatabaseEvent(int event) __asm__("FUN_08ec0ad8");
int removeUpperLayers() __asm__("FUN_08eaf88c");
int removeGroups(unsigned int parts) __asm__("FUN_08eb5a9c");
int removeUnusedGroups(unsigned int parts, int group) __asm__("FUN_08eb5af4");
int xacAreNeighbours(int first, int second) __asm__("FUN_08278248");
void requestMemory(const char *name, int size) __asm__("FUN_08eb4fa8");

extern const char enoughFreeMemoryPanikText[] __asm__("s_0988dad8");
extern const char acdbmIsEnoughMemoryFreeText[] __asm__("s_0988daf4");
extern const char requestMinimumFreeMemoryStichwortText[] __asm__("s_0988db40");
extern const char requestMemoryGivingUpJobText[] __asm__("s_0988dbcc");
extern const char requestMemoryRemoveExternalCacheText[] __asm__("s_0988dbf4");
extern const char requestMemoryRemoveExternalPOIText[] __asm__("s_0988dc1c");
extern const char freeMemoryRetText[] __asm__("s_0988e040");
extern const char endlosschleifeDurchFreeMemoryWhileText[] __asm__("s_0988dc40");
extern const char illegalDeleteModeTreatingAsText[] __asm__("s_0988dce0");
extern const char memoryIsSuccessfullyFreedText[] __asm__("s_0988dd74");
extern const char notEnoughFreeMemoryExitText[] __asm__("s_0988dd94");
extern const char requestMemoryRemoveL1VText[] __asm__("s_0988ddd8");
extern const char requestMemoryRemoveUnusedFEsText[] __asm__("s_0988ddf4");
extern const char requestMemoryReducesFeNumText[] __asm__("s_0988de18");
extern const char requestMemoryProtectsCorridorLevelText[] __asm__("s_0988de50");
extern const char requestMemoryRemoveLayer234Text[] __asm__("s_0988de88");
extern const char requestMemoryRemoveNondefaultFEText[] __asm__("s_0988deac");
extern const char requestMemoryRemoveNondefaultFEText2[] __asm__("s_0988ded8");
extern const char requestMemoryDoNotProtectText[] __asm__("s_0988df0c");
extern const char requestMemoryRemoveFegroupsText[] __asm__("s_0988df40");
extern const char requestMemoryRemoveUnusedFegroupsText[] __asm__("s_0988df60");
extern const char requestMemoryGivingUpText[] __asm__("s_0988df88");
extern const char noMemoryIgnoreThisAndText[] __asm__("s_0988dfa4");
extern const char requestMemoryLoeschtWichtigeDatenText[] __asm__("s_0988e054");
extern const char requestMemoryRemoveReservedFEText[] __asm__("s_0988e0e4");
extern const char requestMemoryRemoveStartFEText[] __asm__("s_0988e10c");
extern const char requestMemoryRemoveZemOfText[] __asm__("s_0988e130");
extern const char requestMemoryRemoveZenOfText[] __asm__("s_0988e15c");
extern const char requestMemoryRemoveOfStartText[] __asm__("s_0988e188");
extern const char requestMemoryRemoveMostOfText[] __asm__("s_0988e1b4");
extern const char requestMemoryRemoveStartFeText[] __asm__("s_0988e1e0");
extern const char requestMemoryRemoveStartFeText2[] __asm__("s_0988e204");
extern const char requestMinimumFreeMemoryStichwortText2[] __asm__("s_0988e228");
extern const char coresizeText[] __asm__("s_0988e2dc");

void requestMemory(const char *name, int size)
{
    char text[TEXT_SIZE];
    int total;
    short chunk;
    if (hasFreeMemory(size, &total, 0)) {
        if (countPanic(enoughFreeMemoryPanikText, 1)) {
            navTrace(navInfo, acdbmIsEnoughMemoryFreeText, name, size, total);
            dumpMemory(enoughFreeMemoryPanikText);
        }
        return;
    }
    navTrace(navInfo, requestMinimumFreeMemoryStichwortText, name, size, total, navJob.m_chunk, getChunkCount(&navJob.m_chunks),
        getChunkListText(&navDatabase->m_kept, text, TEXT_SIZE), getChunkCount(&navDatabase->m_visited), navDatabase->m_96,
        navJob.m_kind);
    if (navDatabase->m_96 == DELETE_NOTHING) {
        navTrace(navInfo, requestMemoryGivingUpJobText, navJob.m_kind);
        return;
    }
    navTrace(navInfo, requestMemoryRemoveExternalCacheText);
    if (hasFreeMemory(size, &total, 1))
        return;
    if (navDatabase->m_96 == DELETE_CACHE) {
        navTrace(navInfo, requestMemoryGivingUpJobText, navJob.m_kind);
        return;
    }
    if (navJob.m_kind != POI_JOB && navJob.m_kind != POI_LIST_JOB) {
        navTrace(navInfo, requestMemoryRemoveExternalPOIText);
        total += removeExternalPoi(&navDatabase->m_poi);
    }
    if (navDatabase->m_96 == DELETE_CORRIDOR) {
        if (!isCorridorReducible())
            return;
        short round = 0;
        for (;;) {
            int error = reduceLoadingCorridor();
            if (error) {
                navTrace(navInfo, freeMemoryRetText, error);
                return;
            }
            if (checkFreeMemory(size, &total, 0, 1))
                return;
            round++;
            if (round > MAX_ROUNDS) {
                navTrace(xacTraceChannel, endlosschleifeDurchFreeMemoryWhileText, -1, 182);
                return;
            }
        }
    }
    if (__builtin_expect(navDatabase->m_96 != DELETE_NORMAL && navDatabase->m_96 != DELETE_CAREFUL, 0))
        XAC_TRACE(illegalDeleteModeTreatingAsText, -1, 191, navDatabase->m_96);
    if (navDatabase->m_96 == DELETE_CAREFUL && navJob.m_kind == SCOUT_JOB) {
        freeScoutMemory(size);
        if (hasFreeMemory(size, &total, 0)) {
            navTrace(navInfo, memoryIsSuccessfullyFreedText);
            return;
        }
        navTrace(navInfo, notEnoughFreeMemoryExitText);
        return;
    }
    navDatabase->m_removed |= REMOVED_LOWER;
    navTrace(navInfo, requestMemoryRemoveL1VText);
    total += removeLowerVectors();
    if (hasFreeMemory(size, &total, 1))
        return;
    navTrace(navInfo, requestMemoryRemoveUnusedFEsText);
    navDatabase->m_removed |= REMOVED_CHUNKS;
    for (chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        if (!isMemoryMissing(0))
            break;
        if (navJob.m_chunk == chunk || isChunkListed(&navDatabase->m_kept, chunk)
            || isChunkListed(&navDatabase->m_visited, chunk) || isChunkListed(&navJob.m_chunks, chunk))
            continue;
        if (xacAreNeighbours(chunk, navJob.m_chunk) > 0) {
            if (NAV_BIT(getCorridorFlags(chunk), 2)) {
                navTrace(*(const CNavTraceChannel *)0, requestMemoryReducesFeNumText, chunk);
                reduceChunk(chunk, 2);
            }
            if (NAV_BIT(getCorridorFlags(chunk), 1)) {
                navTrace(navInfo, requestMemoryProtectsCorridorLevelText, chunk);
                continue;
            }
        }
        unloadChunk(chunk, 1, PART_CHUNK);
    }
    if (navDatabase->m_96 != DELETE_CAREFUL) {
        navTrace(navInfo, requestMemoryRemoveLayer234Text);
        setDatabaseEvent(1);
        removeUpperLayers();
    }
    navTrace(navInfo, requestMemoryRemoveNondefaultFEText);
    for (chunk = 0; chunk < xacHeader->m_chunkCount; chunk++)
        unloadChunk(chunk, 1, 0);
    navTrace(navInfo, requestMemoryRemoveNondefaultFEText2);
    removeGroups(0);
    if (hasFreeMemory(size, &total, 0))
        return;
    navTrace(navInfo, requestMemoryDoNotProtectText);
    for (chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
        if (!isMemoryMissing(0))
            break;
        if (navJob.m_chunk == chunk || isChunkListed(&navDatabase->m_kept, chunk)
            || isChunkListed(&navDatabase->m_visited, chunk) || isChunkListed(&navJob.m_chunks, chunk))
            continue;
        unloadChunk(chunk, 1, PART_CHUNK);
    }
    if (hasFreeMemory(size, &total, 0))
        return;
    navDatabase->m_removed |= REMOVED_GROUPS;
    unsigned int sections = navJob.m_sections;
    if (!(sections & PART_GROUPS)) {
        navTrace(navInfo, requestMemoryRemoveFegroupsText);
        total += removeGroups(PART_GROUPS);
        if (hasFreeMemory(size, &total, 1))
            return;
    } else {
        navTrace(navInfo, requestMemoryRemoveUnusedFegroupsText);
        total += removeUnusedGroups(PART_GROUPS, navJob.m_group);
        if (hasFreeMemory(size, &total, 1))
            return;
    }
    if (!isMemoryMissing(size))
        return;
    if (navDatabase->m_96 == DELETE_CAREFUL) {
        navTrace(navInfo, requestMemoryGivingUpText);
        navTrace(xacTraceChannel, noMemoryIgnoreThisAndText, -1, 488);
        return;
    }
    navTrace(xacTraceChannel, requestMemoryLoeschtWichtigeDatenText, -1, 494);
    SListIndex i;
    for (i.m_value = 0; i.m_value < navDatabase->m_visited.m_count; i.m_value++) {
        chunk = navDatabase->m_visited.m_chunks[i.m_value];
        if (navJob.m_chunk != chunk && !isChunkListed(&navDatabase->m_kept, chunk)) {
            navTrace(navInfo, requestMemoryRemoveReservedFEText, chunk);
            unloadChunk(chunk, 1, PART_CHUNK);
        }
    }
    if (hasFreeMemory(size, &total, 0))
        return;
    for (i.m_value = 0; i.m_value < navJob.m_chunks.m_count; i.m_value++) {
        chunk = navJob.m_chunks.m_chunks[i.m_value];
        if (navJob.m_chunk != chunk && !isChunkListed(&navDatabase->m_kept, chunk)) {
            navTrace(navInfo, requestMemoryRemoveStartFEText, chunk);
            unloadChunk(chunk, 1, PART_CHUNK);
        }
    }
    if (hasFreeMemory(size, &total, 0))
        return;
    unsigned int parts = PART_CENTERS;
    unsigned int used = navJob.m_sections & parts;
    if (!used) {
        navTrace(navInfo, requestMemoryRemoveZemOfText);
        unloadChunk(navJob.m_chunk, 1, PART_CENTERS);
        for (i.m_value = 0; i.m_value < navDatabase->m_kept.m_count; i.m_value++)
            unloadChunk(navDatabase->m_kept.m_chunks[i.m_value], 1, PART_CENTERS);
        if (hasFreeMemory(size, &total, 0))
            return;
    }
    used = navJob.m_sections & PART_NODES;
    if (!used) {
        navTrace(navInfo, requestMemoryRemoveZenOfText);
        unloadChunk(navJob.m_chunk, 1, PART_NODES);
        for (i.m_value = 0; i.m_value < navDatabase->m_kept.m_count; i.m_value++)
            unloadChunk(navDatabase->m_kept.m_chunks[i.m_value], 1, PART_NODES);
        if (hasFreeMemory(size, &total, 0))
            return;
    }
    sections = navJob.m_sections;
    parts = ~sections & PART_ALL;
    used = sections & parts;
    if (!used) {
        navTrace(navInfo, requestMemoryRemoveOfStartText, parts);
        unloadChunk(navJob.m_chunk, 1, parts);
        for (i.m_value = 0; i.m_value < navDatabase->m_kept.m_count; i.m_value++)
            unloadChunk(navDatabase->m_kept.m_chunks[i.m_value], 1, parts);
        if (hasFreeMemory(size, &total, 0))
            return;
    }
    if (navJob.m_chunk >= 0 && !isChunkListed(&navDatabase->m_kept, navJob.m_chunk)) {
        navTrace(navInfo, requestMemoryRemoveMostOfText, navJob.m_chunk);
        unloadChunk(navJob.m_chunk, 1, PART_CENTERS);
        if (hasFreeMemory(size, &total, 0))
            return;
        navTrace(navInfo, requestMemoryRemoveStartFeText);
        unloadChunk(navJob.m_chunk, 1, PART_NODES);
        if (hasFreeMemory(size, &total, 0))
            return;
        if (navJob.m_isAsynchronous != 2) {
            navTrace(navInfo, requestMemoryRemoveStartFeText2);
            unloadChunk(navJob.m_chunk, 1, PART_CHUNK);
            if (hasFreeMemory(size, &total, 0))
                return;
        }
    }
    XAC_TRACE(requestMinimumFreeMemoryStichwortText2, -1, 606, name, size);
    hasFreeMemory(size, &total, 0);
    navTrace(navInfo, coresizeText, total);
}
