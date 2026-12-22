/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopCore_Shutdown(struct SaopCore *core)
{
    int ret = 0;

    if (core == 0)
        ret = 3;
    else if (core->mutex == 0 || StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        if (core->next != 0) {
            if (SaopChain_Free(&core->next) != 0)
                ret = 7;
        }
        if (core->current != 0) {
            if (SaopChain_Stop(core->current) != 0)
                ret = 7;
            if (SaopChain_Free(&core->current) != 0)
                ret = 7;
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
