/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int ScoreBlock_GetValueCount(struct MemBlock *block) __asm__("FUN_0810b924");
int ScoreBlock_SetValues(struct MemBlock *block, const int *values) __asm__("FUN_0810b954");

int ScoreBlock_SetValues(struct MemBlock *block, const int *values)
{
    int count = ScoreBlock_GetValueCount(block);
    int i;

    if (values != 0) {
        for (i = 0; i < count; i++)
            ((int *)block->f12)[i] = values[i];
    } else {
        for (i = 0; i < count; i++)
            ((int *)block->f12)[i] = 0;
    }
    return 0;
}
