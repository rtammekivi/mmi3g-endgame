/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int *btio_mapStatus(int *out, int code) __asm__("FUN_0820e7c4");

int *btio_mapStatus(int *out, int code)
{
    switch (code) {
    case 0:
        *out = 0;
        break;
    case 1:
        *out = 2;
        break;
    case 2:
        *out = 1;
        break;
    case 3:
        *out = 3;
        break;
    case 4:
        *out = 5;
        break;
    }
    return out;
}

void btio_error(struct btio_dev *d, int err)
{
    int ev[3];

    if (d->user != 0 && d->cb != 0)
        d->cb(btio_mapStatus(ev, err), d->ctx);
}
