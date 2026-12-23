/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_Abort(void *handle, struct Stts *stts)
{
    int ret = 0;

    if (STTS_CheckHandle(handle, stts) != 0)
        return 4;
    if (StarRec_PAL_MutexWait(stts->mutex) != 0) {
        ret = 1;
    } else {
        if (stts->type == STTS_TYPE_SVOX)
            ret = Svox_Abort(stts->svox, &stts->f32);
        if (StarRec_PAL_MutexSignal(stts->mutex) != 0)
            ret = 1;
    }
    return ret;
}

