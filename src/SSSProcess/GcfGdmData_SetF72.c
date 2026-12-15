/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_SetF72(struct GdmData *d, int v) __asm__("FUN_0804f104");

int GcfGdmData_SetF72(struct GdmData *d, int v)
{
    int ret = 0;

    if (d == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        d->f72 = v;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
