/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_GetHandle(struct GdmData *d, int *out) __asm__("FUN_0804ebf8");

int GcfGdmData_GetHandle(struct GdmData *d, int *out)
{
    int ret = 0;

    if (d == 0 || out == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        *out = d->handle;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
