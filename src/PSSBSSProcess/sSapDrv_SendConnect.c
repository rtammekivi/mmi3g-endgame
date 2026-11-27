/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

extern const char sap_connFmt[] __asm__("s_083527cc");
extern const char sap_connArgs[] __asm__("s_08352810");

int sSapDrv_SendConnect(struct SapDrv *d)
{
    int ret = 0;
    char fmt[65];
    char args[58];

    memcpy(fmt, sap_connFmt, 65);
    memcpy(args, sap_connArgs, 58);
    if (d == 0)
        ret = 2;
    else if (d->open != 1)
        ret = 1;
    else {
        StarRec_PAL_sprintf(args, fmt, d->id, 2, d->io.devId, 1, 0);
        if (d->io.send(d->io.handle, 0, args) != 0)
            ret = 1;
    }
    return ret;
}
