/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_SetEntries(struct GdmData *d, void *v) __asm__("FUN_0804e030");

int GcfGdmData_SetEntries(struct GdmData *d, void *v)
{
    int ret = 0;

    if (d == 0 || v == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        d->entries = v;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
