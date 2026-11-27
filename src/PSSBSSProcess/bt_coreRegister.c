/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

struct bt_coreReg {
    struct dl dl;
    void *f8;
    void *fc;
    void *f10;
    void *f14;
};

int bt_coreRegister(struct bt_coreReg *r, unsigned char flags) __asm__("FUN_081ea5f8");

int bt_coreRegister(struct bt_coreReg *r, unsigned char flags)
{
    int ret = 5;

    if (r == 0)
        return 18;
    if (r->f8 == 0 && r->fc == 0 && r->f10 == 0 && r->f14 == 0)
        return 18;
    if (dl_contains(&bt_coreRegs, &r->dl) == 0) {
        if (!(flags & 1))
            dl_insertTail(&bt_coreRegs, &r->dl);
        else
            dl_insertHead(&bt_coreRegs, &r->dl);
        ret = 0;
    }
    return ret;
}
