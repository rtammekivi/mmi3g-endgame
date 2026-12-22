/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"

extern char g_neighbourLock[] __asm__("d_094339b0");

const char *xacNeighbourData(void) __asm__("FUN_08eb3aa4");
int xacGetStreetChunkCount(void) __asm__("FUN_0827e7f8");
int xacReadNeighbours(const char *data, int *offset) __asm__("FUN_082780fc");
int xacFindNeighbours(const char *data, int chunk, int *offset) __asm__("FUN_08278004");
int xacGetNeighbours(int chunk, int *offset) __asm__("FUN_08278188");

int xacGetNeighbours(int chunk, int *offset)
{
    const char *data;

    xacLock(g_neighbourLock);
    if (!offset || chunk < 0 || chunk >= xacGetStreetChunkCount()) {
        xacUnlock(g_neighbourLock, 193);
        return -1;
    }
    data = xacNeighbourData();
    if (!data) {
        xacUnlock(g_neighbourLock, 199);
        return -1;
    }
    if (xacFindNeighbours(data, chunk, offset)) {
        xacUnlock(g_neighbourLock, 204);
        return -1;
    }
    chunk = xacReadNeighbours(data, offset);
    xacUnlock(g_neighbourLock, 208);
    return chunk;
}

int xacReadNeighbours(const char *data, int *offset)
{
    int value;

    if (!data)
        return -1;
    if (!offset || *offset < 0)
        return -1;
    ++*offset;
    data += *offset * 2 + 24;
    value = (short)(data[0] << 8 | (unsigned char)data[1]);
    if (value == -1)
        *offset = value;
    return value;
}
