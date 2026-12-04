/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

void btio_lock(int h) __asm__("FUN_0820e670");
void btio_unlock(int h) __asm__("FUN_0820e67e");
unsigned short btio_rxAvail(int h) __asm__("FUN_0820e69a");
int bt_l2Mtu(void *ch) __asm__("FUN_081f418c");
int bt_chCredit(void *ch, unsigned char n) __asm__("FUN_081f4234");
void btio_rxCredit(struct btio_dev *d) __asm__("FUN_082270c0");

void btio_rxCredit(struct btio_dev *d)
{
    int c;
    unsigned char n;
    int r;

    btio_unlock(d->f0);
    c = (signed char)((short)(d->f9c - btio_rxAvail(d->f0)) / bt_l2Mtu(&d->ch));
    btio_lock(d->f0);
    if (c > 0xff)
        n = 0xff;
    else
        n = c;
    if (d->f9e < n) {
        n -= d->f9e;
        btio_unlock(d->f0);
        r = bt_chCredit(&d->ch, n);
        btio_lock(d->f0);
        if (r == 0)
            d->f9e += n;
        d->f8e &= ~2;
    }
}

