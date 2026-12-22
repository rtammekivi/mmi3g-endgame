/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Svox_CloseDecoder(struct Svox *svox)
{
    int ret = 0;

    if (svox == 0 || svox->decoderMutex == 0 || StarRec_PAL_MutexWait(svox->decoderMutex) != 0) {
        ret = 1;
    } else {
        if (svox->decoder != 0) {
            if (SVOX_CloseChannel(svox->engine, &svox->decoder) != 0)
                ret = 9;
            svox->decoder = 0;
        }
        if (StarRec_PAL_MutexSignal(svox->decoderMutex) != 0)
            ret = 1;
    }
    return ret;
}

