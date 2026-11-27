/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void bt_devClearAll(void) __asm__("FUN_081e0ba4");

void bt_devClearAll(void)
{
    unsigned i;

    for (i = 0;; i++) {
        if (i >= bt_devCount)
            break;
        if (bt_devs[i].list1) {
            internStarRec_PAL_free(bt_devs[i].list1);
            bt_devs[i].list1 = 0;
            bt_devs[i].n1 = 0;
        }
        if (bt_devs[i].list2) {
            internStarRec_PAL_free(bt_devs[i].list2);
            bt_devs[i].list2 = 0;
            bt_devs[i].n2 = 0;
        }
    }
    StarRec_PAL_memset(bt_devs, 0, sizeof bt_devs);
    bt_devCount = 0;
}
