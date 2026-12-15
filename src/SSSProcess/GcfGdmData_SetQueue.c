/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_SetQueue(struct GdmData *d, void *v) __asm__("FUN_0804e5c4");

int GcfGdmData_SetQueue(struct GdmData *d, void *v)
{
    int ret = 0;

    if (d == 0 || v == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        d->queue = v;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
