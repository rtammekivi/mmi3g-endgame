/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int bt_chResume(void *c) __asm__("FUN_081f3dbc");
int bt_linkDrop(void *l) __asm__("FUN_081e7d00");
int bt_linkStop(void *l) __asm__("FUN_081e7d80");
int bt_linkFree(void *l) __asm__("FUN_081e7bb8");
void btio_devNotify(struct btio_dev *d, int code) __asm__("FUN_0820e858");
void btio_devFlush(struct btio_dev *d) __asm__("FUN_08226a20");
void btio_linkDown(struct btio_dev *d) __asm__("FUN_08227220");
int btio_cbDisc(struct btio_dev *d, unsigned char *ev) __asm__("FUN_08227254");
int btio_cbDisc2(struct btio_dev *d, unsigned char *ev) __asm__("FUN_082272c4");
int btio_cbEvent(struct btio_dev *d, unsigned char *ev) __asm__("FUN_08227338");
int btio_cbEvent2(struct btio_dev *d, unsigned char *ev) __asm__("FUN_082273c8");

void btio_linkDown(struct btio_dev *d)
{
    void *l = d->lk;

    bt_linkDrop(l);
    bt_linkStop(l);
    bt_linkFree(l);
}

int btio_cbDisc(struct btio_dev *d, unsigned char *ev)
{
    if (ev[0] != 4)
        return 0;
    d->f8c &= 0x73;
    btio_lnkRelease(&d->lnk, d->lnk.link, 19, 0);
    btio_linkDown(d);
    d->excl = 0;
    d->f7 = 0;
    btio_error((struct btio_dev *)d->f0, 1);
    btio_devNotify((struct btio_dev *)d->f0, 1);
    return 1;
}

int btio_cbDisc2(struct btio_dev *d, unsigned char *ev)
{
    if (ev[0] != 4)
        return 0;
    d->f8c &= 0x73;
    btio_lnkRelease(&d->lnk, d->lnk.link, 19, 0);
    btio_linkDown(d);
    d->excl = 0;
    d->up = 0;
    d->f7 = 0;
    btio_error((struct btio_dev *)d->f0, 1);
    btio_devNotify((struct btio_dev *)d->f0, 1);
    return 1;
}

int btio_cbEvent(struct btio_dev *d, unsigned char *ev)
{
    if (ev[0] == 2)
        bt_chResume(&d->ch);
    else if (ev[0] == 4) {
        d->f8c &= 0x73;
        btio_lnkRelease(&d->lnk, d->lnk.link, 19, 0);
        btio_devFlush(d);
        btio_linkDown(d);
        btio_error((struct btio_dev *)d->f0, 1);
        btio_devNotify((struct btio_dev *)d->f0, 1);
        d->excl = 0;
        d->up = 0;
        d->f7 = 0;
    }
    return 1;
}

int btio_cbEvent2(struct btio_dev *d, unsigned char *ev)
{
    if (ev[0] == 2)
        bt_chResume(&d->ch);
    else if (ev[0] == 4) {
        d->f8c &= 0x73;
        btio_lnkRelease(&d->lnk, d->lnk.link, 19, 0);
        btio_linkDown(d);
        btio_error((struct btio_dev *)d->f0, 1);
        btio_devNotify((struct btio_dev *)d->f0, 1);
        d->excl = 0;
        d->up = 0;
        d->f7 = 0;
    }
    return 1;
}
