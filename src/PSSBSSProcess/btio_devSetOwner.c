/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

void btio_devSetOwner(void *owner, const char *name) __asm__("FUN_0820e088");

void btio_devSetOwner(void *owner, const char *name)
{
    struct btio_dev *d = btio_devs;
    int i = 8;

    do {
        if (StarRec_PAL_strcmp(d->name, name) == 0) {
            d->owner = owner;
            return;
        }
        d++;
    } while (--i != -1);
}
