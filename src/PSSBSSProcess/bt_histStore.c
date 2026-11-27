/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_histInfo {
    unsigned char addr[8];
    int f8;
};

int bt_devAddFromHist(struct bt_histInfo *e) __asm__("FUN_081e1aa4");
struct bt_ldev *bt_ldevFind(unsigned char *addr) __asm__("FUN_081ef764");

int bt_histStore(struct bt_histInfo *e) __asm__("FUN_081f0d90");

int bt_histStore(struct bt_histInfo *e)
{
    struct bt_ldev *d;
    int ret = 18;

    if (e) {
        ret = bt_devAddFromHist(e);
        if (ret == 0) {
            d = bt_ldevFind(e->addr);
            if (d) {
                d->flags |= 2;
                if (e->f8)
                    d->flags |= 4;
                else
                    d->flags &= ~4;
            }
        }
    }
    return ret;
}
