/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

int checkChunk(int chunk) __asm__("FUN_08eb5bf4");
int firstNeighbour(int region, int *iterator) __asm__("FUN_08278188");
int xacGetLayerBox(int chunk, int layer, int *left, int *top, int *right, int *bottom) __asm__("FUN_08ea3f8c");
int hasNeighbour(int chunk) __asm__("FUN_08eac808");
int getLayerBox(int chunk, int layer, int *box) __asm__("FUN_08eac87c");

extern const char acdbmHasNeighbourFeNumText[] __asm__("s_09886848");
extern const char acdbmHasNeighbourFeNumText2[] __asm__("s_09886874");

int hasNeighbour(int chunk)
{
    if (checkChunk(chunk)) {
        navTrace(navInfo, acdbmHasNeighbourFeNumText, chunk);
        return -1;
    }
    int iterator;
    int neighbour = firstNeighbour(chunk, &iterator);
    if (neighbour == -1 || checkChunk(neighbour)) {
        navTrace(navInfo, acdbmHasNeighbourFeNumText2, chunk, neighbour);
        return 0;
    }
    return 1;
}

int getLayerBox(int chunk, int layer, int *box)
{
    if (!box)
        return -1;
    return xacGetLayerBox(chunk, layer, &box[0], &box[2], &box[1], &box[3]);
}
