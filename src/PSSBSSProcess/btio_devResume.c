/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int bt_chResume(void *c) __asm__("FUN_081f3dbc");
void btio_lock(int h) __asm__("FUN_0820e670");
void btio_unlock(int h) __asm__("FUN_0820e67e");
int btio_devResume(struct btio_dev *d) __asm__("FUN_082269ac");

int btio_devResume(struct btio_dev *d)
{
    int ret = 0;

    btio_lock(d->f0);
    if (d->excl == 2) {
        int r;

        btio_unlock(d->f0);
        r = bt_chResume(&d->ch);
        ret = (r == 2 || r == 19) == 0;
        d->excl = 1;
        btio_lock(d->f0);
    }
    d->up = 0;
    btio_unlock(d->f0);
    __asm__ volatile ("" : : "r" (ret));
    return ret;
}
