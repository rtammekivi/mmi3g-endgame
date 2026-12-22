/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_SetVolumeInRange(struct Stts *stts, int value, int min, int max)
{
    int ret;

    if (value >= min && value <= max)
        ret = STTS_SetVolume(stts, value);
    return ret;
}

