/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct MeanInfo {
    int f0;
    int f4;
    int f8;
    const int *values;
};

struct MeanBlock {
    int f0;
    int f4;
    int f8;
    const int *values;
    short *means;
    int f20;
    short *old;
};

int MeanBlock_Reset(struct MeanBlock *block) __asm__("FUN_0810d674");
int MeanBlock_Create(struct MeanBlock **handle, void **extra, struct MeanInfo *info) __asm__("FUN_0810d6dc");

int MeanBlock_Create(struct MeanBlock **handle, void **extra, struct MeanInfo *info)
{
    struct MeanBlock *block;
    int count;
    int i;

    *handle = internStarRec_PAL_calloc(1, sizeof(struct MeanBlock));
    block = *handle;
    if (block == 0)
        return 0xa710;
    block->old = 0;
    if (extra != 0) {
        *extra = internStarRec_PAL_calloc(info->f8, 4);
        if (*extra == 0) {
            MemBlock_FreePair((struct MemBlock **)handle, extra);
            return 0xa710;
        }
    }
    block->old = internStarRec_PAL_calloc(info->f0 * info->f4, 2);
    if (block->old == 0) {
        MemBlock_FreePair((struct MemBlock **)handle, extra);
        return 0xa710;
    }
    block->f0 = info->f0;
    block->f4 = info->f4;
    block->f8 = info->f8;
    block->values = info->values;
    count = info->f8 * info->f0 * info->f4;
    block->means = internStarRec_PAL_calloc(count, 2);
    if (block->means == 0) {
        MemBlock_FreePair((struct MemBlock **)handle, extra);
        return 0xa710;
    }
    for (i = 0; i < count; i++)
        block->means[i] = block->values[i];
    return MeanBlock_Reset(block);
}
