/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"
#include "navLists.h"

struct SRouteTable;
struct SFallbackRoute;

enum { CORRIDOR_STOPPED = -99, CORRIDOR_GIVEN_UP = -98, LOWER_PARTS = 0x7000000, LONG_CORRIDOR = 0x100 };

int reduceLoadingCorridor() __asm__("FUN_08ea6da8");
void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
int freeCorridorNames() __asm__("FUN_08ea557c");
int freeUnusedChunks(int isSingle) __asm__("FUN_08ea5658");
int hasLoadedChunk() __asm__("FUN_08ea5794");
int freeForCorridor(int level, int distance) __asm__("FUN_08ea5e64");
int freeOffRoute(int level) __asm__("FUN_08ea6bf8");
int removeUpperLayers() __asm__("FUN_08eaf88c");
int removeGroups(unsigned int parts) __asm__("FUN_08eb5a9c");
SFallbackRoute *getFallbackRoute() __asm__("FUN_08ebe9b8");
int removeOffRoute(const SFallbackRoute *route, int level) __asm__("FUN_08ebeb10");
int getFallbackLevelCount() __asm__("FUN_08ebec54");
void setCorridorState(int state) __asm__("FUN_08ec1018");

extern short cutoffLevel __asm__("d_09a5bdaa");
extern short isLongCorridor __asm__("d_09d22594");
extern int corridorLevel __asm__("d_09d22598");
extern SRouteTable *corridorRoute __asm__("d_09d225ac");
extern const char visitedLock[] __asm__("d_09883314");
extern const char keptLock[] __asm__("d_09883320");
extern const char startLock[] __asm__("d_0988332c");

extern const char statusHintText[] __asm__("s_09881bc8");
extern const char globalDataFreesText[] __asm__("s_09881bf0");
extern const char loadNoNamesText[] __asm__("s_09881c20");
extern const char namesFreeText[] __asm__("s_09881c4c");
extern const char loadOnlyNormalCorridorText[] __asm__("s_09881c80");
extern const char loadNoCentersText[] __asm__("s_09881cb0");
extern const char removeCentersText[] __asm__("s_09881cd8");
extern const char loadOnlyMinimalCorridorText[] __asm__("s_09881d08");
extern const char givingUpText[] __asm__("s_09881d38");
extern const char restOfLayersText[] __asm__("s_09881d60");
extern const char reductionDisabledText[] __asm__("s_09881d9c");
extern const char activatesFallbackText[] __asm__("s_09881de0");
extern const char fallbackFreesText[] __asm__("s_09881e10");
extern const char noMoreMemoryText[] __asm__("s_09881e4c");
extern const char notEnoughMemoryText[] __asm__("s_09881e80");
extern const char chunkLoadedText[] __asm__("s_09881f10");
extern const char removeVisitedCenterText[] __asm__("s_09881f44");
extern const char removeKeptCenterText[] __asm__("s_09881f84");
extern const char removeStartCenterText[] __asm__("s_09881fc0");
extern const char noChunkLoadedText[] __asm__("s_09881ffc");
extern const char longCorridorStoppedText[] __asm__("s_09882030");
extern const char longJourneyText[] __asm__("s_0988206c");

inline SXacChunk &getChunk(short chunk)
{
    return xacChunks[chunk];
}

int reduceLoadingCorridor()
{
    int size = 0;
    short chunk;
    const SNavDatabase *database;
    SListIndex i;
    navTrace(navInfo, statusHintText, navDatabase->m_flags);
    if (!NAV_BIT(navDatabase->m_flags, 0)) {
        if (corridorRoute)
            navDatabase->m_flags |= 1;
        size = freeOffRoute(0);
        if (size > 0)
            return 0;
    }
    if (!NAV_BIT(navDatabase->m_flags, 1)) {
        navDatabase->m_flags |= 2;
        size = removeGroups(LOWER_PARTS);
        if (size > 0) {
            navTrace(navInfo, globalDataFreesText, size);
            return 0;
        }
    }
    if (!NAV_BIT(navDatabase->m_flags, 2)) {
        if (corridorRoute)
            navDatabase->m_flags |= 4;
        size = freeOffRoute(1);
        if (size > 0)
            return 0;
    }
    if (!NAV_BIT(navDatabase->m_flags, 3)) {
        navDatabase->m_flags |= 8;
        navTrace(navInfo, loadNoNamesText);
        if (NAV_BIT(navDatabase->m_flags, 13))
            return CORRIDOR_STOPPED;
    }
    if (!NAV_BIT(navDatabase->m_flags, 4)) {
        navDatabase->m_flags |= 0x18;
        size = freeCorridorNames();
        navTrace(navInfo, namesFreeText, size);
        return 0;
    }
    if (!NAV_BIT(navDatabase->m_flags, 5)) {
        navDatabase->m_flags |= 0x20;
        navTrace(navInfo, loadOnlyNormalCorridorText);
        if (NAV_BIT(navDatabase->m_flags, 13))
            return CORRIDOR_STOPPED;
    }
    if (!NAV_BIT(navDatabase->m_flags, 6)) {
        navDatabase->m_flags |= 0x60;
        size += freeForCorridor(4, 2);
        if (size > 0)
            return 0;
    }
    if (!NAV_BIT(navDatabase->m_flags, 9)) {
        navDatabase->m_flags |= 0x200;
        navTrace(navInfo, loadNoCentersText);
        if (NAV_BIT(navDatabase->m_flags, 13))
            return CORRIDOR_STOPPED;
    }
    if (!NAV_BIT(navDatabase->m_flags, 10)) {
        navDatabase->m_flags |= 0x600;
        size = freeUnusedChunks(0);
        if (size > 0) {
            navTrace(navInfo, removeCentersText, size);
            return 0;
        }
    }
    if (!NAV_BIT(navDatabase->m_flags, 7)) {
        navDatabase->m_flags |= 0x80;
        navTrace(navInfo, loadOnlyMinimalCorridorText);
        if (NAV_BIT(navDatabase->m_flags, 13))
            return CORRIDOR_STOPPED;
    }
    if (!NAV_BIT(navDatabase->m_flags, 8)) {
        size += freeForCorridor(3, 2);
        if (size > 0)
            return 0;
    }
    if (NAV_BIT(navDatabase->m_flags, 14)) {
        navTrace(navInfo, givingUpText);
        return CORRIDOR_GIVEN_UP;
    }
    if (!NAV_BIT(navDatabase->m_flags, 8)) {
        navDatabase->m_flags |= 0x180;
        size += freeForCorridor(2, 2);
        if (size > 0)
            return 0;
    }
    if (!NAV_BIT(navDatabase->m_flags, 11)) {
        if (corridorRoute)
            navDatabase->m_flags |= 0x800;
        size = freeOffRoute(2);
        if (size > 0)
            return 0;
    }
    if (!hasLoadedChunk() && !NAV_BIT(navDatabase->m_flags, 12)) {
        navDatabase->m_flags |= 0x1000;
        size = removeUpperLayers();
        if (size > 0) {
            navTrace(navInfo, restOfLayersText, size);
            return 0;
        }
    }
    int level = cutoffLevel;
    if (level < 0)
        navTrace(navInfo, reductionDisabledText, level + 2, 1);
    level += 2;
    for (short distance = level; distance > 1; distance--) {
        size += freeForCorridor(1, distance);
        if (size > 0)
            return 0;
    }
    for (i.m_value = 0; i.m_value < (database = navDatabase)->m_visited.m_count; i.m_value++) {
        chunk = database->m_visited.m_chunks[i.m_value];
        if (getChunk(chunk).m_records[XAC_CENTER].m_memory) {
            size += getChunk(chunk).m_records[XAC_CENTER].m_size;
            lockNdl(visitedLock);
            releaseBlock((SMemoryBlock *)&xacChunks[chunk].m_records[XAC_CENTER]);
            unlockNdl(visitedLock, 1146);
            database = navDatabase;
            if (size > 0) {
                navTrace(navInfo, removeVisitedCenterText, chunk, size);
                return 0;
            }
        }
    }
    for (i.m_value = 0; i.m_value < (database = navDatabase)->m_kept.m_count; i.m_value++) {
        chunk = database->m_kept.m_chunks[i.m_value];
        if (getChunk(chunk).m_records[XAC_CENTER].m_memory) {
            size += getChunk(chunk).m_records[XAC_CENTER].m_size;
            lockNdl(keptLock);
            releaseBlock((SMemoryBlock *)&xacChunks[chunk].m_records[XAC_CENTER]);
            unlockNdl(keptLock, 1164);
            database = navDatabase;
            if (size > 0) {
                navTrace(navInfo, removeKeptCenterText, chunk, size);
                return 0;
            }
        }
    }
    for (i.m_value = 0; i.m_value < navJob.m_chunks.m_count; i.m_value++) {
        chunk = navJob.m_chunks.m_chunks[i.m_value];
        if (getChunk(chunk).m_records[XAC_CENTER].m_memory) {
            size += getChunk(chunk).m_records[XAC_CENTER].m_size;
            lockNdl(startLock);
            releaseBlock((SMemoryBlock *)&xacChunks[chunk].m_records[XAC_CENTER]);
            unlockNdl(startLock, 1182);
            if (size > 0) {
                navTrace(navInfo, removeStartCenterText, chunk, size);
                return 0;
            }
        }
    }
    if (!corridorRoute) {
        navTrace(navInfo, activatesFallbackText);
        SFallbackRoute *route = getFallbackRoute();
        int index = 0;
        do {
            if (!route || index >= getFallbackLevelCount())
                break;
            size += removeOffRoute(route, index++);
        } while (size <= 0);
        navTrace(navInfo, fallbackFreesText, size);
        if (size > 0)
            return 0;
    }
    navTrace(navInfo, noMoreMemoryText);
    if (!hasLoadedChunk()) {
        navTrace(xacTraceChannel, notEnoughMemoryText, -1, 1247);
    } else {
        if (corridorLevel > 2)
            navTrace(navInfo, chunkLoadedText);
        else
            navTrace(navInfo, noChunkLoadedText);
        navTrace(navInfo, longCorridorStoppedText);
        isLongCorridor = 1;
        navTrace(navInfo, longJourneyText);
        setCorridorState(LONG_CORRIDOR);
    }
    return -1;
}
