#include "scp.h"

typedef struct SAM {
    StarRec_PAL_Mutex mutex;
} SAM;

int sSAM_Stop(SAM *sam) __asm__("FUN_00020d40");

int SAM_Stop(SAM *sam)
{
    int ret = 1;

    if (sam != NULL) {
        ret = 3;
        if (StarRec_PAL_MutexWait(sam->mutex) == 0) {
            ret = sSAM_Stop(sam);
            if (StarRec_PAL_MutexSignal(sam->mutex) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
