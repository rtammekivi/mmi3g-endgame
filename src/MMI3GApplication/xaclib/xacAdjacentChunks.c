/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacEndian.h"
#include "xacTrace.h"

extern char g_adjacentLock[] __asm__("d_094339d0");

int xacGetChunkCount(void) __asm__("FUN_08280730");
const char *xacNeighbourData(void) __asm__("FUN_08eb3aa4");
int xacFindNeighbours(const char *data, int chunk, int *offset) __asm__("FUN_08278004");
int xacAreNeighbours(int chunk, int other) __asm__("FUN_08278248");

static inline int xacAreChunks(int chunk, int other, int count)
{
    if (chunk >= count)
        return 0;
    if (other >= count)
        return 0;
    return 1;
}

int xacAreNeighbours(int chunk, int other)
{
    int offset;
    int result = 0;
    int age = 0;
    int oldest = 0;
    int isKnown = 0;
    int count;
    int i;
    int k;
    int value;
    SXacGlobals *state;
    SXacRegionCache *cache;
    SXacRegion *region;
    const char *data;

    if (chunk < 0 || other < 0)
        return -1;
    count = xacGetChunkCount();
    if (!xacAreChunks(chunk, other, count))
        return -1;
    state = xacState();
    if (!state)
        return -1;
    cache = &state->m_regions;
    for (i = 0; i < 10; i++) {
        if (cache->m_regions[i].m_layer == chunk) {
            isKnown = 1;
            cache->m_regions[i].m_size = cache->m_count;
            for (k = 0; k < 10 && k < cache->m_regions[i].m_position; k++)
                if (cache->m_regions[i].m_entries[k] == other)
                    return 1;
            if (k < 10)
                return 0;
        } else if (cache->m_regions[i].m_layer == other) {
            isKnown = 1;
            cache->m_regions[i].m_size = cache->m_count;
            for (k = 0; k < 10 && k < cache->m_regions[i].m_position; k++)
                if (cache->m_regions[i].m_entries[k] == chunk)
                    return 1;
            if (k < 10)
                return 0;
        }
        if (i == 0 || cache->m_regions[i].m_size < age) {
            age = cache->m_regions[i].m_size;
            oldest = i;
        }
    }
    if (++cache->m_count < 0) {
        cache->m_count = 1;
        for (i = 0; i < 10; i++)
            cache->m_regions[i].m_size = 0;
    }
    cache->m_regions[oldest].m_layer = chunk;
    cache->m_regions[oldest].m_position = 0;
    cache->m_regions[oldest].m_size = cache->m_count;
    k = 0;
    xacLock(g_adjacentLock);
    data = xacNeighbourData();
    if (!data) {
        xacUnlock(g_adjacentLock, 309);
        return -1;
    }
    if (xacFindNeighbours(data, chunk, &offset)) {
        xacUnlock(g_adjacentLock, 314);
        return -1;
    }
    for (;;) {
        offset++;
        value = XAC_SHORT(data + offset * 2 + 24);
        if (value == -1)
            break;
        if (!isKnown)
            if (k < 10) {
                cache->m_regions[oldest].m_entries[k++] = value;
                cache->m_regions[oldest].m_position++;
            }
        if (value == other)
            result = 1;
    }
    if (result) {
        xacUnlock(g_adjacentLock, 346);
        return 1;
    }
    xacUnlock(g_adjacentLock, 349);
    return 0;
}
