/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int hist_remove(const unsigned char *addr) __asm__("FUN_081e180c");
struct bt_ldev *bt_ldevFind(unsigned char *addr) __asm__("FUN_081ef764");

int bt_histForget(unsigned char *addr) __asm__("FUN_081f0d44");

int bt_histForget(unsigned char *addr)
{
    struct bt_ldev *d;
    int ret = 18;

    if (addr) {
        ret = hist_remove(addr);
        if (ret == 0) {
            d = bt_ldevFind(addr);
            if (d)
                d->flags &= ~6;
        }
    }
    return ret;
}
