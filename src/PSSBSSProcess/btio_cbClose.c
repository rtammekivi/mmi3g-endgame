/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int bt_chSendCtl(void *c, int on) __asm__("FUN_081f3e80");
void btio_lock(int h) __asm__("FUN_0820e670");
void btio_unlock(int h) __asm__("FUN_0820e67e");
int btio_cbClose(int on, const char *addr, struct btio_dev *d) __asm__("FUN_08226914");

int btio_cbClose(int on, const char *addr, struct btio_dev *d)
{
    char buf[20];
    int ret = 1;

    btio_lock(d->f0);
    if (d->f7 && StarRec_PAL_strcmp(bt_addr2str((char *)d->lnk.link + 0x3c, buf), addr) == 0) {
        btio_unlock(d->f0);
        if (on)
            bt_chSendCtl(&d->ch, 1);
        else
            bt_chSendCtl(&d->ch, 0);
        ret = 0;
        btio_lock(d->f0);
        d->f7 = 0;
    }
    btio_unlock(d->f0);
    return ret;
}
