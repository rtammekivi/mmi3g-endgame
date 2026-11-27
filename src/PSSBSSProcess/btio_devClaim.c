/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

struct btio_dev *btio_devClaim(const char *name, void *user, int excl) __asm__("FUN_0820df38");

struct btio_dev *btio_devClaim(const char *name, void *user, int excl)
{
    struct btio_dev *d = btio_devs;
    int i = 8;
    int want = 0;

    do {
        if (name != 0 && d->name != 0 && d->owner != 0 && StarRec_PAL_strcmp(name, d->name) == 0) {
            if (d->flags & 1 & (excl != 0))
                want = 1;
            if (d->user != 0)
                return 0;
            if (d->excl != want)
                return 0;
            d->user = user;
            return d;
        }
        d++;
    } while (--i != -1);
    return 0;
}
