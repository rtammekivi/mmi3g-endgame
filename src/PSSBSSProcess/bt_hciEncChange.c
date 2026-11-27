/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_lnk *bt_lnkByHandle(unsigned short h) __asm__("FUN_081ee118");
void bt_lnkEncDone(struct bt_lnk *l, unsigned char on) __asm__("FUN_081f32d8");

void bt_hciEncChange(int len, unsigned char *p) __asm__("FUN_081f33a0");

void bt_hciEncChange(int len, unsigned char *p)
{
    struct bt_lnk *l = bt_lnkByHandle(le16_get(p + 1) & 0xfff);

    if (l == 0)
        return;
    bt_glob.f31 = *p;
    p += 3;
    bt_lnkEncDone(l, *p);
}
