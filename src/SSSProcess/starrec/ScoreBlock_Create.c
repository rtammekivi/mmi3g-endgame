/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct ScoreInfo {
    int count;
    int f4;
    int width;
    int f12[17];
    int nvalues;
    int f84;
    int hasValues;
};

struct ScoreBlock {
    struct ScoreInfo *info;
    int *sums;
    int *scores;
    int *values;
    int *old;
    int f20[7];
};

int ScoreBlock_Reset(struct ScoreBlock *block, const int *values) __asm__("FUN_0810b530");
struct ScoreBlock *ScoreBlock_Create(struct ScoreInfo *info, const int *values) __asm__("FUN_0810b858");

struct ScoreBlock *ScoreBlock_Create(struct ScoreInfo *info, const int *values)
{
    struct ScoreBlock *block = internStarRec_PAL_calloc(1, sizeof(struct ScoreBlock));
    int count;
    int width;

    if (block == 0)
        return 0;
    count = info->count;
    width = info->width;
    block->info = info;
    block->sums = internStarRec_PAL_calloc(count, 4);
    if (block->sums == 0)
        goto fail;
    block->scores = internStarRec_PAL_calloc(count * width, 4);
    if (block->scores == 0)
        goto fail;
    if (info->hasValues != 0) {
        block->values = internStarRec_PAL_calloc(info->nvalues, 4);
        if (block->values == 0)
            goto fail;
        block->old = internStarRec_PAL_calloc(info->nvalues, 4);
        if (block->old == 0)
            goto fail;
    } else {
        block->values = 0;
        block->old = 0;
    }
    if (ScoreBlock_Reset(block, values) != 0) {
    fail:
        MemBlock_FreeAll((struct MemBlock **)&block);
        return 0;
    }
    return block;
}
