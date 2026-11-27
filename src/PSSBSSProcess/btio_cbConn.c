/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

void btio_devNotify(struct btio_dev *d, int code) __asm__("FUN_0820e858");
void btio_linkDown(struct btio_dev *d) __asm__("FUN_08227220");
int btio_linkUp(struct btio_dev *d, void *addr) __asm__("FUN_0822744c");
int btio_cbConn(struct btio_dev *d, unsigned char *ev) __asm__("FUN_08227504");
int btio_cbConn2(struct btio_dev *d, unsigned char *ev) __asm__("FUN_082275cc");
void btio_rxCredit(struct btio_dev *d) __asm__("FUN_082270c0");
void btio_rxLimit(struct btio_dev *d) __asm__("FUN_082271c8");
void btio_txKick(struct btio_dev *d) __asm__("FUN_08226e20");

int btio_cbConn(struct btio_dev *d, unsigned char *ev)
{
    if (ev[0] == 2) {
        d->excl = 2;
        d->f8e = 0x8c;
        btio_rxLimit(d);
        btio_rxCredit(d);
        btio_txKick(d);
        btio_linkUp(d, (char *)*(int *)(ev + 0xc) + 0x3c);
        btio_error((struct btio_dev *)d->f0, 0);
        btio_devNotify((struct btio_dev *)d->f0, 0);
    } else if (ev[0] == 4) {
        d->f8c &= 0x73;
        btio_lnkRelease(&d->lnk, d->lnk.link, 19, 0);
        btio_linkDown(d);
        btio_error((struct btio_dev *)d->f0, 1);
        btio_devNotify((struct btio_dev *)d->f0, 1);
        d->excl = 0;
        d->f7 = 0;
    }
    return 1;
}

int btio_cbConn2(struct btio_dev *d, unsigned char *ev)
{
    if (ev[0] == 2) {
        d->excl = 2;
        d->f8e = 0x8c;
        btio_rxLimit(d);
        btio_rxCredit(d);
        btio_txKick(d);
        btio_linkUp(d, (char *)*(int *)(ev + 0xc) + 0x3c);
        btio_error((struct btio_dev *)d->f0, 0);
        btio_devNotify((struct btio_dev *)d->f0, 0);
    } else if (ev[0] == 4) {
        d->f8c &= 0x73;
        btio_linkDown(d);
        btio_lnkRelease(&d->lnk, d->lnk.link, 19, 0);
        d->excl = 0;
        d->up = 0;
        d->f7 = 0;
        btio_error((struct btio_dev *)d->f0, 2);
    }
    return 1;
}
