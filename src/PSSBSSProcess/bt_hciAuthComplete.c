/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_lnk *bt_lnkByHandle(unsigned short h) __asm__("FUN_081ee118");
void bt_lnkAuthDone(struct bt_lnk *l) __asm__("FUN_081f34b0");

void bt_hciAuthComplete(int len, unsigned char *p) __asm__("FUN_081f3590");

void bt_hciAuthComplete(int len, unsigned char *p)
{
    struct bt_lnk *l = bt_lnkByHandle(le16_get(p + 1) & 0xfff);

    if (l == 0)
        return;
    bt_glob.f31 = p[0];
    bt_lnkAuthDone(l);
}
