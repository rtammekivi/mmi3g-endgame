/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrConfig {
    int f0[262];
    int recordAll;
    int record;
    int f1056[208];
    int mode;
    int f1892[415];
    int rate;
};

extern char s_0815f174[], s_081609e8[];

int Srec_GetUtterance(void *srec, void *samples, int rate) __asm__("FUN_080c0f34");
int DsrF_GetUtterance(int handle, void *samples, int *count) __asm__("FUN_080b018c");

int DsrF_GetUtterance(int handle, void *samples, int *count)
{
    int ret = DsrF_CheckState(handle, DSR_ANY_STATE);

    if (ret == 0) {
        if (DSR_handles[handle]->config->record == 0
            && (DSR_handles[handle]->config->recordAll == 0 || DSR_handles[handle]->config->mode != 5)) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_081609e8);
            ret = 21;
        } else if (samples != 0 && count != 0)
            *count = Srec_GetUtterance(DSR_handles[handle]->srec, samples, DSR_handles[handle]->config->rate);
        else {
            ret = 21;
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f174);
        }
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
