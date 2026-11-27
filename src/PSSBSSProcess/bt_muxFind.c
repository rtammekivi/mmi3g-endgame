/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_muxFind(struct bt_muxL2 *l2, unsigned char *pm) __asm__("FUN_081f7240");

int bt_muxFind(struct bt_muxL2 *l2, unsigned char *pm)
{
    int ret = 1;
    unsigned int m;

    for (m = 0; m <= 6; m++) {
        if ((bt_glob.mux[m].flags & 2) && bt_glob.mux[m].f110 == l2) {
            *pm = m;
            ret = 0;
            break;
        }
    }
    return ret;
}
