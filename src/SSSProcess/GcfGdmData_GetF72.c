/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_GetF72(struct GdmData *d, int *out) __asm__("FUN_0804f148");

int GcfGdmData_GetF72(struct GdmData *d, int *out)
{
    int ret = 0;

    if (d == 0 || out == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        *out = d->f72;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
