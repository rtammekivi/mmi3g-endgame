/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_lnk *bt_lnkByHandle(unsigned short h) __asm__("FUN_081ee118");
int bt_coreCmdDone(unsigned short op) __asm__("FUN_081ea7c8");
void bt_lnkModeChanged(struct bt_lnk *l) __asm__("FUN_081ee444");

void bt_hciModeChange(int len, unsigned char *p) __asm__("FUN_081ee8dc");

void bt_hciModeChange(int len, unsigned char *p)
{
    struct bt_lnk *l = bt_lnkByHandle(le16_get(p + 1) & 0xfff);

    if (l == 0)
        return;
    bt_glob.f31 = p[0];
    bt_glob.reqSt = p[3];
    l->mode = p[3];
    if (p[0] == 0)
        bt_glob.intv = le16_get(p + 4);
    if (p[3] == 0) {
        l->f88 = 1;
        bt_coreCmdDone(l->handle);
    } else if (p[3] == 1 || p[3] == 3)
        l->f88 = 0;
    bt_lnkModeChanged(l);
}
