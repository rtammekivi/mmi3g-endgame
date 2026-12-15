/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_GetF56F60(struct GdmData *d, void **a, int *b) __asm__("FUN_0804eef4");

int GcfGdmData_GetF56F60(struct GdmData *d, void **a, int *b)
{
    int ret = 0;

    if (d == 0 || a == 0 || b == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        *a = d->f56;
        *b = d->f60;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
