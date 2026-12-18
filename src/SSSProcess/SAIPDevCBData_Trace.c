/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevCBData_Trace(struct SAIPDevCBData *d, const char *msg) __asm__("FUN_080f9248");

int SAIPDevCBData_Trace(struct SAIPDevCBData *d, const char *msg)
{
    int ret;

    if (d == 0)
        ret = 5;
    else if (msg == 0)
        ret = 4;
    else
        ret = SAIP_TraceError(d->trace, 0, d->instId, msg);
    return ret;
}
