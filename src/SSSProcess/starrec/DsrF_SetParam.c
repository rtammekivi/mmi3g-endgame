/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

#include <stdarg.h>

int DsrParam_ParseValuesV(void *param, int no, va_list args) __asm__("FUN_080a9b4c");
int DsrF_SetParam(int handle, int no, ...) __asm__("FUN_080aa180");

int DsrF_SetParam(int handle, int no, ...)
{
    int ret;
    va_list args;

    switch (no) {
    case 264:
    case 271:
    case 273:
    case 274:
    case 275:
        ret = DsrF_CheckState(handle, 3, 4, 14, 11, 13, DSR_END_STATES);
        break;
    case 259:
    case 260:
    case 261:
    case 262:
        ret = DsrF_CheckState(handle, 4, 14, 11, 13, DSR_END_STATES);
        break;
    case 270:
        ret = DsrF_CheckState(handle, 4, 14, 11, 13, DSR_END_STATES);
        break;
    default:
        ret = DsrF_CheckState(handle, DSR_ANY_STATE);
        break;
    }
    if (ret == 0) {
        va_start(args, no);
        ret = DsrParam_ParseValuesV((void *)handle, no, args);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
