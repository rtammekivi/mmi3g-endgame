/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopChain_Stop(struct SaopChain *chain)
{
    int ret = 0;

    if (chain == 0)
        ret = 3;
    else if (chain->deviceCnt == 0)
        chain->f32 = 0;
    else if (chain->devices == 0 || chain->mutex == 0)
        ret = 7;
    else if (StarRec_PAL_MutexWait(chain->mutex) != 0)
        ret = 7;
    else {
        chain->f32 = 0;
        if (SaopChain_Abort(chain) != 0)
            ret = 7;
        if (StarRec_PAL_MutexSignal(chain->mutex) != 0)
            ret = 7;
    }
    return ret;
}
