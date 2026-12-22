/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_LoadDecoders(struct Stts *stts, int a, int b)
{
    int ret = 0;

    if (stts != 0)
        ret = SttsConfig_LoadDecoders(stts->config, a, b);
    return ret;
}

