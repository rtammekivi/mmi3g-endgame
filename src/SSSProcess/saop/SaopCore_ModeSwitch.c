/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopCore_ModeSwitch(struct SaopCore *core)
{
    int ret = 0;
    struct SaopChain *old;

    if (core == 0)
        ret = 3;
    else if (core->mutex == 0 || StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        if (core->prepared == 0) {
            if (SaopChain_Switch(core->current, core->next) != 0)
                ret = 7;
            else {
                old = core->current;
                core->current = core->next;
                core->next = old;
                core->prepared = 1;
            }
        }
        if (core->next != 0) {
            if (SaopChain_Free(&core->next) != 0)
                ret = 7;
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
