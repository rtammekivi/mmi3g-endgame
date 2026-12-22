/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopCore_Destroy(struct SaopCore **core)
{
    int ret = 0;

    if (core == 0 || *core == 0)
        ret = 3;
    else {
        if ((*core)->mutex != 0) {
            if (StarRec_PAL_MutexWait((*core)->mutex) != 0)
                ret = 7;
        }
        if ((*core)->config != 0) {
            if (SaopConfig_Destroy(&(*core)->config) != 0)
                ret = 7;
        }
        if ((*core)->next != 0) {
            if (SaopChain_Free(&(*core)->next) != 0)
                ret = 7;
        }
        if ((*core)->current != 0) {
            if (SaopChain_Free(&(*core)->current) != 0)
                ret = 7;
        }
        if ((*core)->mutex != 0) {
            if (StarRec_PAL_MutexDeInit(&(*core)->mutex) != 0)
                ret = 7;
        }
        if ((*core)->idleName != 0) {
            internStarRec_PAL_free((*core)->idleName);
            (*core)->idleName = 0;
        }
        internStarRec_PAL_free(*core);
        *core = 0;
    }
    return ret;
}
