/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_CheckEngine(struct SttsEngine *engine)
{
    int ret = 0;

    if (engine == 0 || engine->magic != 193)
        ret = 3;
    return ret;
}

