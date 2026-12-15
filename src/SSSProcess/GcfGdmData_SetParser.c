/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdmData_SetParser(struct GdmData *d, void *v) __asm__("FUN_0804e8f4");

int GcfGdmData_SetParser(struct GdmData *d, void *v)
{
    int ret = 0;

    if (d == 0 || v == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        if (d->parser != 0)
            ret = 1;
        else
            d->parser = v;
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
