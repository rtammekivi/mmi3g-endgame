/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopCore_GetActiveCore(struct SaopCore *core, struct SaopChain **chain)
{
    int ret = 0;

    if (core == 0)
        ret = 3;
    else if (chain == 0 || *chain != 0)
        ret = 1;
    else if (core->mutex == 0 || StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        *chain = core->current;
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
