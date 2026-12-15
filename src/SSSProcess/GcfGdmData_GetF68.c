/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_GetF68(struct GdmData *d, void **out) __asm__("FUN_0804f0a8");

int GcfGdmData_GetF68(struct GdmData *d, void **out)
{
    int ret = 0;

    if (d == 0 || out == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        if (d->f68 == 0)
            ret = 1;
        else
            *out = d->f68;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
