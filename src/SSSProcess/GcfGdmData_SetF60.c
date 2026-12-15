/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_SetF60(struct GdmData *d, void *v) __asm__("FUN_0804eeb4");

int GcfGdmData_SetF60(struct GdmData *d, void *v)
{
    int ret = 0;

    if (d == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        d->f60 = v;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
