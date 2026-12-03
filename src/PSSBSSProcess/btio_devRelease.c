/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int bt_srvReg(void *ch, struct btio_srv *s) __asm__("FUN_081f38f4");
int bt_srvSync(struct btio_srv *s) __asm__("FUN_081f392c");
int sppch_sdpRemove(void *r) __asm__("FUN_081fa124");
int btio_devResume(struct btio_dev *d) __asm__("FUN_082269ac");
void btio_devFlush(struct btio_dev *d) __asm__("FUN_08226a20");
int btio_srvRelease(struct btio_dev *d) __asm__("FUN_08226b9c");

int btio_srvRelease(struct btio_dev *d)
{
    if (bt_srvReg(&d->ch, d->u.srv) == 0) {
        d->u.srv->refs--;
        if (d->u.srv->refs == 0) {
            bt_srvSync(d->u.srv);
            sppch_sdpRemove(d->u.srv->rec);
            d->u.srv->used = 0;
        }
    }
}

int btio_devRelease(struct btio_dev *d)
{
    int r = btio_devResume(d);

    if ((d->flags & 1) && d->excl == 0) {
        btio_srvRelease(d);
        btio_devFlush(d);
        d->up = 0;
    }
    return r;
}
