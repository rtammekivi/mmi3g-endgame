/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

int DsrParam_LoadConfig(void *param, void *config) __asm__("FUN_08104c0c");
const char *DsrParam_GetF12(void *param) __asm__("FUN_0810466c");
int DsrF_ApplyParams(int handle) __asm__("FUN_080a98b4");
int DsrF_LoadConfig(int handle, void *config) __asm__("FUN_080a99f8");

extern char s_0815f174[];

int DsrF_LoadConfig(int handle, void *config)
{
    int ret = DsrF_CheckState(handle, DSR_ANY_STATE);
    int err;

    if (ret == 0) {
        err = 0;
        if (config == 0) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, s_0815f174);
            ret = 21;
        }
        if (ret == 0)
            err = DsrParam_LoadConfig(DSR_handles[handle]->param, config);
        if (err != 0) {
            StarRec_PAL_strcpy(DSR_handles[handle]->message, DsrParam_GetF12(DSR_handles[handle]->param));
            if (err == -6)
                ret = 5;
            else if (err == -2)
                ret = 3;
            else if (err == -3)
                ret = 4;
            else
                ret = 21;
        }
        if (ret == 0)
            ret = DsrF_ApplyParams(handle);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
