/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_LoadDecoders(struct SttsEngine *engine, int a, int b)
{
    int ret = 0;

    if (engine != 0)
        ret = SttsConfig_LoadDecoders((struct SttsConfig *)engine->item, a, b);
    return ret;
}

