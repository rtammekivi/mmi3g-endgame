/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdm_Hash(const char *name) __asm__("FUN_0804dc84");

int GcfGdmData_GetCallId(struct GdmData *d, const char *name, int *id) __asm__("FUN_0804f25c");

int GcfGdmData_GetCallId(struct GdmData *d, const char *name, int *id)
{
    int ret = 0;

    if (d == 0 || name == 0 || id == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        *id = GcfGdm_Hash(name);
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
