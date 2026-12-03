/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int bt_chSendCtl(void *c, int on) __asm__("FUN_081f3e80");
int bt_chResume(void *c) __asm__("FUN_081f3dbc");
void btio_setAddr(struct btio_dev *d, const void *addr) __asm__("FUN_0820e83c");
void btio_devNotify(struct btio_dev *d, int code) __asm__("FUN_0820e858");
int btio_devIsOpen(struct btio_dev *d) __asm__("FUN_08226778");
int btio_cbAccept(void) __asm__("FUN_0822678c");
int btio_cbCtl(struct btio_dev *d, unsigned char *ev) __asm__("FUN_0822679c");
int btio_cbResume(struct btio_dev *d) __asm__("FUN_082267c0");
int btio_cbResume2(struct btio_dev *d) __asm__("FUN_082267e8");
int btio_cbAccept2(void) __asm__("FUN_08226810");
int btio_cbOpen(struct btio_dev *d, unsigned char *ev) __asm__("FUN_08226820");
void btio_devReset(struct btio_dev *d, char *bufs, unsigned short n) __asm__("FUN_08226894");

int btio_devIsOpen(struct btio_dev *d)
{
    return d->flags & 1;
}

int btio_cbAccept(void)
{
    return 1;
}

int btio_cbCtl(struct btio_dev *d, unsigned char *ev)
{
    if (ev[0] == 1)
        bt_chSendCtl(&d->ch, 0);
    return 1;
}

int btio_cbResume(struct btio_dev *d)
{
    bt_chResume(&d->ch);
    d->excl = 1;
    return 1;
}

int btio_cbResume2(struct btio_dev *d)
{
    bt_chResume(&d->ch);
    d->excl = 1;
    return 1;
}

int btio_cbAccept2(void)
{
    return 1;
}

int btio_cbOpen(struct btio_dev *d, unsigned char *ev)
{
    if (ev[0] == 1) {
        int data = *(int *)(ev + 0xc);

        d->f7 = 1;
        d->lnk.f4 = 0;
        d->lnk.f0 = 0;
        d->lnk.link = data;
        btio_lnkOpen(&d->lnk, (char *)data + 0x3c, 0, &d->lnk.link);
        btio_setAddr((struct btio_dev *)d->f0, (char *)d->lnk.link + 0x3c);
        btio_devNotify((struct btio_dev *)d->f0, 5);
        d->excl = 1;
    }
    return 1;
}

void btio_devReset(struct btio_dev *d, char *bufs, unsigned short n)
{
    unsigned short i;

    if (d == 0 || (unsigned char)(d->flags - 1) > 1)
        return;
    d->excl = 0;
    d->up = 0;
    d->f7 = 0;
    d->q.prev = &d->q;
    d->q.next = &d->q;
    for (i = 0; i < n; i++)
        dl_insertHead(&d->q, (struct dl *)(bufs + i * 0x3c));
}
