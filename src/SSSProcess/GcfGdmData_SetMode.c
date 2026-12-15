/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_SetMode(struct GdmData *d, int v) __asm__("FUN_0804e7c4");

int GcfGdmData_SetMode(struct GdmData *d, int v)
{
    int ret = 0;

    if (d == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        d->mode = v;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
