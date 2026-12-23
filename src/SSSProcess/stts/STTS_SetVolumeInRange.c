/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

void STTS_SetVolumeInRange(struct Stts *stts, int value, int min, int max, const char *engine)
{
    int ret = 0;

    if (value >= min && value <= max)
        ret = STTS_SetVolume(stts, value);
    if (ret != 0)
        ret = 1;
}

