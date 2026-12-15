/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GDM_Free(int *handle) __asm__("FUN_08050070");

int GcfGdmData_FreeHandle(struct GdmData *d) __asm__("FUN_0804ec44");

int GcfGdmData_FreeHandle(struct GdmData *d)
{
    int h = 0;
    int ret = 0;

    if (d == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        if (d->handle != 0) {
            h = d->handle;
            d->handle = 0;
            if (GDM_Free(&h) != 0)
                ret = 1;
        }
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
