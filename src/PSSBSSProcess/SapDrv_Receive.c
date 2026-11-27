/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

int SapDrv_Receive(struct SapDrv *d, int *len) __asm__("FUN_081646b4");

int SapDrv_Receive(struct SapDrv *d, int *len)
{
    struct SapDrvEvent ev;
    char buf[256];

    if (d != 0 && d->open == 1) {
        *len = d->io.recv(d->io.handle, buf, 256);
        if (*len != -1) {
            if (*len > 0) {
                d->idle = 0;
                ev.type = 2;
                ev.data = buf;
                ev.len = *len;
                d->cb(&ev, d->ctx);
            }
        }
    }
    return 0;
}
