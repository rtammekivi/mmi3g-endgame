/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc __udivsi3_i4=0x0804a33c */

#include "xacTrace.h"

extern const char s_xac_glob[] __asm__("s_09435b28");
extern const char s_nameStatistics[] __asm__("s_09435b7c");
extern const char s_vectorStatistics[] __asm__("s_09435bdc");
extern const char s_statistics[] __asm__("s_09435c10");
extern const char s_nullPointer[] __asm__("s_09435bb0");
extern const char s_initTwice[] __asm__("s_09435ae0");
extern const char s_initFailed[] __asm__("s_09435b04");
extern char g_state[100] __asm__("d_09c9a640");
#define XAC_SOURCE_FILE s_xac_glob

void *memset(void *destination, int value, unsigned size);

void *xacAlloc(unsigned size) __asm__("FUN_0805e5e0");
SXacGlobals *xacConstructState(void *memory) __asm__("FUN_0827d974");
int xacIsNameBlock(unsigned block) __asm__("FUN_08282790");
unsigned xacBlockHash(int layer, int block) __asm__("FUN_0827d224");
void xacClearVectorCache(SXacVectorCache *cache) __asm__("FUN_0827d258");
SXacGlobals *xacInitLibrary(void) __asm__("FUN_0827ce48");
void xacInitNameBlock(SXacNameBlock *block) __asm__("FUN_0827cf10");
void xacInitNameCache(SXacNameCache *cache) __asm__("FUN_0827cfd4");
void xacClearNameCache(SXacNameCache *cache) __asm__("FUN_0827d094");
SXacNameBlock *xacGetNameBlock(SXacNameCache *cache, unsigned block) __asm__("FUN_0827d0f4");
void xacInitVectorCache(SXacVectorCache *cache) __asm__("FUN_0827d2a8");
SXacVectorSlot *xacFindVectorBlock(SXacVectorCache *cache, int layer, int block) __asm__("FUN_0827d364");
SXacVectorSlot *xacNewVectorBlock(SXacVectorCache *cache, int layer, int block) __asm__("FUN_0827d408");
void xacInitPlaces(SXacPlaceCache *cache) __asm__("FUN_0827d4f4");
void xacInitRegions(SXacRegionCache *cache) __asm__("FUN_0827d55c");
void xacInitLists(SXacGlobals *state) __asm__("FUN_0827d5cc");
int xacAddVectorBlocks(SXacVectorSlot *blocks, int count) __asm__("FUN_0827d7b4");
int xacAddNameBlocks(SXacNameBlock *blocks, int count) __asm__("FUN_0827d880");
void xacClearKey(SXacNameBlock *block) __asm__("FUN_0827ceec");
void xacPrintNameCache(SXacNameCache *cache, const char *title) __asm__("FUN_0827d064");
void xacPrintVectorCache(SXacVectorCache *cache, const char *title) __asm__("FUN_0827d330");
void xacInitGridLinks(SXacCacheLink *links) __asm__("FUN_0827d4b0");
void xacInitState(SXacGlobals *state, int mode) __asm__("FUN_0827d63c");
void xacResetState(void) __asm__("FUN_0827d738");
void xacPrintVectorStatistics(void) __asm__("FUN_0827d77c");
void xacPrintNameStatistics(void) __asm__("FUN_0827d848");

void xacClearKey(SXacNameBlock *block)
{
    block->m_age = 0;
    block->m_layer = 0;
    block->m_kind = 0;
    block->m_block = 0x3ffff;
}

void xacPrintNameCache(SXacNameCache *cache, const char *title)
{
    xacTrace(s_nameStatistics, title, cache->m_count, cache->m_hits, cache->m_misses);
}

void xacPrintVectorCache(SXacVectorCache *cache, const char *title)
{
    xacTrace(s_vectorStatistics, title, cache->m_count, cache->m_hits, cache->m_misses);
}

void xacInitGridLinks(SXacCacheLink *links)
{
    int i;
    XAC_ASSERT(links, 753);
    if (!links)
        return;
    for (i = 0; i < 4; i++) {
        links[i].m_entry = -1;
        links[i].m_next = -1;
        links[i].m_previous = -1;
    }
}

void xacResetState(void)
{
    memset(g_state, 0, 100);
    SXacGlobals *state = xacState();
    if (state)
        xacInitState(state, 0);
}

void xacPrintVectorStatistics(void)
{
    SXacGlobals *state = xacState();
    if (state)
        xacPrintVectorCache(&state->m_vectors, s_statistics);
}

void xacPrintNameStatistics(void)
{
    SXacGlobals *state = xacState();
    if (state)
        xacPrintNameCache(&state->m_names, s_statistics);
}

SXacGlobals *xacInitLibrary(void)
{
    SXacGlobals *state = xacGlobals();
    if (state) {
        xacTrace(s_initTwice);
        return state;
    }
    void *memory = xacAlloc(23776);
    if (!memory) {
        xacTrace(s_initFailed);
        return 0;
    }
    return xacConstructState(memory);
}

void xacInitNameBlock(SXacNameBlock *block)
{
    int i, j;
    XAC_ASSERT(block, 128);
    if (!block)
        return;
    xacClearKey(block);
    for (i = 0; i < 16; i++) {
        block->m_texts[i][0] = 0;
        block->m_ids[i] = -1;
        block->m_flags[i] = 0;
        block->m_firstLimits[i] = 0x3ffff;
        block->m_secondLimits[i] = 0x3ffff;
        block->m_thirdLimits[i] = 0x3ffff;
        block->m_states[i] = 0;
        for (j = 0; j < 16; j++)
            block->m_links[i][j] = -1;
    }
}

void xacInitNameCache(SXacNameCache *cache)
{
    int i;
    XAC_ASSERT(cache, 160);
    if (!cache)
        return;
    cache->m_count = 2;
    cache->m_hits = 0;
    cache->m_misses = 0;
    cache->m_current = -1;
    cache->m_age = 0;
    memset(cache->m_blocks, 0, sizeof(cache->m_blocks));
    for (i = 0; i < cache->m_count; i++) {
        cache->m_blocks[i] = &cache->m_defaults[i];
        xacInitNameBlock(cache->m_blocks[i]);
    }
}

void xacClearNameCache(SXacNameCache *cache)
{
    int i;
    XAC_ASSERT(cache, 217);
    if (!cache)
        return;
    cache->m_current = -1;
    cache->m_age = 0;
    for (i = 0; i < cache->m_count; i++)
        xacClearKey(cache->m_blocks[i]);
}

SXacNameBlock *xacGetNameBlock(SXacNameCache *cache, unsigned block)
{
    SXacNameBlock *found = 0;
    SXacNameBlock *oldest = 0;
    int age = 0x7fffffff;
    unsigned key;
    int i;
    if (!cache)
        return 0;
    XAC_ASSERT(xacIsNameBlock(block), 249);
    if (!xacIsNameBlock(block))
        return 0;
    key = block & ~15;
    for (i = 0; i < cache->m_count; i++) {
        found = cache->m_blocks[i];
        if (!found) {
            xacPrintNameCache(cache, s_nullPointer);
            xacInitNameCache(cache);
            i = cache->m_count;
            oldest = cache->m_blocks[0];
            break;
        }
        if (key == found->m_block)
            break;
        if (found->m_age < age) {
            age = found->m_age;
            oldest = found;
        }
    }
    if (i < cache->m_count) {
        cache->m_hits++;
    } else {
        cache->m_misses++;
        if (!oldest)
            oldest = cache->m_defaults;
        xacClearKey(oldest);
        found = oldest;
        oldest->m_block = key;
    }
    if (cache->m_age != 0x7fffffff) {
        cache->m_age++;
    } else {
        for (i = 0; i < cache->m_count; i++)
            if (cache->m_blocks[i]->m_age > 0)
                cache->m_blocks[i]->m_age = 1;
        cache->m_age = 2;
    }
    found->m_age = cache->m_age;
    return found;
}

void xacInitVectorCache(SXacVectorCache *cache)
{
    int i;
    XAC_ASSERT(cache, 517);
    if (!cache)
        return;
    cache->m_count = 1;
    cache->m_hits = 0;
    cache->m_misses = 0;
    memset(cache->m_blocks, 0, sizeof(cache->m_blocks));
    for (i = 0; i < cache->m_count; i++)
        cache->m_blocks[i] = &cache->m_defaults[i];
    xacClearVectorCache(cache);
}

SXacVectorSlot *xacFindVectorBlock(SXacVectorCache *cache, int layer, int block)
{
    if (!cache)
        return 0;
    unsigned count = cache->m_count;
    SXacVectorSlot *found;
    if (count <= 1) {
        found = cache->m_defaults;
    } else {
        found = cache->m_blocks[xacBlockHash(layer, block) % count];
        if (!found) {
            xacPrintVectorCache(cache, s_nullPointer);
            xacInitVectorCache(cache);
            found = cache->m_defaults;
        }
    }
    if (found->m_layer == layer && found->m_block == block) {
        cache->m_last = found;
        return found;
    }
    return 0;
}

SXacVectorSlot *xacNewVectorBlock(SXacVectorCache *cache, int layer, int block)
{
    XAC_ASSERT(cache, 620);
    if (!cache)
        return 0;
    unsigned count = cache->m_count;
    SXacVectorSlot *found;
    if (count <= 1) {
        found = cache->m_defaults;
    } else {
        found = cache->m_blocks[xacBlockHash(layer, block) % count];
        if (!found) {
            xacPrintVectorCache(cache, s_nullPointer);
            xacInitVectorCache(cache);
            found = cache->m_defaults;
        }
    }
    found->m_layer = layer;
    found->m_block = block;
    cache->m_last = found;
    return found;
}

void xacInitPlaces(SXacPlaceCache *cache)
{
    int i;
    XAC_ASSERT(cache, 785);
    if (!cache)
        return;
    cache->m_counters[0] = 0;
    cache->m_counters[1] = 0;
    cache->m_counters[2] = 0;
    cache->m_counters[3] = 0;
    cache->m_counters[4] = 0;
    cache->m_counters[5] = 0;
    cache->m_counters[6] = 0;
    cache->m_counters[7] = 0;
    cache->m_counters[8] = 0;
    cache->m_counters[9] = 0;
    cache->m_counters[10] = 0;
    for (i = 0; i < 1000; i++) {
        cache->m_places[i].m_x = 0;
        cache->m_places[i].m_y = 0;
        cache->m_places[i].m_layer = -1;
    }
}

void xacInitRegions(SXacRegionCache *cache)
{
    int i, j;
    XAC_ASSERT(cache, 826);
    if (!cache)
        return;
    cache->m_count = 0;
    for (i = 0; i < 100; i++) {
        cache->m_keys[i].m_layer = -1;
        cache->m_keys[i].m_position = -1;
    }
    for (i = 0; i < 10; i++) {
        cache->m_regions[i].m_layer = -1;
        cache->m_regions[i].m_position = 0;
        cache->m_regions[i].m_size = 0;
        for (j = 0; j < 10; j++)
            cache->m_regions[i].m_entries[j] = -1;
    }
}

void xacInitState(SXacGlobals *state, int mode)
{
    if (mode) {
        memset(state, 0, sizeof(*state));
        xacInitLists(state);
        xacInitNameCache(&state->m_names);
        xacInitVectorCache(&state->m_vectors);
        xacInitGridLinks(state->m_grids.m_links);
        xacInitPlaces(&state->m_places);
        xacInitRegions(&state->m_regions);
    } else {
        xacInitLists(state);
        xacClearNameCache(&state->m_names);
        xacClearVectorCache(&state->m_vectors);
        xacInitGridLinks(state->m_grids.m_links);
        xacInitPlaces(&state->m_places);
        xacInitRegions(&state->m_regions);
    }
    state->m_layer = -1;
    state->m_vectorKinds = 30;
}

int xacAddVectorBlocks(SXacVectorSlot *blocks, int count)
{
    SXacGlobals *state = xacState();
    if (!state)
        return -1;
    SXacVectorCache *cache = &state->m_vectors;
    xacInitVectorCache(cache);
    if (blocks && count > 0)
        while (count > 0 && cache->m_count < 32) {
            blocks->m_layer = -1;
            blocks->m_block = 0;
            cache->m_blocks[cache->m_count] = blocks;
            cache->m_count++;
            blocks++;
            count = (short)(count - 1);
        }
    return 0;
}

int xacAddNameBlocks(SXacNameBlock *blocks, int count)
{
    SXacGlobals *state = xacState();
    if (!state)
        return -1;
    SXacNameCache *cache = &state->m_names;
    xacInitNameCache(cache);
    if (blocks && count > 0)
        while (count > 0 && cache->m_count < 8) {
            cache->m_blocks[cache->m_count] = blocks;
            xacInitNameBlock(blocks);
            cache->m_count++;
            blocks++;
            count = (short)(count - 1);
        }
    return 0;
}
