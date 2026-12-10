#include "scp.h"

int sLocked_Run(StarRec_PAL_Mutex *o, void **p) __asm__("FUN_00017534");
int sLocked_Op(StarRec_PAL_Mutex *o, void **p) __asm__("FUN_00017948");

int sLocked_Op(StarRec_PAL_Mutex *o, void **p)
{
    int ret;

    if (o == NULL || p == NULL || *p != NULL) {
        ret = 1;
    } else {
        ret = 3;
        if (StarRec_PAL_MutexWait(*o) == 0) {
            ret = sLocked_Run(o, p);
            if (StarRec_PAL_MutexSignal(*o) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
