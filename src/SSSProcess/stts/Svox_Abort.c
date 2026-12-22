/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Svox_Abort(struct Svox *svox, int *aborted)
{
    int ret = 0;

    if (svox == 0 || aborted == 0) {
        ret = 1;
    } else {
        *aborted = 0;
        if (StarRec_PAL_MutexWait(svox->mutex) != 0) {
            ret = 1;
        } else {
            if (svox->state == 2) {
                if (SVOX_Abort(svox->engine, svox->channel) != 0)
                    ret = 9;
                *aborted = 1;
            }
            if (StarRec_PAL_MutexSignal(svox->mutex) != 0)
                ret = 1;
        }
        if (StarRec_PAL_MutexWait(svox->decoderMutex) != 0) {
            ret = 1;
        } else {
            if (svox->decoder != 0) {
                if (SVOX_Abort(svox->engine, svox->decoder) != 0)
                    ret = 9;
                *aborted = 1;
            }
            if (StarRec_PAL_MutexSignal(svox->decoderMutex) != 0)
                ret = 1;
        }
    }
    return ret;
}

