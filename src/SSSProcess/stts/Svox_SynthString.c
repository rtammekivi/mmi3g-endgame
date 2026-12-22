/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Svox_SynthString(struct Svox *svox, const char *text)
{
    int ret = 0;

    if (svox == 0 || Svox_SetState(svox, 2) != 0) {
        ret = 1;
    } else {
        if (SVOX_SynthString(svox->engine, svox->channel, text, 0) != 0)
            ret = 1;
        if (Svox_SetState(svox, 1) != 0)
            ret = 1;
    }
    return ret;
}

