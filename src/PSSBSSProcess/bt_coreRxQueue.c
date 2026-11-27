/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

struct bt_coreRx {
    struct dl dl;
    char pad8[0x20];
    unsigned char flags;
};

void bt_coreRxQueue(struct bt_coreRx *p) __asm__("FUN_081eac08");

void bt_coreRxQueue(struct bt_coreRx *p)
{
    dl_insertTail(&bt_coreListB, &p->dl);
    if (!(p->flags & 16))
        bt_coreKick();
}
