/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_secOp {
    struct dl dl;
    void (*cb)(void *ev);
    struct bt_lnk *lnk;
    char pad10[4];
    int f14;
    unsigned char st;
    char pad19[3];
    int f1c;
    unsigned char mask;
};

struct bt_pinOp {
    struct dl dl;
    unsigned char busy;
    char pad9[3];
    struct bt_lnk *lnk;
    char pad10[0x28 - 0x10];
    unsigned char f28;
};

struct bt_pinOp *bt_pinOpAlloc(void) __asm__("FUN_081f2b64");
int bt_lnkAuthReq(struct bt_lnk *l) __asm__("FUN_081f300c");

unsigned int bt_secStep(struct bt_secOp *op) __asm__("FUN_081f307c");

unsigned int bt_secStep(struct bt_secOp *op)
{
    unsigned int ret = 1;
    unsigned char bit = 1;
    unsigned char code;
    struct bt_lnk *l;
    struct bt_pinOp *p;

    if (op->f14 == 0)
        bit = 8;
    if ((op->mask & bit) && op->lnk->f7b == 0) {
        switch (op->lnk->f79) {
        case 0:
        case 5:
        case 7:
            l = op->lnk;
            if (~l->f78 & 1) {
                l->authReg = 0;
                l->f48 = op->f1c;
                ret = bt_lnkAuthReq(l);
                if (ret != 2)
                    ret = 1;
            }
            return ret;
        case 8:
            break;
        default:
            goto busy;
        }
    }
    bit <<= 1;
    if (op->mask & bit) {
        switch (op->lnk->f7a) {
        case 1:
            goto busy;
        case 0:
            if (bt_glob.f168 == 0)
                goto out;
            if (op->lnk->f78 & 2)
                return ret;
            op->lnk->f7a = 1;
            op->lnk->f48 = op->f1c;
            code = 12;
            goto alloc;
        }
    }
    bit <<= 1;
    if (op->mask & bit) {
        switch (op->lnk->f7b) {
        case 1:
        case 3:
            goto busy;
        case 0:
            if (op->lnk->f78 & 4)
                goto out;
            op->lnk->f7b = 1;
            code = 13;
            op->lnk->encReg = 0;
            goto alloc;
        }
    }
    ret = 0;
    if (op->lnk->f7a == 3)
        op->lnk->f7a = 0;
    goto out;
alloc:
    p = bt_pinOpAlloc();
    if (p == 0)
        goto out;
    p->busy = code;
    p->lnk = op->lnk;
    if (code == 13)
        p->f28 = 1;
    if (op->lnk->f78 == 0)
        dl_insertTail(&bt_glob.hq[1], &p->dl);
    else
        dl_insertHead(&bt_glob.hq[1], &p->dl);
busy:
    ret = 2;
out:
    return ret;
}
