/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_SetSpeedInRange(struct Stts *stts, int value, int min, int max)
{
    int ret;

    if (value >= min && value <= max)
        ret = STTS_SetSpeed(stts, value);
    return ret;
}

