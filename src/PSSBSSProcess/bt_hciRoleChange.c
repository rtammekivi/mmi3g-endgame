/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_lnk *bt_lnkByAddr(unsigned char *addr) __asm__("FUN_081edfe8");
void bt_lnkChanged(struct bt_lnk *l) __asm__("FUN_081ee2f4");

void bt_hciRoleChange(int len, unsigned char *p) __asm__("FUN_081ee9a8");

void bt_hciRoleChange(int len, unsigned char *p)
{
    struct bt_lnk *l = bt_lnkByAddr(p + 1);

    if (l) {
        bt_glob.f31 = p[0];
        bt_glob.reqSt = p[7];
        l->role = p[7];
        bt_lnkChanged(l);
    }
}
