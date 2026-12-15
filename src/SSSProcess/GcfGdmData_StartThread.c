/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int StarRec_PAL_ThreadInit(void **thread, void *fn, int prio);

int GcfGdmData_StartThread(struct GdmData *d, void *fn) __asm__("FUN_0804e70c");

int GcfGdmData_StartThread(struct GdmData *d, void *fn)
{
    int ret = 0;

    if (d == 0 || fn == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        if (StarRec_PAL_ThreadInit(&d->thread, fn, 3) != 0) {
            d->thread = 0;
            ret = 1;
        }
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
