/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdm_ListAdd(void **list, void *item) __asm__("FUN_0804d948");

int GcfGdmData_AddF64(struct GdmData *d, void *item) __asm__("FUN_0804eff8");

int GcfGdmData_AddF64(struct GdmData *d, void *item)
{
    int ret;

    if (d == 0 || item == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        ret = GcfGdm_ListAdd(&d->f64, item);
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
