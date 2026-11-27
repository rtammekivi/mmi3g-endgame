/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

unsigned bt_devIndex(const char *addr) __asm__("FUN_081e0994");
unsigned bt_devGetCount(void) __asm__("FUN_081e08b0");
struct bt_device_entry *bt_devGet(unsigned i) __asm__("FUN_081e08c8");

int bt_devProfileState(const char *addr, int mode) __asm__("FUN_081e0f34");

int bt_devProfileState(const char *addr, int mode)
{
    int ret = 0;
    unsigned i;
    struct bt_device_entry *d;

    i = bt_devIndex(addr);
    if (i >= bt_devGetCount())
        return 0;
    d = bt_devGet(i);
    if (mode == 2)
        d->f128 = 1;
    else if (mode == 1)
        d->f128 = 0;
    if (d->f120)
        ret = d->f128 ? 2 : 1;
    return ret;
}
