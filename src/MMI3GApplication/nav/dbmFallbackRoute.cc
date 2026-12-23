/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
#include "dbmRouteTable.h"

class CWayStream;

enum EFallbackPhase { FALLBACK_NONE, FALLBACK_SET, FALLBACK_ALLOCATED, FALLBACK_3, FALLBACK_READY };

struct SFallbackRoute {
    int m_phase;
    SMemoryBlock *m_block;
    CWayStream *m_way;
};

void copyWay(CWayStream *way, const CWayStream *source) __asm__("FUN_08eccc34");
unsigned int navPathNextLink(CWayStream *way) __asm__("FUN_08ecd2a8");
int xacGetBlockChunk(unsigned int block) __asm__("FUN_08ea44f4");
void initFallbackBlock(SMemoryBlock *block) __asm__("FUN_08eae548");
int reduceChunk(int chunk, int level) __asm__("FUN_08ea5abc");
int releaseLayerCorridor(int chunk, short layer) __asm__("FUN_08eb65dc");
void setDatabaseEvent(int event) __asm__("FUN_08ec0ad8");
void setFallbackLevel(SFallbackRoute *route, int chunk, char level) __asm__("FUN_08ebe888");
void setFallbackRoute(const CWayStream *way) __asm__("FUN_08ebe8c8");
void freeFallbackRoute() __asm__("FUN_08ebe934");
SFallbackRoute *getFallbackRoute() __asm__("FUN_08ebe9b8");
int removeOffRoute(const SFallbackRoute *route, int level) __asm__("FUN_08ebeb10");
extern "C" void *memset(void *target, int value, unsigned int size);

extern SFallbackRoute fallbackRoute __asm__("d_09d23280");
extern CWayStream fallbackWay __asm__("d_09d23294");
extern const CNavTraceChannel navError __asm__("d_09a5be58");
extern const char offRouteLock[] __asm__("d_09894544");

extern const char ltSetFallbackRoutePhaseText[] __asm__("s_09894324");
extern const char ltSetFallbackRouteNullText[] __asm__("s_09894344");
extern const char ltFreeFallbackRouteNr1Text[] __asm__("s_09894368");
extern const char ltAllocFallbackRouteNr1Text[] __asm__("s_09894390");
extern const char ltInitFallbackRouteNullText[] __asm__("s_098943b8");
extern const char ltInitFallbackRouteNoText[] __asm__("s_098943e0");
extern const char ltInitFallbackRouteNoText2[] __asm__("s_09894400");
extern const char acdbmRemoveLayer1234OffText[] __asm__("s_0989447c");
extern const char removeL234OffRouteUnknownText[] __asm__("s_098944b8");
extern const char freeForCorridorLayer1234Text[] __asm__("s_098944e8");

void setFallbackLevel(SFallbackRoute *route, int chunk, char level)
{
    if (!route)
        return;
    SMemoryBlock *block = route->m_block;
    if (__builtin_expect(block && chunk >= 0, 1) && chunk < block->m_size)
{
        char *data = block->m_data;
        data[chunk] = level;
    }
}

void setFallbackRoute(const CWayStream *way)
{
    if (fallbackRoute.m_phase)
        navTrace(navError, ltSetFallbackRoutePhaseText, fallbackRoute.m_phase);
    if (way) {
        copyWay(&fallbackWay, way);
        fallbackRoute.m_way = &fallbackWay;
        fallbackRoute.m_phase = FALLBACK_SET;
    } else {
        navTrace(navError, ltSetFallbackRouteNullText);
    }
}

void freeFallbackRoute()
{
    SMemoryBlock *block = fallbackRoute.m_block;
    if (block) {
        SFallbackRoute *route = &fallbackRoute;
        if (block->m_id != 1 || block->m_part != 1)
            navTrace(navError, ltFreeFallbackRouteNr1Text, block->m_id, block->m_part);
        block->m_id = 0;
        block->m_part = 0;
        block->m_data = 0;
        disableMemoryBlock(block);
        route->m_block = 0;
        route->m_way = 0;
        route->m_phase = FALLBACK_NONE;
    }
    fallbackRoute.m_way = 0;
    fallbackRoute.m_phase = FALLBACK_NONE;
}

inline int allocateFallback(SFallbackRoute *route)
{
    SMemoryBlock *block = &navDatabase->m_fallback;
    initFallbackBlock(block);
    dropChecksum(block);
    route->m_block = block;
    if (block->m_id || block->m_part)
        navTrace(navError, ltAllocFallbackRouteNr1Text, block->m_id, block->m_part);
    block->m_id = 1;
    block->m_part = 1;
    resetData(block);
    return FALLBACK_ALLOCATED;
}

inline int initFallback(SFallbackRoute *route)
{
    CWayStream *way = route->m_way;
    int previous = -2;
    SMemoryBlock *block = route->m_block;
    if (!block) {
        navTrace(navError, ltInitFallbackRouteNullText);
        return FALLBACK_READY;
    }
    if (!isXacLoaded) {
        navTrace(navError, ltInitFallbackRouteNoText);
        return FALLBACK_READY;
    }
    int count = xacHeader->m_chunkCount;
    if (!block->m_data || count > block->m_size) {
        navTrace(navError, ltInitFallbackRouteNoText2);
        return FALLBACK_READY;
    }
    memset(block->m_data, 127, count);
    unsigned int link;
    for (;;) {
        link = navPathNextLink(way);
        if (!link)
            break;
        int chunk = xacGetBlockChunk(link >> 16);
        if (chunk != previous) {
            previous = chunk;
            setFallbackLevel(&fallbackRoute, chunk, 0);
        }
    }
    return FALLBACK_READY;
}

SFallbackRoute *getFallbackRoute()
{
    SFallbackRoute *result = 0;
    SFallbackRoute *newRoute = &fallbackRoute;
    if (newRoute->m_phase == FALLBACK_SET) {
        newRoute->m_phase = allocateFallback(newRoute);
        result = &fallbackRoute;
    }
    SFallbackRoute *allocatedRoute = &fallbackRoute;
    if (allocatedRoute->m_phase == FALLBACK_ALLOCATED) {
        result = &fallbackRoute;
        allocatedRoute->m_phase = initFallback(allocatedRoute);
    }
    if (fallbackRoute.m_phase == FALLBACK_READY)
        result = &fallbackRoute;
    return result;
}

inline unsigned char getFallbackLevel(const SFallbackRoute *route, int chunk)
{
    const SMemoryBlock *block;
    if (!route || !(block = route->m_block))
        return 0;
    if (chunk < 0 || chunk >= block->m_size)
        return 0;
    char *data = block->m_data;
    return data[chunk];
}

int removeOffRoute(const SFallbackRoute *route, int level)
{
    int size = 0;
    navTrace(navInfo, acdbmRemoveLayer1234OffText, level);
    if (route) {
        lockNdl(offRouteLock);
        for (short chunk = 0; chunk < xacHeader->m_chunkCount; chunk++) {
            int fallback = getFallbackLevel(route, chunk);
            if (fallback > 0) {
                switch (level) {
                case 4:
                    size += reduceChunk(chunk, 2);
                case 3:
                    size += reduceChunk(chunk, 4);
                case 2:
                    size += releaseLayerCorridor(chunk, 2);
                case 1:
                    size += releaseLayerCorridor(chunk, 3);
                case 0:
                    size += releaseLayerCorridor(chunk, 4);
                    break;
                }
            }
        }
        unlockNdl(offRouteLock, 505);
    } else {
        navTrace(navError, removeL234OffRouteUnknownText);
    }
    navTrace(navInfo, freeForCorridorLayer1234Text, level, size);
    if (size > 0)
        setDatabaseEvent(1);
    return size;
}
