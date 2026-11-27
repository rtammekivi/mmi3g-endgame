/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_secOp {
    struct dl dl;
    unsigned char busy;
    char pad9[0x1f];
    unsigned char mode;
    char pad29[3];
    int arg;
};

struct bt_hciTmr {
    char pad0[0x30];
    void *f30;
};

extern struct bt_hciTmr bt_hciTmrA __asm__("d_083d6ea8");
extern struct dl bt_hq1 __asm__("d_083d6d74");

struct bt_secOp *bt_pinOpAlloc(void) __asm__("FUN_081f2b64");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
void bt_hciKick(void) __asm__("FUN_081ebc34");

int bt_secOpQueue5(void *cb, int arg) __asm__("FUN_081f37c8");

int bt_secOpQueue5(void *cb, int arg)
{
    struct bt_secOp *op;

    if (cb == 0)
        return 18;
    op = bt_pinOpAlloc();
    if (op == 0)
        return 12;
    op->busy = 14;
    op->arg = arg;
    op->mode = 5;
    bt_hciTmrA.f30 = cb;
    dl_append(&bt_hq1, &op->dl);
    bt_hciKick();
    return 2;
}
