/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_pinOp {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
};

struct bt_pinOp *bt_pinOpAlloc(void) __asm__("FUN_081f2b64");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_lnkAuthReq(struct bt_lnk *l) __asm__("FUN_081f300c");

int bt_lnkAuthReq(struct bt_lnk *l)
{
    struct bt_pinOp *op;

    if (l->used != 3)
        return 1;
    if (l->f7b)
        return 0;
    op = bt_pinOpAlloc();
    if (op == 0)
        return 12;
    op->lnk = l;
    op->busy = 9;
    if (l->f79 == 0)
        l->f79 = 1;
    dl_insertTail(&bt_glob.hq[1], &op->dl);
    bt_hciKick();
    return 2;
}
