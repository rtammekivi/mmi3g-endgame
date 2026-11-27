/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

struct bt_corePkt {
    struct dl dl;
    char pad8[8];
    unsigned char id;
};

void bt_free(void *p) __asm__("FUN_0822788c");

void bt_coreTxDone(struct bt_corePkt *p, int err) __asm__("FUN_081eabb8");

void bt_coreTxDone(struct bt_corePkt *p, int err)
{
    if (err == 0) {
        dl_insertTail(&bt_coreListA, &p->dl);
        bt_coreKick();
    } else {
        bt_free(p);
        bt_coreTimer.f24(p->id);
    }
}
