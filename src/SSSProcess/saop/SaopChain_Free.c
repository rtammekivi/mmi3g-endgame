/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int PaCo_DeInit(void **paco, int arg);
int StarRec_CC_Deinit(void *cc);

int SaopChain_Free(struct SaopChain **chain)
{
    int ret = 0;
    unsigned int i;

    if (chain == 0 || *chain == 0)
        ret = 3;
    else {
        if ((*chain)->mutex != 0) {
            if (StarRec_PAL_MutexWait((*chain)->mutex) != 0)
                ret = 7;
        }
        if ((*chain)->devices != 0) {
            (*chain)->started = 0;
            for (i = 0; i < (*chain)->deviceCnt; i++) {
                if ((*chain)->devices[i] != 0) {
                    if (SaopDevice_Close((*chain)->devices[i]) != 0)
                        ret = 7;
                    if (SaopDevice_Free(&(*chain)->devices[i]) != 0)
                        ret = 7;
                }
            }
            internStarRec_PAL_free((*chain)->devices);
            (*chain)->devices = 0;
        }
        if ((*chain)->paco != 0) {
            if (PaCo_DeInit(&(*chain)->paco, 0) != 0)
                ret = 7;
        }
        if ((*chain)->cc != 0) {
            if (StarRec_CC_Deinit((*chain)->cc) != 0)
                ret = 7;
        }
        if ((*chain)->inputs != 0) {
            internStarRec_PAL_free((*chain)->inputs);
            (*chain)->inputs = 0;
        }
        if ((*chain)->format != 0) {
            if (SaopFormat_Destroy(&(*chain)->format) != 0)
                ret = 7;
        }
        if ((*chain)->name != 0) {
            if (dynstring_deInit(&(*chain)->name) != 0)
                ret = 7;
        }
        if ((*chain)->mutex != 0) {
            if (StarRec_PAL_MutexDeInit(&(*chain)->mutex) != 0)
                ret = 7;
        }
        internStarRec_PAL_free(*chain);
        *chain = 0;
    }
    return ret;
}
