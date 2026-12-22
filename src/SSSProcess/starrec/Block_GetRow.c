/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int Block_GetRow(struct Block *block, int *count, short *keys, int *values, int row, int max)
{
    int n = block->sizes[row];
    int width = block->width;
    short *key;
    int *value;
    int i;

    if (row > block->count || row < 0)
        return 0xa982;
    if (max < n)
        n = max;
    *count = n;
    key = block->keys + row * width;
    value = block->values + row * width;
    for (i = 0; i < n; i++) {
        keys[i] = key[i];
        values[i] = value[i];
    }
    return 0;
}

