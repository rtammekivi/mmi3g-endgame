/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

extern char s_0815f174[];

const char *DsrParam_GetError(void *param) __asm__("FUN_0810466c");
int DsrParam_Load(void *param, const char *file, int flags) __asm__("FUN_08104878");
int DsrF_LoadParams(unsigned int handle, const char *file, int flags) __asm__("FUN_080aa298");

int DsrF_LoadParams(unsigned int handle, const char *file, int flags)
{
    int ret;
    int err;

    if (handle > 63 || DSR_handles[handle] == 0)
        return 1;
    DsrParam_MutexWait(DSR_handles[handle]->mutex);
    if (file == 0) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f174);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        return 21;
    }
    ret = 0;
    err = DsrParam_Load(DSR_handles[handle]->param, file, flags);
    if (err != 0) {
        StarRec_PAL_strcpy(DSR_handles[handle]->message, DsrParam_GetError(DSR_handles[handle]->param));
        if (err == -5)
            ret = 9;
        else if (err == -6)
            ret = 5;
        else if (err == -2)
            ret = 3;
        else if (err == -4)
            ret = 6;
        else
            ret = 21;
    }
    DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    return ret;
}
