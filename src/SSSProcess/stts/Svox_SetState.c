/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Svox_SetState(struct Svox *svox, int state)
{
    int ret = 0;

    if (svox == 0) {
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(svox->mutex) != 0)
            ret = 1;
        svox->state = state;
        if (StarRec_PAL_MutexSignal(svox->mutex) != 0)
            ret = 1;
    }
    return ret;
}

