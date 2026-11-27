/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

void btio_lnkEvent(struct btio_lnkEv *ev)
{
    struct btio_dev *d = (struct btio_dev *)((char *)ev->lnk - 0xa4);
    unsigned char up = d->up;

    switch (ev->code) {
    case 7:
        if (ev->reason == 0) {
            if (up)
                btio_send(d, ev->data);
            else
                btio_devDrop(d);
        } else {
            d->excl = 0;
            btio_error((struct btio_dev *)d->f0, 2);
        }
        break;
    case 6:
        if (ev->status == 0) {
            d->excl = 0;
            btio_error((struct btio_dev *)d->f0, 2);
        }
        break;
    }
}
