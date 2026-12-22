/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

int Srec_GetAdaptiveParams(void *srec, void *params) __asm__("FUN_080b5a38");
int DsrF_GetAdaptiveParams(int handle, void *params) __asm__("FUN_080aba54");

extern char s_0815f6f4[];

int DsrF_GetAdaptiveParams(int handle, void *params)
{
    int ret = DsrF_CheckState(handle, 4, 11, 13, DSR_END_STATES);

    if (ret == 0) {
        ret = Srec_GetAdaptiveParams(DSR_handles[handle]->srec, params);
        if (ret != 0)
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f6f4);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
