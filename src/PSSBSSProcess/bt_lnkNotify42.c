/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_lnkNotify42(struct bt_lnk *l) __asm__("FUN_081f28f8");

void bt_lnkNotify42(struct bt_lnk *l)
{
    struct bt_reg *r;

    if (bt_glob.f31) {
        l->f78 |= 1;
        l->f7a = 0;
    }
    r = bt_glob.f168;
    if (r) {
        bt_glob.f30 = 42;
        bt_glob.req = l;
        bt_glob.f34 = r;
        r->cb(&bt_glob.f30);
    }
}
