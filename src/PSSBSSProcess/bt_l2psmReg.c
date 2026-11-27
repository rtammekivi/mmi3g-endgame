/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_l2regCheck(struct bt_l2reg *r) __asm__("FUN_082295b4");
int bt_l2psmReg(struct bt_l2reg *r) __asm__("FUN_08227918");

int bt_l2psmReg(struct bt_l2reg *r)
{
    unsigned short i;

    if (r == 0 || (r->psm != 0 && !(r->psm & 1)))
        return 1;
    if (bt_l2regCheck(r) != 0)
        return 5;
    if (r->mtu > 0x2a0)
        return 1;
    for (i = 0; i < 6; i++) {
        if (bt_glob.l2reg[i] == 0) {
            bt_glob.l2reg[i] = r;
            if (r->psm == 0x1101)
                r->psm = ((i & 0x3f80) << 2) | ((i << 1) & 0xff) | 0x1001;
            return 0;
        }
    }
    return 12;
}
