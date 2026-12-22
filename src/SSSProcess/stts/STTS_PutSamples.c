/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_PutSamples(struct Stts *stts, void *a, void *data, void *size)
{
    int err;

    if (stts == 0 || a == 0 || size == 0)
        return 6;
    if (STTS_CheckQueue(stts->queue) != 0)
        return 6;
    err = SttsConfig_GetSynthesizer(stts->queue, data, size);
    if (err != 0)
        err = 6;
    return err;
}

