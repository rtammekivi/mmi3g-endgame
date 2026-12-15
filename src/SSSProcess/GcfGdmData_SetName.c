/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_SetName(struct GdmData *d, char **name) __asm__("FUN_0804ef50");

int GcfGdmData_SetName(struct GdmData *d, char **name)
{
    int ret = 0;

    if (d == 0 || name == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        d->name = name;
        d->params->name = name;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
