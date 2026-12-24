/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Svox_GetChannelCount(void *svox, int *count) __asm__("FUN_080e3754");
int STTS_Release(struct SttsEngine *engine, struct Stts *stts) __asm__("FUN_080dd3bc");

int STTS_Release(struct SttsEngine *engine, struct Stts *stts)
{
    int count = 0;
    int ret = 0;
    struct SttsEngine *owner;

    if (STTS_CheckHandle(engine, stts) != 0)
        return 4;
    owner = (struct SttsEngine *)stts->f0[0];
    if (stts->type == STTS_TYPE_SVOX) {
        if (Svox_Close(engine->svox, &stts->svox) != 0)
            ret = 1;
        if (Svox_GetChannelCount(owner->svox, &count) != 0 ||
            (count == 0 && Svox_Free(engine->item, &engine->svox) != 0))
            ret = 1;
    }
    SttsText_Free(stts->f556);
    if (stts->f1112[1] != 0 && StarRec_DecoderMgr_DeInit(&stts->f1112[1]) != 0)
        ret = 1;
    if (stts->queue != 0 && SttsItem_Free((struct SttsItem **)&stts->queue) != 0)
        ret = 1;
    if (stts->f1092 != 0 && dynstring_deInit((struct DynString **)&stts->f1092) != 0)
        ret = 1;
    if (stts->f1112[0] != 0 && dynstring_deInit((struct DynString **)&stts->f1112[0]) != 0)
        ret = 1;
    if (stts->converted != 0 && dynstring_deInit(&stts->converted) != 0)
        ret = 1;
    if (stts->ansi != 0) {
        internStarRec_PAL_free((void *)stts->ansi);
        stts->ansi = 0;
        stts->ansiSize = 0;
    }
    if (stts->mutex != 0 && StarRec_PAL_MutexDeInit(&stts->mutex) != 0)
        ret = 1;
    StarRec_PAL_memset(stts->voice, 0, 512);
    StarRec_PAL_memset(stts->lang, 0, 7);
    StarRec_PAL_memset(stts->f572, 0, 512);
    stts->f1112[3] = 0;
    stts->type = STTS_TYPE_NONE;
    stts->f0[4] = 0;
    stts->f0[5] = 0;
    stts->f28 = 0;
    stts->f32 = 0;
    stts->f0[1] = 0;
    if (owner->f1040 != 0xc1) {
        stts->f0[0] = 0;
        internStarRec_PAL_free(stts);
    } else {
        owner->f1040 = 0;
    }
    return ret;
}
