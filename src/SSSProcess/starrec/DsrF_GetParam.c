/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

#include <stdarg.h>

int DsrParam_ScanValuesV(void *param, int no, va_list args) __asm__("FUN_080aa4e4");
int DsrF_GetParam(int handle, int no, ...) __asm__("FUN_080aacb0");

int DsrF_GetParam(int handle, int no, ...)
{
    int ret;
    va_list args;

    switch (no) {
    case 286:
    case 512:
    case 515:
    case 523:
        ret = DsrF_CheckState(handle, 1, DSR_ANY_STATE);
        break;
    case 516:
    case 517:
    case 518:
    case 519:
    case 520:
    case 521:
    case 522:
    case 524:
        ret = DsrF_CheckState(handle, 1, 2, DSR_ANY_STATE);
        break;
    default:
        ret = DsrF_CheckState(handle, DSR_ANY_STATE);
        break;
    }
    if (ret == 0) {
        va_start(args, no);
        ret = DsrParam_ScanValuesV((void *)handle, no, args);
        DsrParam_MutexSignal(DSR_handles[handle]->mutex);
    }
    return ret;
}
