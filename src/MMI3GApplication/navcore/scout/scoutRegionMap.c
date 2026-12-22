/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc __sdivsi3_i4=0x08048e3c */
#include "../tmc/tmcJobs.h"

enum {
    REGION_OPEN = 1,
    REGION_CENTRE = 2,
    REGION_NONE = -1,
    REGION_LIST = 100,
    REGION_PASSES = 2,
    SCOUT_BLOCK_SIZE = 148,
    SCOUT_BLOCKS = 2250
};

extern char *s_regions __asm__("d_09c4bd18");
extern short s_blockCount __asm__("d_09c43fc4");
extern char *s_blocks __asm__("d_09a32ac4");
extern TmcTraceChannel scoutTraceMarks __asm__("d_09bf0114");
extern const char s_allocate[] __asm__("s_09427ae0");
extern const char s_noAllocate[] __asm__("s_09427af0");

void *memset(void *target, int value, unsigned size);
int regionCount(void) __asm__("FUN_08280730");
int firstNeighbour(int region, int *iterator) __asm__("FUN_08278188");
int nextNeighbour(int *iterator) __asm__("FUN_08278138");
int scoutAllocateRegions(int isUsed) __asm__("FUN_082485f8");
int scoutOpenRegion(const short *count, int region) __asm__("FUN_082486a8");
int scoutIsOuterRegion(const short *count, int region) __asm__("FUN_08248718");
int scoutIsOpenRegion(const short *count, int region) __asm__("FUN_08248754");
int scoutSpreadRegions(const short *count, int region, int other) __asm__("FUN_08248790");
int scoutStartRegions(short *count, int region, int other) __asm__("FUN_0824888c");

int scoutAllocateRegions(int isUsed)
{
    short size;
    short blocks;
    s_regions = 0;
    s_blockCount = SCOUT_BLOCKS;
    if (isUsed) {
        size = SCOUT_BLOCK_SIZE;
        blocks = ((short)regionCount() + size - 1) / size;
        tmcTrace(&scoutTraceMarks, s_allocate, blocks);
        if (blocks * 10 > s_blockCount)
            return 0;
        s_blockCount -= blocks;
        s_regions = s_blocks + s_blockCount * size;
        return 1;
    } else {
        tmcTrace(&scoutTraceMarks, s_noAllocate);
    }
    return 1;
}

int scoutOpenRegion(const short *count, int region)
{
    if (s_regions && region >= 0) {
        if (*count <= region)
            return 0;
        if (s_regions[region] != REGION_CENTRE) {
            s_regions[region] = REGION_OPEN;
            return 1;
        }
    }
    return 0;
}

int scoutIsOuterRegion(const short *count, int region)
{
    int result = 0;
    if (s_regions && region >= 0 && region < *count && s_regions[region] != REGION_CENTRE)
        result = 1;
    return result;
}

int scoutIsOpenRegion(const short *count, int region)
{
    int result = 0;
    if (s_regions && region >= 0 && region < *count && s_regions[region] == REGION_OPEN)
        result = 1;
    return result;
}

int scoutSpreadRegions(const short *count, int region, int other)
{
    short lists[REGION_PASSES][REGION_LIST];
    int iterator;
    int current;
    int size;
    int pass;
    if (!s_regions)
        return 0;
    s_regions[region] = REGION_CENTRE;
    lists[0][0] = region;
    current = 0;
    size = 1;
    if (other != region) {
        s_regions[other] = REGION_CENTRE;
        lists[0][1] = other;
        size = 2;
    }
    for (pass = 0; pass < REGION_PASSES; pass++) {
        const short *const from = lists[current];
        short *const to = lists[1 - current];
        int added = 0;
        while (--size >= 0) {
            int neighbour;
            for (neighbour = firstNeighbour(from[size], &iterator); neighbour != REGION_NONE;
                 neighbour = nextNeighbour(&iterator)) {
                if (s_regions[neighbour] != REGION_CENTRE) {
                    if (added >= REGION_LIST)
                        return 0;
                    to[added++] = neighbour;
                    s_regions[neighbour] = REGION_CENTRE;
                }
            }
        }
        size = added;
        current = 1 - current;
    }
    return 1;
}

int scoutStartRegions(short *count, int region, int other)
{
    if (s_regions) {
        *count = regionCount();
        memset(s_regions, 0, *count);
        if (region < 0 || region >= *count || other < 0 || *count <= other)
            return 0;
        return scoutSpreadRegions(count, region, other);
    }
    return 0;
}
