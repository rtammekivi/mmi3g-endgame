/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_lnkModeCheck(struct bt_lnk *l, unsigned char op) __asm__("FUN_081ef658");

int bt_lnkModeCheck(struct bt_lnk *l, unsigned char op)
{
    unsigned char want;

    if (l == 0)
        return 18;
    if (bt_glob.hciState > 1)
        return 22;
    if (op == 23)
        want = 3;
    else
        want = (op == 21) * 2;
    if (l->used != 3 || l->mode != want)
        return 1;
    if (l->busy)
        return 19;
    return 0;
}
