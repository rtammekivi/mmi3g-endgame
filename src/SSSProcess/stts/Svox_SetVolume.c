/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Svox_SetVolume(struct Svox *svox, int value)
{
    int ret = 0;

    if (svox == 0 || SVOX_PutSynthModifInt(svox->engine, svox->channel, 2, value) != 0
        || StarRec_PAL_MutexWait(svox->mutex) != 0) {
        ret = 1;
    } else {
        if (svox->state != 2) {
            if (SVOX_SynthFinish(svox->engine, svox->channel) != 0)
                ret = 1;
        }
        if (StarRec_PAL_MutexSignal(svox->mutex) != 0)
            ret = 1;
    }
    return ret;
}

